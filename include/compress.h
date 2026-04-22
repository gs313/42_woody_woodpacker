#ifndef COMPRESS_H
#define COMPRESS_H

#include <stddef.h>
#include <stdint.h>

uint8_t *compress_section64(const uint8_t *data, size_t size, size_t *compressed_size);

#endif
