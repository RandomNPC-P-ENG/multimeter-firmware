#pragma once
// UART driver for STM32F103 / STM32F103 UART驱动
#include <stdint.h>

void uart_init(uint32_t baudrate);
void uart_print(const char* str);
void uart_send(uint8_t byte);
uint8_t uart_read(void);
int uart_readline(char* buf, int max_len);
int uart_read_float(float* val);
