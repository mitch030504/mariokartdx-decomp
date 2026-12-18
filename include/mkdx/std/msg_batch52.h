#pragma once
// ---------------------------------------------------------------------------
// msg_batch52.h - msg shapes of the cont-msg15 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_batch34.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007F9B30 - honor texture record update, sibling of 007F9A40 (msg_batch34).
// this in ecx (kept in esi), no stack arguments.
//   record  = [this+0x178];
//   lookup  = [0xEAEEB8] as five words (w0..w10);
//   owner   = [this+0x154];
//   rec     = 0x006F4410(owner, out, w0);
//   index   = rec+8; if (w4 == 0 && (rec+0 - 0x86) <= 0x82) index = rec+8 + 4;
//   record  = [record+0x40] + index*0x14;
//   sub     = [[owner+8]+0x70];
//   if (sub) { n = sub->vtable+0x24(sub, 0x009F6484);
//              [sub+0x1C][n*0x14] = {record, 0.0f, 0.0f, 1.0f, 1.0f}; }
//   [owner+0x58]->vtable+0x14(0xE501D072, [this + ([this+0x18C])*4 + 0x1F4] + 4);
//   elem = [this + ([this+0x18C])*4 + 0xC0];
//   p    = [[elem+0x2C]];
//   dest = [p + w10*5*8 + 0x30] + ([p+8] + [p+4]*10)*4 + 0xC + p;
//   map  = [owner+8]+0xD4; if (map) *0x00891070(map + 0x20, &0xE501D072) = dest;
// The exact meaning of the arrays is not established.
// ---------------------------------------------------------------------------
class OwnerPtr8_52 {
public:
    char _Reserved0[0x70];
    struct HonorSub70 *_Sub70;                // +0x70
};
// 0x006F4410 writes its record here (only +0 and +8 are read).
class ItemCategoryRecord {
public:
    std::uint32_t _Field0;                    // [ebp-0x2C]
    std::uint32_t _Field4;
    std::uint32_t _Field8;                    // [ebp-0x24]
};
// 0x14-byte record filled by the sub-object slot.
class HonorRecord52 {
public:
    std::uint32_t _Word0;                     // +0x00
    float _Word4;                             // +0x04
    float _Word8;                             // +0x08
    float _WordC;                             // +0x0C
    float _Word10;                            // +0x10
};
extern char g_text9F6484[];                    // 0x009F6484
void **std_map_get_or_insert(void *map, const void *key); // 0x00891070 (partition name)
void msg_honor_tex01_7F9B30(HonorObj *self);
void msg_honor_tex02_7F9C70(HonorObj *self);
    }
}
#pragma pack(pop)
