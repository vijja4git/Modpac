# ModPac Architecture

High-level firmware layout for the focus companion. Details will grow as phases land; this doc captures the target shape early so driver boundaries stay clear.

---

## Layer diagram

```
┌─────────────────────────────────────────────────────────┐
│  Application                                            │
│  session_manager · activity_monitor · notifier          │
├─────────────────────────────────────────────────────────┤
│  Middleware                                             │
│  protocol (framing/CRC) · event_log · time/scheduler    │
├─────────────────────────────────────────────────────────┤
│  Board drivers                                          │
│  button · led/buzzer · pir · display · mic · camera     │
├─────────────────────────────────────────────────────────┤
│  MCU HAL (STM32 LL / bare-metal)                        │
│  gpio · usart+dma · i2c · spi · i2s · dcmi · rtc        │
└─────────────────────────────────────────────────────────┘
```

**Rule:** Application code never touches registers directly. Board drivers never encode session policy (e.g. “what counts as slacking”).

---

## Runtime model (FreeRTOS, Phase 2+)

| Task | Priority | Responsibility |
|------|----------|----------------|
| `input_task` | High | Button debounce, PIR edges, serial RX dequeue |
| `session_task` | Medium | State machine, timers, slack rules |
| `notify_task` | Low | LED patterns, buzzer, display refresh triggers |
| `telemetry_task` | Low | TX queue drain, protocol replies to host |

Inter-task IPC: queues for discrete events (`BTN_PRESS`, `PRESENCE_LOST`), software timers for session durations.

---

## Session state machine

```
        ┌──────┐
        │ IDLE │
        └──┬───┘
     start │                    end
           ▼                      │
        ┌──────┐    pause    ┌────┐ │
        │ FOCUS│◄───────────►│PAUSE│ │
        └──┬───┘             └────┘ │
  slack   │                         │
  rules   ▼                         │
   ┌─────────────┐                  │
   │SLACK_WARNING│──────────────────┤
   └──────┬──────┘                  │
          │ ack / timeout            │
          ▼                          ▼
        ┌──────┐                 ┌──────────┐
        │ BREAK│────────────────►│ COMPLETE │
        └──────┘   break done    └──────────┘
```

**FOCUS:** Presence check-ins and idle timer active.  
**SLACK_WARNING:** Nudge emitted; user can acknowledge or session escalates (policy TBD in Phase 3).  
**BREAK:** Timed rest; slack rules off.

---

## Data paths

### Serial / host (Phase 1)

- USART2 + DMA1 Stream5 (circular) → idle-line ISR advances SPSC ring head → `uart_dma_read()` in application super-loop (non-blocking)
- TX path (Phase 1+): event queue → frame builder → TX ring buffer → DMA

### ML inference (Phase 1 stub)

- `gesture_task` fills an `int8_t` sensor/frame buffer → `nn_inference_conv2d_s8_demo()` → CMSIS-NN `arm_convolve_wrapper_s8()` on Cortex-M4 DSP paths
- Weights, biases, and per-channel quant params are embedded in `middleware/cmsis_nn/nn_inference.c`

### Sensors (Phase 3+)

- GPIO/EXTI for button and PIR
- Future: I2S + DMA ping-pong for audio; DCMI + DMA for camera frames

---

## Protocol touchpoint

Host-facing messages are defined in `docs/PROTOCOL.md` (added in Phase 1). The device emits `EVENT` packets for session transitions and slack conditions; the host may send `SESSION_CMD` for HIL testing before buttons exist.

---

## Directory layout

```
app/
  src/           main.c, gesture_task.c, (future RTOS tasks)
  inc/           public application headers
drivers/
  mcu_peripherals/   RCC, GPIO, USART, uart_dma, SysTick (register-level)
  components/        display_st7789, camera_ov7670, … (Phase 4+)
middleware/
  freertos/      RTOS kernel placeholder (Phase 2)
  cmsis_nn/      CMSIS-NN inference wrapper + FetchContent
firmware/
  CMakeLists.txt build root, startup, linker, device headers
  include/       stm32f401xe.h, modpac_board.h (not visible to app/)
protocol/        frame encode/decode, CRC
tools/hil/       Python serial simulator
docs/            ROADMAP, ARCHITECTURE, PROTOCOL
```

**Boundary rule:** `app/` sources include only `drivers/` and `middleware/cmsis_nn/` headers. Register definitions in `firmware/include/stm32f401xe.h` are compiled exclusively into `modpac_mcu`.

---

## Privacy

Default posture: no network, no persistent PII. Serial logs are for development. If Phase 5 adds Wi-Fi, document what leaves the device and provide a hardware disable or “local only” build flag.
