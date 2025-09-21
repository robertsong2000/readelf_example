#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <elf.h>

int main() {
    FILE *fp = fopen("test.elf", "wb");
    if (!fp) {
        perror("fopen");
        return 1;
    }

    // ELF header
    Elf64_Ehdr ehdr = {0};
    
    // Magic number
    ehdr.e_ident[EI_MAG0] = ELFMAG0;
    ehdr.e_ident[EI_MAG1] = ELFMAG1;
    ehdr.e_ident[EI_MAG2] = ELFMAG2;
    ehdr.e_ident[EI_MAG3] = ELFMAG3;
    
    // 64-bit
    ehdr.e_ident[EI_CLASS] = ELFCLASS64;
    
    // Little endian
    ehdr.e_ident[EI_DATA] = ELFDATA2LSB;
    
    // Version
    ehdr.e_ident[EI_VERSION] = EV_CURRENT;
    
    // ELF type
    ehdr.e_type = ET_EXEC;
    
    // Architecture (x86-64)
    ehdr.e_machine = EM_X86_64;
    
    // Version
    ehdr.e_version = EV_CURRENT;
    
    // Entry point
    ehdr.e_entry = 0x400000;
    
    // Program header offset
    ehdr.e_phoff = sizeof(Elf64_Ehdr);
    
    // Section header offset (no sections)
    ehdr.e_shoff = 0;
    
    // Flags
    ehdr.e_flags = 0;
    
    // ELF header size
    ehdr.e_ehsize = sizeof(Elf64_Ehdr);
    
    // Program header size
    ehdr.e_phentsize = sizeof(Elf64_Phdr);
    
    // Number of program headers
    ehdr.e_phnum = 2;
    
    // Section header size
    ehdr.e_shentsize = 0;
    
    // Number of section headers
    ehdr.e_shnum = 0;
    
    // Section header string table index
    ehdr.e_shstrndx = 0;
    
    // Write ELF header
    fwrite(&ehdr, sizeof(Elf64_Ehdr), 1, fp);
    
    // Program header 1: INTERP
    Elf64_Phdr phdr1 = {0};
    phdr1.p_type = PT_INTERP;
    phdr1.p_flags = PF_R;
    phdr1.p_offset = sizeof(Elf64_Ehdr) + 2 * sizeof(Elf64_Phdr);
    phdr1.p_vaddr = 0x400000;
    phdr1.p_paddr = 0x400000;
    phdr1.p_filesz = 28;  // strlen("/lib64/ld-linux-x86-64.so.2") + 1
    phdr1.p_memsz = 28;
    phdr1.p_align = 1;
    
    // Program header 2: LOAD
    Elf64_Phdr phdr2 = {0};
    phdr2.p_type = PT_LOAD;
    phdr2.p_flags = PF_R | PF_X;
    phdr2.p_offset = 0x1000;
    phdr2.p_vaddr = 0x401000;
    phdr2.p_paddr = 0x401000;
    phdr2.p_filesz = 0x1000;
    phdr2.p_memsz = 0x1000;
    phdr2.p_align = 0x1000;
    
    // Write program headers
    fwrite(&phdr1, sizeof(Elf64_Phdr), 1, fp);
    fwrite(&phdr2, sizeof(Elf64_Phdr), 1, fp);
    
    // Write interpreter string
    const char *interp = "/lib64/ld-linux-x86-64.so.2";
    fwrite(interp, strlen(interp) + 1, 1, fp);
    
    fclose(fp);
    
    printf("Created test ELF file: test.elf\n");
    return 0;
}