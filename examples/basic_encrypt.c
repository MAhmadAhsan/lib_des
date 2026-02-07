#include "../include/des/des.h"
#include <stdint.h>

int main()
{
    uint64_t block = 0x0AFA6385EF748292;
    uint64_t key = 0x034AF45623446734;

    des_ctx store;

    des_init(key, &store);
    uint64_t cipher = des_encrypt(block, &store);
}