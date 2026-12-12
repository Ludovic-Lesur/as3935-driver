/*
 * as3935_hw.c
 *
 *  Created on: 08 dec. 2026
 *      Author: Ludo
 */

#include "as3935_hw.h"

#ifndef AS3935_DRIVER_DISABLE_FLAGS_FILE
#include "as3935_driver_flags.h"
#endif
#include "as3935.h"
#include "types.h"

#ifndef AS3935_DRIVER_DISABLE

/*** AS3935 HW functions ***/

/*******************************************************************/
AS3935_status_t __attribute__((weak)) AS3935_HW_init(void) {
    // Local variables.
    AS3935_status_t status = AS3935_ERROR_HW_FUNCTION_NOT_IMPLEMENTED;
    /* To be implemented */
    return status;
}

/*******************************************************************/
AS3935_status_t __attribute__((weak)) AS3935_HW_de_init(void) {
    // Local variables.
    AS3935_status_t status = AS3935_ERROR_HW_FUNCTION_NOT_IMPLEMENTED;
    /* To be implemented */
    return status;
}

/*******************************************************************/
AS3935_status_t __attribute__((weak)) AS3935_HW_i2c_write(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes, uint8_t stop_flag) {
    // Local variables.
    AS3935_status_t status = AS3935_ERROR_HW_FUNCTION_NOT_IMPLEMENTED;
    /* To be implemented */
    UNUSED(i2c_address);
    UNUSED(data);
    UNUSED(data_size_bytes);
    UNUSED(stop_flag);
    return status;
}

/*******************************************************************/
AS3935_status_t __attribute__((weak)) AS3935_HW_i2c_read(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes) {
    // Local variables.
    AS3935_status_t status = AS3935_ERROR_HW_FUNCTION_NOT_IMPLEMENTED;
    /* To be implemented */
    UNUSED(i2c_address);
    UNUSED(data);
    UNUSED(data_size_bytes);
    return status;
}

/*******************************************************************/
AS3935_status_t __attribute__((weak)) AS3935_HW_delay_milliseconds(uint32_t delay_ms) {
    // Local variables.
    AS3935_status_t status = AS3935_ERROR_HW_FUNCTION_NOT_IMPLEMENTED;
    /* To be implemented */
    UNUSED(delay_ms);
    return status;
}

/*******************************************************************/
AS3935_status_t __attribute__((weak)) AS3935_HW_set_gpio_interrupt(uint8_t enable, AS3935_gpio_irq_cb_t gpio_irq_callback) {
    // Local variables.
    AS3935_status_t status = AS3935_ERROR_HW_FUNCTION_NOT_IMPLEMENTED;
    /* To be implemented */
    UNUSED(enable);
    UNUSED(gpio_irq_callback);
    return status;
}

#endif /* AS3935_DRIVER_DISABLE */
