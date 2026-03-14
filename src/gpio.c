/**
 * GPIO Driver
 */

#include "gpio.h"

void gpio_init(void) {
    /* Enable GPIO clocks */
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN 
                  | RCC_APB2ENR_IOPBEN 
                  | RCC_APB2ENR_IOPCEN
                  | RCC_APB2ENR_AFIOEN;
}

void gpio_pin_mode(GPIO_TypeDef *port, uint8_t pin, gpio_mode_t mode, gpio_speed_t speed) {
    volatile uint32_t *cr;
    uint32_t shift;
    uint32_t mode_bits = 0;
    uint32_t cnf_bits = 0;

    /* Select CRL (pins 0-7) or CRH (pins 8-15) */
    if (pin < 8) {
        cr = &port->CRL;
        shift = pin * 4;
    } else {
        cr = &port->CRH;
        shift = (pin - 8) * 4;
    }

    switch (mode) {
        case GPIO_MODE_INPUT_FLOAT:
            mode_bits = GPIO_MODE_INPUT;
            cnf_bits = GPIO_CNF_IN_FLOAT;
            break;
        case GPIO_MODE_INPUT_PULLUP:
            mode_bits = GPIO_MODE_INPUT;
            cnf_bits = GPIO_CNF_IN_PUPD;
            port->ODR |= (1U << pin);  /* Pull-up */
            break;
        case GPIO_MODE_INPUT_PULLDOWN:
            mode_bits = GPIO_MODE_INPUT;
            cnf_bits = GPIO_CNF_IN_PUPD;
            port->ODR &= ~(1U << pin); /* Pull-down */
            break;
        case GPIO_MODE_INPUT_ANALOG:
            mode_bits = GPIO_MODE_INPUT;
            cnf_bits = GPIO_CNF_IN_ANALOG;
            break;
        case GPIO_MODE_OUTPUT_PP:
            mode_bits = speed;
            cnf_bits = GPIO_CNF_OUT_PP;
            break;
        case GPIO_MODE_OUTPUT_OD:
            mode_bits = speed;
            cnf_bits = GPIO_CNF_OUT_OD;
            break;
        case GPIO_MODE_AF_PP:
            mode_bits = speed;
            cnf_bits = GPIO_CNF_AF_PP;
            break;
        case GPIO_MODE_AF_OD:
            mode_bits = speed;
            cnf_bits = GPIO_CNF_AF_OD;
            break;
    }

    /* Clear and set mode + cnf bits */
    *cr &= ~(0xF << shift);
    *cr |= ((cnf_bits << 2) | mode_bits) << shift;
}

void gpio_pin_set(GPIO_TypeDef *port, uint8_t pin) {
    port->BSRR = (1U << pin);
}

void gpio_pin_clear(GPIO_TypeDef *port, uint8_t pin) {
    port->BRR = (1U << pin);
}

void gpio_pin_toggle(GPIO_TypeDef *port, uint8_t pin) {
    port->ODR ^= (1U << pin);
}

uint8_t gpio_pin_read(GPIO_TypeDef *port, uint8_t pin) {
    return (port->IDR >> pin) & 1U;
}
