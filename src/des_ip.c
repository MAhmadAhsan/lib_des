#include "../include/des/des_ip.h"
#include "../include/des/des_utils.h"
#include <stdint.h>

uint64_t IP(uint64_t x)
{
    uint32_t l = (uint32_t)(x >> 32);
    uint32_t r = (uint32_t)x;

    const int shift[5] = {4, 16, -2, -8, 1};
    const uint32_t mask[5] = {
        0x0F0F0F0F,
        0x0000FFFF,
        0xCCCCCCCC,
        0xFF00FF00,
        0x55555555};

    for (int i = 0; i < 5; i++)
    {
        delta_swap(&l, &r, shift[i], mask[i]);
    }

    return ((uint64_t)l << 32) | r;
}

uint64_t IP_1(uint64_t x)
{
    uint32_t l = (uint32_t)(x >> 32);
    uint32_t r = (uint32_t)(x);
    const int shift[5] = {4, 16, -2, -8, 1};
    const uint32_t mask[5] = {
        0x0F0F0F0F,
        0x0000FFFF,
        0xCCCCCCCC,
        0xFF00FF00,
        0x55555555};

    for (int i = 4; i >= 0; i--)
    {
        delta_swap(&l, &r, shift[i], mask[i]);
    }

    return ((uint64_t)l << 32) | r;
}