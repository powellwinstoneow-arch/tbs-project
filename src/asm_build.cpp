#include "asm_build.hpp"

using namespace reg_alias;

void AsmKernel::emit_rex(bool w, Reg re, Reg rm)
{
    uint8_t regix = 0x40;
    if(w) regix |= 0x08; //W bit
    if(static_cast<uint8_t>(re) >= 8) regix |= 0x04; //R bit
    if(static_cast<uint8_t>(rm) >= 8) regix |= 0x01; //B bit
    if(regix != 0x40 || w) buffer.push_back(regix);
}

void AsmKernel::mov(Reg dst, Reg src)
{
    emit_rex(true, src, dst);
    buffer.push_back(0x89);// Opcode
    //ModRM byte: 11 (reg to reg) | src_reg | dst_reg
    uint8_t modrm = 0xc0 | ((static_cast<uint8_t>(src) & 7) << 3) | (static_cast<uint8_t>(dst) & 7);
    buffer.push_back(modrm);
}

void AsmKernel::mov(Reg dst, uint64_t imm)
{
    emit_rex(true, rax, dst);
    buffer.push_back(0xb8 + (static_cast<uint8_t>(dst) & 7));
    for(int i = 0; i < 8; ++i)
    {
        buffer.push_back((imm >> (i * 8)) & 0xFF);
    }
}

void AsmKernel::syscall()
{
    buffer.push_back(0x0f);
    buffer.push_back(0x05);
}