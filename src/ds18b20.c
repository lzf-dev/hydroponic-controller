/**
 * DS18B20 Waterproof Temperature Sensor Driver
 * 
 * Uses Dallas 1-Wire protocol
 */

#include "ds18b20.h"
#include "gpio.h"
#include "delay.h"

/* 1-Wire commands */
#define OW_CMD_SKIP_ROM     0xCC

/* DS18B20 commands */
#define DS18B20_CMD_CONVERT      0x44
#define DS18B20_CMD_READ_SCRATCH 0xBE
#define DS18B20_CMD_WRITE_SCRATCH 0x4E

static void ow_set_output(void) {
    gpio_pin_mode(DS18B20_PORT, DS18B20_PIN, GPIO_MODE_OUTPUT_OD, GPIO_SPEED_2MHZ);
}

static void ow_set_input(void) {
    gpio_pin_mode(DS18B20_PORT, DS18B20_PIN, GPIO_MODE_INPUT_PULLUP, GPIO_SPEED_2MHZ);
}

static void ow_write_pin(uint8_t val) {
    if (val) {
        gpio_pin_set(DS18B20_PORT, DS18B20_PIN);
    } else {
        gpio_pin_clear(DS18B20_PORT, DS18B20_PIN);
    }
}

static uint8_t ow_read_pin(void) {
    return gpio_pin_read(DS18B20_PORT, DS18B20_PIN);
}

/* 1-Wire Reset: returns 1 if device present, 0 if not */
static uint8_t ow_reset(void) {
    uint8_t presence;

    ow_set_output();
    ow_write_pin(0);
    delay_us(480);          /* Hold low for 480us */

    ow_set_input();
    delay_us(70);           /* Wait 70us for presence pulse */

    presence = !ow_read_pin();  /* Device pulls low if present */

    delay_us(410);          /* Wait for rest of time slot */
    return presence;
}

/* Write a single bit */
static void ow_write_bit(uint8_t bit) {
    ow_set_output();
    ow_write_pin(0);

    if (bit) {
        delay_us(6);        /* Short low for '1' */
        ow_set_input();
        delay_us(64);
    } else {
        delay_us(60);       /* Long low for '0' */
        ow_set_input();
        delay_us(10);
    }
}

/* Read a single bit */
static uint8_t ow_read_bit(void) {
    uint8_t bit;

    ow_set_output();
    ow_write_pin(0);
    delay_us(6);            /* Pull low */

    ow_set_input();
    delay_us(9);            /* Sample near middle of slot */
    bit = ow_read_pin();

    delay_us(55);           /* Complete the time slot */
    return bit;
}

/* Write a byte */
static void ow_write_byte(uint8_t byte) {
    for (int i = 0; i < 8; i++) {
        ow_write_bit(byte & 0x01);
        byte >>= 1;
    }
}

/* Read a byte */
static uint8_t ow_read_byte(void) {
    uint8_t byte = 0;
    for (int i = 0; i < 8; i++) {
        byte >>= 1;
        if (ow_read_bit()) {
            byte |= 0x80;
        }
    }
    return byte;
}

void ds18b20_init(void) {
    ow_set_input();  /* External pull-up required */
}

bool ds18b20_start_conversion(void) {
    if (!ow_reset()) return false;

    ow_write_byte(OW_CMD_SKIP_ROM);      /* Address all devices */
    ow_write_byte(DS18B20_CMD_CONVERT);  /* Start temperature conversion */

    return true;
}

bool ds18b20_read_temperature(float *temp) {
    uint8_t scratch[9];

    if (!ow_reset()) return false;

    ow_write_byte(OW_CMD_SKIP_ROM);
    ow_write_byte(DS18B20_CMD_READ_SCRATCH);

    /* Read scratchpad (9 bytes) */
    for (int i = 0; i < 9; i++) {
        scratch[i] = ow_read_byte();
    }

    /* Calculate CRC (simple check: last byte) */
    uint8_t crc = 0;
    for (int i = 0; i < 8; i++) {
        uint8_t byte = scratch[i];
        for (int j = 0; j < 8; j++) {
            uint8_t mix = (crc ^ byte) & 0x01;
            crc >>= 1;
            if (mix) crc ^= 0x8C;
            byte >>= 1;
        }
    }
    if (crc != scratch[8]) return false;

    /* Parse temperature (12-bit default) */
    int16_t raw = (scratch[1] << 8) | scratch[0];
    *temp = raw / 16.0f;  /* 12-bit resolution: 0.0625°C per LSB */

    return true;
}

bool ds18b20_set_resolution(ds18b20_resolution_t res) {
    if (!ow_reset()) return false;

    ow_write_byte(OW_CMD_SKIP_ROM);
    ow_write_byte(DS18B20_CMD_WRITE_SCRATCH);

    /* Write TH, TL (alarm limits - not used), Config */
    ow_write_byte(0x00);  /* TH */
    ow_write_byte(0x00);  /* TL */
    ow_write_byte(res);   /* Config register */

    return true;
}
