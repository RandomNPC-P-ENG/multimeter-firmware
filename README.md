# Multimeter Firmware 📏

Firmware for a DIY digital multimeter based on STM32 with auto-ranging.

## Features
- DC Voltage measurement (0-50V, auto-ranging)
- DC Current measurement (0-10A)
- Resistance measurement (0-10MΩ)
- Continuity buzzer
- Auto-ranging with relay switching
- OLED display (SSD1306)
- Data hold function
- Auto power-off
- Calibration via UART

## Hardware
- STM32F103C8T6 (Blue Pill)
- ADS1115 16-bit ADC (I2C)
- Voltage divider network (auto-range relays)
- ACS712 current sensor
- OLED 0.96" display
- Rotary encoder for mode selection

## Measurement Circuit
```
Input ──▶ Voltage Divider ──▶ ADS1115 ──▶ STM32 ──▶ OLED
         (auto-range)         (16-bit)     │
                                            ├──▶ Buzzer
                                            └──▶ Relay Control
```

## Tech Stack
- **MCU**: STM32F103C8T6 (ARM Cortex-M3)
- **Language**: C++17
- **ADC**: ADS1115 (16-bit, I2C)
- **Display**: SSD1306 OLED (I2C)
- **Build**: PlatformIO + STM32 HAL

## Skills Demonstrated
- Analog circuit design (voltage dividers, current sensing)
- Precision measurement (16-bit ADC, calibration)
- Embedded C++ (I2C drivers, state machines)
- PCB design integration

Built by Isaac © 2026
