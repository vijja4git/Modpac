# Application layer

Core application logic, FreeRTOS tasks, and session management.

## Phase 1

| File | Role |
|------|------|
| `src/main.c` | Boot, init, super-loop (heartbeat, async UART drain) |
| `src/gesture_task.c` | Stub ML task calling CMSIS-NN conv2d demo |
| `inc/gesture_task.h` | Public gesture task API |

## Planned (Phase 2–3)

- `session_manager.c` — focus state machine
- `activity_monitor.c` — presence and idle heuristics
- `notifier.c` — LED/buzzer/display patterns
- `input_task.c` — button, PIR, serial RX dequeue (FreeRTOS)

Application code must not include `stm32f401xe.h` or access MCU registers directly.
