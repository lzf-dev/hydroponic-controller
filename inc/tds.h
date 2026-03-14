/**
 * TDS (Total Dissolved Solids) Meter Driver
 */

#ifndef TDS_H
#define TDS_H

#include <stdint.h>

/* TDS Configuration */
#define TDS_ADC_CHANNEL     2       /* PA2 */
#define TDS_VREF            3.3f    /* Reference voltage */
#define TDS_ADC_RESOLUTION  4096    /* 12-bit ADC */

/* Calibration factor (adjust based on your sensor) */
#define TDS_FACTOR          0.5f

/* Functions */
void tds_init(void);
float tds_read_ppm(float water_temp_c);
uint16_t tds_read_raw(void);

#endif /* TDS_H */
