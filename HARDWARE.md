# ModPac Hardware

Baseline bill of materials for Phase 0–3. Rich sensing (Phase 4) is listed as optional add-ons.

**Target board:** STM32 Nucleo-64 (recommend **NUCLEO-F401RE** or **NUCLEO-F446RE** for headroom on I2S/DMA later).

---

## Phase 0–3 baseline BOM

| Item | Qty | Est. cost | Notes |
|------|-----|-----------|-------|
| Nucleo-F401RE (or F446RE) | 1 | ~$15 | USB powers the board; ST-LINK included |
| Tactile push button | 1 | ~$1 | Start / pause / check-in |
| 5 mm LED + 330 Ω resistor | 1 | ~$1 | Or use onboard LD2 (green) only at first |
| Passive buzzer (optional) | 1 | ~$2 | Slack nudge audio |
| HC-SR501 PIR (optional, Phase 3) | 1 | ~$3 | Desk presence |
| Breadboard + jumper wires | 1 kit | ~$5 | Bench wiring |

**Rough total:** ~$25–30 with PIR and buzzer.

---

## Pin map (draft — verify against your Nucleo variant)

Connect external parts to morpho Arduino headers; avoid pins already used by ST-LINK UART.

| Function | Suggested pin | Notes |
|----------|---------------|-------|
| User button | `PC13` (blue user button) | Onboard — no wire needed for Phase 2 |
| Status LED | `PA5` (LD2) | Onboard |
| Buzzer | `PB0` + GND | PWM optional later |
| PIR out | `PB1` + 3V3/GND | Active-high module; add pull-down if floating |
| UART debug | USART2 via USB | Virtual COM — no wiring |

Update this table when you lock a custom shield or perfboard layout.

---

## Power

- **Phase 0–3:** USB from Nucleo (5 V → on-board 3.3 V regulator).
- **Portable (later):** LiPo + charger module — not required for desk focus companion v1.

---

## Phase 4 optional add-ons

| Item | Purpose |
|------|---------|
| SSD1306 128×64 OLED (I2C) | Session timer and status on device |
| INMP441 or similar I2S mic | Ambient activity proxy |
| OV2640 / parallel camera module | Presence/gesture (advanced; needs DCMI-capable Nucleo) |

Add one peripheral at a time; each gets its own driver under `drivers/` before tying into `activity_monitor`.

---

## Bench setup

1. Flash firmware via ST-LINK (on-board).
2. Open serial terminal: **115200 8N1** on the Nucleo VCP port.
3. Button on `PC13`; observe LD2 for state feedback.

---

## Revision log

| Date | Change |
|------|--------|
| 2026-07-09 | Initial baseline BOM for reframed focus companion |
