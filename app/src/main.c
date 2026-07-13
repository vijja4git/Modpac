#include "hal_debug.h"
#include "hal_gpio.h"
#include "hal_rcc.h"
#include "hal_systick.h"
#include "hal_usart.h"

int main(void)
{
    hal_rcc_init();
    hal_gpio_init();
    hal_gpio_led_init();
    hal_usart_debug_init();
    hal_systick_init();

    debug_puts("\r\n");
    debug_puts("ModPac firmware — Phase 0\r\n");
    debug_puts("Board: NUCLEO-F401RE\r\n");
    debug_put_line_u32("Sysclk: ", hal_rcc_get_sysclk_hz());
    debug_puts("Ready. LD2 (PA5) blinks every 500 ms.\r\n");

    uint32_t last_blink = hal_get_tick();

    while (1) {
        if ((hal_get_tick() - last_blink) >= 500U) {
            hal_gpio_led_toggle();
            last_blink = hal_get_tick();
            debug_puts("[");
            debug_put_u32(hal_get_tick());
            debug_puts(" ms] heartbeat\r\n");
        }
    }

    return 0;
}
