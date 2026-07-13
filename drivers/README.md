# Drivers

Hardware abstraction for ModPac.

## Layout

| Directory | Contents |
|-----------|----------|
| `mcu_peripherals/` | Register-level STM32 drivers (RCC, GPIO, USART, UART DMA, SysTick) |
| `components/` | External peripherals (display, camera, sensors) |

Phase 0 HAL modules were moved from `firmware/hal/` to `drivers/mcu_peripherals/`.

## UART DMA (Phase 1)

`uart_dma.c` implements a lock-free SPSC ring buffer fed by USART2 RX DMA (DMA1 Stream5, channel 4) with idle-line detection. Application code reads via `uart_dma_read()` without blocking the CPU.
