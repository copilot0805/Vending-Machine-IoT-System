/*
 * app_sensor.c
 *
 *  Created on: Dec 14, 2025
 *      Author: DELL
 */

#include "app_sensor.h"
#include "modbus_shtc3.h"
#include "software_timer.h"
#include "lcd.h"
#include <stdio.h>
#include <string.h>

extern UART_HandleTypeDef huart2; // Nối ESP8266
extern UART_HandleTypeDef huart3; // Nối Cảm biến

static int16_t env_temp = 0;
static int16_t env_humi = 0;
static char lcd_buf[32];
static char esp_buf[32];

void Sensor_Init(void) {
    setTimer(1, 5000);
}

void Sensor_Process_Task(void) {
    if (isFlag(1)) {
        setTimer(1, 5000);

        if (SHTC3_ReadData(&huart3, &env_temp, &env_humi) == HAL_OK) {

            int16_t t_int = env_temp / 10;
            int16_t t_frac = (env_temp < 0) ? (-env_temp % 10) : (env_temp % 10);
            int16_t h_int = env_humi / 10;
            int16_t h_frac = env_humi % 10;

            sprintf(lcd_buf, "T:%d.%d H:%d.%d  ", t_int, t_frac, h_int, h_frac);
            lcd_show_string(10, 300, lcd_buf, BLUE, WHITE, 16, 0);

            sprintf(esp_buf, "ENV:%d,%d\n", env_temp, env_humi);
            HAL_UART_Transmit(&huart2, (uint8_t*)esp_buf, strlen(esp_buf), 100);

        } else {
            lcd_show_string(10, 300, "SENSOR ERROR   ", RED, WHITE, 16, 0);
        }
    }
}
