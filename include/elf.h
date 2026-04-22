#ifndef ELF_H
#define ELF_H

#include <elf.h>
#include <stddef.h>
#include "util.h"

typedef struct s_elf64
{
    void        *file;
    size_t      size;
    Elf64_Ehdr  *ehdr;
    Elf64_Phdr  *phdr;
    Elf64_Shdr  *shdr;
    int         type;
} t_elf64;

typedef struct s_elf32
{
    void        *file;
    size_t      size;
    Elf32_Ehdr  *ehdr;
    Elf32_Phdr  *phdr;
    Elf32_Shdr  *shdr;
    int         type;
} t_elf32;

typedef struct s_elf
{
    int type;
    void *mapped_file;
    size_t mapped_size;

    union
    {
        t_elf32 elf32;
        t_elf64 elf64;
    };

} t_elf;


t_elf       *parse_elf(char *filename);
int         inject_stub64(t_elf *elf, Elf64_Phdr *seg, void *stub, size_t stub_size);
Elf64_Phdr  *find_exec_segment64(t_elf *elf);
Elf64_Shdr  *find_text_section64(t_elf *elf);
void        inject_stub32(t_elf *elf, Elf32_Phdr *seg, void *stub, size_t stub_size);
Elf32_Phdr  *find_exec_segment32(t_elf *elf);
Elf32_Shdr  *find_text_section32(t_elf *elf);
int         run64(t_elf *elf, uint8_t *key, size_t key_len);
int         run32(t_elf *elf, uint8_t *key, size_t key_len);
void        cleanup_binary(t_elf *elf);

#endif
