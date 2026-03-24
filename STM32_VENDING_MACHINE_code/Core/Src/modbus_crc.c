#include "modbus_crc.h"

// Tính CRC16 cho khung Modbus RTU
uint16_t Modbus_CRC16(uint8_t *buffer, uint16_t length) {
    uint16_t crc = 0xFFFF;

    for (uint16_t i = 0; i < length; i++) {
        crc ^= buffer[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x0001) {
                crc >>= 1;
                crc ^= 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

// Xác thực CRC từ frame nhận về
uint8_t Modbus_Validate_CRC(uint8_t *buffer, uint16_t length) {
    if (length < 2) return 0;  // frame quá ngắn

    uint16_t crc_calc = Modbus_CRC16(buffer, length - 2);
    uint16_t crc_recv = buffer[length - 2] | (buffer[length - 1] << 8);

    return (crc_calc == crc_recv);
}
