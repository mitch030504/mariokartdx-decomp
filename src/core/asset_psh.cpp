// asset_psh.cpp - see include/mkdx/core/asset_psh.h.
#include "mkdx/core/asset_psh.h"
namespace mkdx {
// 0x005EAF70 - initialises the parameter block: integer flags first, then two
// identity-style float matrices. `this` arrives in EAX.
// @lift 005EAF70
// @this eax
// @class AssetPshParams
// @branches 0
// @indirect 0
// @extra 0x58,0x5C,0x60,0x64,0x68,0x6C,0x70,0x74,0x78,0x7C,0x80,0x84,0x88,0x8C,0x90,0x94,0x98,0x9C,0xA0,0xA4,0xA8,0xAC,0xB0,0xB4,0xB8,0xBC,0xC0,0xC4,0xC8,0xCC,0xD0,0xD4,0xD8,0xDC,0xE0,0xE4 (float stores; the checker counts integer accesses only)
void AssetPshParams::InitDefaults()
{
    field40 = 0;                        // +0x40
    field54 = 0;                        // +0x54
    field44 = 1;                        // +0x44
    field48 = 1;                        // +0x48
    field4C = 1;                        // +0x4C
    field50 = 1;                        // +0x50
    field18 = 1;                        // +0x18
    field1C = 1;                        // +0x1C
    field20 = 1;                        // +0x20
    field24 = 1;                        // +0x24
    field28 = 1;                        // +0x28
    field2C = 1;                        // +0x2C
    field30 = 1;                        // +0x30
    field34 = 0;                        // +0x34
    field38 = 0;                        // +0x38
    field3C = 0;                        // +0x3C

    m58 = 1.0f;                     // +0x58
    m5C = 0.0f;                     // +0x5C
    m60 = 0.0f;                     // +0x60
    m64 = 0.0f;                     // +0x64
    m68 = 0.0f;                     // +0x68
    m70 = 0.0f;                     // +0x70
    m74 = 0.0f;                     // +0x74
    m78 = 0.0f;                     // +0x78
    m7C = 0.0f;                     // +0x7C
    m84 = 0.0f;                     // +0x84
    m88 = 0.0f;                     // +0x88
    m8C = 0.0f;                     // +0x8C
    m90 = 0.0f;                     // +0x90
    m6C = 1.0f;                     // +0x6C
    m80 = 1.0f;                     // +0x80
    m94 = 1.0f;                     // +0x94
    m98 = 0.0f;                     // +0x98
    m9C = 0.0f;                     // +0x9C
    mA0 = 0.0f;                     // +0xA0
    mA4 = 0.0f;                     // +0xA4
    mA8 = 0.0f;                     // +0xA8
    mAC = 0.0f;                     // +0xAC
    mB0 = 0.0f;                     // +0xB0
    mB4 = 1.0f;                     // +0xB4
    mB8 = 0.0f;                     // +0xB8
    mBC = 0.0f;                     // +0xBC
    mC0 = 0.0f;                     // +0xC0
    mC4 = 1.0f;                     // +0xC4
    mC8 = 0.0f;                     // +0xC8
    mCC = 0.0f;                     // +0xCC
    mD0 = 0.0f;                     // +0xD0
    mD4 = 1.0f;                     // +0xD4
    mD8 = 0.0f;                     // +0xD8
    mDC = 0.0f;                     // +0xDC
    mE0 = 0.0f;                     // +0xE0
    mE4 = 1.0f;                     // +0xE4
}
// 0x005EB090 - copies three 4-dword blocks and three floats into the
// parameter tail, after two geometry queries and one FPU leaf. `this` is in
// ESI; the blocks arrive on the stack, the fourth block in EDI.
// @lift 005EB090
// @this esi
// @class AssetPshParams
// @branches 0
// @indirect 0
// @extra 0x58 (address passed to GeometryQuery, never accessed as rd/wr)
void AssetPshParams::Set(AssetPshBlock *a, AssetPshBlock *b, AssetPshBlock *c,
                         float f0, float f1, float f2)
{
    GeometryQuery(&m58);                // 0x00899460 (arg on the stack)
    GeometryQuery(a);                   // 0x00899460
    FpuLeaf();                          // 0x00899840

    m98 = BitCast(b->v0);                    // +0x98
    m9C = BitCast(b->v1);                    // +0x9C
    mA0 = BitCast(b->v2);                    // +0xA0
    mA4 = BitCast(b->v3);                    // +0xA4
    mA8 = BitCast(a->v0);                    // +0xA8
    mAC = BitCast(a->v1);                    // +0xAC
    mB0 = BitCast(a->v2);                    // +0xB0
    mB4 = BitCast(a->v3);                    // +0xB4
    mB8 = f0;                  // +0xB8
    mBC = 1.0f;                // +0xBC
    mC0 = f0;                  // +0xC0
    mC4 = f0;                  // +0xC4
    mC8 = BitCast(c->v0);                    // +0xC8
    mCC = BitCast(c->v1);                    // +0xCC
    mD0 = BitCast(c->v2);                    // +0xD0
    mD4 = BitCast(c->v3);                    // +0xD4
    mD8 = f1;                  // +0xD8
    mDC = f2;                  // +0xDC
    mE0 = 0.0f;                        // +0xE0
    mE4 = 0.0f;                // +0xE4
}
}
