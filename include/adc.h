#pragma once
#include <stdint.h>

// ADS1115 16-bit ADC driver via I2C
// ADS1115 16位ADC驱动（I2C接口）

#define ADS1115_ADDR 0x48
#define ADS1115_REG_CONVERT 0x00
#define ADS1115_REG_CONFIG 0x01

typedef enum {
    ADC_RANGE_6V = 0,   // ±6.144V
    ADC_RANGE_4V = 1,   // ±4.096V
    ADC_RANGE_2V = 2,   // ±2.048V (default)
    ADC_RANGE_1V = 3,   // ±1.024V
    ADC_RANGE_0V = 4,   // ±0.512V
    ADC_RANGE_02V = 5,  // ±0.256V
} adc_range_t;

void adc_init(void);
int16_t adc_read_channel(uint8_t channel);
float adc_read_voltage(uint8_t channel, adc_range_t range);
