#include "../include/elf.h"
#include "../include/crypto.h"
#include "../include/compress.h"
#include "../include/stub.h"
#include "../include/util.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int run64(t_elf *elf, uint8_t *key, size_t key_len)
{
    Elf64_Phdr *seg;
    uint8_t *code;
    size_t original_size;
    size_t compressed_size;
    void *stub;
    size_t stub_size;
    uint8_t *compressed;
    uint8_t *packed_blob;
    size_t packed_size;
    uint64_t payload_addr;
    uint64_t addr;
    uint64_t entry;
    Elf64_Shdr *text = NULL;
    int fd;
    ssize_t written;

    seg = find_exec_segment64(elf);
    if (!seg)
    {
        printf("[ERROR] executable segment not found\n");
        return (1);
    }
    text = find_text_section64(elf);
    if (!text)
    {
        printf("[ERROR] .text section not found\n");
        return (1);
    }

    code = elf->elf64.file + text->sh_offset;
    addr = text->sh_addr;
    entry = elf->elf64.ehdr->e_entry;
    if (!(entry >= seg->p_vaddr &&
          entry < seg->p_vaddr + seg->p_memsz))
    {
        printf("[ERROR] entry not in segment\n");
    }
    original_size = text->sh_size;

    compressed = compress_section64(code, original_size, &compressed_size);
    if (!compressed)
    {
        printf("[ERROR] compression failed\n");
        return (1);
    }

    printf("original_size: %zu bytes\n", original_size);
    printf("compressed_size: %zu bytes\n", compressed_size);

    stub = build_stub64((uint8_t *)key, entry, addr, original_size, 0,
        compressed_size, &stub_size);
    if (!stub)
    {
        printf("[ERROR] build_stub failed\n");
        free(compressed);
        return (1);
    }
    free(stub);

    payload_addr = seg->p_vaddr + seg->p_filesz + stub_size;
    stub = build_stub64((uint8_t *)key, entry, addr, original_size,
        payload_addr, compressed_size, &stub_size);
    if (!stub)
    {
        printf("[ERROR] build_stub failed\n");
        free(compressed);
        return (1);
    }

    encrypt_section64(compressed, compressed_size, (uint8_t *)key, key_len);
    for (size_t i = 0; i < original_size; i++)
        code[i] = 0x90;

    packed_size = stub_size + compressed_size;
    packed_blob = malloc(packed_size);
    if (!packed_blob)
    {
        printf("[ERROR] packed blob allocation failed\n");
        free(stub);
        free(compressed);
        return (1);
    }
    ft_memcpy(packed_blob, stub, stub_size);
    ft_memcpy(packed_blob + stub_size, compressed, compressed_size);

    if (inject_stub64(elf, seg, packed_blob, packed_size) != 0)
    {
        printf("[ERROR] inject_stub failed\n");
        free(stub);
        free(compressed);
        free(packed_blob);
        return (1);
    }

    free(stub);
    free(compressed);
    free(packed_blob);

    fd = open("woody", O_CREAT | O_WRONLY | O_TRUNC, 0755);
    if (fd < 0)
    {
        printf("[ERROR] open failed\n");
        return (1);
    }

    written = write(fd, elf->elf64.file, elf->elf64.size);
    if (written < 0)
    {
        printf("[ERROR] write failed\n");
        close(fd);
        return (1);
    }

    close(fd);

    printf("[SUCCESS] Packed successfully!\n");

    return (0);
}
