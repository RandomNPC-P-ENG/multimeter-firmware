/* Auto-ranging logic with relay switching
 * 自动量程切换逻辑（继电器切换）
 */

#include "ranging.h"
#include "adc.h"
#include "display.h"

// Voltage divider ranges / 分压器量程
// Range 0: 0-50V   (1:100 divider)
// Range 1: 0-20V   (1:40 divider)
// Range 2: 0-5V    (1:10 divider)
// Range 3: 0-1V    (1:2 divider)
static const float vdiv_ratio[] = {100.0f, 40.0f, 10.0f, 2.0f};
static const float vdiv_max[] = {50.0f, 20.0f, 5.0f, 1.0f};

// Current ranges / 电流量程
// Range 0: 0-10A (0.01Ω shunt)
// Range 1: 0-1A  (0.1Ω shunt)
// Range 2: 0-100mA (1Ω shunt)
static const float ishunt_r[] = {0.01f, 0.1f, 1.0f};
static const float ishunt_max[] = {10.0f, 1.0f, 0.1f};

void ranging_init(void) {
    // Initialize relay GPIOs / 初始化继电器GPIO
    set_relay_range(0);
}

void set_relay_range(uint8_t range) {
    // GPIO control for relay switching / GPIO控制继电器切换
    // PA0-PA3 control 4 relays
    uint8_t gpio_val = (1 << range);
    // GPIO_Write(GPIOA, gpio_val);  // Platform-specific
    (void)gpio_val;
}

measurement_t measure(measure_mode_t mode) {
    measurement_t m = {0};
    m.mode = mode;

    if (mode == MODE_DC_VOLTAGE) {
        m.range = 0;
        set_relay_range(0);
        float raw = adc_read_voltage(0, ADC_RANGE_4V);
        m.value = raw * vdiv_ratio[m.range];
        autorange(&m);
    }
    else if (mode == MODE_DC_CURRENT) {
        m.range = 0;
        float raw = adc_read_voltage(1, ADC_RANGE_4V);
        m.value = raw / ishunt_r[m.range];
        autorange(&m);
    }
    else if (mode == MODE_RESISTANCE) {
        // 4-wire resistance via constant current source
        m.range = 0;
        float raw = adc_read_voltage(2, ADC_RANGE_4V);
        m.value = raw / 0.001f;  // 1mA constant current
    }

    return m;
}

void autorange(measurement_t* m) {
    for (int attempt = 0; attempt < 4; attempt++) {
        if (m->mode == MODE_DC_VOLTAGE) {
            if (m->value > vdiv_max[m->range] && m->range > 0) {
                m->range--;
                set_relay_range(m->range);
                float raw = adc_read_voltage(0, ADC_RANGE_4V);
                m->value = raw * vdiv_ratio[m->range];
            } else if (m->value < vdiv_max[m->range] * 0.1f && m->range < 3) {
                m->range++;
                set_relay_range(m->range);
                float raw = adc_read_voltage(0, ADC_RANGE_4V);
                m->value = raw * vdiv_ratio[m->range];
            } else {
                break;
            }
        }
    }
    m->overflow = (m->value > vdiv_max[0]) ? 1 : 0;
}
