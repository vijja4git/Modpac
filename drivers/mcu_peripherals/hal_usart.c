#include "hal_usart.h"

#include "hal_rcc.h"
#include "modpac_board.h"
#include "stm32f401xe.h"

void hal_usart_debug_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    /* PA2 = USART2_TX, PA3 = USART2_RX */
    GPIOA->MODER &= ~((3U << 4) | (3U << 6));
    GPIOA->MODER |= GPIO_MODER_AF(2) | GPIO_MODER_AF(3);
    GPIOA->OSPEEDR |= GPIO_OSPEEDR_HIGH(2) | GPIO_OSPEEDR_HIGH(3);
    GPIOA->PUPDR |= GPIO_PUPDR_PULLUP(3);
    GPIOA->AFR[0] &= ~((0xFU << 8) | (0xFU << 12));
    GPIOA->AFR[0] |= GPIO_AFR_AF7(2) | GPIO_AFR_AF7(3);

    MODPAC_DEBUG_USART->CR1 = 0U;
    {
        const uint32_t pclk = hal_rcc_get_pclk1_hz();
        const uint32_t baud = 115200U;
        /* USARTDIV = f_CK / (16 * baud); BRR stores fixed-point USARTDIV */
        const uint32_t usartdiv = (pclk + (8U * baud)) / (16U * baud);
        MODPAC_DEBUG_USART->BRR = usartdiv;
    }
    MODPAC_DEBUG_USART->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void hal_usart_debug_putc(char c)
{
    if (c == '\n') {
        hal_usart_debug_putc('\r');
    }
    while ((MODPAC_DEBUG_USART->SR & USART_SR_TXE) == 0U) {
    }
    MODPAC_DEBUG_USART->DR = (uint32_t)(uint8_t)c;
}
