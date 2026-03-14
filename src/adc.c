/**
 * ADC Driver
 */

#include "stm32f103.h"
#include "gpio.h"
#include "adc.h"
#include "delay.h"

void adc_init(void) {
    /* Enable ADC1 clock */
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

    /* Configure PA2 as analog input (for TDS) */
    gpio_pin_mode(GPIOA, 2, GPIO_MODE_INPUT_ANALOG, GPIO_SPEED_2MHZ);

    /* Reset ADC */
    ADC1->CR2 = 0;

    /* Power on ADC */
    ADC1->CR2 |= ADC_CR2_ADON;
    delay_ms(2);  /* Wait for ADC to stabilize */

    /* Calibrate ADC */
    ADC1->CR2 |= ADC_CR2_CAL;
    while (ADC1->CR2 & ADC_CR2_CAL);

    /* Configure sample time (239.5 cycles for all channels) */
    ADC1->SMPR2 = (ADC_SMPR_SMP_239_5 << 0)   /* CH0 */
                | (ADC_SMPR_SMP_239_5 << 3)   /* CH1 */
                | (ADC_SMPR_SMP_239_5 << 6)   /* CH2 */
                | (ADC_SMPR_SMP_239_5 << 9);  /* CH3 */
}

uint16_t adc_read(uint8_t channel) {
    /* Select channel */
    ADC1->SQR3 = channel;

    /* Start conversion */
    ADC1->CR2 |= ADC_CR2_ADON;

    /* Wait for conversion */
    while (!(ADC1->SR & ADC_SR_EOC));

    /* Read result */
    return ADC1->DR;
}

float adc_read_voltage(uint8_t channel) {
    uint16_t raw = adc_read(channel);
    return (raw * 3.3f) / 4096.0f;
}
