#include "hal_rcc.h"

#include "stm32f401xe.h"

static uint32_t s_sysclk_hz = SYSCLK_FREQ;
static uint32_t s_pclk1_hz = SYSCLK_FREQ / 2U;

void hal_rcc_init(void)
{
    RCC->CR |= RCC_CR_HSEON;
    while ((RCC->CR & RCC_CR_HSERDY) == 0U) {
    }

    RCC->PLLCFGR = RCC_PLLCFGR_PLLM_8
                 | RCC_PLLCFGR_PLLN_336
                 | RCC_PLLCFGR_PLLP_DIV4
                 | RCC_PLLCFGR_PLLSRC_HSE
                 | RCC_PLLCFGR_PLLQ_7;

    RCC->CR |= RCC_CR_PLLON;
    while ((RCC->CR & RCC_CR_PLLRDY) == 0U) {
    }

    RCC->CFGR |= RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PPRE2_DIV1 | RCC_CFGR_HPRE_DIV1;
    RCC->CFGR &= ~0x3U;
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS_PLL) == 0U) {
    }

    s_sysclk_hz = SYSCLK_FREQ;
    s_pclk1_hz = SYSCLK_FREQ / 2U;
}

uint32_t hal_rcc_get_sysclk_hz(void)
{
    return s_sysclk_hz;
}

uint32_t hal_rcc_get_pclk1_hz(void)
{
    return s_pclk1_hz;
}
