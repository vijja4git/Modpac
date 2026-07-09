# ModPac Roadmap

This document is the **source of truth** for what each phase means, when it is done, and what to build next. Update the status fields and checkboxes as you ship work.

**Status values:** `not-started` · `in-progress` · `blocked` · `complete`

---

## Progress overview

| Phase | Name | Status | Target exit |
|-------|------|--------|-------------|
| 0 | Project skeleton | `complete` | Builds, flashes, blinks, prints over UART |
| 1 | Bare-metal I/O + protocol | `not-started` | Host HIL can drive a session over serial |
| 2 | RTOS + session engine | `not-started` | Full focus cycle on hardware, no PC required |
| 3 | Activity sensing + nudges | `not-started` | Device detects leave-desk / missed check-in |
| 4 | Rich sensing + UI | `not-started` | Mic or camera signal + display feedback |
| 5 | Gateway / companion | `not-started` | Optional sync to host or cloud |

---

## Phase 0 — Project skeleton

**Goal:** A reproducible firmware tree and the smallest proof that hardware works.

**Status:** `complete`

### Deliverables

- [x] Directory layout: `firmware/`, `drivers/`, `app/`, `protocol/`, `tools/hil/`, `docs/`
- [x] Build system (CMake + `arm-none-eabi-gcc` or STM32CubeIDE project)
- [x] Clock, GPIO, SysTick configured
- [x] UART `printf` debug on Nucleo virtual COM port
- [x] LED blink (or onboard LED toggle)
- [x] `.gitignore` for build artifacts and `.DS_Store`
- [x] `HARDWARE.md` filled in with your board variant and pin map

### Exit criteria

Firmware builds and flashes; serial terminal shows boot message and LED toggles at a fixed interval.

### Notes

- Target: **NUCLEO-F401RE** @ 84 MHz SYSCLK, USART2 @ 115200 on ST-LINK VCP.
- Build/flash instructions: `firmware/README.md`.

---

## Phase 1 — Bare-metal I/O + protocol

**Goal:** Non-blocking serial I/O and a framed binary protocol you can test from a PC.

**Status:** `not-started`  
**Depends on:** Phase 0

### Deliverables

- [ ] USART TX/RX with DMA
- [ ] Lock-free ring buffers (RX and TX)
- [ ] Packet format: SOF, version, type, length, payload, CRC16
- [ ] Packet types: `HELLO`, `SESSION_CMD`, `EVENT`, `STATUS`, `ACK`
- [ ] Python HIL script: connect serial, send `SESSION_CMD`, parse `EVENT` replies
- [ ] `docs/PROTOCOL.md` with frame layout and type definitions

### Exit criteria

From a laptop, the HIL tool starts a timed session and receives `SESSION_COMPLETE` (or equivalent events) without wedging the MCU.

### Notes

_Session timing can still run in a simple super-loop here; FreeRTOS comes in Phase 2._

---

## Phase 2 — RTOS + session engine

**Goal:** Focus sessions as a proper state machine under FreeRTOS.

**Status:** `not-started`  
**Depends on:** Phase 1

### Deliverables

- [ ] FreeRTOS integrated (tasks, queues, timers)
- [ ] Task split: input / session logic / notifier / telemetry TX
- [ ] Session state machine: `IDLE → FOCUS → BREAK → SLACK_WARNING → COMPLETE`
- [ ] Button: start / pause / end session
- [ ] LED or buzzer patterns per state
- [ ] Watchdog and safe default if RTOS tick fails

### Exit criteria

Press button on device → focus block runs → break runs → completes; behavior matches state diagram in `docs/ARCHITECTURE.md` without a host connected.

### Notes

_Define default focus/break durations here (e.g. 25 / 5 minutes)._

---

## Phase 3 — Activity sensing + slack detection

**Goal:** The device knows when you are not holding up your end of a focus block.

**Status:** `not-started`  
**Depends on:** Phase 2

### Deliverables

- [ ] Presence input: PIR **or** periodic check-in prompt (button within N seconds)
- [ ] Idle timer tied to session state (only counts during `FOCUS`)
- [ ] Slack rules documented (e.g. missed check-in ×2 → `SLACK_WARNING`)
- [ ] Nudge output: LED pattern, buzzer, or display message
- [ ] Event log: timestamped `PRESENCE_LOST`, `IDLE_TIMEOUT`, `SLACK_WARNING` over serial

### Exit criteria

During an active focus session, leaving the desk (or ignoring check-in) triggers a nudge within a defined latency.

### Notes

_Record false-positive policy (thinking time vs slacking) here._

---

## Phase 4 — Rich sensing + on-device UI

**Goal:** More context about distractions and clearer feedback on the device itself.

**Status:** `not-started`  
**Depends on:** Phase 3

### Deliverables

- [ ] Display driver (e.g. SSD1306 OLED) **or** keep LED-only and defer display
- [ ] Optional I2S mic: ambient activity / conversation proxy
- [ ] Optional DCMI camera: presence or gesture (stretch goal)
- [ ] LVGL or minimal UI: session timer, state, last nudge reason
- [ ] DMA where streaming applies (audio frame ping-pong)

### Exit criteria

User can read session status on the device; at least one additional sensor beyond button/PIR feeds the activity engine.

### Notes

_Pick one sensor path first (mic **or** camera), not both at once._

---

## Phase 5 — Gateway / companion (optional)

**Goal:** Sync stats and tasks with a host — still optional for daily use.

**Status:** `not-started`  
**Depends on:** Phase 4 (or Phase 3 if you skip rich UI)

### Deliverables

- [ ] Wi-Fi or BLE module driver
- [ ] Gateway process on PC or Pi: protocol bridge, persistence
- [ ] Daily/weekly focus stats export
- [ ] Optional: STT / LLM for voice check-in (only if you still want this path)

### Exit criteria

Session history survives power cycle on the gateway; device can reconnect after reboot.

### Notes

_Keep cloud optional; local gateway is enough for a personal project._

---

## Progress tracking

### Recommended setup (lightweight)

Use **two layers** so docs and execution stay in sync:

| Layer | Tool | Role |
|-------|------|------|
| **Spec** | This file (`docs/ROADMAP.md`) | What each phase means, exit criteria, checkboxes |
| **Execution** | GitHub Issues + Milestones | Day-to-day tasks, labels, close when done |

**Workflow**

1. Create GitHub Milestones: `Phase 0` … `Phase 5`.
2. For each unchecked item above, open an Issue titled `Phase N: <task>`, assign the milestone, label `phase-N`.
3. When an issue closes, check the box here and update the phase **Status** if all items in that phase are done.
4. Use a GitHub Project board (Board view) with columns: *Backlog → In progress → Done*, grouped by milestone.

**Repo links**

- Issues: https://github.com/vijja4git/Modpac/issues
- New milestone: https://github.com/vijja4git/Modpac/milestones
- New project: https://github.com/vijja4git/Modpac/projects

### Alternatives

| Tool | Best for |
|------|----------|
| **GitHub only** | Free, lives next to code, good for solo/small teams |
| **Linear** | Faster issue UI, cycles; overkill until many parallel workstreams |
| **Notion** | Long-form notes + databases; copy milestone tables from here |
| **Markdown only** | Zero setup; fine if you are the only contributor |

**Recommendation:** GitHub Milestones + this `ROADMAP.md` file. No extra accounts, and the roadmap stays version-controlled with the firmware.

---

## Changelog

| Date | Change |
|------|--------|
| 2026-07-09 | Phase 0 firmware skeleton: CMake, HAL, blink + UART debug |
