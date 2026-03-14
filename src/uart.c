/**
 * UART Driver (USART1)
 * TX: PA9, RX: PA10
 */

#include "stm32f103.h"
#include "gpio.h"
#include "uart.h"
#include <stdarg.h>

void uart_init(uint32_t baudrate) {
    /* Enable USART1 clock */
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    /* Configure TX (PA9) as AF push-pull, RX (PA10) as input */
    gpio_pin_mode(GPIOA, 9, GPIO_MODE_AF_PP, GPIO_SPEED_50MHZ);
    gpio_pin_mode(GPIOA, 10, GPIO_MODE_INPUT_FLOAT, GPIO_SPEED_2MHZ);

    /* Configure baudrate (APB2 = 72MHz) */
    USART1->BRR = 72000000UL / baudrate;

    /* Enable TX, RX, and USART */
    USART1->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void uart_putc(char c) {
    while (!(USART1->SR & USART_SR_TXE));
    USART1->DR = c;
}

void uart_puts(const char *s) {
    while (*s) {
        if (*s == '\n') {
            uart_putc('\r');
        }
        uart_putc(*s++);
    }
}

char uart_getc(void) {
    while (!(USART1->SR & USART_SR_RXNE));
    return USART1->DR;
}

int uart_available(void) {
    return (USART1->SR & USART_SR_RXNE) ? 1 : 0;
}

/* Simple printf implementation */
static void print_int(int n) {
    char buf[12];
    int i = 0;
    int neg = 0;

    if (n < 0) {
        neg = 1;
        n = -n;
    }

    do {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    } while (n > 0);

    if (neg) uart_putc('-');
    while (i > 0) uart_putc(buf[--i]);
}

static void print_uint(unsigned int n) {
    char buf[12];
    int i = 0;

    do {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    } while (n > 0);

    while (i > 0) uart_putc(buf[--i]);
}

static void print_hex(unsigned int n) {
    char buf[8];
    int i = 0;
    static const char hex[] = "0123456789ABCDEF";

    do {
        buf[i++] = hex[n & 0xF];
        n >>= 4;
    } while (n > 0);

    while (i > 0) uart_putc(buf[--i]);
}

void uart_printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            switch (*fmt) {
                case 'd':
                case 'i':
                    print_int(va_arg(args, int));
                    break;
                case 'u':
                    print_uint(va_arg(args, unsigned int));
                    break;
                case 'x':
                case 'X':
                    print_hex(va_arg(args, unsigned int));
                    break;
                case 's':
                    uart_puts(va_arg(args, char*));
                    break;
                case 'c':
                    uart_putc((char)va_arg(args, int));
                    break;
                case '%':
                    uart_putc('%');
                    break;
                default:
                    uart_putc('%');
                    uart_putc(*fmt);
                    break;
            }
        } else {
            if (*fmt == '\n') uart_putc('\r');
            uart_putc(*fmt);
        }
        fmt++;
    }

    va_end(args);
}
