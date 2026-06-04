#pragma once
#include <stdint.h>

// Auto-ranging for multimeter / 万用表自动量程

typedef enum {
    MODE_DC_VOLTAGE,
    MODE_DC_CURRENT,
    MODE_RESISTANCE,
    MODE_CONTINUITY,
} measure_mode_t;

typedef struct {
    measure_mode_t mode;
    uint8_t range;          // Current range index / 当前量程
    float multiplier;       // Scaling factor / 缩放系数
    float value;            // Measured value / 测量值
    uint8_t overflow;       // Over-range flag / 超量程标志
} measurement_t;

void ranging_init(void);
measurement_t measure(measure_mode_t mode);
void autorange(measurement_t* m);
void set_relay_range(uint8_t range);
