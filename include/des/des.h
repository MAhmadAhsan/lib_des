#ifndef DES_H
#define DES_H
#include <stdint.h>

typedef struct
{
    uint64_t subkeys[16];
} des_ctx;

void des_init(uint64_t key, des_ctx *ctx);

uint64_t des_encrypt(uint64_t block, const des_ctx *ctx);

uint64_t des_decrypt(uint64_t block, const des_ctx *ctx);

#endif