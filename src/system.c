/**
 * System Clock Configuration
 * Configure for 72MHz using 8MHz HSE crystal
 */

#include "stm32f103.h"

void system_init(void) {
    /* Enable HSE */
    RCC->CR |= RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY));

    /* Configure Flash latency (2 wait states for 72MHz) */
    FLASH->ACR = FLASH_ACR_LATENCY_2 | FLASH_ACR_PRFTBE;

    /* Configure PLL: HSE * 9 = 72MHz */
    RCC->CFGR = RCC_CFGR_PLLSRC        /* HSE as PLL source */
              | RCC_CFGR_PLLMULL9      /* PLL x9 */
              | RCC_CFGR_PPRE1_DIV2    /* APB1 = 36MHz (max) */
              | RCC_CFGR_ADCPRE_DIV6;  /* ADC = 12MHz */

    /* Enable PLL */
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY));

    /* Select PLL as system clock */
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != (2 << 2));
}

uint32_t system_get_sysclk(void) {
    return 72000000UL;
}

uint32_t system_get_apb1clk(void) {
    return 36000000UL;
}

uint32_t system_get_apb2clk(void) {
    return 72000000UL;
}
