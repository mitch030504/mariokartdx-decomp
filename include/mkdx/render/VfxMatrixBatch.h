#pragma once
// VFX matrix batch kernel - B12-render continuation 6, target 004F3570.
//
// The 3,245-line lifted body at 004F3570 is one kernel that Ghidra merged from
// many symbol-map entries (004F35BC, 004F39E1, 004F4068, 004F44C3, 004F457D,
// 004F4721, 004F477C, 004F4787, 004F494E, 004F498A, 004F4C64, 004F4D7D,
// 004F5029, 004F510A, 004F5112, 004F5160 - see
// docs/re/symbols/catalog-aliases.tsv). The shared prologue/loop and the four
// jump tables are the merge points.
//
// There is no RTTI and no type-corpus entry for this object. Every role name
// below is LIKELY: it comes from how 004F3570 uses the field, not from a
// validated class. Offsets are the only hard fact; they are the link the
// self-check uses.
#include <stdint.h>
namespace render {
// Four-word xorshift state. The guest keeps it in the four argument slots
// [ebp+0x10..0x1c] and advances it at every random site inside 004F3570.
struct RandState {
    uint32_t s0; // +0x00 spilled to [ebp+0x10]
    uint32_t s1; // +0x04 spilled to [ebp+0x14]
    uint32_t s2; // +0x08 spilled to [ebp+0x18]
    uint32_t s3; // +0x0C spilled to [ebp+0x1c], mirrored in EDI
};
// One 0xCC-byte VFX instance record written by the kernel. The batch loop at
// 004F35BC advances EBX by 0xCC until it reaches the end pointer in [ebp+0xc].
// Field roles are LIKELY (the stores are exact, the meaning is inferred).
struct VfxParticleRecord {
    uint8_t  pad00[0x10];     // +0x00
    int32_t  packed10;       // +0x10 random value << 16
    int32_t  bits14;         // +0x14 random sign/mask bits
    float    one18;          // +0x18 written as st(3) = 1.0
    float    recip1C;        // +0x1C 1.0f / (packed10 * k)
    uint8_t  flags20;        // +0x20 emitter flag bit 0
    uint8_t  flag21;         // +0x21 written as 1
    uint8_t  style22;        // +0x22 copied from VfxEmitterType::style4C
    uint8_t  pad23[5];        // +0x23
    float    posX28;         // +0x28
    float    posY2C;         // +0x2C
    float    posZ30;         // +0x30
    uint8_t  pad34[0xC];      // +0x34
    float    offset40X;      // +0x40  (float4 +0x40..+0x4c)
    float    offset40Y;      // +0x44
    float    offset40Z;      // +0x48
    float    offset40W;      // +0x4C
    float    offset50X;      // +0x50  (float4 +0x50..+0x5c)
    float    offset50Y;      // +0x54
    float    offset50Z;      // +0x58
    float    offset50W;      // +0x5C
    float    offset60X;      // +0x60  (float4 +0x60..+0x6c, written by 004BE650)
    float    offset60Y;      // +0x64
    float    offset60Z;      // +0x68
    float    offset60W;      // +0x6C
    float    angle70;        // +0x70
    float    angle74X;       // +0x74  (angle vec4 +0x74..+0x80)
    float    angle74Y;       // +0x78
    float    angle74Z;       // +0x7C
    float    angle74W;       // +0x80
    float    row84X;         // +0x84  (float4 +0x84..+0x90)
    float    row84Y;         // +0x88
    float    row84Z;         // +0x8C
    float    row84W;         // +0x90
    float    row94X;         // +0x94  (float4 +0x94..+0xa0)
    float    row94Y;         // +0x98
    float    row94Z;         // +0x9C
    float    row94W;         // +0xA0
    float    rowA4X;         // +0xA4  (float4 +0xa4..+0xb0)
    float    rowA4Y;         // +0xA8
    float    rowA4Z;         // +0xAC
    float    rowA4W;         // +0xB0
    float    tailB4;         // +0xB4
    float    tailB8;         // +0xB8 written as [ebx-0x14] after the 0xCC step
    float    tailBC;         // +0xBC written as [ebx-0x10]
    float    tailC0;         // +0xC0 written as [ebx-0xc]
    int32_t  packedC4;       // +0xC4
    uint8_t  padC8[4];        // +0xC8
};
// The emitter-type object the kernel runs on (this in ECX at entry, moved to
// ESI at 004F35A8). Size unknown; the last field established here is +0x1e4.
struct VfxEmitterType {
    uint8_t  pad00[0x0C];      // +0x00
    uint8_t  flags0C;          // +0x0C bit 0 is copied to the record flag
    uint8_t  pad0D[0x2F];      // +0x0D
    int32_t  posCenter3C;     // +0x3C centre of the first random range
    int32_t  posHalf40;       // +0x40 half width of the first range
    int32_t  rangeCenter44;   // +0x44 centre of the second random range
    int32_t  rangeHalf48;     // +0x48 half width of the second range
    uint8_t  style4C;         // +0x4C copied to VfxParticleRecord::style22
    uint8_t  pad4D[0x63];      // +0x4D
    int32_t  drawModeB0;      // +0xB0 dispatch 2 selector (bound 4)
    uint8_t  padB4;           // +0xB4
    uint8_t  flagB5;          // +0xB5 selects scaled vs raw offsets
    uint8_t  padB6[6];         // +0xB6
    int32_t  effectIdBC;      // +0xBC key passed to StandardHash slot 5
    float    sizeC0;          // +0xC0 curve size
    float    scaleXC4;        // +0xC4
    float    scaleYC8;        // +0xC8
    float    scaleZCC;        // +0xCC
    float    rotXD4;          // +0xD4 rotation angle X (degrees)
    float    rotYD8;          // +0xD8 rotation angle Y
    float    rotZDC;          // +0xDC rotation angle Z
    float    postScaleXE4;     // +0xE4 applied to the matrix row after the callbacks
    float    postScaleYE8;     // +0xE8
    float    postScaleZEC;     // +0xEC
    float    curveF4;         // +0xF4 curve input X
    float    curveF8;         // +0xF8 curve input Y
    float    curveFC;         // +0xFC curve input Z
    float    curve100;        // +0x100 curve input W
    int32_t  offsetMode104;   // +0x104 dispatch 3 selector (bound 3)
    float    offsetSrcA108;   // +0x108 address-taken source (extent not established)
    float    offsetSrcB118;   // +0x118 address-taken source
    float    offsetParam128;  // +0x128 address-taken parameter
    float    offsetScaleX130; // +0x130
    float    offsetScaleY134; // +0x134
    float    offsetScaleZ138; // +0x138
    float    offsetSrcC140;   // +0x140 address-taken source
    float    offsetSrcD150;   // +0x150 address-taken source
    float    offsetScale2X158; // +0x158
    float    offsetScale2Y15C; // +0x15C
    float    offsetScale2Z160; // +0x160
    float    offsetDst168;    // +0x168 address-taken destination
    int32_t  positionMode178; // +0x178 dispatch 1 selector (bound 3)
    float    angleXLo17C;     // +0x17C
    float    angleXHi180;     // +0x180
    float    angleArgX184;    // +0x184 &field passed to 005D4060
    float    angleYLo18C;     // +0x18C
    float    angleYHi190;     // +0x190
    float    angleArgY194;    // +0x194 &field passed to 005D4060
    float    angleZLo19C;     // +0x19C
    float    angleZHi1A0;     // +0x1A0
    int32_t  modeBits1A4;     // +0x1A4 shifted left 2 into the detail mode word
    float    matrixA0_1A8;    // +0x1A8 first row of matrix A (4 floats)
    float    matrixA1_1AC;    // +0x1AC
    float    matrixA2_1B0;    // +0x1B0
    float    matrixA3_1B4;    // +0x1B4
    float    matrixB0_1B8;    // +0x1B8 first row of matrix B (4 floats)
    float    matrixB1_1BC;    // +0x1BC
    float    matrixB2_1C0;    // +0x1C0
    float    matrixB3_1C4;    // +0x1C4
    uint8_t  flag1C8;         // +0x1C8 selects the weighted matrix blend
    uint8_t  pad1C9[0x0F];    // +0x1C9
    int32_t  modeBits1D8;     // +0x1D8 OR-ed into the detail mode word
    float    range1DC;       // +0x1DC
    float    range1E0;       // +0x1E0
    float    curveBase1E4;   // +0x1E4 base passed to 004C3FD0

    // 004F3570 - the batch kernel. 7 stack arguments, this in ECX (moved to
    // ESI). Fills [rec, recEnd) with 0xCC-byte records.
    void BuildMatrixBatch(VfxParticleRecord* rec, VfxParticleRecord* recEnd,
                          uint32_t seed0, uint32_t seed1, uint32_t seed2,
                          uint32_t seed3, bool advanceSeed);
};
}
