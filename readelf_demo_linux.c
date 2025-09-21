#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <elf.h>

#define ERROR(msg) do { perror(msg); exit(EXIT_FAILURE); } while(0)

void print_program_headers(char *elf_data, int is_64bit);
void print_interpreter(char *elf_data, int is_64bit);
const char *get_phdr_type_name(uint32_t type);
const char *get_flags_string(uint32_t flags);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <elf_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        ERROR("open");
    }

    struct stat st;
    if (fstat(fd, &st) == -1) {
        ERROR("fstat");
    }

    char *elf_data = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (elf_data == MAP_FAILED) {
        ERROR("mmap");
    }

    // Check ELF magic number
    if (memcmp(elf_data, ELFMAG, SELFMAG) != 0) {
        fprintf(stderr, "Not a valid ELF file\n");
        munmap(elf_data, st.st_size);
        close(fd);
        return EXIT_FAILURE;
    }

    int is_64bit = elf_data[EI_CLASS] == ELFCLASS64;
    
    printf("ELF file: %s\n", filename);
    printf("Architecture: %s\n\n", is_64bit ? "64-bit" : "32-bit");

    print_program_headers(elf_data, is_64bit);
    print_interpreter(elf_data, is_64bit);

    munmap(elf_data, st.st_size);
    close(fd);
    return EXIT_SUCCESS;
}

void print_program_headers(char *elf_data, int is_64bit) {
    if (is_64bit) {
        Elf64_Ehdr *ehdr = (Elf64_Ehdr *)elf_data;
        
        // Safety checks
        if (ehdr->e_phoff == 0 || ehdr->e_phnum == 0) {
            printf("No program headers found\n");
            return;
        }
        
        Elf64_Phdr *phdr = (Elf64_Phdr *)(elf_data + ehdr->e_phoff);
        
        printf("Program Headers:\n");
        printf("  Type           Offset             VirtAddr           PhysAddr\n");
        printf("                 FileSiz            MemSiz              Flags  Align\n");
        printf("  ======================================================================\n");
        
        for (int i = 0; i < ehdr->e_phnum; i++) {
            printf("  %-14s 0x%016llx 0x%016llx 0x%016llx\n",
                   get_phdr_type_name(phdr[i].p_type),
                   (unsigned long long)phdr[i].p_offset,
                   (unsigned long long)phdr[i].p_vaddr,
                   (unsigned long long)phdr[i].p_paddr);
            printf("                 0x%016llx 0x%016llx  %-6s 0x%llx\n",
                   (unsigned long long)phdr[i].p_filesz,
                   (unsigned long long)phdr[i].p_memsz,
                   get_flags_string(phdr[i].p_flags),
                   (unsigned long long)phdr[i].p_align);
        }
    } else {
        Elf32_Ehdr *ehdr = (Elf32_Ehdr *)elf_data;
        
        // Safety checks
        if (ehdr->e_phoff == 0 || ehdr->e_phnum == 0) {
            printf("No program headers found\n");
            return;
        }
        
        Elf32_Phdr *phdr = (Elf32_Phdr *)(elf_data + ehdr->e_phoff);
        
        printf("Program Headers:\n");
        printf("  Type           Offset   VirtAddr   PhysAddr\n");
        printf("                 FileSiz  MemSiz     Flags  Align\n");
        printf("  ==================================================\n");
        
        for (int i = 0; i < ehdr->e_phnum; i++) {
            printf("  %-14s 0x%08x 0x%08x 0x%08x\n",
                   get_phdr_type_name(phdr[i].p_type),
                   phdr[i].p_offset,
                   phdr[i].p_vaddr,
                   phdr[i].p_paddr);
            printf("                 0x%08x 0x%08x  %-6s 0x%x\n",
                   phdr[i].p_filesz,
                   phdr[i].p_memsz,
                   get_flags_string(phdr[i].p_flags),
                   phdr[i].p_align);
        }
    }
    printf("\n");
}

void print_interpreter(char *elf_data, int is_64bit) {
    if (is_64bit) {
        Elf64_Ehdr *ehdr = (Elf64_Ehdr *)elf_data;
        
        if (ehdr->e_phoff == 0 || ehdr->e_phnum == 0) {
            return;
        }
        
        Elf64_Phdr *phdr = (Elf64_Phdr *)(elf_data + ehdr->e_phoff);
        
        for (int i = 0; i < ehdr->e_phnum; i++) {
            if (phdr[i].p_type == PT_INTERP) {
                printf("Requesting program interpreter: %s\n", 
                       elf_data + phdr[i].p_offset);
                break;
            }
        }
    } else {
        Elf32_Ehdr *ehdr = (Elf32_Ehdr *)elf_data;
        
        if (ehdr->e_phoff == 0 || ehdr->e_phnum == 0) {
            return;
        }
        
        Elf32_Phdr *phdr = (Elf32_Phdr *)(elf_data + ehdr->e_phoff);
        
        for (int i = 0; i < ehdr->e_phnum; i++) {
            if (phdr[i].p_type == PT_INTERP) {
                printf("Requesting program interpreter: %s\n", 
                       elf_data + phdr[i].p_offset);
                break;
            }
        }
    }
}

const char *get_phdr_type_name(uint32_t type) {
    switch (type) {
        case PT_NULL:    return "NULL";
        case PT_LOAD:    return "LOAD";
        case PT_DYNAMIC: return "DYNAMIC";
        case PT_INTERP:  return "INTERP";
        case PT_NOTE:    return "NOTE";
        case PT_SHLIB:   return "SHLIB";
        case PT_PHDR:    return "PHDR";
        case PT_TLS:     return "TLS";
        case PT_GNU_EH_FRAME: return "GNU_EH_FRAME";
        case PT_GNU_STACK:    return "GNU_STACK";
        case PT_GNU_RELRO:    return "GNU_RELRO";
        default: return "UNKNOWN";
    }
}

const char *get_flags_string(uint32_t flags) {
    static char flags_str[4];
    int pos = 0;
    if (flags & PF_R) flags_str[pos++] = 'R';
    if (flags & PF_W) flags_str[pos++] = 'W';
    if (flags & PF_X) flags_str[pos++] = 'E';
    flags_str[pos] = '\0';
    return flags_str;
}