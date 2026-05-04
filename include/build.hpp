#pragma once
#include "pch.hpp"
#include "elf_type.hpp"
#include "interface.hpp"

namespace tbs
{
    class Section
    {
    public:
        std::string name;
        uint32_t type;      // SHT_PROGBITS (1) など
        uint64_t flags;     // SHF_ALLOC (2) | SHF_EXECINSTR (4) など
        uint64_t addr;      //メモリ上のアドレス
        uint64_t offset;    //ファイル上のオフセット
        uint32_t name_index; //sh_name
        std::vector<uint8_t> data;

        Section(std::string n, uint32_t t, uint64_t f, std::vector<uint8_t> d)
            : name(n), type(t), flags(f), addr(0), offset(0), data(d) {}
    };


    class ElfBuilder
    {
    private:
        const Architecture& arch;
        std::vector<uint8_t> code_payload;
        std::vector<Section> sections;
        uint64_t sh_offset_start = 0; // Section Header Tableの開始位置
    
    public:
        ElfBuilder(const Architecture& a);

        void set_code(const std::vector<uint8_t>&);

        void write(const std::string&);

        void add_section(const Section&);
    
    private:
        void prepare_shstrtab();
        void compute_layout();
        
        void setup_ehdr(tbs::Elf64_Ehdr&);
        void setup_phdr(tbs::Elf64_Phdr&);

        std::vector<uint8_t> build_shstrtab();
    };
}