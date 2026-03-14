/**
 * Hydroponics Controller - Main
 * 
 * STM32F103C8T6 (Blue Pill)
 * 
 * Sensors:
 *   - DHT22: Air temperature & humidity (PA0)
 *   - DS18B20: Water temperature (PA1)
 *   - TDS Meter: Nutrient concentration (PA2)
 * 
 * Outputs:
 *   - 4-channel relay: Pump, Light, Fan, Heater (PB12-15)
 *   - UART: Serial output for monitoring (PA9/PA10)
 */

#include "stm32f103.h"
#include "gpio.h"
#include "uart.h"
#include "delay.h"
#include "adc.h"
#include "dht22.h"
#include "ds18b20.h"
#include "tds.h"
#include "relay.h"

/* System initialization (in system.c) */
extern void system_init(void);

/* Sensor data */
static dht22_data_t air_data;
static float water_temp = 0.0f;
static float tds_ppm = 0.0f;

/* Control thresholds (adjust for your setup) */
#define TEMP_AIR_MIN        20.0f   /* °C - turn on heater below */
#define TEMP_AIR_MAX        28.0f   /* °C - turn on fan above */
#define TEMP_WATER_MIN      18.0f   /* °C - turn on heater below */
#define TEMP_WATER_MAX      26.0f   /* °C - turn off heater above */
#define HUMIDITY_MIN        50.0f   /* % - could control humidifier */
#define HUMIDITY_MAX        80.0f   /* % - turn on fan above */
#define TDS_MIN             400.0f  /* ppm - nutrient low */
#define TDS_MAX             1200.0f /* ppm - nutrient high */

/* Timing */
#define SENSOR_READ_INTERVAL    2000   /* ms */
#define PRINT_INTERVAL          5000   /* ms */

static void print_status(void) {
    uart_puts("\n=== Hydroponics Status ===\n");

    /* Air conditions */
    if (air_data.valid) {
        uart_printf("Air Temp:    %d.%d C\n", 
                    (int)air_data.temperature, 
                    (int)(air_data.temperature * 10) % 10);
        uart_printf("Humidity:    %d.%d %%\n", 
                    (int)air_data.humidity, 
                    (int)(air_data.humidity * 10) % 10);
    } else {
        uart_puts("Air Temp:    ERROR\n");
        uart_puts("Humidity:    ERROR\n");
    }

    /* Water conditions */
    uart_printf("Water Temp:  %d.%d C\n", 
                (int)water_temp, 
                (int)(water_temp * 10) % 10);
    uart_printf("TDS:         %d ppm\n", (int)tds_ppm);

    /* Relay states */
    uart_puts("\n--- Relay States ---\n");
    uart_printf("Pump:   %s\n", relay_state(RELAY_PUMP) ? "ON" : "OFF");
    uart_printf("Light:  %s\n", relay_state(RELAY_LIGHT) ? "ON" : "OFF");
    uart_printf("Fan:    %s\n", relay_state(RELAY_FAN) ? "ON" : "OFF");
    uart_printf("Heater: %s\n", relay_state(RELAY_HEATER) ? "ON" : "OFF");
}

static void control_logic(void) {
    /* Fan control based on air temp/humidity */
    if (air_data.valid) {
        if (air_data.temperature > TEMP_AIR_MAX || air_data.humidity > HUMIDITY_MAX) {
            relay_on(RELAY_FAN);
        } else if (air_data.temperature < (TEMP_AIR_MAX - 2.0f) && 
                   air_data.humidity < (HUMIDITY_MAX - 5.0f)) {
            relay_off(RELAY_FAN);
        }
    }

    /* Water heater control */
    if (water_temp < TEMP_WATER_MIN) {
        relay_on(RELAY_HEATER);
    } else if (water_temp > TEMP_WATER_MAX) {
        relay_off(RELAY_HEATER);
    }

    /* 
     * TODO: Add more control logic:
     * - Light timer (needs RTC or time tracking)
     * - Pump scheduling (intermittent or continuous)
     * - TDS-based nutrient dosing alerts
     */
}

int main(void) {
    uint32_t last_sensor_read = 0;
    uint32_t last_print = 0;
    bool ds18b20_converting = false;
    uint32_t ds18b20_start_time = 0;

    /* Initialize system clock (72MHz) */
    system_init();

    /* Initialize peripherals */
    gpio_init();
    delay_init();
    uart_init(115200);
    adc_init();
    dht22_init();
    ds18b20_init();
    tds_init();
    relay_init();

    uart_puts("\n\n");
    uart_puts("=============================\n");
    uart_puts("  Hydroponics Controller\n");
    uart_puts("  STM32F103C8T6 (Blue Pill)\n");
    uart_puts("=============================\n");
    uart_puts("Initializing...\n");

    /* Initial sensor read */
    delay_ms(100);

    while (1) {
        uint32_t now = millis();

        /* Read sensors periodically */
        if ((now - last_sensor_read) >= SENSOR_READ_INTERVAL) {
            last_sensor_read = now;

            /* Read DHT22 (air temp/humidity) */
            dht22_read(&air_data);

            /* Start DS18B20 conversion if not already converting */
            if (!ds18b20_converting) {
                if (ds18b20_start_conversion()) {
                    ds18b20_converting = true;
                    ds18b20_start_time = now;
                }
            }

            /* Read TDS (needs water temp for compensation) */
            tds_ppm = tds_read_ppm(water_temp > 0 ? water_temp : 25.0f);

            /* Run control logic */
            control_logic();
        }

        /* Check if DS18B20 conversion is complete (750ms for 12-bit) */
        if (ds18b20_converting && (now - ds18b20_start_time) >= 750) {
            ds18b20_read_temperature(&water_temp);
            ds18b20_converting = false;
        }

        /* Print status periodically */
        if ((now - last_print) >= PRINT_INTERVAL) {
            last_print = now;
            print_status();
        }

        /* Small delay to prevent tight loop */
        delay_ms(10);
    }

    return 0;
}
