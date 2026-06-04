#pragma once
#include <stdint.h>

// SSD1306 OLED display driver (I2C, 128x64)
// SSD1306 OLED显示驱动（I2C，128x64）

#define SSD1306_ADDR 0x3C
#define SSD1306_WIDTH 128
#define SSD1306_HEIGHT 64

void display_init(void);
void display_clear(void);
void display_update(void);
void display_set_cursor(uint8_t x, uint8_t y);
void display_print(const char* str, uint8_t size);
void display_print_float(float val, uint8_t decimals, uint8_t size);
void display_draw_bar(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t fill);
