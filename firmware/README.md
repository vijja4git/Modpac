# ModPac Firmware

Bare-metal firmware for **NUCLEO-F401RE** (STM32F401RE).

## Prerequisites

- [ARM GNU Toolchain](https://developer.arm.com/downloads/-/gnu-rm) (`arm-none-eabi-gcc`)
- [CMake](https://cmake.org/) 3.20+
- [OpenOCD](https://openocd.org/) or STM32CubeProgrammer (for flashing)

**macOS (Homebrew):**

```bash
brew install arm-none-eabi-gcc cmake openocd
```

Homebrew's `arm-none-eabi-gcc` does not ship newlib headers; this project uses vendored `modpac_types.h` instead. For full `printf`/newlib support, install the [ARM GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) (`gcc-arm-embedded` cask) and point `CMAKE_C_COMPILER` at that install.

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

Expected output:

```
ModPac firmware — Phase 0
Board: NUCLEO-F401RE
Sysclk: 84000000 Hz
Ready. LD2 (PA5) blinks every 500 ms.
[500 ms] heartbeat
...
```

The green **LD2** LED on PA5 toggles every 500 ms.

## Layout

```
firmware/
  hal/          MCU register-level drivers (RCC, GPIO, USART, SysTick)
  include/      Device headers and board pin map
  src/          main, syscalls, system init
  startup/      Vector table and Reset_Handler
  linker/       STM32F401RETx_FLASH.ld
  cmake/        arm-none-eabi toolchain file
```

Higher layers (`drivers/`, `app/`, `protocol/`) are placeholders until later phases.
