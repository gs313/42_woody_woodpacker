#include "../../include/elf.h"
#include "../../include/util.h"
#include <stdio.h>


Elf64_Phdr *find_exec_segment64(t_elf *elf)
{
    for (int i = 0; i < elf->elf64.ehdr->e_phnum; i++)
    {
        if (elf->elf64.phdr[i].p_type == PT_LOAD &&
            (elf->elf64.phdr[i].p_flags & PF_X))
        {
            return &elf->elf64.phdr[i];
        }
    }
    return NULL;
}

Elf64_Shdr *find_text_section64(t_elf *elf)
{
    Elf64_Ehdr *eh = elf->elf64.ehdr;
    Elf64_Shdr *sh = elf->elf64.shdr;

    char *shstr = elf->elf64.file + sh[eh->e_shstrndx].sh_offset;

    for (int i = 0; i < eh->e_shnum; i++)
    {
        char *name = shstr + sh[i].sh_name;

        if (ft_strcmp(name, ".text") == 0)
            return &sh[i];
    }
    return NULL;
}


Elf32_Phdr *find_exec_segment32(t_elf *elf)
{
    for (int i = 0; i < elf->elf32.ehdr->e_phnum; i++)
    {
        if (elf->elf32.phdr[i].p_type == PT_LOAD &&
            (elf->elf32.phdr[i].p_flags & PF_X))
        {
            return &elf->elf32.phdr[i];
        }
    }
    return NULL;
}

Elf32_Shdr *find_text_section32(t_elf *elf)
{
    Elf32_Ehdr *eh = elf->elf32.ehdr;
    Elf32_Shdr *sh = elf->elf32.shdr;

    char *shstr = elf->elf32.file + sh[eh->e_shstrndx].sh_offset;

    for (int i = 0; i < eh->e_shnum; i++)
    {
        char *name = shstr + sh[i].sh_name;
        printf("[%d] - %s\n", i, name);

        if (ft_strcmp(name, ".text") == 0)
            return &sh[i];
    }
    return NULL;
}
