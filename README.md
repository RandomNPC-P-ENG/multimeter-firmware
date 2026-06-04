# Multimeter Firmware 📏

Firmware for a DIY digital multimeter based on STM32 with auto-ranging.

基于 STM32 的 DIY 数字万用表固件，支持自动量程切换。

---

## Features / 功能特性

- **DC Voltage** — 0-50V measurement with auto-ranging (4 ranges)
  直流电压 — 0-50V 测量，自动量程（4档）
- **DC Current** — 0-10A measurement with auto-ranging (3 ranges)
  直流电流 — 0-10A 测量，自动量程（3档）
- **Resistance** — 0-10MΩ measurement
  电阻 — 0-10MΩ 测量
- **Continuity buzzer** — Audible alert for <50Ω
  通断蜂鸣器 — 电阻 <50Ω 时蜂鸣提示
- **Auto-ranging** — Relay-switched voltage divider network
  自动量程 — 继电器切换分压网络
- **OLED display** — SSD1306 128×64 via I2C
  OLED 显示 — SSD1306 128×64 I2C 接口
- **Data hold** — Freeze current reading
  数据保持 — 冻结当前读数
- **Auto power-off** — Battery saving after idle
  自动关机 — 空闲后省电
- **UART calibration** — Calibrate via serial terminal
  UART 校准 — 通过串口终端校准

---

## Hardware / 硬件

- **MCU:** STM32F103C8T6 (Blue Pill) / 蓝色药丸板
- **ADC:** ADS1115 16-bit (I2C) / 16位ADS1115（I2C接口）
- **Display:** SSD1306 OLED 0.96" / 0.96寸OLED显示屏
- **Current sensor:** ACS712 (5A/20A/30A variants)
- **Voltage divider:** Relay-switched resistor network / 继电器切换电阻网络
- **Encoder:** Rotary encoder for mode selection / 旋转编码器选择模式
- **Buzzer:** Active buzzer for continuity / 有源蜂鸣器用于通断检测

---

## Measurement Circuit / 测量电路

```
Voltage / 电压:
Input ──▶ [Relay Network] ──▶ ADS1115 CH0 ──▶ STM32
          (4 voltage dividers)

Current / 电流:
Input ──▶ [ACS712] ──▶ ADS1115 CH1 ──▶ STM32

Resistance / 电阻:
DUT ──▶ [1mA CC Source] ──▶ ADS1115 CH2 ──▶ STM32
```

---

## Project Structure / 项目结构

```
multimeter-firmware/
├── include/
│   ├── adc.h            # ADS1115 ADC driver / ADC驱动
│   ├── display.h        # SSD1306 OLED driver / OLED驱动
│   ├── ranging.h        # Auto-ranging logic / 自动量程逻辑
│   └── calibration.h    # UART calibration / UART校准
├── src/
│   ├── main.c           # Main application / 主程序
│   ├── adc.c            # ADC implementation / ADC实现
│   ├── display.c        # OLED implementation / OLED实现
│   ├── ranging.c        # Ranging implementation / 量程实现
│   └── calibration.c    # Calibration implementation / 校准实现
├── Makefile             # Build system / 构建系统
└── README.md
```

---

## Quick Start / 快速开始

```bash
# Install ARM GCC toolchain / 安装ARM GCC工具链
# Windows: download from arm.com
# Linux: sudo apt install gcc-arm-none-eabi

# Build / 编译
make

# Flash to Blue Pill / 烧录到蓝色药丸板
make flash

# UART calibration / UART校准
# Connect to 115200 baud, send:
# CAL_V → Voltage calibration / 电压校准
# CAL_I → Current calibration / 电流校准
# CAL_R → Resistance calibration / 电阻校准
```

---

## Calibration Procedure / 校准流程

1. Connect via serial terminal (115200 baud)
   连接串口终端（115200 波特率）
2. Send `CAL_V`, apply known voltage, enter value
   发送 `CAL_V`，接入已知电压，输入数值
3. Send `CAL_I`, apply known current, enter value
   发送 `CAL_I`，接入已知电流，输入数值
4. Send `CAL_R`, connect known resistor, enter value
   发送 `CAL_R`，接入已知电阻，输入数值
5. Calibration data saved to Flash automatically
   校准数据自动保存到 Flash

---

## License / 许可证
MIT License

## Author / 作者
Isaac — Diploma in Electronic Engineering, TAR UMT

Built with ❤️ for learning embedded measurement
用 ❤️ 构建，用于学习嵌入式测量技术
