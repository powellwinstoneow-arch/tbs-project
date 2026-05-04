#include "pch.hpp"
#include "build.hpp"

int main()
{
    using namespace tbs;

    ArchX86_64 x64;

    ElfBuilder builder(x64);

    // builder.set_code(x64.get_exit_code(0));
    auto code = x64.get_exit_code(0);
    builder.add_section(Section(".text", 1, 6, code));

    try
    {
        builder.write("./build/bin/refactored_elf");
    }
    catch(const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    

    // Elf64_Ehdr eh;

    // // \x7fELF
    // std::memcpy(eh.e_ident, "\x7f\x45\x4c\x46\x02\x01\x01\x00",8);
    // eh.e_type = 2;          //ET_EXEC（実行可能ファイル）
    // eh.e_machine = 0x3E;    //EM_X86_64
    // eh.e_version = 1;
    // eh.e_entry = 0x401000;  //実行可能アドレス
    // eh.e_phoff = sizeof(Elf64_Ehdr);    // ヘッダーの直後にProgram Header
    // eh.e_ehsize = sizeof(Elf64_Ehdr);
    // eh.e_phentsize = sizeof(Elf64_Phdr);
    // eh.e_phnum = 1;

    // //プログラムヘッダー（メモリロード用）
    // Elf64_Phdr ph;
    // std::memset(&ph,0,sizeof(ph));
    // ph.p_type = 1;      // PT_LOAD
    // ph.p_flags = 5;     // PF_R | PF_X （読込と実行を許可）
    // ph.p_offset = 0;    //ファイルの先頭から
    // ph.p_vaddr = 0x400000;
    // ph.p_paddr = 0x400000;
    // ph.p_filesz = 0x2000; //適当
    // ph.p_memsz = 0x2000;
    // ph.p_align = 0x1000;
    
    // std::vector<uint8_t> code = {
    //     0x48, 0xc7, 0xc0, 0x3c, 0x00, 0x00, 0x00, // mov rax, 60
    //     0x48, 0xc7, 0xc7, 0x00, 0x00, 0x00, 0x00, // mov rdi, 0
    //     0x0f, 0x05                                // syscall
    // };

    // std::ofstream out("./build/bin/test_elf",std::ios::binary);
    // out.write(reinterpret_cast<char*>(&eh),sizeof(eh));
    // out.write(reinterpret_cast<char*>(&ph),sizeof(ph));

    // // コードまでのパディング（エントリポイント0x401000に合わせる）
    // // ファイル先頭（0x400000）から0x1000バイトの位置にコードを置く
    // std::vector<uint8_t> padding(0x1000 - (sizeof(eh) + sizeof(ph)), 0);
    // out.write(reinterpret_cast<char*>(padding.data()), padding.size());
    // out.write(reinterpret_cast<char*>(code.data()), code.size());
    // out.close();

    // std::filesystem::permissions("./build/bin/test_elf",std::filesystem::perms::all);

    // std::cout << "ELF file generated: ./build/bin/test_elf" << std::endl;

    return 0;
}