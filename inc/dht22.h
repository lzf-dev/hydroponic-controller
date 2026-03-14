/**
 * DHT22 Temperature & Humidity Sensor Driver
 */

#ifndef DHT22_H
#define DHT22_H

#include <stdint.h>
#include <stdbool.h>
#include "stm32f103.h"

/* DHT22 Configuration */
#define DHT22_PORT      GPIOA
#define DHT22_PIN       0

/* Data structure */
typedef struct {
    float temperature;  /* °C */
    float humidity;     /* % RH */
    bool valid;
} dht22_data_t;

/* Functions */
void dht22_init(void);
bool dht22_read(dht22_data_t *data);

#endif /* DHT22_H */
