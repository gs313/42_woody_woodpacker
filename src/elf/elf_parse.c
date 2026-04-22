#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include "../../include/elf.h"
#include "../../include/util.h"

t_elf *parse_elf(char *filename)
{
    int fd;
    t_elf *elf;

    fd = open(filename, O_RDWR);
    if (fd < 0)
        return NULL;

    elf = malloc(sizeof(t_elf));

    size_t size = lseek(fd, 0, SEEK_END);
    lseek(fd, 0, SEEK_SET);

    void *file = mmap(NULL, size,
                      PROT_READ | PROT_WRITE,
                      MAP_PRIVATE, fd, 0);
    close(fd);

    if (file == MAP_FAILED)
        return NULL;

    unsigned char *id = (unsigned char *)file;

    if (id[0] == 0x7f && id[1] == 'E' && id[2] == 'L' && id[3] == 'F')
    {
        elf->mapped_file = file;
        elf->mapped_size = size;

        if (id[EI_CLASS] == ELFCLASS64)
        {
            elf->type = ELFCLASS64;

            elf->elf64.file = file;
            elf->elf64.size = size;
            elf->elf64.ehdr = (Elf64_Ehdr *)file;
            elf->elf64.phdr = (Elf64_Phdr *)(file + elf->elf64.ehdr->e_phoff);
            elf->elf64.shdr = (Elf64_Shdr *)(file + elf->elf64.ehdr->e_shoff);
        }
        else if (id[EI_CLASS] == ELFCLASS32)
        {
            elf->type = ELFCLASS32;

            elf->elf32.file = file;
            elf->elf32.size = size;
            elf->elf32.ehdr = (Elf32_Ehdr *)file;
            elf->elf32.phdr = (Elf32_Phdr *)(file + elf->elf32.ehdr->e_phoff);
            elf->elf32.shdr = (Elf32_Shdr *)(file + elf->elf32.ehdr->e_shoff);
        }
        else
        {
            munmap(file, size);
            free(elf);
            return NULL;
        }
    }
    else if (id[0] == 'M' && id[1] == 'Z')
    {
        // 0x5A4D is 'MZ'
        printf("[DEBUG] Detected Windows PE file!\n");

        // TODO: You will likely need to add a "PE32" and "PE64" type to your t_elf struct
        // elf->type = PE32;
        // elf->pe.file = file;
        // elf->pe.size = size;

        // (You will add the PE header parsing here later)
    }
    // -----------------------------------------
    // 3. UNKNOWN FILE FORMAT
    // -----------------------------------------
    else
    {
        printf("[ERROR] Not an ELF or PE file.\n");
        munmap(file, size); // Clean up!
        free(elf);          // Clean up!
        return NULL;
    }

    return elf;
}
