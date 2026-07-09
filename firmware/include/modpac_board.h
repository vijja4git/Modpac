#pragma once

/* NUCLEO-F401RE onboard peripherals */

#define MODPAC_LED_PORT     GPIOA
#define MODPAC_LED_PIN      5U

#define MODPAC_BTN_PORT     GPIOC
#define MODPAC_BTN_PIN      13U

/* USART2 — ST-LINK virtual COM (PA2 TX, PA3 RX) */
#define MODPAC_DEBUG_USART  USART2
