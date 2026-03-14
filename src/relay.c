/**
 * 4-Channel Relay Module Driver
 * 
 * Relay pins: PB12, PB13, PB14, PB15
 * Most relay modules are active LOW (pull low to activate)
 */

#include "relay.h"
#include "gpio.h"
#include "stm32f103.h"

/* Relay GPIO mapping */
static const uint8_t relay_pins[4] = {12, 13, 14, 15};

/* Track relay states */
static uint8_t relay_states = 0;

void relay_init(void) {
    /* Configure relay pins as push-pull outputs */
    for (int i = 0; i < 4; i++) {
        gpio_pin_mode(GPIOB, relay_pins[i], GPIO_MODE_OUTPUT_PP, GPIO_SPEED_2MHZ);

        /* Start with all relays OFF */
#if RELAY_ACTIVE_LOW
        gpio_pin_set(GPIOB, relay_pins[i]);    /* High = OFF for active-low */
#else
        gpio_pin_clear(GPIOB, relay_pins[i]);  /* Low = OFF for active-high */
#endif
    }
    relay_states = 0;
}

void relay_on(relay_channel_t ch) {
    if (ch > RELAY_HEATER) return;

#if RELAY_ACTIVE_LOW
    gpio_pin_clear(GPIOB, relay_pins[ch]);  /* Low = ON */
#else
    gpio_pin_set(GPIOB, relay_pins[ch]);    /* High = ON */
#endif
    relay_states |= (1 << ch);
}

void relay_off(relay_channel_t ch) {
    if (ch > RELAY_HEATER) return;

#if RELAY_ACTIVE_LOW
    gpio_pin_set(GPIOB, relay_pins[ch]);    /* High = OFF */
#else
    gpio_pin_clear(GPIOB, relay_pins[ch]);  /* Low = OFF */
#endif
    relay_states &= ~(1 << ch);
}

void relay_toggle(relay_channel_t ch) {
    if (relay_states & (1 << ch)) {
        relay_off(ch);
    } else {
        relay_on(ch);
    }
}

bool relay_state(relay_channel_t ch) {
    return (relay_states >> ch) & 1;
}

void relay_all_off(void) {
    for (int i = 0; i < 4; i++) {
        relay_off((relay_channel_t)i);
    }
}
