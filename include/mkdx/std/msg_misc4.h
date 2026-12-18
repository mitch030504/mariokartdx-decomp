#pragma once
// ---------------------------------------------------------------------------
// msg_misc4.h - fourth batch of small message helpers (B04-std msg slice,
// MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// 0x14-byte allocation record zeroed by the operator-new alias.
class Alloc14 {
public:
    std::uint32_t _W0;             // +0x00
    std::uint32_t _W4;             // +0x04
    std::uint32_t _W8;             // +0x08
    unsigned char _B10;            // +0x10
};
// Kart size parameter block (0x3B0 bytes; the copied header is 0x10).
class KartParam {
public:
    std::uint32_t _W0;             // +0x00
    std::uint32_t _W4;             // +0x04
    std::uint32_t _W8;             // +0x08
    std::uint16_t _W12;            // +0x0C
};
// One pointer word.
class ObjectPtr {
public:
    void *_Field0;                 // +0x00
};
// Menu object: table pointer and state word.
class MenuObject {
public:
    void *_Table;                  // +0x00
    std::uint32_t _State;          // +0x14
};
// Globals.
extern void *g_msgSubOwner;            // 0x00EAEEC0
extern std::uint32_t g_kartParam0;     // 0x009EF01C
extern std::uint32_t g_kartParam1;     // 0x009EF020
extern std::uint32_t g_kartParam2;     // 0x009EF024
extern std::uint16_t g_kartParam3;     // 0x009EF028
extern void *(*g_msgReporter)(void *, void *, void *, std::uint32_t); // 0x009434CC
extern void *g_menuSlotA;             // 0x00A9C724
extern void *g_menuSlotB;             // 0x00A9C730
// Helpers.
void crt_init_slots(void *dst, std::uint32_t count, std::uint32_t arg,
                    void *fnA, void *fnB);                    // 0x008C6920
void *crt_memset(void *dst, int value, std::size_t size);     // 0x008C6F7E
void helper_609510(void *self);                              // 0x00609510
    }
}
