#include "../../include/elf.h"
#include "../../include/util.h"
#include <stdio.h>
#include <stdlib.h>

static size_t find_exec_cave64(t_elf *elf, Elf64_Phdr *seg)
{
    size_t inject_offset = seg->p_offset + seg->p_filesz;
    size_t available = elf->elf64.size - inject_offset;

    for (int i = 0; i < elf->elf64.ehdr->e_phnum; i++)
    {
        Elf64_Phdr *candidate = &elf->elf64.phdr[i];

        if (candidate->p_offset > seg->p_offset && candidate->p_offset > inject_offset)
        {
            size_t gap = candidate->p_offset - inject_offset;

            if (gap < available)
                available = gap;
        }
    }
    return (available);
}

int inject_stub64(t_elf *elf, Elf64_Phdr *seg, void *stub, size_t stub_size)
{
    size_t inject_offset;
    size_t available;
    void *new_file;

    inject_offset = seg->p_offset + seg->p_filesz;
    available = find_exec_cave64(elf, seg);
    if (stub_size > available)
    {
        printf("[ERROR] not enough executable segment slack for compressed payload\n");
        return (1);
    }

    new_file = malloc(elf->elf64.size);
    if (!new_file)
        return (1);

    ft_memcpy(new_file, elf->elf64.file, elf->elf64.size);
    ft_memcpy(new_file + inject_offset, stub, stub_size);

    elf->elf64.file = new_file;

    // 🔥 re-map
    elf->elf64.ehdr = (Elf64_Ehdr *)elf->elf64.file;
    elf->elf64.phdr = (Elf64_Phdr *)(elf->elf64.file + elf->elf64.ehdr->e_phoff);
    elf->elf64.shdr = (Elf64_Shdr *)(elf->elf64.file + elf->elf64.ehdr->e_shoff);

    // 🔥 re-find segment
    Elf64_Phdr *new_seg = NULL;
    for (int i = 0; i < elf->elf64.ehdr->e_phnum; i++)
    {
        if (elf->elf64.phdr[i].p_type == PT_LOAD &&
            (elf->elf64.phdr[i].p_flags & PF_X))
        {
            new_seg = &elf->elf64.phdr[i];
            break;
        }
    }

    if (!new_seg)
        return (1);

    // 🔥 compute stub addr
    uint64_t stub_addr = new_seg->p_vaddr + new_seg->p_filesz;

    // 🔥 expand
    new_seg->p_filesz += stub_size;
    new_seg->p_memsz  += stub_size;

    elf->elf64.size = elf->mapped_size;

    // 🔥 set entry
    elf->elf64.ehdr->e_entry = stub_addr;
    return (0);
}


void inject_stub32(t_elf *elf, Elf32_Phdr *seg, void *stub, size_t stub_size)
{
    size_t inject_offset = seg->p_offset + seg->p_filesz;

    size_t new_size = elf->elf32.size + stub_size;
    void *new_file = malloc(new_size);
    if (!new_file)
    {
        printf("[ERROR] malloc failed\n");
        return;
    }

    ft_memcpy(new_file, elf->elf32.file, elf->elf32.size);
    ft_memcpy(new_file + inject_offset, stub, stub_size);

    elf->elf32.file = new_file;

    elf->elf32.ehdr = (Elf32_Ehdr *)elf->elf32.file;
    elf->elf32.phdr = (Elf32_Phdr *)(elf->elf32.file + elf->elf32.ehdr->e_phoff);
    elf->elf32.shdr = (Elf32_Shdr *)(elf->elf32.file + elf->elf32.ehdr->e_shoff);

    Elf32_Phdr *new_seg = NULL;
    for (int i = 0; i < elf->elf32.ehdr->e_phnum; i++)
    {
        if (elf->elf32.phdr[i].p_type == PT_LOAD &&
            (elf->elf32.phdr[i].p_flags & PF_X))
        {
            new_seg = &elf->elf32.phdr[i];
            break;
        }
    }

    if (!new_seg)
    {
        printf("[ERROR] segment lost\n");
        return;
    }

    uint32_t stub_addr = new_seg->p_vaddr + new_seg->p_filesz;

    new_seg->p_filesz += stub_size;
    new_seg->p_memsz  += stub_size;

    elf->elf32.size = new_size;

    elf->elf32.ehdr->e_entry = stub_addr;

}
