#include "app_vending.h"
#include "lcd.h"
#include "button.h"
#include "software_timer.h"
#include <stdio.h>
#include <string.h>

// --- CẤU HÌNH PHÍM BẤM ---
#define BTN_5K      0   // Phím 1: Nạp 5k / Admin chọn món 1 / Nhập số 1
#define BTN_10K     1   // Phím 2: Nạp 10k / Admin chọn món 2 / Nhập số 2
#define BTN_20K     2   // Phím 3: Nạp 20k / Admin chọn món 3 / Nhập số 3
#define BTN_50K     3   // Phím 4: Nạp 50k / Admin chọn món 4 / Nhập số 4

#define BTN_ENTER   12  // Phím Enter (E)
#define BTN_CANCEL  14  // Phím Cancel/Back (B)
#define BTN_ADMIN   15  // Phím Admin (<)

extern UART_HandleTypeDef huart2;

GPIO_TypeDef* SERVO_PORTS[4] = {
    SERVO_GREEN_GPIO_Port,
    SERVO_YELLOW_GPIO_Port,
    SERVO_ORANGE_GPIO_Port,
    SERVO_GREY_GPIO_Port
};

uint16_t SERVO_PINS[4] = {
    SERVO_GREEN_Pin,
    SERVO_YELLOW_Pin,
    SERVO_ORANGE_Pin,
    SERVO_GREY_Pin
};

Product products[4] = {
    {"Nuoc Ngot", 10000, 10},
    {"Banh My",   15000, 5},
    {"Sua Tuoi",  5000, 8},
    {"Khan Giay", 5000,  20}
};

MachineState currentState = IDLE;
int8_t selectedItem = -1;
int purchaseQty = 0;
uint32_t totalCost = 0;
uint32_t moneyEntered = 0;

uint32_t adminInput = 0;

void Send_To_ESP(int id, int qty) {
    char buffer[32];

    sprintf(buffer, "STK:%d,%d\n", id, qty);

    HAL_UART_Transmit(&huart2, (uint8_t*)buffer, strlen(buffer), 200);
    HAL_Delay(50);
}


void Show_Idle_Menu() {
    lcd_clear(BLACK);
    lcd_show_string_center(0, 10, "MAY BAN HANG", RED, BLACK, 24, 1);
    char buf[30];
    for(int i=0; i<4; i++) {
        sprintf(buf, "%d.%s: %dk", i+1, products[i].name, products[i].price/1000);
        lcd_show_string(10, 50 + i*40, buf, WHITE, BLACK, 16, 1);

        sprintf(buf, "SL: %02d", products[i].quantity); // %02d để in số đẹp (05, 10)
        lcd_show_string(160, 50 + i*40, buf, YELLOW, BLACK, 16, 1);
    }
}

void UI_Update_Money() {
    char lcd_buf[32];
    sprintf(lcd_buf, "Da nap: %-10lu", moneyEntered);
    lcd_show_string(10, 100, lcd_buf, GREEN, BLACK, 24, 0);

    if (moneyEntered < totalCost) {
        sprintf(lcd_buf, "Thieu: %-10lu", totalCost - moneyEntered);
        lcd_show_string(10, 140, lcd_buf, RED, BLACK, 16, 0);
    } else {
        lcd_show_string(10, 140, "DU TIEN! Bam E    ", GREEN, BLACK, 16, 0);
    }
}

void UI_Show_Invalid_Money() {
    lcd_show_string(10, 180, "Menh gia sai!", RED, BLACK, 16, 0);
    HAL_Delay(500);
    lcd_show_string(10, 180, "             ", BLACK, BLACK, 16, 0); // Xóa thông báo
}


void Vending_Init(void) {
	HAL_Delay(2000);//!

	lcd_clear(BLACK);
	lcd_show_string_center(0, 100, "DANG DONG BO WIFI...", YELLOW, BLACK, 16, 1);

	for(int i = 0; i < 4; i++){
		Send_To_ESP(i, products[i].quantity);

		HAL_Delay(1500);
	}
	lcd_show_string_center(0, 140, "XONG!", GREEN, BLACK, 16, 1);
	HAL_Delay(500);

    Show_Idle_Menu();
}

void Vending_Loop(void) {
    char lcd_buf[32];

    switch (currentState) {

    case IDLE:
        for (int i = 0; i < 4; i++) {
            if (button_count[i] == 1) {
                selectedItem = i;
                lcd_clear(BLACK);
                lcd_show_string(10, 10, "Ban chon:", WHITE, BLACK, 16, 1);
                lcd_show_string(10, 40, products[selectedItem].name, CYAN, BLACK, 24, 1);
                lcd_show_string(10, 80, "Nhap SL (1-9):", WHITE, BLACK, 16, 1);

                purchaseQty = 0;
                currentState = ITEM_SELECTED;
                setTimer(0, 30000); // Timeout 30s
            }
        }

        if (button_count[BTN_ADMIN] > 300) {
            lcd_clear(BLUE);
            lcd_show_string_center(0, 100, "ADMIN MODE...", WHITE, BLUE, 24, 1);
            HAL_Delay(1000);

            lcd_clear(BLUE);
            lcd_show_string_center(0, 10, "QUAN LY KHO", WHITE, BLUE, 24, 1);
            lcd_show_string(10, 50, "Chon SP (1-4):", YELLOW, BLUE, 16, 1);
            for(int i=0; i<4; i++){
                sprintf(lcd_buf, "%d. %s", i+1, products[i].name);
                lcd_show_string(10, 80 + i*30, lcd_buf, WHITE, BLUE, 16, 1);
            }
            currentState = ADMIN_MENU;
        }
        break;

    case ITEM_SELECTED:
        if (button_count[BTN_CANCEL] == 1 || isFlag(0)) {
            Show_Idle_Menu();
            currentState = IDLE;
        }

        for(int i=1; i<=9; i++) {
            if (button_count[i] == 1) {
                purchaseQty = i;
                sprintf(lcd_buf, "SL: %d   ", purchaseQty);
                lcd_show_string(10, 120, lcd_buf, YELLOW, BLACK, 24, 0);
                setTimer(0, 30000);
            }
        }

        if (button_count[BTN_ENTER] == 1) {
            if (purchaseQty > 0 && purchaseQty <= products[selectedItem].quantity) {
                totalCost = products[selectedItem].price * purchaseQty;
                moneyEntered = 0;

                lcd_clear(BLACK);
                sprintf(lcd_buf, "Tong: %lu", totalCost);
                lcd_show_string(10, 20, lcd_buf, YELLOW, BLACK, 24, 1);
                lcd_show_string(10, 60, "Moi dua tien vao:", WHITE, BLACK, 16, 1);

                UI_Update_Money();

                currentState = GETTING_PAYMENT;
                setTimer(0, 60000);
            } else {
                lcd_show_string(10, 160, "Het hang/Loi SL", RED, BLACK, 16, 1);
                HAL_Delay(1000);
                Show_Idle_Menu();
                currentState = IDLE;
            }
        }
        break;

    case GETTING_PAYMENT:
        int money_value = 0;
        if (button_count[BTN_5K] == 1) money_value = 5000;
        else if (button_count[BTN_10K] == 1) money_value = 10000;
        else if (button_count[BTN_20K] == 1) money_value = 20000;
        else if (button_count[BTN_50K] == 1) money_value = 50000;

        for(int k=4; k<=9; k++) {
            if (button_count[k] == 1) {
                UI_Show_Invalid_Money();
                setTimer(0, 60000);
            }
        }

        if (money_value > 0) {
            moneyEntered += money_value;
            UI_Update_Money();
            setTimer(0, 60000);
        }

        if (button_count[BTN_ENTER] == 1) {
            if (moneyEntered >= totalCost) {
                currentState = VALIDATING;
            } else {
                lcd_show_string(10, 140, "Thieu tien!       ", RED, BLACK, 16, 0);
            }
        }

        if (button_count[BTN_CANCEL] == 1 || isFlag(0)) {
            totalCost = 0;
            currentState = RETURNING_CHANGE;
        }
        break;

    case VALIDATING:
        if (moneyEntered >= totalCost) {
            currentState = DISPENSING;
        } else {
            currentState = GETTING_PAYMENT;
        }
        break;

    case DISPENSING:
        lcd_clear(BLACK);
        char disp_buf[32];
        sprintf(disp_buf, "GIAO: %s", products[selectedItem].name);
        lcd_show_string_center(0, 80, disp_buf, GREEN, BLACK, 24, 1);

        sprintf(disp_buf, "SO LUONG: %d", purchaseQty);
        lcd_show_string_center(0, 120, disp_buf, WHITE, BLACK, 24, 1);

        products[selectedItem].quantity -= purchaseQty;
        Send_To_ESP(selectedItem, products[selectedItem].quantity);

        int total_blinks = purchaseQty * 3;
        GPIO_TypeDef* port = SERVO_PORTS[selectedItem];
        uint16_t pin = SERVO_PINS[selectedItem];

        for(int k = 0; k < total_blinks; k++) {
            HAL_GPIO_WritePin(port, pin, GPIO_PIN_SET);
            HAL_Delay(200);
            HAL_GPIO_WritePin(port, pin, GPIO_PIN_RESET);
            HAL_Delay(200);
        }

        currentState = RETURNING_CHANGE;
        break;

    case RETURNING_CHANGE:
        lcd_clear(BLACK);
        uint32_t change = 0;

        if (moneyEntered >= totalCost && totalCost > 0) {
            change = moneyEntered - totalCost;
            lcd_show_string_center(0, 60, "GIAO DICH OK", GREEN, BLACK, 24, 1);
        } else {
            change = moneyEntered;
            lcd_show_string_center(0, 60, "DA HUY", RED, BLACK, 24, 1);
        }

        if (change > 0) {
            sprintf(lcd_buf, "Tra lai: %lu", change);
            lcd_show_string_center(0, 120, lcd_buf, YELLOW, BLACK, 24, 1);
            lcd_show_string_center(0, 160, "Moi nhan tien", WHITE, BLACK, 16, 1);
            HAL_Delay(4000);
        } else {
            if (moneyEntered == 0 && totalCost == 0) {
                HAL_Delay(500);
            } else {
                lcd_show_string_center(0, 160, "CAM ON QUY KHACH", WHITE, BLACK, 16, 1);
                HAL_Delay(2000);
            }
        }

        moneyEntered = 0;
        totalCost = 0;
        selectedItem = -1;
        purchaseQty = 0;

        Show_Idle_Menu();
        currentState = IDLE;
        break;

    /* =================================================================
     * LOGIC ADMIN MENU
     * ================================================================= */
    case ADMIN_MENU:
        for (int i = 0; i < 4; i++) {
            if (button_count[i] == 1) {
                selectedItem = i;

                lcd_clear(BLUE);
                lcd_show_string_center(0, 20, "SUA THONG TIN", WHITE, BLUE, 24, 1);
                lcd_show_string_center(0, 60, products[selectedItem].name, YELLOW, BLUE, 24, 1);

                lcd_show_string(20, 110, "1. Sua GIA TIEN", WHITE, BLUE, 16, 1);
                lcd_show_string(20, 150, "2. Sua SO LUONG", WHITE, BLUE, 16, 1);

                currentState = ADMIN_EDIT_ITEM;
            }
        }

        if (button_count[BTN_CANCEL] == 1) {
            Show_Idle_Menu();
            currentState = IDLE;
        }
        break;

    case ADMIN_EDIT_ITEM:
        if (button_count[0] == 1) {
            adminInput = 0;
            lcd_clear(BLACK);
            lcd_show_string(10, 10, "SUA GIA BAN:", WHITE, BLACK, 24, 1);
            sprintf(lcd_buf, "Goc: %lu", products[selectedItem].price);
            lcd_show_string(10, 50, lcd_buf, YELLOW, BLACK, 16, 1);
            lcd_show_string(10, 90, "Moi: 0", GREEN, BLACK, 24, 1);
            currentState = ADMIN_SET_PRICE;
        }
        else if (button_count[1] == 1) {
            adminInput = 0;
            lcd_clear(BLACK);
            lcd_show_string(10, 10, "SUA SO LUONG:", WHITE, BLACK, 24, 1);
            sprintf(lcd_buf, "Goc: %d", products[selectedItem].quantity);
            lcd_show_string(10, 50, lcd_buf, YELLOW, BLACK, 16, 1);
            lcd_show_string(10, 90, "Moi: 0", GREEN, BLACK, 24, 1);
            currentState = ADMIN_SET_QUANTITY;
        }
        // Cancel -> Quay lại chọn món
        else if (button_count[BTN_CANCEL] == 1) {
            lcd_clear(BLUE);
            lcd_show_string_center(0, 10, "QUAN LY KHO", WHITE, BLUE, 24, 1);
            lcd_show_string(10, 50, "Chon SP (1-4):", YELLOW, BLUE, 16, 1);
            for(int i=0; i<4; i++){
                sprintf(lcd_buf, "%d. %s", i+1, products[i].name);
                lcd_show_string(10, 80 + i*30, lcd_buf, WHITE, BLUE, 16, 1);
            }
            currentState = ADMIN_MENU;
        }
        break;

    case ADMIN_SET_PRICE:
        for(int i=0; i<=9; i++) {
            if (button_count[i] == 1) {
                if (adminInput < 100000) {
                    adminInput = adminInput * 10 + i;
                    sprintf(lcd_buf, "Moi: %-10lu", adminInput);
                    lcd_show_string(10, 90, lcd_buf, GREEN, BLACK, 24, 0);
                }
            }
        }
        if (button_count[BTN_ENTER] == 1) {
            products[selectedItem].price = adminInput;
            lcd_show_string(10, 150, "DA LUU GIA!", YELLOW, BLACK, 24, 1);
            HAL_Delay(1000);

            lcd_clear(BLUE);
            lcd_show_string_center(0, 10, "QUAN LY KHO", WHITE, BLUE, 24, 1);
            lcd_show_string(10, 50, "Chon SP (1-4):", YELLOW, BLUE, 16, 1);
            for(int i=0; i<4; i++){
                sprintf(lcd_buf, "%d. %s", i+1, products[i].name);
                lcd_show_string(10, 80 + i*30, lcd_buf, WHITE, BLUE, 16, 1);
            }
            currentState = ADMIN_MENU;
        }
        if (button_count[BTN_CANCEL] == 1) {
            adminInput = 0;
            lcd_show_string(10, 90, "Moi: 0         ", GREEN, BLACK, 24, 0);
        }
        break;

    case ADMIN_SET_QUANTITY:
        for(int i=0; i<=9; i++) {
            if (button_count[i] == 1) {
                if (adminInput < 100) { // Giới hạn 100 cái
                    adminInput = adminInput * 10 + i;
                    sprintf(lcd_buf, "Moi: %-5lu", adminInput);
                    lcd_show_string(10, 90, lcd_buf, GREEN, BLACK, 24, 0);
                }
            }
        }
        if (button_count[BTN_ENTER] == 1) {
            products[selectedItem].quantity = (uint16_t)adminInput;

            lcd_show_string(10, 150, "Update Wifi...", WHITE, BLACK, 16, 1);

            Send_To_ESP(selectedItem, products[selectedItem].quantity);
            HAL_Delay(500);

            lcd_show_string(10, 150, "DA LUU KHO!   ", YELLOW, BLACK, 24, 0);
            HAL_Delay(1000);

            lcd_clear(BLUE);
            lcd_show_string_center(0, 10, "QUAN LY KHO", WHITE, BLUE, 24, 1);
            lcd_show_string(10, 50, "Chon SP (1-4):", YELLOW, BLUE, 16, 1);
            for(int i=0; i<4; i++){
                sprintf(lcd_buf, "%d. %s", i+1, products[i].name);
                lcd_show_string(10, 80 + i*30, lcd_buf, WHITE, BLUE, 16, 1);
            }
            currentState = ADMIN_MENU;
        }
        if (button_count[BTN_CANCEL] == 1) {
            adminInput = 0;
            lcd_show_string(10, 90, "Moi: 0         ", GREEN, BLACK, 24, 0);
        }
        break;

    default:
        currentState = IDLE;
        break;
    }
}
