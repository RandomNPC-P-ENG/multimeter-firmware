/* DIY Digital Multimeter — Main Application
 * DIY数字万用表 — 主应用程序
 *
 * Hardware: STM32F103C8T6 (Blue Pill)
 * 硬件：STM32F103C8T6（蓝色药丸板）
 *
 * Features / 功能：
 * - DC Voltage: 0-50V auto-range / 直流电压：0-50V自动量程
 * - DC Current: 0-10A auto-range / 直流电流：0-10A自动量程
 * - Resistance: 0-10MΩ / 电阻：0-10MΩ
 * - Continuity buzzer / 蜂鸣器通断检测
 * - OLED display / OLED显示
 */

#include "adc.h"
#include "display.h"
#include "ranging.h"
#include "calibration.h"
#include "uart.h"

static measure_mode_t current_mode = MODE_DC_VOLTAGE;
static uint8_t hold_active = 0;
static measurement_t held_value;

int main(void) {
    // System init / 系统初始化
    adc_init();
    display_init();
    ranging_init();
    cal_init();
    uart_init(115200);

    display_clear();
    display_set_cursor(0, 0);
    display_print("Multimeter Ready", 1);
    display_update();

    while (1) {
        // Handle rotary encoder for mode selection / 旋转编码器选择模式
        // (External interrupt driven)

        // Measure / 测量
        measurement_t m = measure(current_mode);

        // Apply calibration / 应用校准
        if (current_mode == MODE_DC_VOLTAGE) {
            m.value = cal_apply_voltage(m.value);
        } else if (current_mode == MODE_DC_CURRENT) {
            m.value = cal_apply_current(m.value);
        }

        // Hold function / 数据保持
        if (hold_active) {
            m = held_value;
        }

        // Update display / 更新显示
        display_clear();
        display_set_cursor(0, 0);

        switch (current_mode) {
            case MODE_DC_VOLTAGE:
                display_print("DC VOLTAGE", 1);
                display_set_cursor(0, 16);
                display_print_float(m.value, 3, 2);
                display_print(" V", 2);
                break;
            case MODE_DC_CURRENT:
                display_print("DC CURRENT", 1);
                display_set_cursor(0, 16);
                display_print_float(m.value, 3, 2);
                display_print(" A", 2);
                break;
            case MODE_RESISTANCE:
                display_print("RESISTANCE", 1);
                display_set_cursor(0, 16);
                display_print_float(m.value, 1, 2);
                display_print(" Ohm", 2);
                break;
            case MODE_CONTINUITY:
                display_print("CONTINUITY", 1);
                display_set_cursor(0, 16);
                if (m.value < 50.0f) {
                    display_print("SHORT!", 2);
                    // Buzzer on / 蜂鸣器响
                } else {
                    display_print("OPEN", 2);
                }
                break;
        }

        if (m.overflow) {
            display_set_cursor(100, 0);
            display_print("OL", 1);
        }

        display_update();

        // Auto power-off timer / 自动关机定时器
        cal_uart_process();

        delay_ms(100);  // 10 Hz update rate
    }
}
