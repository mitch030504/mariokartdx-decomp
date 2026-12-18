#pragma once
// ---------------------------------------------------------------------------
// msg_batch70.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_batch68.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00804CD0 - the small namcam texture setup: same shape as 00804760 with the
// sub-record base at +0x700, the descriptor at 0x00A0DFD4, sizes 0x3A/0x48 and
// the element table at +0x6B0.
// ---------------------------------------------------------------------------
class Host48 {
public:
    char _Reserved00[8];     // +0x00
    char _Reserved08[0x104]; // +0x08
    char _Buf10C;            // +0x10C
    char _Reserved10D[0x28]; // +0x10D
    unsigned char _Byte135;  // +0x135
    char _Reserved136[2];    // +0x136
    void *_Field138;         // +0x138
    std::uint32_t _Field13C; // +0x13C
    std::uint32_t _Field140; // +0x140
    char _Reserved144[0x56C]; // +0x144
    void *_Table6B0[1];       // +0x6B0  element table, 0x14 bytes per element
};
// 0x00A0DFD4 - descriptor name for this variant.
extern char g_strA0DFD4[];                                 // 0x00A0DFD4
bool namcamtexsmall_setup_00804CD0(Host48 *self, std::int32_t index);
    }
}
#pragma pack(pop)
