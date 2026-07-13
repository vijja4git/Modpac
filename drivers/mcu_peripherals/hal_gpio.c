#include "hal_gpio.h"

#include "modpac_board.h"
#include "stm32f401xe.h"

void hal_gpio_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOCEN;
}

void hal_gpio_led_init(void)
{
    MODPAC_LED_PORT->MODER &= ~(3U << (MODPAC_LED_PIN * 2U));
    MODPAC_LED_PORT->MODER |= GPIO_MODER_OUTPUT(MODPAC_LED_PIN);
    MODPAC_LED_PORT->OTYPER &= ~GPIO_OTYPER_PP(MODPAC_LED_PIN);
    MODPAC_LED_PORT->OSPEEDR |= GPIO_OSPEEDR_HIGH(MODPAC_LED_PIN);
    MODPAC_LED_PORT->BSRR = (1U << MODPAC_LED_PIN);
}

void hal_gpio_led_toggle(void)
{
    MODPAC_LED_PORT->ODR ^= (1U << MODPAC_LED_PIN);
}

void hal_gpio_led_write(int on)
{
    if (on) {
        MODPAC_LED_PORT->BSRR = (1U << MODPAC_LED_PIN);
    } else {
        MODPAC_LED_PORT->BSRR = (1U << (MODPAC_LED_PIN + 16U));
    }
}
