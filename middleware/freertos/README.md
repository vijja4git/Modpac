# FreeRTOS middleware (Phase 2)

Placeholder for the FreeRTOS kernel, `FreeRTOSConfig.h`, heap implementation, and Cortex-M4F port files.

## Planned integration

1. Vendor kernel sources under this directory or via FetchContent.
2. Add `freertos_hooks.c` for stack overflow and optional tick hooks.
3. Replace the bare-metal super-loop in `app/src/main.c` with `xTaskCreate()` for input, session, notify, and telemetry tasks.
4. Route `SysTick_Handler` through `xPortSysTickHandler` when the scheduler is running.
