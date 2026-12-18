// ---------------------------------------------------------------------------
// asset_psh.h - asset shader-parameter block helpers.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// 4-dword source block copied by Set().
struct AssetPshBlock {
    u32 v0;                             // +0x00
    u32 v1;                             // +0x04
    u32 v2;                             // +0x08
    u32 v3;                             // +0x0C
};

// Parameter block written by InitDefaults()/Set(); the float tail is a
// 5x5 and a 4x4 identity-style matrix (diagonal 1.0 at +0x58..+0x94 step 0x14
// and +0xB4..+0xE4 step 0x10).
class AssetPshParams {
public:
    void InitDefaults();                // 0x005EAF70 (this in EAX)
    void Set(AssetPshBlock *a, AssetPshBlock *b, AssetPshBlock *c,
             float f0, float f1, float f2); // 0x005EB090 (this in ESI, ret 0x18)

    u8 pad00[0x18];                     // +0x00
    u32 field18;                        // +0x18
    u32 field1C;                        // +0x1C
    u32 field20;                        // +0x20
    u32 field24;                        // +0x24
    u32 field28;                        // +0x28
    u32 field2C;                        // +0x2C
    u32 field30;                        // +0x30
    u32 field34;                        // +0x34
    u32 field38;                        // +0x38
    u32 field3C;                        // +0x3C
    u32 field40;                        // +0x40
    u32 field44;                        // +0x44
    u32 field48;                        // +0x48
    u32 field4C;                        // +0x4C
    u32 field50;                        // +0x50
    u32 field54;                        // +0x54
    float m58;                          // +0x58
    float m5C;                          // +0x5C
    float m60;                          // +0x60
    float m64;                          // +0x64
    float m68;                          // +0x68
    float m6C;                          // +0x6C
    float m70;                          // +0x70
    float m74;                          // +0x74
    float m78;                          // +0x78
    float m7C;                          // +0x7C
    float m80;                          // +0x80
    float m84;                          // +0x84
    float m88;                          // +0x88
    float m8C;                          // +0x8C
    float m90;                          // +0x90
    float m94;                          // +0x94
    float m98;                          // +0x98
    float m9C;                          // +0x9C
    float mA0;                          // +0xA0
    float mA4;                          // +0xA4
    float mA8;                          // +0xA8
    float mAC;                          // +0xAC
    float mB0;                          // +0xB0
    float mB4;                          // +0xB4
    float mB8;                          // +0xB8
    float mBC;                          // +0xBC
    float mC0;                          // +0xC0
    float mC4;                          // +0xC4
    float mC8;                          // +0xC8
    float mCC;                          // +0xCC
    float mD0;                          // +0xD0
    float mD4;                          // +0xD4
    float mD8;                          // +0xD8
    float mDC;                          // +0xDC
    float mE0;                          // +0xE0
    float mE4;                          // +0xE4
};

// Reinterpret a 32-bit value as float without changing the bits.
inline float BitCast(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }

void GeometryQuery(void *out);          // 0x00899460 (math leaf)
void FpuLeaf();                        // 0x00899840 (shape fpu leaf)

} // namespace mkdx
