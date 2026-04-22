#include "../../include/crypto.h"
#include <stdint.h>
#include <stddef.h>

static void xtea_encrypt_block(uint32_t *v, uint32_t *k)
{
    uint32_t v0 = v[0];
    uint32_t v1 = v[1];
    uint32_t sum = 0;
    uint32_t delta = 0x9E3779B9;

    for (int i = 0; i < 32; i++)
    {
        v0 += (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (sum + k[sum & 3]);
        sum += delta;
        v1 += (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (sum + k[(sum >> 11) & 3]);
    }

    v[0] = v0;
    v[1] = v1;
}

void encrypt_section64(uint8_t *data, size_t size, uint8_t *key, size_t key_len)
{
    uint32_t *k = (uint32_t *)key;

    size_t i = 0;

    for (; i + 8 <= size; i += 8)
    {
        xtea_encrypt_block((uint32_t *)(data + i), k);
    }

    for (; i < size; i++)
    {
        data[i] ^= key[i % key_len];
    }
}


void encrypt_section32(uint8_t *data, size_t size, uint8_t *key, size_t key_len)
{
    for (size_t i = 0; i < size; i++)
    {
        data[i] ^= key[i % key_len];
    }
}
