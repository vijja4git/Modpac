#pragma once

#include "modpac_types.h"

void hal_rcc_init(void);
uint32_t hal_rcc_get_sysclk_hz(void);
uint32_t hal_rcc_get_pclk1_hz(void);
