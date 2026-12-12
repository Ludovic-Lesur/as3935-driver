/*
 * as3935_hw.h
 *
 *  Created on: 08 dec. 2026
 *      Author: Ludo
 */

#ifndef __AS3935_HW_H__
#define __AS3935_HW_H__

#ifndef AS3935_DRIVER_DISABLE_FLAGS_FILE
#include "as3935_driver_flags.h"
#endif
#include "as3935.h"
#include "types.h"

#ifndef AS3935_DRIVER_DISABLE

/*** AS3935 HW structures ***/

/*!******************************************************************
 * \fn AS3935_gpio_irq_cb_t
 * \brief AS3935 GPIO interrupt callback.
 *******************************************************************/
typedef void (*AS3935_gpio_irq_cb_t)(void);

/*** AS3935 HW functions ***/

/*!******************************************************************
 * \fn AS3935_status_t AS3935_HW_init(void)
 * \brief Init AS3935 hardware interface.
 * \param[in]   none
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_HW_init(void);

/*!******************************************************************
 * \fn AS3935_status_t AS3935_HW_de_init(void)
 * \brief Release AS3935 hardware interface.
 * \param[in]   none
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_HW_de_init(void);

/*!******************************************************************
 * \fn AS3935_status_t AS3935_HW_i2c_write(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes, uint8_t stop_flag)
 * \brief Write data to sensor over I2C bus.
 * \param[in]   i2c_address: 7-bits sensor address.
 * \param[in]   data: Byte array to send.
 * \param[in]   data_size_bytes: Number of bytes to send.
 * \param[in]   stop_flag: Generate stop condition at the end of the transfer if non zero.
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_HW_i2c_write(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes, uint8_t stop_flag);

/*!******************************************************************
 * \fn AS3935_status_t AS3935_HW_i2c_read(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes)
 * \brief Read data from sensor over I2C bus.
 * \param[in]   i2c_address: 7-bits sensor address.
 * \param[in]   data_size_bytes: Number of bytes to read.
 * \param[out]  data: Byte array that will contain the read data.
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_HW_i2c_read(uint8_t i2c_address, uint8_t* data, uint8_t data_size_bytes);

/*!******************************************************************
 * \fn AS3935_status_t AS3935_HW_delay_milliseconds(uint32_t delay_ms)
 * \brief Delay function.
 * \param[in]   delay_ms: Delay to wait in ms.
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_HW_delay_milliseconds(uint32_t delay_ms);

/*!******************************************************************
 * \fn AS3935_status_t AS3935_HW_set_gpio_interrupt(uint8_t enable, AS3935_gpio_irq_cb_t gpio_irq_callback)
 * \brief Set IRQ pin interrupt state.
 * \param[in]   enable: Disable (0) or enable (otherwise) the IRQ pin interrupt.
 * \param[in]   gpio_irq_callback: Function to call on IRQ pin rising edge.
 * \param[out]  none
 * \retval      Function execution status.
 *******************************************************************/
AS3935_status_t AS3935_HW_set_gpio_interrupt(uint8_t enable, AS3935_gpio_irq_cb_t gpio_irq_callback);

#endif /* AS3935_DRIVER_DISABLE */

#endif /* __AS3935_HW_H__ */
