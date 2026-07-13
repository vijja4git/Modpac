#include "gesture_task.h"
#include "hal_debug.h"
#include "hal_gpio.h"
#include "hal_rcc.h"
#include "hal_systick.h"
#include "nn_inference.h"
#include "uart_dma.h"

static uint8_t s_uart_rx_ring[256];

int main(void)
{
    hal_rcc_init();
    hal_gpio_init();
    hal_gpio_led_init();
    hal_systick_init();

    uart_dma_init(&(uart_dma_rx_config_t){
        .buf = s_uart_rx_ring,
        .size = sizeof(s_uart_rx_ring),
    });

    nn_inference_init();

    debug_puts("\r\n");
    debug_puts("ModPac firmware — Phase 1\r\n");
    debug_puts("Board: NUCLEO-F401RE\r\n");
    debug_put_line_u32("Sysclk: ", hal_rcc_get_sysclk_hz());
    debug_puts("Ready. LD2 (PA5) blinks every 500 ms.\r\n");
    debug_puts("USART2 RX: DMA + idle-line ring buffer active.\r\n");

    uint32_t last_blink = hal_get_tick();
    uint8_t rx_scratch[64];

    while (1) {
        const uint32_t rx_count = uart_dma_read(rx_scratch, sizeof(rx_scratch));
        if (rx_count > 0U) {
            debug_puts("[uart] async rx bytes=");
            debug_put_u32(rx_count);
            debug_puts("\r\n");
        }

        if ((hal_get_tick() - last_blink) >= 500U) {
            hal_gpio_led_toggle();
            last_blink = hal_get_tick();
            gesture_task_run_once();
            debug_puts("[");
            debug_put_u32(hal_get_tick());
            debug_puts(" ms] heartbeat\r\n");
        }
    }

    return 0;
}
