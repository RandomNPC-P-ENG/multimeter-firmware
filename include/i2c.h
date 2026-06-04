#pragma once
// I2C driver for STM32F103 (software I2C / 软件I2C)
#include <stdint.h>

void i2c_init(uint32_t freq);
void i2c_write(uint8_t addr, const uint8_t* data, uint32_t len);
void i2c_read(uint8_t addr, uint8_t* data, uint32_t len);
void delay_ms(uint32_t ms);
