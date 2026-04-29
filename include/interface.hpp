#pragma once
#include "pch.hpp"

namespace tbs
{
    class Architecture
    {
    public:
        virtual ~Architecture() = default;

        //ELFヘッダー
        virtual uint16_t machine_id() const = 0;

        //メモリレイアウト
        virtual uint64_t default_load_addr() const = 0;
        virtual uint64_t page_size() const = 0;

        //命令セット
        virtual std::vector<uint8_t> get_exit_code(int) const = 0;
    };

    class ArchX86_64 : public Architecture
    {
    public:
        uint16_t machine_id() const override;
        uint64_t default_load_addr() const override;
        uint64_t page_size() const override;

        std::vector<uint8_t> get_exit_code(int) const override;
    };

    // class ArchAArch64 : public Architecture
    // {
    // public:
    //     uint16_t machine_id() const override { return 0xB7; } // EM_AARCH64
    //     uint64_t default_load_addr() const override { return 0x400000; }
    //     uint64_t page_size() const override { return 0x1000; } // または 0x10000 (64KB)

    //     std::vector<uint8_t> get_exit_code(int status) const override {
    //         // AArch64: mov x8, #93 (sys_exit); mov x0, status; svc #0
    //         return {
    //             0x28, 0x0b, 0x80, 0xd2, // mov x8, #93
    //             0x00, 0x00, 0x80, 0xd2, // mov x0, #status (簡易実装)
    //             0x01, 0x00, 0x00, 0xd4  // svc #0
    //         };
    //     }
    // };
}