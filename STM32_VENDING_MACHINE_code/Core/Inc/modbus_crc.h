//#ifndef INC_MODBUS_CRC_H_
//#define INC_MODBUS_CRC_H_
//
//#include "stm32f4xx_hal.h"
//
//uint16_t Modbus_CRC16(uint8_t *buf, uint16_t len);
//
//#endif

#ifndef INC_MODBUS_CRC_H_
#define INC_MODBUS_CRC_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>

uint16_t Modbus_CRC16(uint8_t *buffer, uint16_t length);
uint8_t Modbus_Validate_CRC(uint8_t *buffer, uint16_t length);

#endif /* INC_MODBUS_CRC_H_ */
