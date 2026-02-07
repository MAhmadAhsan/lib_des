#include "../include/des/des_round.h"
#include "../include/des/des_function.h"
#include <stdint.h>

uint64_t des_round(uint64_t input, uint64_t sub_key)
{
    uint32_t R = (uint32_t)(input >> 32) ^ f((uint32_t)input, sub_key);
    return (input << 32) | ((uint64_t)R);
}