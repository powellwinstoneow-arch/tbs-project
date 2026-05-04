#include "build.hpp"

using namespace tbs;

void ElfBuilder::set_code(const std::vector<uint8_t>& code)
{
    code_payload = code;
}

ElfBuilder::ElfBuilder(const Architecture& a):arch(a)
{
    sections.push_back(Section("",0,0,{}));
}

void ElfBuilder::write(const std::string& filename)
{
    // .shstrtab Sections
    prepare_shstrtab();

    compute_layout();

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

    // --- Section Data ---
        for (const auto& sec : sections) {
            if (sec.data.empty()) continue;
            fs.seekp(sec.offset);
            fs.write(reinterpret_cast<const char*>(sec.data.data()), sec.data.size());
        }

    // --- Section Header Table ---
        fs.seekp(sh_offset_start);
        for (const auto& sec : sections) {
            Elf64_Shdr sh = {};
            sh.sh_name      = sec.name_index;
            sh.sh_type      = sec.type;
            sh.sh_flags     = sec.flags;
            sh.sh_addr      = sec.addr;
            sh.sh_offset    = sec.offset;
            sh.sh_size      = sec.data.size();
            sh.sh_addralign = 16; // 簡易的に16固定
            fs.write(reinterpret_cast<char*>(&sh), sizeof(sh));
        }

    // Code
    // fs.write(reinterpret_cast<char*>(code_payload.data()), code_payload.size());
    fs.close();
    
    std::filesystem::permissions(filename, std::filesystem::perms::all);

    std::cout << "Successfully generated: " << filename << std::endl;
}

void ElfBuilder::prepare_shstrtab()
{
    add_section(Section(".shstrtab",3,0,{})); // SHT_STRTAB=3
    std::vector<uint8_t> table = {0};
    for(auto& sec : sections)
    {
        if(sec.name.empty())
        {
            sec.name_index = 0;
            continue;
        }
        sec.name_index = table.size();
        table.insert(table.end(), sec.name.begin(), sec.name.end());
        table.push_back(0);
    }
    sections.back().data = table;
}

void ElfBuilder::compute_layout()
{
    uint64_t current_offset = sizeof(Elf64_Ehdr) + sizeof(Elf64_Phdr);

    for (auto& sec : sections)
    {
        if(sec.type == 0) continue;

        current_offset = (current_offset + 15) & ~15;
        sec.offset = current_offset;

        if(sec.flags & 2)
        {
            sec.addr = arch.default_load_addr() + sec.offset;
        }
        current_offset += sec.data.size();
    }

    sh_offset_start = (current_offset + 7) & ~7;
}

void ElfBuilder::setup_ehdr(Elf64_Ehdr& eh)
{
    std::memcpy(eh.e_ident, "\x7f\x45\x4c\x46\x02\x01\x01\x00", 8);
    eh.e_type = 2; // ET_EXEC
    eh.e_machine = arch.machine_id();
    eh.e_version = 1;
    eh.e_entry     = sections.size() > 1 ? sections[1].addr : 0;
    eh.e_phoff = sizeof(Elf64_Ehdr);
    eh.e_shoff     = sh_offset_start;
    eh.e_ehsize = sizeof(Elf64_Ehdr);
    eh.e_phentsize = sizeof(Elf64_Phdr);
    eh.e_phnum = 1;
    eh.e_shentsize = sizeof(Elf64_Shdr);
    eh.e_shnum     = sections.size();
    eh.e_shstrndx  = sections.size() - 1; // 最後に足した.shstrtab
}

void ElfBuilder::setup_phdr(Elf64_Phdr& ph)
{
        ph.p_type = 1; // PT_LOAD
        ph.p_flags = 5; // R+X
        ph.p_offset = 0;
        ph.p_vaddr = arch.default_load_addr();
        ph.p_paddr = arch.default_load_addr();
        ph.p_filesz =sh_offset_start;
        ph.p_memsz = sh_offset_start;
        ph.p_align = arch.page_size();
}

std::vector<uint8_t> ElfBuilder::build_shstrtab()
{
    std::vector<uint8_t> table = {0};   //最初はヌル文字
    for(auto& sec : sections) {
        // TODO: 各Section上にインデックスを覚えさせる工夫が必要
        table.insert(table.end(), sec.name.begin(), sec.name.end());
        table.push_back(0); //ヌル終端
    }
    return table;
}

void ElfBuilder::add_section(const Section& sec)
{
    sections.push_back(sec);
}