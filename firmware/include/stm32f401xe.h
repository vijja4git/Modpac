#pragma once

#include "modpac_types.h"

/* STM32F401xE — register map for ModPac HAL */

#define PERIPH_BASE      0x40000000UL
#define APB1PERIPH_BASE  PERIPH_BASE
#define APB2PERIPH_BASE  (PERIPH_BASE + 0x00010000UL)
#define AHB1PERIPH_BASE  (PERIPH_BASE + 0x00020000UL)
#define AHB2PERIPH_BASE  (PERIPH_BASE + 0x10000000UL)

#define RCC_BASE         (AHB1PERIPH_BASE + 0x3800UL)
#define GPIOA_BASE       (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOC_BASE       (AHB1PERIPH_BASE + 0x0800UL)
#define USART2_BASE      (APB1PERIPH_BASE + 0x4400UL)
#define DMA1_BASE        (AHB1PERIPH_BASE + 0x6000UL)
#define DMA1_STREAM5_BASE (DMA1_BASE + 0x88UL)

#define SCS_BASE         0xE000E000UL
#define SYSTICK_BASE     (SCS_BASE + 0x0010UL)
#define NVIC_BASE        (SCS_BASE + 0x0100UL)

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

typedef struct {
    volatile uint32_t CR;
    volatile uint32_t NDTR;
    volatile uint32_t PAR;
    volatile uint32_t M0AR;
    volatile uint32_t M1AR;
    volatile uint32_t FCR;
} DMA_Stream_TypeDef;

typedef struct {
    volatile uint32_t LISR;
    volatile uint32_t HISR;
    volatile uint32_t LIFCR;
    volatile uint32_t HIFCR;
} DMA_TypeDef;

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
} NVIC_TypeDef;

#define RCC     ((RCC_TypeDef *)RCC_BASE)
#define GPIOA   ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOC   ((GPIO_TypeDef *)GPIOC_BASE)
#define USART2  ((USART_TypeDef *)USART2_BASE)
#define SysTick ((SysTick_TypeDef *)SYSTICK_BASE)
#define DMA1    ((DMA_TypeDef *)DMA1_BASE)
#define DMA1_Stream5 ((DMA_Stream_TypeDef *)DMA1_STREAM5_BASE)
#define NVIC    ((NVIC_TypeDef *)NVIC_BASE)

typedef enum {
    DMA1_Stream5_IRQn = 9,
    USART2_IRQn       = 38,
} IRQn_Type;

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
#define RCC_AHB1ENR_DMA1EN      (1U << 21)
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
#define USART_CR1_IDLEIE        (1U << 4)
#define USART_SR_TXE            (1U << 7)
#define USART_SR_RXNE           (1U << 5)
#define USART_SR_IDLE           (1U << 4)
#define USART_SR_ORE            (1U << 3)
#define USART_CR3_DMAR          (1U << 6)

/* DMA stream */
#define DMA_SxCR_EN             (1U << 0)
#define DMA_SxCR_CIRC           (1U << 8)
#define DMA_SxCR_MINC           (1U << 10)
#define DMA_SxCR_CHSEL(ch)      ((uint32_t)(ch) << 25)
#define DMA_SxCR_DIR_P2M        (0U << 6)

#define DMA_HISR_TEIF5          (1U << 9)
#define DMA_HISR_HTIF5          (1U << 10)
#define DMA_HISR_TCIF5          (1U << 11)
#define DMA_HIFCR_CTEIF5        (1U << 9)
#define DMA_HIFCR_CHTIF5        (1U << 10)
#define DMA_HIFCR_CTCIF5        (1U << 11)

/* SysTick */
#define SYSTICK_CTRL_ENABLE     (1U << 0)
#define SYSTICK_CTRL_TICKINT    (1U << 1)
#define SYSTICK_CTRL_CLKSOURCE  (1U << 2)

#define HSE_VALUE   8000000UL
#define SYSCLK_FREQ 84000000UL

#define __DMB() __asm volatile ("dmb 0xF" ::: "memory")

static inline void NVIC_EnableIRQ(IRQn_Type irq)
{
    NVIC->ISER[((uint32_t)irq) >> 5U] = (1U << ((uint32_t)irq & 0x1FU));
}

static inline void NVIC_SetPriority(IRQn_Type irq, uint32_t priority)
{
    NVIC->IP[irq] = (uint8_t)((priority << (8U - 4U)) & 0xFFU);
}
