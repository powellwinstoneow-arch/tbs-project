#include "pch.hpp"
#include "asm_build.hpp"

using namespace reg_alias;

int main() {
    AsmKernel as;
    as.mov(rdi, 41);
    as.mov(rax, 60);
    as.syscall();

    // 1. マシンコードの準備 (x86_64)
    // mov edi, 42  -> bf 2a 00 00 00
    // mov eax, 60  -> b8 3c 00 00 00 (sys_exit)
    // syscall      -> 0f 05
    std::vector<uint8_t> code = as.get_code();

    const uint64_t load_addr = 0x400000; // 標準的なロードアドレス
    Elf64_Ehdr ehdr = {};
    Elf64_Phdr phdr = {};

    // 2. ELF Headerの設定
    ehdr.e_ident[EI_MAG0] = ELFMAG0;
    ehdr.e_ident[EI_MAG1] = ELFMAG1;
    ehdr.e_ident[EI_MAG2] = ELFMAG2;
    ehdr.e_ident[EI_MAG3] = ELFMAG3;
    ehdr.e_ident[EI_CLASS] = ELFCLASS64;
    ehdr.e_ident[EI_DATA] = ELFDATA2LSB;
    ehdr.e_ident[EI_VERSION] = EV_CURRENT;
    ehdr.e_ident[EI_OSABI] = ELFOSABI_NONE;
    ehdr.e_type = ET_EXEC;
    ehdr.e_machine = EM_X86_64;
    ehdr.e_version = EV_CURRENT;
    ehdr.e_entry = load_addr + sizeof(ehdr) + sizeof(phdr); // コードの開始位置
    ehdr.e_phoff = sizeof(ehdr);
    ehdr.e_ehsize = sizeof(ehdr);
    ehdr.e_phentsize = sizeof(phdr);
    ehdr.e_phnum = 1;

    // 3. Program Headerの設定 (ロード情報の定義)
    phdr.p_type = PT_LOAD;
    phdr.p_flags = PF_R | PF_X; // 読み取り + 実行権限
    phdr.p_offset = 0;
    phdr.p_vaddr = load_addr;
    phdr.p_paddr = load_addr;
    phdr.p_filesz = sizeof(ehdr) + sizeof(phdr) + code.size();
    phdr.p_memsz = phdr.p_filesz;
    phdr.p_align = 0x1000;

    // 4. ファイル書き出し
    std::ofstream fs("build/bin/tiny_exec", std::ios::binary);
    fs.write(reinterpret_cast<char*>(&ehdr), sizeof(ehdr));
    fs.write(reinterpret_cast<char*>(&phdr), sizeof(phdr));
    fs.write(reinterpret_cast<char*>(code.data()), code.size());
    fs.close();

    std::cout << "Executable 'tiny_exec' created. Run with: chmod +x tiny_exec && ./tiny_exec; echo $?" << std::endl;
    return 0;
}