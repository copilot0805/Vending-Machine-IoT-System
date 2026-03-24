/*
 * app_vending.h
 *
 *  Created on: Nov 27, 2025
 *      Author: DELL
 */

#ifndef INC_APP_VENDING_H_
#define INC_APP_VENDING_H_

#include "main.h"

// Định nghĩa các trạng thái của máy
typedef enum {
    IDLE,
    ITEM_SELECTED,
    GETTING_PAYMENT,
    VALIDATING,
    DISPENSING,
    RETURNING_CHANGE,
    ADMIN_MENU,
    ADMIN_EDIT_ITEM,
    ADMIN_SET_PRICE,
    ADMIN_SET_QUANTITY
} MachineState;

// Cấu trúc sản phẩm
typedef struct {
    char name[16];
    uint32_t price;
    uint16_t quantity;
} Product;

// Các hàm chính
void Vending_Init(void);
void Vending_Loop(void);

#endif /* INC_APP_VENDING_H_ */
