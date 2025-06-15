#include <bfd.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstring>

void read_function_bytes(const std::string& filename, const std::string& function_name) {
    bfd_init();

    bfd* abfd = bfd_openr(filename.c_str(), nullptr);
    if (!abfd) {
        std::cerr << "Failed to open ELF file: " << filename << "\n";
        return;
    }

    if (!bfd_check_format(abfd, bfd_object)) {
        std::cerr << "Invalid ELF format.\n";
        bfd_close(abfd);
        return;
    }

    if (!(bfd_get_file_flags(abfd) & HAS_SYMS)) {
        std::cerr << "No symbols in file.\n";
        bfd_close(abfd);
        return;
    }

    long symtab_storage = bfd_get_symtab_upper_bound(abfd);
    if (symtab_storage <= 0) {
        std::cerr << "No symbol table.\n";
        bfd_close(abfd);
        return;
    }

    asymbol** symtab = (asymbol**)malloc(symtab_storage);
    long num_symbols = bfd_canonicalize_symtab(abfd, symtab);

    for (long i = 0; i < num_symbols; ++i) {
        asymbol* sym = symtab[i];
        if (function_name == sym->name && (sym->flags & BSF_FUNCTION)) {
            bfd_vma vma = sym->value + sym->section->vma;
            //bfd_size_type size = bfd_section_size(abfd, sym->section);
            bfd_size_type size = sym->section->size;

            std::vector<uint8_t> buffer(size);
            bfd_get_section_contents(abfd, sym->section, buffer.data(), 0, size);

            bfd_vma offset = sym->value - sym->section->vma;
            std::cout << "Function '" << function_name << "' found at offset: 0x" << std::hex << offset << "\n";
            std::cout << "Function bytes:\n";

            for (size_t j = 0; j < 64 && offset + j < size; ++j) {
                printf("%02x ", buffer[offset + j]);
                if ((j + 1) % 16 == 0) std::cout << "\n";
            }
            std::cout << "\n";

            free(symtab);
            bfd_close(abfd);
            return;
        }
    }

    std::cerr << "Function not found.\n";
    free(symtab);
    bfd_close(abfd);
}

int main() {
    std::string elf_file = "test_org";
    std::string function_name = "main";  // 심볼 이름 그대로 입력
    read_function_bytes(elf_file, function_name);
    return 0;
}

