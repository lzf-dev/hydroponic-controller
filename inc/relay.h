/**
 * 4-Channel Relay Module Driver
 */

#ifndef RELAY_H
#define RELAY_H

#include <stdint.h>
#include <stdbool.h>

/* Relay assignments */
typedef enum {
    RELAY_PUMP   = 0,   /* PB12 - Water pump */
    RELAY_LIGHT  = 1,   /* PB13 - Grow light */
    RELAY_FAN    = 2,   /* PB14 - Exhaust fan */
    RELAY_HEATER = 3    /* PB15 - Water heater */
} relay_channel_t;

/* Active level (most relay modules are active LOW) */
#define RELAY_ACTIVE_LOW    1

/* Functions */
void relay_init(void);
void relay_on(relay_channel_t ch);
void relay_off(relay_channel_t ch);
void relay_toggle(relay_channel_t ch);
bool relay_state(relay_channel_t ch);
void relay_all_off(void);

#endif /* RELAY_H */
