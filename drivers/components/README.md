# Component drivers

External hardware abstraction modules live here. MCU register access stays in `drivers/mcu_peripherals/`.

## Planned modules

| Module | Hardware | Bus |
|--------|----------|-----|
| `display_st7789` | ST7789 TFT | SPI |
| `camera_ov7670` | OV7670 sensor | DCMI / I2C |

Each component exposes a header-only or `.c/.h` pair with init/read/write APIs. Application code must include only these headers, never `stm32f401xe.h`.
