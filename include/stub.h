#ifndef STUB_H
#define STUB_H

#include <stdint.h>
#include <stddef.h>
#include "util.h"

void *build_stub64(uint8_t *key,
                   uint64_t entry,
                   uint64_t text_addr,
                   uint64_t text_size,
                   uint64_t payload_addr,
                   uint64_t payload_size,
                   size_t *stub_size);

void *build_stub32(uint8_t *key,
                   uint32_t entry,
                   uint32_t text_addr,
                   uint32_t text_size,
                   uint32_t page_start, 
                   uint32_t page_size,
                   size_t *stub_size);

#endif
