/* ADS1115 16-bit ADC driver
 * ADS1115 16位ADC驱动
 */

#include "adc.h"
#include "i2c.h"  // Platform I2C driver

static uint16_t config_word(uint8_t channel, adc_range_t range) {
    uint16_t cfg = 0x8000;  // Start single conversion
    cfg |= (0x4 | (channel & 0x03)) << 12;  // MUX: AINx vs GND
    cfg |= (range & 0x07) << 9;              // PGA range
    cfg |= 0x0080;  // 128 SPS, single-shot
    cfg |= 0x0003;  // Disable comparator
    return cfg;
}

void adc_init(void) {
    i2c_init(400000);  // 400kHz I2C
}

int16_t adc_read_channel(uint8_t channel) {
    uint16_t cfg = config_word(channel, ADC_RANGE_4V);
    uint8_t buf[3];

    // Write config register / 写入配置寄存器
    buf[0] = ADS1115_REG_CONFIG;
    buf[1] = (cfg >> 8) & 0xFF;
    buf[2] = cfg & 0xFF;
    i2c_write(ADS1115_ADDR, buf, 3);

    // Wait for conversion (~8ms at 128SPS)
    delay_ms(10);

    // Read conversion register / 读取转换结果
    buf[0] = ADS1115_REG_CONVERT;
    i2c_write(ADS1115_ADDR, buf, 1);
    i2c_read(ADS1115_ADDR, buf, 2);

    return (int16_t)((buf[0] << 8) | buf[1]);
}

float adc_read_voltage(uint8_t channel, adc_range_t range) {
    int16_t raw = adc_read_channel(channel);
    float fsr[] = {6.144f, 4.096f, 2.048f, 1.024f, 0.512f, 0.256f};
    return (float)raw * fsr[range] / 32767.0f;
}
