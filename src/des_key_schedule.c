#include "../include/des/des_key_schedule.h"
#include "../include/des/des_utils.h"
#include <stdint.h>
#include <assert.h>
#include <stdbool.h>

const uint8_t PC_1_table[56] = {
    57, 49, 41, 33, 25, 17, 9, 1,
    58, 50, 42, 34, 26, 18, 10, 2,
    59, 51, 43, 35, 27, 19, 11, 3,
    60, 52, 44, 36, 63, 55, 47, 39,
    31, 23, 15, 7, 62, 54, 46, 38,
    30, 22, 14, 6, 61, 53, 45, 37,
    29, 21, 13, 5, 28, 20, 12, 4};

uint64_t PC_1(uint64_t key)
{
    uint64_t output = 0;

    for (int i = 0; i < 56; i++)
    {
        delta_copy(&output, key, i - PC_1_table[i] + 1 + 8, 0x0080000000000000 >> i);
    }

    return output;
}

const uint8_t PC_2_table[48] = {
    14, 17, 11, 24, 1, 5, 3, 28,
    15, 6, 21, 10, 23, 19, 12, 4,
    26, 8, 16, 7, 27, 20, 13, 2,
    41, 52, 31, 37, 47, 55, 30, 40,
    51, 45, 33, 48, 44, 49, 39, 56,
    34, 53, 46, 42, 50, 36, 29, 32};

uint64_t PC_2(uint64_t key)
{
    uint64_t output = 0;

    for (int i = 0; i < 48; i++)
    {
        delta_copy(&output, key, i - PC_2_table[i] + 1 + 8, 0x0000800000000000 >> i);
    }

    return output;
}

uint32_t rotate_left(uint32_t x, int no_bits)
{
    assert(1 == no_bits || 2 == no_bits);

    uint32_t left_bits = x >> (28 - no_bits);
    uint32_t remaining_bits = x << no_bits;

    return (remaining_bits | left_bits) & 0x0FFFFFFF;
}

void generate_sub_keys(uint64_t key, uint64_t sub_keys_store[])
{
    key = PC_1(key);
    uint32_t C = ((uint32_t)(key >> 28));
    uint32_t D = ((uint32_t)key) & 0x0FFFFFFF;

    for (int i = 1; i <= 16; i++)
    {
        bool is_single_shift_round = ((i == 1) | (i == 2) | (i == 9) | (i == 16));
        C = is_single_shift_round ? rotate_left(C, 1) : rotate_left(C, 2);
        D = is_single_shift_round ? rotate_left(D, 1) : rotate_left(D, 2);

        uint64_t C_D = (((uint64_t)C) << 28) | ((uint64_t)D);
        sub_keys_store[i - 1] = PC_2(C_D);
    }
}