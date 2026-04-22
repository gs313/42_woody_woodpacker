#include "../../include/stub.h"
#include "../../include/util.h"
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

void *build_stub64(uint8_t *key,
                   uint64_t entry,
                   uint64_t text_addr,
                   uint64_t text_size,
                   uint64_t payload_addr,
                   uint64_t payload_size,
                   size_t *stub_size)
{
    int fd = open("obj/stub/stub64.bin", O_RDONLY);
    if (fd < 0)
        return NULL;

    unsigned char buffer[4096];
    ssize_t size = read(fd, buffer, sizeof(buffer));
    close(fd);

    unsigned char *stub = malloc(size);
    if (!stub)
        return NULL;

    ft_memcpy(stub, buffer, size);

    for (size_t i = 0; i <= size - 8; i++)
    {
        uint64_t val;
        ft_memcpy(&val, stub + i, 8);

        if (val == 0x1111111111111111)
            ft_memcpy(stub + i, &text_addr, 8);

        if (val == 0x2222222222222222)
            ft_memcpy(stub + i, &text_size, 8);

        if (val == 0x3333333333333333)
            ft_memcpy(stub + i, &entry, 8);

        if (val == 0x4444444444444444)
            ft_memcpy(stub + i, &payload_addr, 8);

        if (val == 0x5555555555555555)
            ft_memcpy(stub + i, &payload_size, 8);
    }

    uint8_t marker[16] = {
        0xDE, 0xAD, 0xBE, 0xEF, 0xCA, 0xFE, 0xBA, 0xBE,
        0xFE, 0xED, 0xFA, 0xCE, 0x12, 0x34, 0x56, 0x78};

    for (size_t i = 0; i <= size - 16; i++)
    {
        if (ft_memcmp(stub + i, marker, 16) == 0)
        {
            ft_memcpy(stub + i, key, 16);
            break;
        }
    }

    *stub_size = size;
    return stub;
}

void *build_stub32(uint8_t *key,
                   uint32_t entry,
                   uint32_t text_addr,
                   uint32_t text_size,
                   uint32_t page_start,
                   uint32_t page_size,
                   size_t *stub_size)
{
    int fd = open("obj/stub/stub32.bin", O_RDONLY);
    if (fd < 0)
        return NULL;

    unsigned char buffer[4096];
    ssize_t size = read(fd, buffer, sizeof(buffer));
    close(fd);

    unsigned char *stub = malloc(size);
    if (!stub)
        return NULL;

    ft_memcpy(stub, buffer, size);

    for (size_t i = 0; i <= size - 4; i++)
    {
        uint32_t val;
        ft_memcpy(&val, stub + i, 4);

        if (val == 0x11111111)
        {
            ft_memcpy(stub + i, &text_addr, 4);
        }
        else if (val == 0x22222222)
        {
            ft_memcpy(stub + i, &text_size, 4);
        }
        else if (val == 0x33333333)
        {
            ft_memcpy(stub + i, &entry, 4);
        }
        else if (val == 0x44444444)
        {
            ft_memcpy(stub + i, &page_start, 4);
        }
        else if (val == 0x55555555)
        {
            ft_memcpy(stub + i, &page_size, 4);
        }
    }

    uint8_t marker[16] = {
        0xDE, 0xAD, 0xBE, 0xEF, 0xCA, 0xFE, 0xBA, 0xBE,
        0xFE, 0xED, 0xFA, 0xCE, 0x12, 0x34, 0x56, 0x78};

    for (size_t i = 0; i <= size - 16; i++)
    {
        if (ft_memcmp(stub + i, marker, 16) == 0)
        {
            ft_memcpy(stub + i, key, 16);
            break;
        }
    }

    *stub_size = size;
    return stub;
}
