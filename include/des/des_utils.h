#ifndef DES_UTILS_H
#define DES_UTILS_H
#include <stdint.h>

uint64_t bit_shift(uint64_t x, int shift);

void delta_swap(uint32_t *l, uint32_t *r, int shift, uint32_t mask);

void delta_copy(uint64_t *destination, uint64_t source, int shift, uint64_t mask);

#endif