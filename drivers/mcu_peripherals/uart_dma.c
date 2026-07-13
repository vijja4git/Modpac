#include "uart_dma.h"

#include "hal_rcc.h"
#include "modpac_board.h"
#include "stm32f401xe.h"

static uart_dma_rx_config_t s_rx;
static volatile uint32_t s_head;
static volatile uint32_t s_tail;

static uint32_t dma_write_index(void)
{
    return (s_rx.size - DMA1_Stream5->NDTR) & (s_rx.size - 1U);
}

static void usart2_gpio_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    GPIOA->MODER &= ~((3U << 4) | (3U << 6));
    GPIOA->MODER |= GPIO_MODER_AF(2) | GPIO_MODER_AF(3);
    GPIOA->OSPEEDR |= GPIO_OSPEEDR_HIGH(2) | GPIO_OSPEEDR_HIGH(3);
    GPIOA->PUPDR |= GPIO_PUPDR_PULLUP(3);
    GPIOA->AFR[0] &= ~((0xFU << 8) | (0xFU << 12));
    GPIOA->AFR[0] |= GPIO_AFR_AF7(2) | GPIO_AFR_AF7(3);
}

static void usart2_baud_init(void)
{
    const uint32_t pclk = hal_rcc_get_pclk1_hz();
    const uint32_t baud = 115200U;
    const uint32_t usartdiv = (pclk + (8U * baud)) / (16U * baud);

    MODPAC_DEBUG_USART->CR1 = 0U;
    MODPAC_DEBUG_USART->BRR = usartdiv;
}

static void dma1_stream5_rx_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN;

    DMA1_Stream5->CR &= ~DMA_SxCR_EN;
    while ((DMA1_Stream5->CR & DMA_SxCR_EN) != 0U) {
    }

    DMA1_Stream5->PAR = (uint32_t)&MODPAC_DEBUG_USART->DR;
    DMA1_Stream5->M0AR = (uint32_t)s_rx.buf;
    DMA1_Stream5->NDTR = (uint16_t)s_rx.size;
    DMA1_Stream5->FCR = 0U;
    DMA1_Stream5->CR = DMA_SxCR_CHSEL(4)
                     | DMA_SxCR_DIR_P2M
                     | DMA_SxCR_MINC
                     | DMA_SxCR_CIRC
                     | DMA_SxCR_EN;
}

void uart_dma_init(const uart_dma_rx_config_t *cfg)
{
    if ((cfg == 0) || (cfg->buf == 0) || (cfg->size < 2U) || ((cfg->size & (cfg->size - 1U)) != 0U)) {
        return;
    }

    s_rx = *cfg;
    s_head = 0U;
    s_tail = 0U;

    usart2_gpio_init();
    usart2_baud_init();
    dma1_stream5_rx_init();

    MODPAC_DEBUG_USART->CR3 |= USART_CR3_DMAR;
    MODPAC_DEBUG_USART->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_IDLEIE | USART_CR1_UE;

    NVIC_SetPriority(DMA1_Stream5_IRQn, 6U);
    NVIC_SetPriority(USART2_IRQn, 5U);
    NVIC_EnableIRQ(DMA1_Stream5_IRQn);
    NVIC_EnableIRQ(USART2_IRQn);
}

uint32_t uart_dma_available(void)
{
    const uint32_t head = s_head;
    const uint32_t tail = s_tail;
    return (head - tail) & (s_rx.size - 1U);
}

uint32_t uart_dma_read(uint8_t *dst, uint32_t max_len)
{
    if ((dst == 0) || (max_len == 0U)) {
        return 0U;
    }

    uint32_t available = uart_dma_available();
    if (available == 0U) {
        return 0U;
    }

    if (available > max_len) {
        available = max_len;
    }

    const uint32_t tail = s_tail;
    const uint32_t first_chunk = (available < (s_rx.size - tail)) ? available : (s_rx.size - tail);

    for (uint32_t i = 0U; i < first_chunk; i++) {
        dst[i] = s_rx.buf[tail + i];
    }

    const uint32_t remaining = available - first_chunk;
    for (uint32_t i = 0U; i < remaining; i++) {
        dst[first_chunk + i] = s_rx.buf[i];
    }

    __DMB();
    s_tail = (tail + available) & (s_rx.size - 1U);
    return available;
}

void uart_dma_rx_isr(void)
{
    if ((MODPAC_DEBUG_USART->SR & USART_SR_IDLE) != 0U) {
        (void)MODPAC_DEBUG_USART->SR;
        (void)MODPAC_DEBUG_USART->DR;

        const uint32_t new_head = dma_write_index();
        if (new_head != s_head) {
            __DMB();
            s_head = new_head;
        }
    }

    if ((MODPAC_DEBUG_USART->SR & USART_SR_ORE) != 0U) {
        (void)MODPAC_DEBUG_USART->SR;
        (void)MODPAC_DEBUG_USART->DR;
    }
}

void uart_dma_dma_isr(void)
{
    const uint32_t flags = DMA1->HISR
                         & (DMA_HISR_TEIF5 | DMA_HISR_HTIF5 | DMA_HISR_TCIF5);

    if (flags != 0U) {
        DMA1->HIFCR = flags;
    }
}

void USART2_IRQHandler(void)
{
    uart_dma_rx_isr();
}

void DMA1_Stream5_IRQHandler(void)
{
    uart_dma_dma_isr();
}
