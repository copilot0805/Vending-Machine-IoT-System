
//#include "modbus_shtc3.h"
//#include "modbus_crc.h"
//
//#define RS485_EN_GPIO_Port GPIOA
//#define RS485_EN_Pin       GPIO_PIN_11   // chân DE/RE
//
//static void RS485_TX_Enable(void) {
//    HAL_GPIO_WritePin(RS485_EN_GPIO_Port, RS485_EN_Pin, GPIO_PIN_SET);
//}
//
//static void RS485_RX_Enable(void) {
//    HAL_GPIO_WritePin(RS485_EN_GPIO_Port, RS485_EN_Pin, GPIO_PIN_RESET);
//}
//
//HAL_StatusTypeDef SHTC3_ReadData(UART_HandleTypeDef *huart, int16_t *temperature, int16_t *humidity)
//{
//    uint8_t req[8];
//    uint8_t resp[9];
//
//    // Frame: SlaveAddr=0x01, Function=0x03, Start=0x0000, Len=0x0002
//    req[0] = 0x01;
//    req[1] = 0x03;
//    req[2] = 0x00;
//    req[3] = 0x00;
//    req[4] = 0x00;
//    req[5] = 0x02;
//
//    uint16_t crc = Modbus_CRC16(req, 6);
//    req[6] = crc & 0xFF;
//    req[7] = (crc >> 8) & 0xFF;
//
//    RS485_TX_Enable();
//    HAL_UART_Transmit(huart, req, 8, 100);
//    RS485_RX_Enable();
//
//    if (HAL_UART_Receive(huart, resp, 9, 200) != HAL_OK) {
//        return HAL_ERROR;
//    }
//
//    // Check CRC
//    uint16_t crc_calc = Modbus_CRC16(resp, 7);
//    uint16_t crc_recv = resp[7] | (resp[8] << 8);
//    if (crc_calc != crc_recv) {
//        return HAL_ERROR;
//    }
//
//    *temperature = (resp[3] << 8) | resp[4];
//    *humidity    = (resp[5] << 8) | resp[6];
//
//    return HAL_OK;
//}

#include "modbus_shtc3.h"
#include "modbus_crc.h"
#include "stm32f4xx_hal.h"
#include "main.h"

extern UART_HandleTypeDef huart3;


void RS485_TX_Enable() {
    HAL_GPIO_WritePin(RS485_EN_GPIO_Port, RS485_EN_Pin, GPIO_PIN_SET);
}
void RS485_RX_Enable() {
    HAL_GPIO_WritePin(RS485_EN_GPIO_Port, RS485_EN_Pin, GPIO_PIN_RESET);
}

HAL_StatusTypeDef SHTC3_ReadData(UART_HandleTypeDef *huart, int16_t *temp, int16_t *humi) {
    uint8_t txData[8] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x02};  // Slave=1, Function=3, Start=0x0000, Length=2
    uint16_t crc = Modbus_CRC16(txData, 6);
    txData[6] = crc & 0xFF;         // CRC Low
    txData[7] = (crc >> 8) & 0xFF;  // CRC High

    uint8_t rxData[9] = {0};

    RS485_TX_Enable();
    if (HAL_UART_Transmit(huart, txData, 8, 100) != HAL_OK) {
        RS485_RX_Enable();
        return HAL_ERROR;
    }
    while(__HAL_UART_GET_FLAG(huart, UART_FLAG_TC) == RESET);
    RS485_RX_Enable();

    if (HAL_UART_Receive(huart, rxData, 9, 200) != HAL_OK) {
        return HAL_ERROR;
    }

    // kiểm tra CRC
    uint16_t crc_calc = Modbus_CRC16(rxData, 7);
    uint16_t crc_recv = rxData[7] | (rxData[8] << 8);
    if (crc_calc != crc_recv) {
        return HAL_ERROR;
    }

    // parse dữ liệu
    *humi = (rxData[3] << 8) | rxData[4];
    *temp = (rxData[5] << 8) | rxData[6];

    return HAL_OK;
}
