/**
 * DHT22 Temperature & Humidity Sensor Driver
 * 
 * Protocol:
 * 1. MCU sends start signal (low for 1ms, then high)
 * 2. DHT22 responds with low (80us) then high (80us)
 * 3. DHT22 sends 40 bits (5 bytes):
 *    - Bytes 0-1: Humidity (16-bit, 0.1% resolution)
 *    - Bytes 2-3: Temperature (16-bit, 0.1°C resolution, MSB = sign)
 *    - Byte 4: Checksum
 * 4. Each bit: low 50us, then high (26-28us = 0, 70us = 1)
 */

#include "dht22.h"
#include "gpio.h"
#include "delay.h"

static void dht22_set_output(void) {
    gpio_pin_mode(DHT22_PORT, DHT22_PIN, GPIO_MODE_OUTPUT_OD, GPIO_SPEED_2MHZ);
}

static void dht22_set_input(void) {
    gpio_pin_mode(DHT22_PORT, DHT22_PIN, GPIO_MODE_INPUT_PULLUP, GPIO_SPEED_2MHZ);
}

static uint8_t dht22_read_pin(void) {
    return gpio_pin_read(DHT22_PORT, DHT22_PIN);
}

static void dht22_write_pin(uint8_t val) {
    if (val) {
        gpio_pin_set(DHT22_PORT, DHT22_PIN);
    } else {
        gpio_pin_clear(DHT22_PORT, DHT22_PIN);
    }
}

static uint8_t dht22_wait_state(uint8_t state, uint16_t timeout_us) {
    while (timeout_us--) {
        if (dht22_read_pin() == state) {
            return 1;  /* Success */
        }
        delay_us(1);
    }
    return 0;  /* Timeout */
}

void dht22_init(void) {
    /* Configure as output, set high (idle state) */
    dht22_set_output();
    dht22_write_pin(1);
    delay_ms(1000);  /* DHT22 needs 1s after power-up */
}

bool dht22_read(dht22_data_t *data) {
    uint8_t bytes[5] = {0};
    uint8_t bit_idx = 7;
    uint8_t byte_idx = 0;

    data->valid = false;

    /* Send start signal */
    dht22_set_output();
    dht22_write_pin(0);
    delay_ms(1);       /* Low for at least 1ms */
    dht22_write_pin(1);
    delay_us(30);      /* High for 20-40us */

    /* Switch to input */
    dht22_set_input();

    /* Wait for DHT22 response: low 80us */
    if (!dht22_wait_state(0, 100)) return false;
    if (!dht22_wait_state(1, 100)) return false;  /* Then high 80us */
    if (!dht22_wait_state(0, 100)) return false;  /* Ready to send data */

    /* Read 40 bits */
    for (int i = 0; i < 40; i++) {
        /* Wait for rising edge (end of 50us low) */
        if (!dht22_wait_state(1, 100)) return false;

        /* Measure high time to determine bit value */
        uint16_t high_time = 0;
        while (dht22_read_pin() && high_time < 100) {
            delay_us(1);
            high_time++;
        }

        /* High time > 40us means '1', otherwise '0' */
        if (high_time > 40) {
            bytes[byte_idx] |= (1 << bit_idx);
        }

        /* Next bit */
        if (bit_idx == 0) {
            bit_idx = 7;
            byte_idx++;
        } else {
            bit_idx--;
        }
    }

    /* Verify checksum */
    uint8_t checksum = bytes[0] + bytes[1] + bytes[2] + bytes[3];
    if (checksum != bytes[4]) {
        return false;
    }

    /* Parse humidity (16-bit, 0.1% resolution) */
    uint16_t raw_humidity = (bytes[0] << 8) | bytes[1];
    data->humidity = raw_humidity / 10.0f;

    /* Parse temperature (16-bit, MSB is sign, 0.1°C resolution) */
    uint16_t raw_temp = (bytes[2] << 8) | bytes[3];
    if (raw_temp & 0x8000) {
        /* Negative temperature */
        raw_temp &= 0x7FFF;
        data->temperature = -(raw_temp / 10.0f);
    } else {
        data->temperature = raw_temp / 10.0f;
    }

    data->valid = true;
    return true;
}
