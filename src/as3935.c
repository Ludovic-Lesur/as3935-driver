/*
 * as3935.c
 *
 *  Created on: 08 dec. 2026
 *      Author: Ludo
 */

#include "as3935.h"

#ifndef AS3935_DRIVER_DISABLE_FLAGS_FILE
#include "as3935_driver_flags.h"
#endif
#include "as3935_hw.h"
#include "maths.h"
#include "types.h"

#ifndef AS3935_DRIVER_DISABLE

/*** AS3935 local macros ***/

#define AS3935_WRITE_COMMAND_BUFFER_SIZE    2

#ifdef AS3935_DRIVER_MODE_INDOOR
#define AS3935_AFE_GAIN_BOOST               0b10010
#else
#define AS3935_AFE_GAIN_BOOST               0b01110
#endif

#define AS3935_RESET_DELAY_MS               10

#define AS3935_COMMAND_VALUE                0x96

#define AS3935_TUN_CAP_RANGE                16

#define AS3935_LCO_TARGET_FREQUENCY_HZ      500000
#define AS3935_LCO_TARGET_TENTH_PERCENT     35
#define AS3935_LCO_DIVIDER                  64
#define AS3935_LCO_ACQUISITION_DELAY_MS     100

#define AS3935_CALIBRATION_DELAY_MS         10

#define AS3935_INTERRUPT_DELAY_MS           5
#define AS3935_INTERRUPT_NOISE_LEVEL        0b0001
#define AS3935_INTERRUPT_DISTURBER          0b0100
#define AS3935_INTERRUPT_LIGHTNING          0b1000

#define AS3935_DISTANCE_OUT_OF_RANGE        0b111111

/*** AS3935 local structures ***/

/*******************************************************************/
typedef enum {
    AS3935_REGISTER_AFE_MODE = 0x00,
    AS3935_REGISTER_DETECTION = 0x01,
    AS3935_REGISTER_FILTER = 0x02,
    AS3935_REGISTER_INTERRUPT = 0x03,
    AS3935_REGISTER_ENERGY_LOW = 0x04,
    AS3935_REGISTER_ENERGY_MIDDLE = 0x05,
    AS3935_REGISTER_ENERGY_HIGH = 0x06,
    AS3935_REGISTER_DISTANCE = 0x07,
    AS3935_REGISTER_TUNING = 0x08,
    AS3935_REGISTER_TRCO_CALIBRATION = 0x3A,
    AS3935_REGISTER_SRCO_CALIBRATION = 0x3B,
    AS3935_REGISTER_PRESET_DEFAULT = 0x3C,
    AS3935_REGISTER_CALIB_RCO = 0x3D,
    AS3935_REGISTER_LAST
} AS3935_register_t;

/*******************************************************************/
typedef struct {
    AS3935_process_cb_t process_callback;
    volatile uint8_t process_flag;
    volatile uint32_t irq_pin_edge_count;
    volatile uint32_t irq_pin_edge_increment;
} AS3935_context_t;

/*** AS3935 local global variables ***/

static AS3935_context_t as3935_ctx = {
    .process_callback = NULL,
    .process_flag = 0,
    .irq_pin_edge_count = 0,
    .irq_pin_edge_increment = 0
};

/*** AS3935 local functions ***/

/*******************************************************************/
static void _AS3935_gpio_irq_callback(void) {
    // Set process flag.
    as3935_ctx.process_flag = 1;
    // Call applicative callback.
    if (as3935_ctx.process_callback != NULL) {
        as3935_ctx.process_callback();
    }
}

/*******************************************************************/
static void _AS3935_antenna_tuning_irq_callback(void) {
    // Increment edge count.
    as3935_ctx.irq_pin_edge_count += as3935_ctx.irq_pin_edge_increment;
}

/*******************************************************************/
static AS3935_status_t _AS3935_write_register(uint8_t i2c_address, AS3935_register_t register_address, uint8_t value) {
    // Local variables.
    AS3935_status_t status = AS3935_SUCCESS;
    uint8_t register_write_command[AS3935_WRITE_COMMAND_BUFFER_SIZE] = { register_address, value };
    // I2C transfer.
    status = AS3935_HW_i2c_write(i2c_address, register_write_command, AS3935_WRITE_COMMAND_BUFFER_SIZE, 1);
    if (status != AS3935_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
static AS3935_status_t _AS3935_read_register(uint8_t i2c_address, AS3935_register_t register_address, uint8_t* value) {
    // Local variables.
    AS3935_status_t status = AS3935_SUCCESS;
    AS3935_register_t local_addr = register_address;
    // I2C transfer.
    status = AS3935_HW_i2c_write(i2c_address, &local_addr, 1, 0);
    if (status != AS3935_SUCCESS) goto errors;
    status = AS3935_HW_i2c_read(i2c_address, value, 1);
    if (status != AS3935_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
static AS3935_status_t _AS3935_write_field(uint8_t i2c_address, AS3935_register_t register_address, uint8_t value, uint8_t mask, uint8_t shift) {
    // Local variables.
    AS3935_status_t status = AS3935_SUCCESS;
    uint8_t reg_value = 0;
    // Register current value.
    status = _AS3935_read_register(i2c_address, register_address, &reg_value);
    if (status != AS3935_SUCCESS) goto errors;
    // Change field.
    reg_value &= ~(mask << shift);
    reg_value |= ((value & mask) << shift);
    // Write register.
    status = _AS3935_write_register(i2c_address, register_address, reg_value);
    if (status != AS3935_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
static AS3935_status_t _AS3935_turn_off(uint8_t i2c_address) {
    // Local variables.
    AS3935_status_t status = AS3935_SUCCESS;
    uint8_t reg_value = 0;
    // Disable interrupts.
    status = AS3935_HW_set_gpio_interrupt(0, NULL);
    // Turn IRQ pin off.
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_TUNING, 0, 0x07, 5);
    // Turn sensor off.
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_AFE_MODE, 1, 0x01, 0);
    // Clear interrupts.
    status = _AS3935_read_register(i2c_address, AS3935_REGISTER_INTERRUPT, &reg_value);
    // Reset context.
    as3935_ctx.process_callback = NULL;
    as3935_ctx.process_flag = 0;
    // Return status.
    return status;
}

/*** AS3935 functions ***/

/*******************************************************************/
AS3935_status_t AS3935_init(void) {
    // Local variables.
    AS3935_status_t status = AS3935_SUCCESS;
    // Init hardware interface.
    status = AS3935_HW_init();
    if (status != AS3935_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
AS3935_status_t AS3935_de_init(void) {
    // Local variables.
    AS3935_status_t status = AS3935_SUCCESS;
    // Release hardware interface.
    status = AS3935_HW_de_init();
    return status;
}

/*******************************************************************/
AS3935_status_t AS3935_antenna_tuning(uint8_t i2c_address, uint32_t* lco_frequency_hz) {
    // Local variables.
    AS3935_status_t status = AS3935_SUCCESS;
    uint32_t frequency_hz = 0;
    int32_t delta_hz = 0;
    uint32_t delta_hz_absolute = 0;
    uint32_t delta_hz_ref = 0xFFFFFFFF;
    uint8_t tun_cap = 0;
    uint8_t tun_cap_ref = 0;
    uint8_t reg_value = 0;
    // Disable GPIO interrupt.
    status = AS3935_HW_set_gpio_interrupt(0, NULL);
    if (status != AS3935_SUCCESS) goto errors;
    // Dummy read to reset sensor I2C state machine.
    _AS3935_read_register(i2c_address, AS3935_REGISTER_AFE_MODE, &reg_value);
    // Turn sensor on.
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_AFE_MODE, 0, 0x01, 0);
    if (status != AS3935_SUCCESS) goto errors;
    // Display LCO frequency divided by 64 on IRQ pin.
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_INTERRUPT, 0x02, 0x03, 6);
    if (status != AS3935_SUCCESS) goto errors;
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_TUNING, 1, 0x01, 7);
    if (status != AS3935_SUCCESS) goto errors;
    // Capacitor bank loop.
    for (tun_cap = 0; tun_cap < AS3935_TUN_CAP_RANGE; tun_cap++) {
        // Write configuration.
        status = _AS3935_write_field(i2c_address, AS3935_REGISTER_TUNING, tun_cap, 0x0F, 0);
        if (status != AS3935_SUCCESS) goto errors;
        // Reset counter.
        as3935_ctx.irq_pin_edge_count = 0;
        // Enable interrupt.
        status = AS3935_HW_set_gpio_interrupt(1, &_AS3935_antenna_tuning_irq_callback);
        if (status != AS3935_SUCCESS) goto errors;
        // Acquisition.
        as3935_ctx.irq_pin_edge_increment = 1;
        status = AS3935_HW_delay_milliseconds(AS3935_LCO_ACQUISITION_DELAY_MS);
        as3935_ctx.irq_pin_edge_increment = 0;
        if (status != AS3935_SUCCESS) goto errors;
        // Disable interrupt.
        status = AS3935_HW_set_gpio_interrupt(0, NULL);
        if (status != AS3935_SUCCESS) goto errors;
        // Compute frequency.
        frequency_hz = ((as3935_ctx.irq_pin_edge_count * AS3935_LCO_DIVIDER * 1000) / (AS3935_LCO_ACQUISITION_DELAY_MS));
        // Compute delta.
        delta_hz = (((int32_t) frequency_hz) - ((int32_t) AS3935_LCO_TARGET_FREQUENCY_HZ));
        MATH_abs(delta_hz, delta_hz_absolute, uint32_t);
        // Compare to reference.
        if (delta_hz_absolute < delta_hz_ref) {
            // Update reference.
            delta_hz_ref = delta_hz_absolute;
            tun_cap_ref = tun_cap;
            if (lco_frequency_hz != NULL) {
                (*lco_frequency_hz) = frequency_hz;
            }
        }
    }
    // Write best configuration.
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_TUNING, tun_cap_ref, 0x0F, 0);
    if (status != AS3935_SUCCESS) goto errors;
    // Check if calibration is within 3.5%.
    if (((delta_hz_ref * 1000) / AS3935_LCO_TARGET_FREQUENCY_HZ) > AS3935_LCO_TARGET_TENTH_PERCENT) {
        status = AS3935_ERROR_ANTENNA_TUNING;
        goto errors;
    }
errors:
    _AS3935_turn_off(i2c_address);
    return status;
}

/*******************************************************************/
AS3935_status_t AS3935_configure(uint8_t i2c_address) {
    // Local variables.
    AS3935_status_t status = AS3935_SUCCESS;
    uint8_t reg_value = 0;
    // Dummy read to reset sensor I2C state machine.
    _AS3935_read_register(i2c_address, AS3935_REGISTER_AFE_MODE, &reg_value);
    // Reset registers.
    status = _AS3935_write_register(i2c_address, AS3935_REGISTER_PRESET_DEFAULT, AS3935_COMMAND_VALUE);
    if (status != AS3935_SUCCESS) goto errors;
    status = AS3935_HW_delay_milliseconds(AS3935_RESET_DELAY_MS);
    if (status != AS3935_SUCCESS) goto errors;
    // Set detector configuration.
    status = _AS3935_turn_off(i2c_address);
    if (status != AS3935_SUCCESS) goto errors;
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_AFE_MODE, AS3935_AFE_GAIN_BOOST, 0x1F, 1);
    if (status != AS3935_SUCCESS) goto errors;
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_DETECTION, AS3935_WATCHDOG_THRESHOLD, 0x0F, 0);
    if (status != AS3935_SUCCESS) goto errors;
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_DETECTION, AS3935_NOISE_FLOOR_LEVEL, 0x07, 4);
    if (status != AS3935_SUCCESS) goto errors;
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_FILTER, AS3935_SPIKE_REJECTION, 0x0F, 0);
    if (status != AS3935_SUCCESS) goto errors;
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_FILTER, AS3935_MINIMUM_NUMBER_OF_LIGHTNING, 0x03, 4);
    if (status != AS3935_SUCCESS) goto errors;
    // Mask disturber.
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_INTERRUPT, 1, 0x01, 5);
    if (status != AS3935_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
AS3935_status_t AS3935_start_lightning_detection(uint8_t i2c_address, AS3935_process_cb_t process_callback) {
    // Local variables.
    AS3935_status_t status = AS3935_SUCCESS;
    uint8_t reg_value = 0;
    // Dummy read to reset sensor I2C state machine.
    _AS3935_read_register(i2c_address, AS3935_REGISTER_AFE_MODE, &reg_value);
    // Start detection.
    status = _AS3935_write_field(i2c_address, AS3935_REGISTER_AFE_MODE, 0, 0x01, 0);
    if (status != AS3935_SUCCESS) goto errors;
    // Calibrate oscillators.
    status = _AS3935_write_register(i2c_address, AS3935_REGISTER_CALIB_RCO, AS3935_COMMAND_VALUE);
    if (status != AS3935_SUCCESS) goto errors;
    status = AS3935_HW_delay_milliseconds(AS3935_CALIBRATION_DELAY_MS);
    if (status != AS3935_SUCCESS) goto errors;
    // Check calibration.
    status = _AS3935_read_register(i2c_address, AS3935_REGISTER_TRCO_CALIBRATION, &reg_value);
    if (status != AS3935_SUCCESS) goto errors;
    if ((reg_value & 0xC0) != 0x80) {
        status = AS3935_ERROR_TRCO_CALIBRATION;
        goto errors;
    }
    status = _AS3935_read_register(i2c_address, AS3935_REGISTER_SRCO_CALIBRATION, &reg_value);
    if (status != AS3935_SUCCESS) goto errors;
    if ((reg_value & 0xC0) != 0x80) {
        status = AS3935_ERROR_SRCO_CALIBRATION;
        goto errors;
    }
    // Register callback.
    as3935_ctx.process_callback = process_callback;
    as3935_ctx.process_flag = 0;
    // Clear interrupt.
    status = _AS3935_read_register(i2c_address, AS3935_REGISTER_INTERRUPT, &reg_value);
    if (status != AS3935_SUCCESS) goto errors;
    // Enable GPIO interrupt.
    status = AS3935_HW_set_gpio_interrupt(1, &_AS3935_gpio_irq_callback);
    if (status != AS3935_SUCCESS) goto errors;
errors:
    return status;
}

/*******************************************************************/
AS3935_status_t AS3935_stop_lightning_detection(uint8_t i2c_address) {
    // Local variables.
    AS3935_status_t status = AS3935_SUCCESS;
    uint8_t reg_value = 0;
    // Dummy read to reset sensor I2C state machine.
    _AS3935_read_register(i2c_address, AS3935_REGISTER_AFE_MODE, &reg_value);
    // Stop detection.
    status = _AS3935_turn_off(i2c_address);
    if (status != AS3935_SUCCESS) goto errors;
errors:

    return status;
}

/*******************************************************************/
AS3935_status_t AS3935_process(uint8_t i2c_address, AS3935_lightning_detection_cb_t lightning_detection_callback) {
    // Local variables.
    AS3935_status_t status = AS3935_SUCCESS;
    uint8_t reg_value = 0;
    uint8_t distance_km = 0;
    // Check process flag.
    if (as3935_ctx.process_flag == 0) goto errors;
    // Clear flag.
    as3935_ctx.process_flag = 0;
    // Delay before interrupt reading.
    status = AS3935_HW_delay_milliseconds(AS3935_INTERRUPT_DELAY_MS);
    if (status != AS3935_SUCCESS) goto errors;
    // Dummy read to reset sensor I2C state machine.
    _AS3935_read_register(i2c_address, AS3935_REGISTER_AFE_MODE, &reg_value);
    // Read interrupt register.
    status = _AS3935_read_register(i2c_address, AS3935_REGISTER_INTERRUPT, &reg_value);
    if (status != AS3935_SUCCESS) goto errors;
    // Check source.
    if (((reg_value & 0x0F) == AS3935_INTERRUPT_LIGHTNING) && (lightning_detection_callback != NULL)) {
        // Read distance.
        status = _AS3935_read_register(i2c_address, AS3935_REGISTER_DISTANCE, &reg_value);
        if (status != AS3935_SUCCESS) goto errors;
        // Convert to kilometers.
        distance_km = (reg_value & 0x3F);
        // Check out of range.
        if (distance_km != AS3935_DISTANCE_OUT_OF_RANGE) {
            // Call applicative callback.
            lightning_detection_callback(distance_km);
        }
    }
errors:
    return status;
}

#endif /* AS3935_DRIVER_DISABLE */
