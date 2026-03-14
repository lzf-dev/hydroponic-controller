/**
 * STM32F103 Register Definitions (Minimal)
 * For Blue Pill - STM32F103C8T6
 */

#ifndef STM32F103_H
#define STM32F103_H

#include <stdint.h>

/* Base addresses */
#define PERIPH_BASE         0x40000000UL
#define APB1PERIPH_BASE     PERIPH_BASE
#define APB2PERIPH_BASE     (PERIPH_BASE + 0x10000UL)
#define AHBPERIPH_BASE      (PERIPH_BASE + 0x20000UL)

/* APB2 peripherals */
#define AFIO_BASE           (APB2PERIPH_BASE + 0x0000UL)
#define GPIOA_BASE          (APB2PERIPH_BASE + 0x0800UL)
#define GPIOB_BASE          (APB2PERIPH_BASE + 0x0C00UL)
#define GPIOC_BASE          (APB2PERIPH_BASE + 0x1000UL)
#define ADC1_BASE           (APB2PERIPH_BASE + 0x2400UL)
#define USART1_BASE         (APB2PERIPH_BASE + 0x3800UL)

/* APB1 peripherals */
#define TIM2_BASE           (APB1PERIPH_BASE + 0x0000UL)
#define TIM3_BASE           (APB1PERIPH_BASE + 0x0400UL)
#define USART2_BASE         (APB1PERIPH_BASE + 0x4400UL)

/* AHB peripherals */
#define RCC_BASE            (AHBPERIPH_BASE + 0x1000UL)
#define FLASH_R_BASE        (AHBPERIPH_BASE + 0x2000UL)

/* System */
#define SCS_BASE            0xE000E000UL
#define SYSTICK_BASE        (SCS_BASE + 0x0010UL)
#define NVIC_BASE           (SCS_BASE + 0x0100UL)
#define SCB_BASE            (SCS_BASE + 0x0D00UL)

/*--------------------------------------------------------------------------*/
/* RCC - Reset and Clock Control                                            */
/*--------------------------------------------------------------------------*/
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t APB1RSTR;
    volatile uint32_t AHBENR;
    volatile uint32_t APB2ENR;
    volatile uint32_t APB1ENR;
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
} RCC_TypeDef;

#define RCC     ((RCC_TypeDef *)RCC_BASE)

/* RCC_CR bits */
#define RCC_CR_HSION        (1U << 0)
#define RCC_CR_HSIRDY       (1U << 1)
#define RCC_CR_HSEON        (1U << 16)
#define RCC_CR_HSERDY       (1U << 17)
#define RCC_CR_PLLON        (1U << 24)
#define RCC_CR_PLLRDY       (1U << 25)

/* RCC_CFGR bits */
#define RCC_CFGR_SW         (3U << 0)
#define RCC_CFGR_SW_HSI     (0U << 0)
#define RCC_CFGR_SW_HSE     (1U << 0)
#define RCC_CFGR_SW_PLL     (2U << 0)
#define RCC_CFGR_SWS        (3U << 2)
#define RCC_CFGR_HPRE       (0xFU << 4)
#define RCC_CFGR_PPRE1      (7U << 8)
#define RCC_CFGR_PPRE1_DIV2 (4U << 8)
#define RCC_CFGR_PPRE2      (7U << 11)
#define RCC_CFGR_ADCPRE     (3U << 14)
#define RCC_CFGR_ADCPRE_DIV6 (2U << 14)
#define RCC_CFGR_PLLSRC     (1U << 16)
#define RCC_CFGR_PLLXTPRE   (1U << 17)
#define RCC_CFGR_PLLMULL    (0xFU << 18)
#define RCC_CFGR_PLLMULL9   (7U << 18)

/* RCC_APB2ENR bits */
#define RCC_APB2ENR_AFIOEN  (1U << 0)
#define RCC_APB2ENR_IOPAEN  (1U << 2)
#define RCC_APB2ENR_IOPBEN  (1U << 3)
#define RCC_APB2ENR_IOPCEN  (1U << 4)
#define RCC_APB2ENR_ADC1EN  (1U << 9)
#define RCC_APB2ENR_USART1EN (1U << 14)

/* RCC_APB1ENR bits */
#define RCC_APB1ENR_TIM2EN  (1U << 0)
#define RCC_APB1ENR_TIM3EN  (1U << 1)
#define RCC_APB1ENR_USART2EN (1U << 17)

/*--------------------------------------------------------------------------*/
/* FLASH                                                                    */
/*--------------------------------------------------------------------------*/
typedef struct {
    volatile uint32_t ACR;
    volatile uint32_t KEYR;
    volatile uint32_t OPTKEYR;
    volatile uint32_t SR;
    volatile uint32_t CR;
    volatile uint32_t AR;
    volatile uint32_t RESERVED;
    volatile uint32_t OBR;
    volatile uint32_t WRPR;
} FLASH_TypeDef;

#define FLASH   ((FLASH_TypeDef *)FLASH_R_BASE)

#define FLASH_ACR_LATENCY   (7U << 0)
#define FLASH_ACR_LATENCY_2 (2U << 0)
#define FLASH_ACR_PRFTBE    (1U << 4)

/*--------------------------------------------------------------------------*/
/* GPIO                                                                     */
/*--------------------------------------------------------------------------*/
typedef struct {
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;
} GPIO_TypeDef;

#define GPIOA   ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB   ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC   ((GPIO_TypeDef *)GPIOC_BASE)

/* GPIO mode/config */
#define GPIO_MODE_INPUT     0x0U
#define GPIO_MODE_OUT_10MHZ 0x1U
#define GPIO_MODE_OUT_2MHZ  0x2U
#define GPIO_MODE_OUT_50MHZ 0x3U

#define GPIO_CNF_IN_ANALOG  0x0U
#define GPIO_CNF_IN_FLOAT   0x1U
#define GPIO_CNF_IN_PUPD    0x2U
#define GPIO_CNF_OUT_PP     0x0U
#define GPIO_CNF_OUT_OD     0x1U
#define GPIO_CNF_AF_PP      0x2U
#define GPIO_CNF_AF_OD      0x3U

/*--------------------------------------------------------------------------*/
/* USART                                                                    */
/*--------------------------------------------------------------------------*/
typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

#define USART1  ((USART_TypeDef *)USART1_BASE)
#define USART2  ((USART_TypeDef *)USART2_BASE)

/* USART_SR bits */
#define USART_SR_PE         (1U << 0)
#define USART_SR_FE         (1U << 1)
#define USART_SR_NE         (1U << 2)
#define USART_SR_ORE        (1U << 3)
#define USART_SR_IDLE       (1U << 4)
#define USART_SR_RXNE       (1U << 5)
#define USART_SR_TC         (1U << 6)
#define USART_SR_TXE        (1U << 7)

/* USART_CR1 bits */
#define USART_CR1_RE        (1U << 2)
#define USART_CR1_TE        (1U << 3)
#define USART_CR1_RXNEIE    (1U << 5)
#define USART_CR1_TCIE      (1U << 6)
#define USART_CR1_TXEIE     (1U << 7)
#define USART_CR1_UE        (1U << 13)

/*--------------------------------------------------------------------------*/
/* ADC                                                                      */
/*--------------------------------------------------------------------------*/
typedef struct {
    volatile uint32_t SR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMPR1;
    volatile uint32_t SMPR2;
    volatile uint32_t JOFR1;
    volatile uint32_t JOFR2;
    volatile uint32_t JOFR3;
    volatile uint32_t JOFR4;
    volatile uint32_t HTR;
    volatile uint32_t LTR;
    volatile uint32_t SQR1;
    volatile uint32_t SQR2;
    volatile uint32_t SQR3;
    volatile uint32_t JSQR;
    volatile uint32_t JDR1;
    volatile uint32_t JDR2;
    volatile uint32_t JDR3;
    volatile uint32_t JDR4;
    volatile uint32_t DR;
} ADC_TypeDef;

#define ADC1    ((ADC_TypeDef *)ADC1_BASE)

/* ADC_SR bits */
#define ADC_SR_AWD          (1U << 0)
#define ADC_SR_EOC          (1U << 1)
#define ADC_SR_JEOC         (1U << 2)
#define ADC_SR_JSTRT        (1U << 3)
#define ADC_SR_STRT         (1U << 4)

/* ADC_CR1 bits */
#define ADC_CR1_AWDCH       (0x1FU << 0)
#define ADC_CR1_EOCIE       (1U << 5)
#define ADC_CR1_AWDIE       (1U << 6)
#define ADC_CR1_JEOCIE      (1U << 7)
#define ADC_CR1_SCAN        (1U << 8)

/* ADC_CR2 bits */
#define ADC_CR2_ADON        (1U << 0)
#define ADC_CR2_CONT        (1U << 1)
#define ADC_CR2_CAL         (1U << 2)
#define ADC_CR2_RSTCAL      (1U << 3)
#define ADC_CR2_ALIGN       (1U << 11)
#define ADC_CR2_JEXTSEL     (7U << 12)
#define ADC_CR2_JEXTTRIG    (1U << 15)
#define ADC_CR2_EXTSEL      (7U << 17)
#define ADC_CR2_EXTTRIG     (1U << 20)
#define ADC_CR2_JSWSTART    (1U << 21)
#define ADC_CR2_SWSTART     (1U << 22)
#define ADC_CR2_TSVREFE     (1U << 23)

/* ADC sample times */
#define ADC_SMPR_SMP_1_5    0x0U
#define ADC_SMPR_SMP_7_5    0x1U
#define ADC_SMPR_SMP_13_5   0x2U
#define ADC_SMPR_SMP_28_5   0x3U
#define ADC_SMPR_SMP_41_5   0x4U
#define ADC_SMPR_SMP_55_5   0x5U
#define ADC_SMPR_SMP_71_5   0x6U
#define ADC_SMPR_SMP_239_5  0x7U

/*--------------------------------------------------------------------------*/
/* SysTick                                                                  */
/*--------------------------------------------------------------------------*/
typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_TypeDef;

#define SysTick ((SysTick_TypeDef *)SYSTICK_BASE)

#define SysTick_CTRL_ENABLE     (1U << 0)
#define SysTick_CTRL_TICKINT    (1U << 1)
#define SysTick_CTRL_CLKSOURCE  (1U << 2)
#define SysTick_CTRL_COUNTFLAG  (1U << 16)

/*--------------------------------------------------------------------------*/
/* NVIC                                                                     */
/*--------------------------------------------------------------------------*/
typedef struct {
    volatile uint32_t ISER[8];
    uint32_t RESERVED0[24];
    volatile uint32_t ICER[8];
    uint32_t RESERVED1[24];
    volatile uint32_t ISPR[8];
    uint32_t RESERVED2[24];
    volatile uint32_t ICPR[8];
    uint32_t RESERVED3[24];
    volatile uint32_t IABR[8];
    uint32_t RESERVED4[56];
    volatile uint8_t IP[240];
    uint32_t RESERVED5[644];
    volatile uint32_t STIR;
} NVIC_TypeDef;

#define NVIC    ((NVIC_TypeDef *)NVIC_BASE)

/* IRQ numbers */
typedef enum {
    NonMaskableInt_IRQn     = -14,
    HardFault_IRQn          = -13,
    MemoryManagement_IRQn   = -12,
    BusFault_IRQn           = -11,
    UsageFault_IRQn         = -10,
    SVCall_IRQn             = -5,
    DebugMonitor_IRQn       = -4,
    PendSV_IRQn             = -2,
    SysTick_IRQn            = -1,
    USART1_IRQn             = 37,
    USART2_IRQn             = 38,
    ADC1_2_IRQn             = 18,
    TIM2_IRQn               = 28,
    TIM3_IRQn               = 29,
} IRQn_Type;

/* NVIC functions */
static inline void NVIC_EnableIRQ(IRQn_Type IRQn) {
    NVIC->ISER[(uint32_t)IRQn >> 5] = (1UL << ((uint32_t)IRQn & 0x1F));
}

static inline void NVIC_DisableIRQ(IRQn_Type IRQn) {
    NVIC->ICER[(uint32_t)IRQn >> 5] = (1UL << ((uint32_t)IRQn & 0x1F));
}

#endif /* STM32F103_H */
