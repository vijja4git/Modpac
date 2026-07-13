#pragma once

#include "stm32f401xe.h"

void hal_gpio_init(void);
void hal_gpio_led_init(void);
void hal_gpio_led_toggle(void);
void hal_gpio_led_write(int on);
