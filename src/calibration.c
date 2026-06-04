/* Calibration via UART interface
 * 通过UART接口进行校准
 */

#include "calibration.h"
#include "uart.h"
#include <string.h>
#include <stdio.h>

static cal_data_t cal = {
    .v_offset = 0.0f, .v_gain = 1.0f,
    .i_offset = 0.0f, .i_gain = 1.0f,
    .r_offset = 0.0f, .r_gain = 1.0f,
};

void cal_init(void) {
    cal_load_from_flash();
}

void cal_load_from_flash(void) {
    // Read calibration data from flash / 从Flash读取校准数据
    // flash_read(CAL_FLASH_ADDR, &cal, sizeof(cal));
}

void cal_save_to_flash(void) {
    // Write calibration data to flash / 写入校准数据到Flash
    // flash_erase(CAL_FLASH_ADDR);
    // flash_write(CAL_FLASH_ADDR, &cal, sizeof(cal));
}

float cal_apply_voltage(float raw) {
    return (raw + cal.v_offset) * cal.v_gain;
}

float cal_apply_current(float raw) {
    return (raw + cal.i_offset) * cal.i_gain;
}

void cal_uart_process(void) {
    char buf[64];
    if (uart_readline(buf, sizeof(buf)) > 0) {
        if (strncmp(buf, "CAL_V", 5) == 0) {
            // Enter voltage calibration / 进入电压校准
            uart_print("Apply known voltage, enter value (V): ");
            float known;
            if (uart_read_float(&known)) {
                float raw = adc_read_voltage(0, ADC_RANGE_4V);
                cal.v_gain = known / raw;
                cal_save_to_flash();
                uart_print("Voltage calibrated! / 电压校准完成！\r\n");
            }
        }
        else if (strncmp(buf, "CAL_I", 5) == 0) {
            uart_print("Apply known current, enter value (A): ");
            float known;
            if (uart_read_float(&known)) {
                float raw = adc_read_voltage(1, ADC_RANGE_4V);
                cal.i_gain = known / raw;
                cal_save_to_flash();
                uart_print("Current calibrated! / 电流校准完成！\r\n");
            }
        }
        else if (strncmp(buf, "CAL_R", 5) == 0) {
            uart_print("Connect known resistor, enter value (Ω): ");
            float known;
            if (uart_read_float(&known)) {
                float raw = adc_read_voltage(2, ADC_RANGE_4V);
                cal.r_gain = known / raw;
                cal_save_to_flash();
                uart_print("Resistance calibrated! / 电阻校准完成！\r\n");
            }
        }
    }
}
