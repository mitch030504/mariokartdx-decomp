// ---------------------------------------------------------------------------
// clTaskBaseCont8.h - helpers of the clTaskBase continuation (B09-core,
// cont-task8-cltask).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/clTaskBase.h"
#include "mkdx/core/clTaskBaseCont6.h"

namespace mkdx {

// A 4-float guest vector (x, y, z, w) as handled by the FPU leaves
// 0x00660250 and 0x006602A0.
struct Vec4 {
    float x, y, z, w;
};

// 0x00660250 - out = src * scale. The guest takes src in ecx, out in eax and
// the scalar as its single stack argument (ret 4); the symbol map knows it as
// the shape name fpu_leaf_00660250.
void Vec4Scale(const Vec4 *src, float scale, Vec4 *out);
// 0x006602A0 - out = a + b, same register/stack convention (ret 4); shape
// name fpu_leaf_006602A0.
void Vec4Add(const Vec4 *a, const Vec4 *b, Vec4 *out);

// 0x00721300 - packs a vector source into a byte state (cont-task6).
void CopyPackedState(PackedSource *src, PackedState *dst);

// ---------------------------------------------------------------------------
// AssetDescriptor - the 0x48-byte descriptor 0x00433E10 writes through esi:
// a byte counter at +0x3C and a table pointer at +0x44 (0x18 is added to the
// table when it is non-null before the entry is indexed).
// ---------------------------------------------------------------------------
struct AssetDescriptor {
    u8 pad00[0x3C];
    u8 field3C;           // +0x3C
    u8 pad3D[0x44 - 0x3D];
    u32 field44;          // +0x44
};

// 0x007D26D0 - object constructor (argument in esi); returns the object.
u32 Sub7D26D0(void *self);
// 0x007D2D80 - consumes a staged float block: (count, pointer to the block
// pointer) on the stack, a third argument in ecx.
void Sub7D2D80(u32 count, float **block, u32 extra);
// 0x008494D0 - argument in esi (the descriptor filled by 0x00433E10).
void Sub8494D0(void *self);

} // namespace mkdx
