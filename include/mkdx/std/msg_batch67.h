#pragma once
// ---------------------------------------------------------------------------
// msg_batch67.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007A3280 - fills one 5-dword stamp record (through +0x8C's +0x40 blob at
// +0x168) and then feeds seven slot values to the dispatcher at +0x64.
// ---------------------------------------------------------------------------
class HostA0 {
public:
    char _Reserved00[0x14];  // +0x00
    void *_Field14;          // +0x14
    char _Reserved18[0x4C];  // +0x18
    void *_Field64;          // +0x64
    char _Reserved68[0x24];  // +0x68
    void *_Field8C;          // +0x8C
};
class ObjAt8C {
public:
    char _Reserved00[0x40];  // +0x00
    void *_Data40;           // +0x40
};
class VtableAt14 {
public:
    char _Reserved00[0x70];  // +0x00
    void *_Owner70;          // +0x70
};
class Vtable67 {
public:
    char _Reserved00[0x24];  // +0x00
    std::uint32_t (*_Slot24)(void *self, const void *tag); // +0x24
};
class SlotOwner67 {
public:
    void *_Vtable0;          // +0x00
    char _Reserved04[0x18];  // +0x04
    void *_RecordTable1C;    // +0x1C
};
class SlotTarget67 {
public:
    char _Reserved00[0x14];  // +0x00
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::uint32_t value);                // +0x14
};
// Callees (symbol map names; roles are LIKELY unless the lift shows them).
void pool_commit_range(void *owner, std::uint32_t count);  // 0x00885CC0
void __security_check_cookie();                            // 0x008C68A1
// Globals.
extern char g_str9FA810[];                                 // 0x009FA810
void stamp_record_fill_007A3280(HostA0 *self);
    }
}
#pragma pack(pop)
