# ModPac — Personal Focus Companion

ModPac is a standalone, desk-side embedded device that helps you stay on daily tasks by limiting distractions and surfacing when attention drifts. It is also a hands-on learning project: bare-metal drivers, a real-time firmware stack, and custom communication protocols built from the ground up on an STM32 Nucleo board.

The device runs focus sessions, tracks simple activity signals (presence, idle time, check-ins), and nudges you when you are slacking — without requiring a PC or phone app in early versions.

---

## Why this project exists

**Product goal:** A small, dedicated companion that keeps you accountable during work blocks — not another app fighting for your attention on the same screen you are trying to ignore.

**Learning goal:** Get comfortable building a custom embedded stack end to end — register-level drivers, DMA pipelines, FreeRTOS task design, and a binary host protocol — before adding richer sensing (audio, camera, display UI).

---

## Design principles

* **Strict modularity:** MCU HAL, board drivers, middleware, and application logic are decoupled so sensors, displays, and radios can be swapped without rewriting session logic.
* **Deterministic I/O:** DMA, ring buffers, and ping-pong buffering for anything that streams continuously (serial, audio, video later).
* **Standalone first:** The device must be useful on its own (timer + presence + nudges) before any gateway or cloud integration.
* **Privacy by default:** Activity sensing stays on-device until you explicitly add a network path.

---

## Key technical features (planned)

| Layer | What it does |
|-------|----------------|
| **Driver architecture** | STM32 LL / bare-metal HAL separated from external component drivers (buttons, displays, PIR, mic, camera). |
| **RTOS core** | FreeRTOS with priority tiers: input ingest → session/activity logic → UI/notifications. |
| **Activity engine** | Rule-based session state machine with presence and idle heuristics (ML/camera later). |
| **Host protocol** | Lightweight binary frames (header / payload / CRC) over UART for debug, HIL simulation, and optional gateway link. |

---

## Roadmap at a glance

| Phase | Focus | Status |
|-------|-------|--------|
| **0** | Repo skeleton, build system, blink + UART | Complete |
| **1** | Bare-metal USART + DMA ring buffers + packet protocol | Not started |
| **2** | FreeRTOS + focus session state machine | Not started |
| **3** | Presence / idle sensing + slack nudges | Not started |
| **4** | Richer sensing (mic, camera) + on-device UI | Not started |
| **5** | Gateway / companion sync (optional) | Not started |

Detailed goals, exit criteria, and checklists live in [`docs/ROADMAP.md`](docs/ROADMAP.md).

---

## Documentation

| Doc | Purpose |
|-----|---------|
| [`docs/ROADMAP.md`](docs/ROADMAP.md) | Phase definitions, status, and checklists |
| [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) | Firmware layers, tasks, and data flow |
| [`HARDWARE.md`](HARDWARE.md) | Bill of materials and wiring for baseline hardware |

---

## Getting started

1. Read [`HARDWARE.md`](HARDWARE.md) for the baseline BOM (Nucleo + button + LED/buzzer).
2. Build and flash firmware: [`firmware/README.md`](firmware/README.md).
3. Follow [`docs/ROADMAP.md`](docs/ROADMAP.md) — **Phase 1** is next (DMA serial + protocol).
4. Use the Python HIL scripts in `tools/hil/` (coming in Phase 1) to exercise the serial protocol without extra peripherals.

---

## Tracking progress

**In-repo (source of truth):** Update phase status and checkboxes in [`docs/ROADMAP.md`](docs/ROADMAP.md) as you complete work.

**GitHub (optional):** Use [GitHub Issues + Milestones](https://github.com/vijja4git/Modpac/issues) or [GitHub Projects](https://github.com/vijja4git/Modpac/projects) — one milestone per phase, one issue per checklist item. Link issues in the roadmap doc for traceability.

See the *Progress tracking* section in `docs/ROADMAP.md` for a recommended workflow.

---

## License

TBD — add a license file before publishing contributions.
