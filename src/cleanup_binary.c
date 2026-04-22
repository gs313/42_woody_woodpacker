#include "../include/elf.h"
#include <sys/mman.h>
#include <sys/stat.h>
#include <stdlib.h>

void cleanup_binary(t_elf *elf)
{
    void *current_file;

    if (!elf)
        return;

    if (elf->type == ELFCLASS32)
        current_file = elf->elf32.file;
    else if (elf->type == ELFCLASS64)
        current_file = elf->elf64.file;
    else
        current_file = NULL;

    if (current_file && current_file != elf->mapped_file)
        free(current_file);
    if (elf->mapped_file)
        munmap(elf->mapped_file, elf->mapped_size);

    free(elf);
}
