// ---------------------------------------------------------------------------
// SpriteAnimeParameter.cpp - reconstructed from the lift.
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
//
// Class attribution of the two packing helpers comes from the symbol-map
// prefix (LIKELY); the only structural fact is that each calls four
// consecutive vtable slots of one object and packs the results.
// ---------------------------------------------------------------------------
#include "mkdx/shape/Common.h"
#include "mkdx/shape/SpriteAnimeParameter.h"
namespace mkdx {
// 0x008833C0 - calls vtable slots 8..11 and packs the four results:
//   ((v10 << 8) | (v8 << 24) | (v9 << 16) | v11)
// after folding each value with the arithmetic `x - (x >> 7)`.
// The fold is what the lift does (sar by 7, then subtract); its numeric
// intent (fixed-point -> 8-bit channel?) is not established.
// @lift 008833C0
// @this esi
// @class SpriteAnimeParameter
// @branches 0
// @indirect 4
uint32_t SpriteAnimeParameter::PackSlots8To11()
{
    const int32_t v8 = Slot8();     // 0x008833CE
    const int32_t v9 = Slot9();     // 0x008833D9
    const int32_t v10 = Slot10();   // 0x008833E4
    const int32_t v11 = Slot11();   // 0x008833F0
    // x >> 7 is an arithmetic shift in the lift (sar), preserved here.
    const int32_t f8 = v8 - (v8 >> 7);
    const int32_t f9 = v9 - (v9 >> 7);
    const int32_t f10 = v10 - (v10 >> 7);
    const int32_t f11 = v11 - (v11 >> 7);
    return static_cast<uint32_t>((f10 << 8) | (f8 << 24) | (f9 << 16) | f11);
}
// 0x00883430 - same shape as 0x008833C0 for vtable slots 13..16.
// @lift 00883430
// @this esi
// @class SpriteAnimeParameter
// @branches 0
// @indirect 4
uint32_t SpriteAnimeParameter::PackSlots13To16()
{
    const int32_t v13 = Slot13();   // 0x0088343E
    const int32_t v14 = Slot14();   // 0x00883449
    const int32_t v15 = Slot15();   // 0x00883454
    const int32_t v16 = Slot16();   // 0x00883460
    const int32_t f13 = v13 - (v13 >> 7);
    const int32_t f14 = v14 - (v14 >> 7);
    const int32_t f15 = v15 - (v15 >> 7);
    const int32_t f16 = v16 - (v16 >> 7);
    return static_cast<uint32_t>((f15 << 8) | (f13 << 24) | (f14 << 16) | f16);
}
// 0x008834A0 - MSVC scalar deleting destructor (trivial destructor body).
// @lift 008834A0
// @this esi   (esi = ecx at entry)
// @class SpriteAnimeParameter
// @branches 1
// @indirect 1
SpriteAnimeParameter *SpriteAnimeParameter::Release(bool deleteThis)
{
    *reinterpret_cast<void **>(this) = &g_vtable_SpriteAnimeParameter;
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_memoryFree(this);
    }
    return this;
}
}
