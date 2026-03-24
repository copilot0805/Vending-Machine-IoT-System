//#ifndef INC_MODBUS_SHTC3_H_
//#define INC_MODBUS_SHTC3_H_
//
//#include "stm32f4xx_hal.h"
//
//HAL_StatusTypeDef SHTC3_ReadData(UART_HandleTypeDef *huart, int16_t *temperature, int16_t *humidity);
//HAL_StatusTypeDef SHTC3_ReadId(UART_HandleTypeDef *huart, uint16_t *id);
//
//#endif /* INC_MODBUS_SHTC3_H_ */

#ifndef INC_MODBUS_SHTC3_H_
#define INC_MODBUS_SHTC3_H_

#include "stm32f4xx_hal.h"

HAL_StatusTypeDef SHTC3_ReadData(UART_HandleTypeDef *huart, int16_t *temp, int16_t *humi);

#endif /* INC_MODBUS_SHTC3_H_ */
