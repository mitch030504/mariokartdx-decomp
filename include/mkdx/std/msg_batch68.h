#pragma once
// ---------------------------------------------------------------------------
// msg_batch68.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00804760 - namcam texture setup.  The index is clamped to 0..3, a sub-record
// at this+0x58+index*0x144 is picked, and two virtual calls initialise it
// through the owner at [0xEABAA8].  The sub-record is stored at
// this+8+index*0x14 (5 dwords per element) and the result is true only when
// both calls returned a non-negative value.
// ---------------------------------------------------------------------------
class Host47 {
public:
    char _Reserved00[8];     // +0x00
    void *_Table8[1];         // +0x08  element table, 0x14 bytes per element (guest indexes past 1)
    char _Reserved0C[0x100]; // +0x0C
    char _Buf10C;            // +0x10C
    char _Reserved10D[0x28]; // +0x10D
    unsigned char _Byte135;  // +0x135
    char _Reserved136[2];    // +0x136
    void *_Field138;         // +0x138
    std::uint32_t _Field13C; // +0x13C
    std::uint32_t _Field140; // +0x140
};
class OwnerEABAA8 {
public:
    void *_Field0;           // +0x00
};
class Vtable124 {
public:
    char _Reserved00[0x124]; // +0x00
    int (*_Slot124)(void *self, void *owner, void *desc,
                    std::uint32_t zero, void *field138); // +0x124
};
class Vtable12C {
public:
    char _Reserved00[0x12C]; // +0x00
    int (*_Slot12C)(void *self, void *owner, std::uint32_t value,
                    void *desc, void *field10C);         // +0x12C
};
// Globals.
extern void (*g_fn9434CC)(void *out, const char *name,
                          std::int32_t index);              // 0x009434CC
extern char g_strA0DFBC[];                                   // 0x00A0DFBC
extern OwnerEABAA8 *g_ptrEABAA8;                             // 0x00EABAA8
void __security_check_cookie();                            // 0x008C68A1
bool namcamtex_setup_00804760(Host47 *self, std::int32_t index);
    }
}
#pragma pack(pop)
