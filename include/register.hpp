#pragma once
#include "pch.hpp"

enum class VReg {
    Arg0, Arg1, Arg2, Arg3, // Arguments
    SyscallNum,             // System call number
    Ret,                    // Return number
    Sp,                     // Stuck pointer
};

enum class SysCall {
    Exit,
    Write,
};