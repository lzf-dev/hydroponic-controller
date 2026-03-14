/**
 * UART Driver Header
 */

#ifndef UART_H
#define UART_H

#include "stm32f103.h"

void uart_init(uint32_t baudrate);
void uart_putc(char c);
void uart_puts(const char *s);
void uart_printf(const char *fmt, ...);
char uart_getc(void);
int uart_available(void);

#endif /* UART_H */
