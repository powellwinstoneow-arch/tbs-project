#pragma once
#include "pch.hpp"
#include "elf_type.hpp"
#include "interface.hpp"

namespace tbs
{
    class ElfBuilder
    {
    private:
        const Architecture& arch;
        std::vector<uint8_t> code_payload;
    
    public:
        ElfBuilder(const Architecture& a) : arch(a) {}

        void set_code(const std::vector<uint8_t>&);

        void write(const std::string&);
    
    private:
        void setup_ehdr(tbs::Elf64_Ehdr&);
        void setup_phdr(tbs::Elf64_Phdr&);
    };
}