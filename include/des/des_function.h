#ifndef DES_FUNCTION_H
#define DES_FUNCTION_H
#include <stdint.h>

uint64_t E(uint32_t R);

uint8_t s_box(uint8_t x, int box_no);

uint32_t S_boxes(uint64_t d);

uint32_t P(uint32_t x);

uint32_t f(uint32_t R, uint64_t k);

#endif
