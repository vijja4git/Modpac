#include "hal_systick.h"

#include "hal_rcc.h"
#include "stm32f401xe.h"

static volatile uint32_t s_tick_ms;

void SysTick_Handler(void)
{
    s_tick_ms++;
}

void hal_systick_init(void)
{
    const uint32_t reload = (hal_rcc_get_sysclk_hz() / 1000U) - 1U;
    SysTick->LOAD = reload;
    SysTick->VAL = 0U;
    SysTick->CTRL = SYSTICK_CTRL_CLKSOURCE | SYSTICK_CTRL_TICKINT | SYSTICK_CTRL_ENABLE;
    s_tick_ms = 0U;
}

void hal_delay_ms(uint32_t ms)
{
    const uint32_t start = s_tick_ms;
    while ((s_tick_ms - start) < ms) {
    }
}

uint32_t hal_get_tick(void)
{
    return s_tick_ms;
}
