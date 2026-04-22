#ifndef CRYPTO_H
#define CRYPTO_H

#include <stdint.h>
#include <stddef.h>
#include "util.h"

void encrypt_section64(uint8_t *data, size_t size, uint8_t *key, size_t key_len);
void encrypt_section32(uint8_t *data, size_t size, uint8_t *key, size_t key_len);
void decrypt_section(uint8_t *data, size_t size, uint8_t *key);
void generate_key(uint8_t *key, size_t len);
int parse_key_argument(const char *arg, uint8_t *key, size_t len);

#endif
