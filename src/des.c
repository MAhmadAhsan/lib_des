#include "../include/des/des.h"
#include "../include/des/des_ip.h"
#include "../include/des/des_key_schedule.h"
#include "../include/des/des_round.h"
#include <stdint.h>

void des_init(uint64_t key, des_ctx *ctx)
{
    generate_sub_keys(key, (uint64_t *)ctx);
}

uint64_t des_encrypt(uint64_t block, const des_ctx *ctx)
{
    uint64_t cipher = IP(block);

    for (int i = 0; i < 16; i++)
    {
        cipher = des_round(cipher, ((uint64_t*)ctx)[i]);
    }

    uint32_t left = (cipher >> 32) & 0xFFFFFFFF;
    uint32_t right = cipher & 0xFFFFFFFF;
    cipher = ((uint64_t)right << 32) | left;

    cipher = IP_1(cipher);

    return cipher;
}

uint64_t des_decrypt(uint64_t block, const des_ctx *ctx)
{
    uint64_t plain = IP(block);

    for (int i = 0; i < 16; i++)
    {
        plain = des_round(plain, ((uint64_t*)ctx)[15 - i]);
    }

    uint32_t left = (plain >> 32) & 0xFFFFFFFF;
    uint32_t right = plain & 0xFFFFFFFF;
    plain = ((uint64_t)right << 32) | left;

    plain = IP_1(plain);

    return plain;
}