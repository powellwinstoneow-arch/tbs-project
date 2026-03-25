#include "pch.hpp"

enum class Reg : uint8_t {
    RAX = 0,
    RCX = 1,
    RDX = 2,
    RBX = 3,
    RSP = 4,
    RBP = 5,
    RSI = 6,
    RDI = 7,
    R8 = 8,
    R9 = 9,
    R10 = 10,
    R11 = 11,
    R12 = 12,
    R13 = 13,
    R14 = 14,
    R15 = 15
};

namespace reg_alias {
    constexpr Reg rax = Reg::RAX;
    constexpr Reg rcx = Reg::RCX;
    constexpr Reg rdx = Reg::RDX;
    constexpr Reg rbx = Reg::RBX;
    constexpr Reg rsp = Reg::RSP;
    constexpr Reg rbp = Reg::RBP;
    constexpr Reg rsi = Reg::RSI;
    constexpr Reg rdi = Reg::RDI;
    constexpr Reg r8 = Reg::R8;
    constexpr Reg r9 = Reg::R9;
    constexpr Reg r10 = Reg::R10;
    constexpr Reg r11 = Reg::R11;
    constexpr Reg r12 = Reg::R12;
    constexpr Reg r13 = Reg::R13;
    constexpr Reg r14 = Reg::R14;
    constexpr Reg r15 = Reg::R15;
}