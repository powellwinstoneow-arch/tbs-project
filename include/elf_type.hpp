#pragma once
#include "pch.hpp"

namespace tbs {

    using Addr64 = uint64_t;
    using Off64 = uint64_t;

    #pragma pack(push, 1)
    //ELFヘッダー（64bit）
    struct Elf64_Ehdr
    {
        unsigned char   e_ident[16];
        uint16_t        e_type;
        uint16_t        e_machine;
        uint32_t        e_version;
        Addr64          e_entry;
        Off64           e_phoff;
        Off64           e_shoff;
        uint32_t        e_flags;
        uint16_t        e_ehsize;
        uint16_t        e_phentsize;
        uint16_t        e_phnum;
        uint16_t        e_shentsize;
        uint16_t        e_shnum;
        uint16_t        e_shstrndx;
    };

    //プログラムヘッダー（実行時にロードされる情報）
    struct Elf64_Phdr
    {
        uint32_t    p_type;
        uint32_t    p_flags;
        Off64       p_offset;
        Addr64      p_vaddr;
        Addr64      p_paddr;
        uint64_t    p_filesz;
        uint64_t    p_memsz;
        uint64_t    p_align;
    };

    //セクションヘッダー（データ領域の情報）
    struct Elf64_Shdr
    {
        uint32_t    sh_name;
        uint32_t    sh_type;
        uint64_t    sh_flags;
        Addr64      sh_addr;
        Off64       sh_offset;
        uint64_t    sh_size;
        uint32_t    sh_link;
        uint32_t    sh_info;
        uint64_t    sh_addralign;
        uint64_t    sh_entsize;
    };
    #pragma pack(pop)
    
    
}