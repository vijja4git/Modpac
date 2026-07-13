#include "modpac_types.h"

void *memcpy(void *dst, const void *src, uint32_t n)
{
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;

    for (uint32_t i = 0U; i < n; i++) {
        d[i] = s[i];
    }

    return dst;
}

void *memset(void *dst, int value, uint32_t n)
{
    uint8_t *d = (uint8_t *)dst;

    for (uint32_t i = 0U; i < n; i++) {
        d[i] = (uint8_t)value;
    }

    return dst;
}

void *memmove(void *dst, const void *src, uint32_t n)
{
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;

    if (d == s) {
        return dst;
    }

    if (d < s) {
        for (uint32_t i = 0U; i < n; i++) {
            d[i] = s[i];
        }
    } else {
        for (uint32_t i = n; i > 0U; i--) {
            d[i - 1U] = s[i - 1U];
        }
    }

    return dst;
}

void _exit(int status)
{
    (void)status;
    while (1) {
    }
}
