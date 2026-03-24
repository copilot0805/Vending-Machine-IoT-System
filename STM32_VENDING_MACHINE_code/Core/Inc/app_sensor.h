/*
 * app_sensor.h
 *
 *  Created on: Dec 14, 2025
 *      Author: DELL
 */

#ifndef INC_APP_SENSOR_H_
#define INC_APP_SENSOR_H_

#include "main.h"

// Hàm khởi tạo (nếu cần thiết lập timer ban đầu)
void Sensor_Init(void);

// Hàm xử lý chính (gọi trong while 1)
void Sensor_Process_Task(void);

#endif /* INC_APP_SENSOR_H_ */
