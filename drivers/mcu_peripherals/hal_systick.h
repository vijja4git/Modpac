#pragma once

#include "modpac_types.h"

void hal_systick_init(void);
void hal_delay_ms(uint32_t ms);
uint32_t hal_get_tick(void);
