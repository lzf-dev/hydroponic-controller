/**
 * Delay Functions using SysTick
 */

#include "stm32f103.h"
#include "delay.h"

static volatile uint32_t tick_count = 0;

void delay_init(void) {
    /* Configure SysTick for 1ms tick at 72MHz */
    SysTick->LOAD = 72000 - 1;  /* 72MHz / 72000 = 1kHz */
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE 
                  | SysTick_CTRL_TICKINT 
                  | SysTick_CTRL_ENABLE;
}

void SysTick_Handler(void) {
    tick_count++;
}

void delay_ms(uint32_t ms) {
    uint32_t start = tick_count;
    while ((tick_count - start) < ms);
}

void delay_us(uint32_t us) {
    /* Approximate delay using loop at 72MHz
     * Each iteration ~= 1/9 us (rough estimate)
     * Adjust multiplier based on actual measurement
     */
    us *= 9;
    while (us--) {
        __asm volatile ("nop");
    }
}

uint32_t millis(void) {
    return tick_count;
}
