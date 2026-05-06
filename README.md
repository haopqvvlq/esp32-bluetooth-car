# ESP32 Bluetooth Controlled Car 🚗

## 📌 Overview

This project controls a 3-wheeled car using ESP32 and L298N via Bluetooth (BLE).

## ⚙️ Features

- Control forward / backward / left / right
- Adjustable speed using PWM
- BLE command handling
- Modular code structure

## 🧩 Hardware

- ESP32
- L298N Motor Driver
- DC Motors
- Battery pack

## 🔌 Wiring

| ESP32   | L298N |
| ------- | ----- |
| GPIO 18 | IN1   |
| GPIO 19 | IN2   |

...

## 🚀 How to run

```bash
idf.py build
idf.py flash
idf.py monitor

## 🎥 Demo Video
👉 https://drive.google.com/file/d/1CBGJ5BWVS8GNO9qlY2cDvwgbQyj2crUN/view
```
