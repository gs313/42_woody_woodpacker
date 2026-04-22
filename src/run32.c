#include "../include/elf.h"
#include "../include/crypto.h"
#include "../include/stub.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int run32(t_elf *elf, uint8_t *key, size_t key_len)
{
    Elf32_Phdr *seg;
    Elf32_Shdr *text;
    uint8_t *code;
    uint32_t addr;
    uint32_t entry;
    size_t original_size;
    void *stub;
    size_t stub_size;


    seg = find_exec_segment32(elf);
    if (!seg)
    {
        printf("[ERROR] exec segment not found\n");
        return 1;
    }

    text = find_text_section32(elf);
    if (!text)
    {
        printf("[ERROR] .text not found\n");
        return 1;
    }

    code = elf->elf32.file + text->sh_offset;
    addr = text->sh_addr;
    entry = elf->elf32.ehdr->e_entry;
    original_size = text->sh_size;

    uint32_t page_start = addr & 0xfffff000;
    uint32_t page_end = addr + original_size;
    uint32_t page_size = (page_end - page_start + 0xfff) & 0xfffff000;

    stub = build_stub32((uint8_t *)key, entry, addr, original_size, page_start, page_size, &stub_size);
    if (!stub)
    {
        printf("[ERROR] build_stub32 failed\n");
        return 1;
    }

    encrypt_section32(code, original_size, (uint8_t *)key, key_len);

    inject_stub32(elf, seg, stub, stub_size);

    int fd = open("woody32", O_CREAT | O_WRONLY | O_TRUNC, 0755);
    if (fd < 0)
    {
        printf("[ERROR] open failed\n");
        return 1;
    }

    ssize_t written = write(fd, elf->elf32.file, elf->elf32.size);
    if (written < 0)
    {
        printf("[ERROR] write failed\n");
        close(fd);
        return 1;
    }

    close(fd);

    printf("[SUCCESS] 32-bit packed!\n");

    return 0;
}
