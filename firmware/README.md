# ModPac Firmware

Bare-metal / RTOS-ready firmware for **NUCLEO-F401RE** (STM32F401RE).

## Prerequisites

- [ARM GNU Toolchain](https://developer.arm.com/downloads/-/gnu-rm) (`arm-none-eabi-gcc`)
- [CMake](https://cmake.org/) 3.20+
- Network access on first configure (CMake FetchContent downloads CMSIS-Core and CMSIS-NN)
- [OpenOCD](https://openocd.org/) or STM32CubeProgrammer (for flashing)

**macOS (Homebrew):**

```bash
brew install arm-none-eabi-gcc cmake openocd
```

## Build

```bash
cd firmware
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

Artifacts:

- `build/modpac_firmware.elf`
- `build/modpac_firmware.bin`
- `build/modpac_firmware.map`

## Flash (OpenOCD + on-board ST-LINK)

```bash
openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
  -c "program build/modpac_firmware.elf verify reset exit"
```

## Serial monitor

Connect USB to the Nucleo. Open the ST-LINK virtual COM port at **115200 8N1**.

Expected output includes Phase 1 banners, gesture-task checksum lines, and 500 ms heartbeats.

## Modular layout

```
../app/src/                  Application (main, gesture_task)
../drivers/mcu_peripherals/  MCU HAL + uart_dma
../drivers/components/       Board peripherals (placeholder)
../middleware/cmsis_nn/      CMSIS-NN inference stub
../middleware/freertos/      FreeRTOS placeholder
firmware/                    Build root, startup, linker, device headers
```

CMake targets: `modpac_app` → `modpac_cmsis_nn` → `modpac_mcu`. The `app/` layer cannot include `firmware/include/stm32f401xe.h`.
