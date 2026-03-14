/**
 * GPIO Driver Header
 */

#ifndef GPIO_H
#define GPIO_H

#include "stm32f103.h"

/* Pin modes */
typedef enum {
    GPIO_MODE_INPUT_FLOAT,
    GPIO_MODE_INPUT_PULLUP,
    GPIO_MODE_INPUT_PULLDOWN,
    GPIO_MODE_INPUT_ANALOG,
    GPIO_MODE_OUTPUT_PP,
    GPIO_MODE_OUTPUT_OD,
    GPIO_MODE_AF_PP,
    GPIO_MODE_AF_OD
} gpio_mode_t;

/* Pin speed (for outputs) */
typedef enum {
    GPIO_SPEED_2MHZ = 2,
    GPIO_SPEED_10MHZ = 1,
    GPIO_SPEED_50MHZ = 3
} gpio_speed_t;

/* Functions */
void gpio_init(void);
void gpio_pin_mode(GPIO_TypeDef *port, uint8_t pin, gpio_mode_t mode, gpio_speed_t speed);
void gpio_pin_set(GPIO_TypeDef *port, uint8_t pin);
void gpio_pin_clear(GPIO_TypeDef *port, uint8_t pin);
void gpio_pin_toggle(GPIO_TypeDef *port, uint8_t pin);
uint8_t gpio_pin_read(GPIO_TypeDef *port, uint8_t pin);

#endif /* GPIO_H */
