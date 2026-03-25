#pragma once
#include "pch.hpp"
#include "register.hpp"

class AsmKernel
{
    std::vector<uint8_t> buffer;

    void emit_rex(bool,Reg,Reg);

public:
    // mov reg, imm64 (実際には movabs)
    void mov(Reg, uint64_t);
    
    // mov dst, src (register to register)
    void mov(Reg, Reg);

    void syscall();

    const std::vector<uint8_t>& get_code() const { return buffer; }
};