#pragma once

#include "modpac_types.h"

/* STM32F401xE — minimal register map for Phase 0 HAL */

#define PERIPH_BASE      0x40000000UL
#define APB1PERIPH_BASE  PERIPH_BASE
#define APB2PERIPH_BASE  (PERIPH_BASE + 0x00010000UL)
#define AHB1PERIPH_BASE  (PERIPH_BASE + 0x00020000UL)
#define AHB2PERIPH_BASE  (PERIPH_BASE + 0x10000000UL)

#define RCC_BASE         (AHB1PERIPH_BASE + 0x3800UL)
#define GPIOA_BASE       (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOC_BASE       (AHB1PERIPH_BASE + 0x0800UL)
#define USART2_BASE      (APB1PERIPH_BASE + 0x4400UL)

#define SCS_BASE         0xE000E000UL
#define SYSTICK_BASE     (SCS_BASE + 0x0010UL)

typedef struct {
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFR[2];
} GPIO_TypeDef;

typedef struct {
    volatile uint32_t CR;
    volatile uint32_t PLLCFGR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t AHB1RSTR;
    volatile uint32_t AHB2RSTR;
    volatile uint32_t AHB3RSTR;
    uint32_t RESERVED0;
    volatile uint32_t APB1RSTR;
    volatile uint32_t APB2RSTR;
    uint32_t RESERVED1[2];
    volatile uint32_t AHB1ENR;
    volatile uint32_t AHB2ENR;
    volatile uint32_t AHB3ENR;
    uint32_t RESERVED2;
    volatile uint32_t APB1ENR;
    volatile uint32_t APB2ENR;
} RCC_TypeDef;

typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;

typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_TypeDef;

#define RCC     ((RCC_TypeDef *)RCC_BASE)
#define GPIOA   ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOC   ((GPIO_TypeDef *)GPIOC_BASE)
#define USART2  ((USART_TypeDef *)USART2_BASE)
#define SysTick ((SysTick_TypeDef *)SYSTICK_BASE)

/* RCC */
#define RCC_CR_HSION            (1U << 0)
#define RCC_CR_HSEON            (1U << 16)
#define RCC_CR_HSERDY           (1U << 17)
#define RCC_CR_PLLON            (1U << 24)
#define RCC_CR_PLLRDY           (1U << 25)

#define RCC_CFGR_SW_PLL         (2U << 0)
#define RCC_CFGR_SWS_PLL        (2U << 2)
#define RCC_CFGR_HPRE_DIV1      (0U << 4)
#define RCC_CFGR_PPRE1_DIV2     (4U << 10)
#define RCC_CFGR_PPRE2_DIV1     (0U << 13)

#define RCC_PLLCFGR_PLLM_8      (8U << 0)
#define RCC_PLLCFGR_PLLN_336    (336U << 6)
#define RCC_PLLCFGR_PLLP_DIV4     (1U << 16)
#define RCC_PLLCFGR_PLLSRC_HSE  (1U << 22)
#define RCC_PLLCFGR_PLLQ_7      (7U << 24)

#define RCC_AHB1ENR_GPIOAEN     (1U << 0)
#define RCC_AHB1ENR_GPIOCEN     (1U << 2)
#define RCC_APB1ENR_USART2EN    (1U << 17)

/* GPIO */
#define GPIO_MODER_OUTPUT(pin)  (1U << ((pin) * 2))
#define GPIO_MODER_AF(pin)      (2U << ((pin) * 2))
#define GPIO_OTYPER_PP(pin)     (0U << (pin))
#define GPIO_OSPEEDR_HIGH(pin)  (3U << ((pin) * 2))
#define GPIO_PUPDR_PULLUP(pin)  (1U << ((pin) * 2))
#define GPIO_AFR_AF7(pin)       (7U << (((pin) % 8) * 4))

/* USART */
#define USART_CR1_UE            (1U << 13)
#define USART_CR1_TE            (1U << 3)
#define USART_CR1_RE            (1U << 2)
#define USART_SR_TXE            (1U << 7)
#define USART_SR_RXNE           (1U << 5)

/* SysTick */
#define SYSTICK_CTRL_ENABLE     (1U << 0)
#define SYSTICK_CTRL_TICKINT    (1U << 1)
#define SYSTICK_CTRL_CLKSOURCE  (1U << 2)

#define HSE_VALUE   8000000UL
#define SYSCLK_FREQ 84000000UL
