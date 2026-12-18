#pragma once
// B12-render continuation 8: the particle billboard vertex builder
// 0x004C83A0 (member of the 0x2D-family billboard updates) and the objects
// it reads.  All offsets are from the lift of 0x004C83A0; field names are by
// role where the role is established, otherwise fNN/wNN follow the offset.
#include <stdint.h>
namespace render {
struct BillboardSource;
struct BillboardRandomState;
struct BillboardTypeState;
struct BillboardAccum;
struct BillboardParticle;
struct BillboardMatrix;
struct BillboardBasis;
struct BillboardRows;
// The 0x4C-byte output vertex written through ECX/ESI.
struct BillboardVertex {
    float    f00; // +0x00 1.0 in mode 0, 0.0 in mode 1, else unwritten
    float    f04; // +0x04 -size*(1 + 2*random)
    float    f08; // +0x08 record +0x94 (type 1) or the curve value (type 2)
    float    f0C; // +0x0C
    float    f10; // +0x10
    float    f14; // +0x14
    float    f18; // +0x18
    float    f1C; // +0x1C
    float    f20; // +0x20
    float    f24; // +0x24
    float    f28; // +0x28
    float    f2C; // +0x2C
    float    f30; // +0x30
    float    f34; // +0x34
    float    f38; // +0x38
    float    f3C; // +0x3C
    float    f40; // +0x40
    float    f44; // +0x44
    float    f48; // +0x48

    void Build(BillboardSource* src, BillboardRandomState* rng);
};
// The source record ([ebp+8]).
struct BillboardSource {
    uint8_t  pad00[0x40]; // +0x00
    int32_t  sel40;      // +0x40 selector for the +0x1C block (0 copy / 1 helper)
    float    f44;        // +0x44
    float    f48;        // +0x48
    float    f4C;        // +0x4C
    float    f50;        // +0x50
    uint8_t  v54[0x08];   // +0x54 pointer passed to the transform helper
    int32_t  sel5C;      // +0x5C selector for the +0x0C block
    float    f60;        // +0x60
    float    f64;        // +0x64
    float    f68;        // +0x68
    float    f6C;        // +0x6C
    uint8_t  v70[0x08];   // +0x70 pointer passed to the transform helper
    int32_t  mode78;     // +0x78 billboard mode (0, 1, other)
    uint8_t  pad7C[0x14]; // +0x7C
    int32_t  type90;     // +0x90 1 = record float, 2 = curve
    float    f94;        // +0x94
    uint8_t  curve98[0x08]; // +0x98 curve handle for vfx_curve_eval
    float    fA0;        // +0xA0 size
};
// The 4-word xorshift state [eax] with its enable byte at +0x10.
struct BillboardRandomState {
    uint32_t s0;       // +0x00
    uint32_t s1;       // +0x04
    uint32_t s2;       // +0x08
    uint32_t s3;       // +0x0C
    uint8_t  enabled;  // +0x10
};
// The 4-float record returned by the transform helper 0x004D4490 in EAX.
struct QuadFloats {
    float v0; // +0x00
    float v1; // +0x04
    float v2; // +0x08
    float v3; // +0x0C
};
// 0x00A17A78 = 2.3283064365386963e-10 (1/2^32), 0x00A17688 = 2^32.
extern double g_inv2pow32; // 0x00A17A78
extern float  g_2pow32;    // 0x00A17688
// ---------------------------------------------------------------------------
// 0x005DAEE0 family member: per-type billboard vertex update.
// The 0x58-byte output vertex written through EBX.  The first two rows and the
// +0x20 row start as (0,0,0,1) / are filled from the type state; the +0x30 and
// +0x40 rows are either copied from the type state or transformed by
// 0x004D4490; +0x50/+0x54 hold the two computed angles.  Offsets from the lift
// of 0x005DAEE0; the field roles are LIKELY.
// ---------------------------------------------------------------------------
struct BillboardVertexOut {
    float f00; // +0x00
    float f04; // +0x04
    float f08; // +0x08
    float f0C; // +0x0C
    float f10; // +0x10
    float f14; // +0x14
    float f18; // +0x18
    float f1C; // +0x1C
    float f20; // +0x20 vec3 part normalised by 0x004BE280 when +0x8C selects it
    float f24; // +0x24
    float f28; // +0x28
    float f2C; // +0x2C
    float f30; // +0x30
    float f34; // +0x34
    float f38; // +0x38
    float f3C; // +0x3C
    float f40; // +0x40
    float f44; // +0x44
    float f48; // +0x48
    float f4C; // +0x4C
    float f50; // +0x50 angle
    float f54; // +0x54 angle

    void UpdateL(BillboardTypeState* src, BillboardRandomState* rng);
};
// The per-type descriptor read through EDI by 0x005DAEE0.  The four selectors
// (+0x40, +0x5C, +0x70, +0x8C) pick copy-from-this-record or transform through
// 0x004D4490 for the matching row; +0xB8 is the angle amplitude and +0x68 a
// curve handle for 0x004C3FD0.  The transform records at +0x54/+0x84/+0xB0
// overlap the selector bytes, so the same storage is read both ways.
struct BillboardTypeState {
    uint8_t  pad00[0x40]; // +0x00
    int32_t  sel40;      // +0x40 selector for the +0x40 row (0 copy / 1 transform)
    float    f44;        // +0x44
    float    f48;        // +0x48
    float    f4C;        // +0x4C
    float    f50;        // +0x50
    float    rec54[4];   // +0x54 transform record handed to 0x004D4490
    int32_t  sel5C;      // +0x5C selector for the angle block (0, 1, other)
    uint8_t  pad60[4];   // +0x60
    float    f64;        // +0x64 angle bias
    float    curve68[2]; // +0x68 curve handle for 0x004C3FD0
    int32_t  sel70;      // +0x70 selector for the +0x30 row (1 copy / 2 transform)
    float    f74;        // +0x74
    float    f78;        // +0x78
    float    f7C;        // +0x7C
    float    f80;        // +0x80
    float    rec84[4];   // +0x84 transform record handed to 0x004D4490
    int32_t  sel8C;      // +0x8C selector for the +0x20 row (0 copy / 1 transform)
    float    f90;        // +0x90
    float    f94;        // +0x94
    float    f98;        // +0x98
    float    f9C;        // +0x9C
    uint8_t  padA0[0x10]; // +0xA0
    float    recB0[4];   // +0xB0 transform record handed to 0x004D4490
    float    fB8;        // +0xB8 angle amplitude
};
// ---------------------------------------------------------------------------
// 0x005D7990: particle billboard matrix update.  Six pointers are live:
// ECX matrix, EAX basis columns, EDX second matrix, EDI position object,
// EBX accumulator, ESI particle state.  Offsets are from the lift; the roles
// (world/view/basis) are LIKELY - the body only shows how the values combine.
// ---------------------------------------------------------------------------
struct BillboardPos {
    float p00; // +0x00
    float p04; // +0x04
    float p08; // +0x08
    uint8_t pad0C[4]; // +0x0C
    float p10; // +0x10
    float p14; // +0x14
    float p18; // +0x18
    uint8_t pad1C[4]; // +0x1C
    float p20; // +0x20
    float p24; // +0x24
    float p28; // +0x28
    float p2C; // +0x2C
    float p30; // +0x30
    float p34; // +0x34 cull distance

    void Update(BillboardAccum* accum, BillboardParticle* state,
                BillboardMatrix* mat, BillboardBasis* basis,
                BillboardRows* rows);
};
struct BillboardParticle {
    uint8_t pad00[0x2D]; // +0x00
    uint8_t flag2D;     // +0x2D update enable
    uint8_t pad2E[0x22]; // +0x2E
    float   f50;        // +0x50
    float   f54;        // +0x54 cull enable
    uint8_t pad58[0x28]; // +0x58
    int32_t sel80;      // +0x80 position-update selector (0, 1, other)
};
struct BillboardAccum {
    float a00; // +0x00
    float a04; // +0x04
    float a08; // +0x08
};
struct BillboardMatrix {
    float m00; // +0x00
    float m04; // +0x04
    float m08; // +0x08
    float m0C; // +0x0C
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    float m1C; // +0x1C
    float m20; // +0x20
    float m24; // +0x24
    float m28; // +0x28
    float m2C; // +0x2C
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    float m3C; // +0x3C
};
struct BillboardBasis {
    uint8_t pad00[0x88]; // +0x00
    float   b88;        // +0x88
    float   b8C;        // +0x8C
    float   b90;        // +0x90
    float   b94;        // +0x94
};
struct BillboardRows {
    uint8_t pad00[0x40]; // +0x00
    float   r40;        // +0x40
    float   r44;        // +0x44
    float   r48;        // +0x48
    uint8_t pad4C[4];    // +0x4C
    float   r50;        // +0x50
    float   r54;        // +0x54
    float   r58;        // +0x58
    uint8_t pad5C[4];    // +0x5C
    float   r60;        // +0x60
    float   r64;        // +0x64
    float   r68;        // +0x68
    uint8_t pad6C[4];    // +0x6C
    float   r70;        // +0x70
    float   r74;        // +0x74
    float   r78;        // +0x78
};
// Constants read by 0x005D7990 (roles not established, named by use).
extern double g_fadeThreshold; // 0x00A176A0 compared against +0x20
extern float  g_fadeClampMax;  // 0x00A1794C 3.402823466e38
extern float  g_fadeClampMin;  // 0x00A179B8 -3.402823466e38
}
