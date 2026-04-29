#include "interface.hpp"

using namespace tbs;

uint16_t ArchX86_64::machine_id() const
{
    return 0x3E;
}

uint64_t ArchX86_64::default_load_addr() const
{
    return 0x400000;
}

uint64_t ArchX86_64::page_size() const
{
    return 0x1000;
}

std::vector<uint8_t> ArchX86_64::get_exit_code(int status) const
{
    // x86_64: mov rax, 60 (sys_exit); mov rdi, status; syscall
    return {
            0x48, 0xc7, 0xc0, 0x3c, 0x00, 0x00, 0x00,
            0x48, 0xc7, 0xc7, static_cast<uint8_t>(status), 0x00, 0x00, 0x00,
            0x0f, 0x05
        };
}