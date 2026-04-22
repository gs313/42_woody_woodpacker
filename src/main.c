#include "../include/elf.h"
#include "../include/crypto.h"
#include "../include/stub.h"
#include "../include/util.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    t_elf *elf;
    uint32_t key[4];
    size_t key_len = 16;

    if (argc != 2 && argc != 3)
    {
        printf("Usage: %s <file> [key]\n", argv[0]);
        printf("       key: 16 ASCII chars or 32 hex chars\n");
        return (1);
    }
    if (argc == 3 && !parse_key_argument(argv[2], (uint8_t *)key, key_len))
    {
        printf("[ERROR] invalid key format\n");
        printf("        expected 16 ASCII chars or 32 hex chars\n");
        return (1);
    }
    if (argc == 2)
        generate_key((uint8_t *)key, key_len);

    elf = parse_elf(argv[1]);
    if (!elf)
    {
        printf("[ERROR] parse_elf failed\n");
        return (1);
    }

    if (elf->type == ELFCLASS64)
        run64(elf, (uint8_t *)key, key_len);
    else
        run32(elf, (uint8_t *)key, key_len);
    cleanup_binary(elf);
    return (0);
}
