#include "hal_debug.h"

#include "hal_usart.h"

void debug_puts(const char *s)
{
    while (*s != '\0') {
        hal_usart_debug_putc(*s++);
    }
}

void debug_put_u32(uint32_t value)
{
    char buf[11];
    int i = 10;
    buf[i] = '\0';

    if (value == 0U) {
        hal_usart_debug_putc('0');
        return;
    }

    while (value > 0U && i > 0) {
        buf[--i] = (char)('0' + (value % 10U));
        value /= 10U;
    }

    debug_puts(&buf[i]);
}

void debug_put_line_u32(const char *label, uint32_t value)
{
    debug_puts(label);
    debug_put_u32(value);
    debug_puts(" Hz\r\n");
}
