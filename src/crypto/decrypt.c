#include "../../include/crypto.h"
#include <stdint.h>

#define DELTA 0x9e3779b9
#define ROUNDS 32
#define KEY_SIZE 16

static void xtea_decrypt(uint32_t v[2], uint32_t key[4])
{
    uint32_t v0 = v[0], v1 = v[1];
    uint32_t sum = DELTA * ROUNDS;

    for (int i = 0; i < ROUNDS; i++)
    {
        v1 -= (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (sum + key[(sum >> 11) & 3]);
        sum -= DELTA;
        v0 -= (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (sum + key[sum & 3]);
    }

    v[0] = v0;
    v[1] = v1;
}

void decrypt_section(uint8_t *data, size_t size, uint8_t *key)
{
    size_t i = 0;

    for (; i + 8 <= size; i += 8)
        xtea_decrypt((uint32_t *)(data + i), (uint32_t *)key);

    for (; i < size; i++)
        data[i] ^= key[i % KEY_SIZE];
}
