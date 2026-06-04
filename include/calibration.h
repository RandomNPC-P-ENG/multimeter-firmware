#pragma once

// Calibration via UART / 通过UART校准

typedef struct {
    float v_offset;
    float v_gain;
    float i_offset;
    float i_gain;
    float r_offset;
    float r_gain;
} cal_data_t;

void cal_init(void);
void cal_load_from_flash(void);
void cal_save_to_flash(void);
void cal_uart_process(void);
float cal_apply_voltage(float raw);
float cal_apply_current(float raw);
