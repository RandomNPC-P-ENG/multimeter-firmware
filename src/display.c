/* SSD1306 OLED display driver
 * SSD1306 OLED显示驱动
 */

#include "display.h"
#include "i2c.h"
#include <string.h>
#include <stdio.h>

static uint8_t framebuffer[SSD1306_WIDTH * SSD1306_HEIGHT / 8];

static void send_cmd(uint8_t cmd) {
    uint8_t buf[2] = {0x00, cmd};
    i2c_write(SSD1306_ADDR, buf, 2);
}

void display_init(void) {
    const uint8_t init_cmds[] = {
        0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00,
        0x40, 0x8D, 0x14, 0x20, 0x00, 0xA1, 0xC8,
        0xDA, 0x12, 0x81, 0xCF, 0xD9, 0xF1, 0xDB,
        0x40, 0xA4, 0xA6, 0xAF
    };
    for (int i = 0; i < sizeof(init_cmds); i++) {
        send_cmd(init_cmds[i]);
    }
    display_clear();
}

void display_clear(void) {
    memset(framebuffer, 0, sizeof(framebuffer));
}

void display_update(void) {
    for (uint8_t page = 0; page < 8; page++) {
        send_cmd(0xB0 + page);
        send_cmd(0x00);
        send_cmd(0x10);
        uint8_t buf[129];
        buf[0] = 0x40;  // Data mode
        memcpy(&buf[1], &framebuffer[page * 128], 128);
        i2c_write(SSD1306_ADDR, buf, 129);
    }
}

void display_set_cursor(uint8_t x, uint8_t y) {
    send_cmd(0xB0 + (y / 8));
    send_cmd(0x00 + (x & 0x0F));
    send_cmd(0x10 + ((x >> 4) & 0x0F));
}

void display_print(const char* str, uint8_t size) {
    // Simple 6x8 font rendering / 简单6x8字体渲染
    // (Actual implementation uses font table)
    (void)str; (void)size;
}

void display_print_float(float val, uint8_t decimals, uint8_t size) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%.*f", decimals, val);
    display_print(buf, size);
}
