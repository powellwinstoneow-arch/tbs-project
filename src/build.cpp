#include "build.hpp"

using namespace tbs;

void ElfBuilder::set_code(const std::vector<uint8_t>& code)
{
    code_payload = code;
}

void ElfBuilder::write(const std::string& filename)
{
    std::ofstream fs(filename, std::ios::binary);
    if(!fs) throw std::runtime_error("Cannot open file");

    // ELF Header
    Elf64_Ehdr eh = {};
    setup_ehdr(eh);
    fs.write(reinterpret_cast<char*>(&eh), sizeof(eh));

    // Program Header
    Elf64_Phdr ph = {};
    setup_phdr(ph);
    fs.write(reinterpret_cast<char*>(&ph), sizeof(ph));

    // Padding 
    size_t current_offset = sizeof(Elf64_Ehdr) + sizeof(Elf64_Phdr);
    std::vector<uint8_t> padding(arch.page_size() - current_offset, 0);
    fs.write(reinterpret_cast<char*>(padding.data()), padding.size());

    // Code
    fs.write(reinterpret_cast<char*>(code_payload.data()), code_payload.size());
    fs.close();
    
    std::filesystem::permissions(filename, std::filesystem::perms::all);

    std::cout << "Successfully generated: " << filename << std::endl;
}

void ElfBuilder::setup_ehdr(Elf64_Ehdr& eh)
{
    std::memcpy(eh.e_ident, "\x7f\x45\x4c\x46\x02\x01\x01\x00", 8);
    eh.e_type = 2; // ET_EXEC
    eh.e_machine = arch.machine_id();
    eh.e_version = 1;
    eh.e_entry = arch.default_load_addr() + arch.page_size();
    eh.e_phoff = sizeof(Elf64_Ehdr);
    eh.e_ehsize = sizeof(Elf64_Ehdr);
    eh.e_phentsize = sizeof(Elf64_Phdr);
    eh.e_phnum = 1;
}

void ElfBuilder::setup_phdr(Elf64_Phdr& ph)
{
        ph.p_type = 1; // PT_LOAD
        ph.p_flags = 5; // R+X
        ph.p_offset = 0;
        ph.p_vaddr = arch.default_load_addr();
        ph.p_paddr = arch.default_load_addr();
        ph.p_filesz = arch.page_size() + code_payload.size();
        ph.p_memsz = ph.p_filesz;
        ph.p_align = arch.page_size();
}