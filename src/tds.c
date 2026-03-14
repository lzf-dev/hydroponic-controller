/**
 * TDS (Total Dissolved Solids) Meter Driver
 * 
 * TDS is measured in ppm (parts per million)
 * Typical hydroponics ranges:
 *   - Seedlings: 200-400 ppm
 *   - Vegetative: 800-1200 ppm
 *   - Flowering: 1000-1400 ppm
 */

#include "tds.h"
#include "adc.h"

/* Temperature compensation coefficient */
#define TEMP_COEFF  0.02f

/* Number of samples for averaging */
#define NUM_SAMPLES 10

void tds_init(void) {
    /* ADC already initialized in adc_init() */
}

uint16_t tds_read_raw(void) {
    uint32_t sum = 0;

    /* Average multiple readings for stability */
    for (int i = 0; i < NUM_SAMPLES; i++) {
        sum += adc_read(TDS_ADC_CHANNEL);
    }

    return sum / NUM_SAMPLES;
}

float tds_read_ppm(float water_temp_c) {
    uint16_t raw = tds_read_raw();

    /* Convert to voltage */
    float voltage = (raw * TDS_VREF) / TDS_ADC_RESOLUTION;

    /* Temperature compensation (reference: 25°C) */
    float compensation = 1.0f + TEMP_COEFF * (water_temp_c - 25.0f);

    /* Compensated voltage */
    float comp_voltage = voltage / compensation;

    /* Convert voltage to TDS (ppm)
     * This formula varies by sensor module - adjust based on calibration
     * Common formula: TDS = (133.42 * V^3 - 255.86 * V^2 + 857.39 * V) * 0.5
     */
    float tds = (133.42f * comp_voltage * comp_voltage * comp_voltage
               - 255.86f * comp_voltage * comp_voltage
               + 857.39f * comp_voltage) * TDS_FACTOR;

    if (tds < 0) tds = 0;

    return tds;
}
