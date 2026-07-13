#pragma once

#include "modpac_types.h"

typedef struct {
    uint8_t *buf;
    uint32_t size;
} uart_dma_rx_config_t;

void uart_dma_init(const uart_dma_rx_config_t *cfg);
uint32_t uart_dma_available(void);
uint32_t uart_dma_read(uint8_t *dst, uint32_t max_len);
void uart_dma_rx_isr(void);
void uart_dma_dma_isr(void);
