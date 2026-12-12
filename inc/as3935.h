/*
 * as3935.h
 *
 *  Created on: 08 dec. 2026
 *      Author: Ludo
 */

#ifndef __AS3935_H__
#define __AS3935_H__

#ifndef AS3935_DRIVER_DISABLE_FLAGS_FILE
#include "as3935_driver_flags.h"
#endif
#include "error.h"
#include "types.h"

/*** AS3935 structures ***/

/*!******************************************************************
 * \enum AS3935_status_t
 * \brief AS3935 driver error codes.
 *******************************************************************/
typedef enum {
    // Driver errors.
    AS3935_SUCCESS = 0,
    AS3935_ERROR_NULL_PARAMETER,
    AS3935_ERROR_ANTENNA_TUNING,
    AS3935_ERROR_TRCO_CALIBRATION,
    AS3935_ERROR_SRCO_CALIBRATION,
    // Low level drivers errors.
    AS3935_ERROR_HW_FUNCTION_NOT_IMPLEMENTED,
    AS3935_ERROR_BASE_GPIO = ERROR_BASE_STEP,
    AS3935_ERROR_BASE_I2C = (AS3935_ERROR_BASE_GPIO + AS3935_DRIVER_GPIO_ERROR_BASE_LAST),
    AS3935_ERROR_BASE_DELAY = (AS3935_ERROR_BASE_I2C + AS3935_DRIVER_I2C_ERROR_BASE_LAST),
    // Last base value.
    AS3935_ERROR_BASE_LAST = (AS3935_ERROR_BASE_DELAY + AS3935_DRIVER_DELAY_ERROR_BASE_LAST)
} AS3935_status_t;

#ifndef AS3935_DRIVER_DISABLE

/*!******************************************************************
 * \fn AS3935_process_cb_t
 * \brief AS3935 process callback.
 *******************************************************************/
typedef void (*AS3935_process_cb_t)(void);

/*!******************************************************************
 * \fn AS3935_lightning_detection_cb_t
 * \brief AS3935 lightning detection callback.
 *******************************************************************/
typedef void (*AS3935_lightning_detection_cb_t)(uint8_t distance_km);

/*** AS3935 functions ***/

/*!******************************************************************
 * \fn AS3935_status_t AS3935_init(void)
 * \brief Init AS3935 driver.
 * \param[in]   none
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_init(void);

/*!******************************************************************
 * \fn AS3935_status_t AS3935_de_init(void)
 * \brief Release AS3935 driver.
 * \param[in]   none
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_de_init(void);

/*!******************************************************************
 * \fn AS3935_status_t AS3935_antenna_tuning(uint8_t i2c_address, uint32_t* lco_frequency_hz)
 * \brief Perform AS3935 antenna tuning.
 * \param[in]   i2c_address: I2C address of the sensor.
 * \param[out]  lco_frequency_hz: Pointer to measured LCO frequency in Hz.
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_antenna_tuning(uint8_t i2c_address, uint32_t* lco_frequency_hz);

/*!******************************************************************
 * \fn AS3935_status_t AS3935_configure(uint8_t i2c_address)
 * \brief Configure lightning detection.
 * \param[in]   i2c_address: I2C address of the sensor.
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_configure(uint8_t i2c_address);

/*!******************************************************************
 * \fn AS3935_status_t AS3935_start_lightning_detection(uint8_t i2c_address, AS3935_process_cb_t process_callback)
 * \brief Start lightning detection.
 * \param[in]   i2c_address: I2C address of the sensor.
 * \param[in]   process_callback: Function to call when the driver has to be processed.
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_start_lightning_detection(uint8_t i2c_address, AS3935_process_cb_t process_callback);

/*!******************************************************************
 * \fn AS3935_status_t AS3935_stop_lightning_detection(uint8_t i2c_address)
 * \brief Stop lightning detection.
 * \param[in]   i2c_address: I2C address of the sensor.
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_stop_lightning_detection(uint8_t i2c_address);

/*!******************************************************************
 * \fn AS3935_status_t AS3935_process(uint8_t i2c_address, AS3935_lightning_detection_cb_t lightning_detection_callback)
 * \brief Function to call in main context after IRQ pin has been triggered.
 * \param[in]   i2c_address: I2C address of the sensor.
 * \param[in]   lightning_detection_callback: Function to call when a lightning has been detected.
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_process(uint8_t i2c_address, AS3935_lightning_detection_cb_t lightning_detection_callback);

/*******************************************************************/
#define AS3935_exit_error(base) { ERROR_check_exit(as3935_status, AS3935_SUCCESS, base) }

/*******************************************************************/
#define AS3935_stack_error(base) { ERROR_check_stack(as3935_status, AS3935_SUCCESS, base) }

/*******************************************************************/
#define AS3935_stack_exit_error(base, code) { ERROR_check_stack_exit(as3935_status, AS3935_SUCCESS, base, code) }

#endif /* AS3935_DRIVER_DISABLE */

#endif /* __AS3935_H__ */
