#include "../include/des/des_utils.h"
#include <stdint.h>
#include <assert.h>

uint64_t bit_shift(uint64_t x, int shift)
{
    if (shift >= 64 || shift <= -64) {
        return 0;
    }

    return shift > 0 ? (x >> shift) : (x << -shift);
}

void delta_swap(uint32_t *l, uint32_t *r, int shift, uint32_t mask)
{
    const uint32_t t = (((uint32_t)bit_shift(*l, shift)) ^ *r) & mask;
    *r ^= t;
    *l ^= (uint32_t)bit_shift(t, -shift);
}

void delta_copy(uint64_t *destination, uint64_t source, int shift, uint64_t mask)
{
    source = bit_shift(source, shift);

    source &= mask;

    *destination &= ~mask;

    *destination |= source;
}