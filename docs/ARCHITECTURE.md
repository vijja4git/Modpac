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

### Serial / host (Phase 1+)

- USART + DMA → RX ring buffer → frame parser → `session_task` / `telemetry_task`
- TX path: event queue → frame builder → TX ring buffer → DMA

### Sensors (Phase 3+)

- GPIO/EXTI for button and PIR
- Future: I2S + DMA ping-pong for audio; DCMI + DMA for camera frames

---

## Protocol touchpoint

Host-facing messages are defined in `docs/PROTOCOL.md` (added in Phase 1). The device emits `EVENT` packets for session transitions and slack conditions; the host may send `SESSION_CMD` for HIL testing before buttons exist.

---

## Directory layout (target)

```
firmware/
  src/           # main, startup, FreeRTOS hook
  hal/           # STM32 register-level code
drivers/         # board peripherals
app/             # session_manager, activity_monitor, notifier
protocol/        # frame encode/decode, CRC
tools/hil/       # Python serial simulator
docs/            # ROADMAP, ARCHITECTURE, PROTOCOL
```

---

## Privacy

Default posture: no network, no persistent PII. Serial logs are for development. If Phase 5 adds Wi-Fi, document what leaves the device and provide a hardware disable or “local only” build flag.
