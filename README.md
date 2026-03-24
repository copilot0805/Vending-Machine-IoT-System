# 🛒 IoT Smart Vending Machine System (BKIT-ARM4)
A high-performance embedded system integrating hardware control, Modbus industrial sensors, and real-time cloud monitoring.

[![Hardware](https://img.shields.io/badge/Hardware-STM32F407ZGT6-blue)](https://www.st.com/)
[![Kit](https://img.shields.io/badge/Kit-BKIT--ARM4-red)](https://hcmut.edu.vn/)
[![IoT](https://img.shields.io/badge/IoT-ESP8266--Firebase-orange)](https://firebase.google.com/)

---

## 📺 Project Overview
Developed as a **Logic Design Project (CO3091)** at HCMUT.The system simulates a professional vending machine with environmental monitoring, using advanced embedded techniques to ensure high speed and reliability.

🎥 **Watch the Demo Video:** [Click here to view the system in action!] (https://drive.google.com/file/d/1wNnZhQ07ipS2tyJyBqP6cHwHoOv2SY_m/view?usp=drive_link)

---

## 🚀 Key Technical Features

### 1. High-Speed System Architecture
- **MCU:** STM32F407ZGT6 (Cortex-M4) running at 168MHz.
- **Display:** 3.2" TFT LCD (ILI9341) interfaced via **FSMC** (Flexible Static Memory Controller) for high frame rates.
- **Input Expansion:** Utilized dual **74HC165** Shift Registers via SPI1 to manage 16 buttons while saving GPIOs.

### 2. Industrial Sensor Integration
- **Environmental Sensing:** Integrated **SHTC3** sensor using **Modbus RTU** protocol over **RS485**.
- **Data Integrity:** Implemented **CRC16 (Modbus)** algorithm to filter noise and ensure data accuracy.

### 3. Firmware Excellence (Non-blocking)
- **Cooperative Scheduler:** Built a custom scheduler based on hardware Timer (TIM2) to replace `HAL_Delay()`, enabling smooth multitasking.
- **Robust FSM:** Finite State Machine logic for handling Idle, Item Selection, Payment, and Dispensing states.
- **UART Circular Buffer:** Implemented a queue mechanism with throttling to prevent data loss when syncing with ESP8266.

### 4. Full-stack IoT Integration
- **Gateway (ESP8266):** Real-time synchronization to **Firebase** using Line-by-Line parsing to avoid packet merging.
- **Web Dashboard:** Responsive UI (Bootstrap 5) with WebSocket (onValue) for instant stock and environmental updates.

---

## 🛠 Tech Stack
- **Languages:** C (Firmware), JavaScript (Web).
- **Protocols:** Modbus RTU, RS485, RS232, FSMC, SPI, UART.
- **Tools:** STM32CubeIDE/Keil uVision, VS Code, Git.

---

## 👨‍💻 Author
**Nguyễn Trung Kiên** - *Sole Developer* 
- **MSSV:** 2311738 
- **University:** Ho Chi Minh City University of Technology (Bach Khoa) 
