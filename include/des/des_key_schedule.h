#ifndef DES_SUB_KEYS_H
#define DES_SUB_KEYS_H
#include <stdint.h>

uint64_t PC_1(uint64_t key);

uint64_t PC_2(uint64_t key);

uint32_t rotate_left(uint32_t x, int no_bits);

void generate_sub_keys(uint64_t key, uint64_t sub_keys_store[]);

#endif
