#pragma once
// Vector length helper and sub-object state machine (B12-render continuation).
#include <stdint.h>
namespace render {
// Three consecutive 3-vectors processed by BasisFromThreeVec3 (0x008997A0, ESI).
struct Vec3Triple {
    float x0; // +0x00
    float y0; // +0x04
    float z0; // +0x08
    uint8_t pad0C[4]; // +0x0C
    float x1; // +0x10
    float y1; // +0x14
    float z1; // +0x18
    uint8_t pad1C[4]; // +0x1C
    float x2; // +0x20
    float y2; // +0x24
    float z2; // +0x28
};
// Output written by BasisFromThreeVec3 (EDI): three lengths plus 1.0.
struct Vec4Lengths {
    float len0; // +0x00
    float len1; // +0x04
    float len2; // +0x08
    float one;  // +0x0C
};
// Sub-object state machine updated by UpdateSubobject (0x00802650, ESI).
struct SubobjectStateMachine {
    void*    current;  // +0x00 active sub-object
    void*    prev4;    // +0x04
    void*    pending8; // +0x08
    void*    sourceC;  // +0x0C source used to create the active object
    void*    gate10;   // +0x10 when non-zero the per-frame call is skipped
    uint32_t phase14;  // +0x14 0 = create, 1 = finish
};
// Three rows of four floats rotated column-pair by column-pair (0x00898F90,
// 0x00899040, 0x008990F0). Only the 3x3 part is used.
struct Matrix4x3 {
    float m00; // +0x00
    float m01; // +0x04
    float m02; // +0x08
    float m03; // +0x0C
    float m10; // +0x10
    float m11; // +0x14
    float m12; // +0x18
    float m13; // +0x1C
    float m20; // +0x20
    float m21; // +0x24
    float m22; // +0x28
    float m23; // +0x2C
};
// Render update owner (0x00806C00, ESI): three sub-object holders at
// +0x70..+0x78, a list at +0x38 and a dispatch block at +0x170.
struct RenderUpdateOwner {
    uint8_t pad00[0x38];  // +0x00
    void*   field38;    // +0x38
    uint8_t pad3C[0x34];  // +0x3C
    void*   field70;    // +0x70
    void*   field74;    // +0x74
    void*   field78;    // +0x78
    uint8_t pad7C[0xF4];  // +0x7C
    void*   field170;   // +0x170
};
// Recursive material-tree node (0x00861C0, ECX): a tree at +0x158 and a
// per-index table at +0.
struct MaterialTree {
    void*    table;    // +0x00
    uint8_t  pad04[0x154]; // +0x04
    void*    tree158;  // +0x158
};
// Chunked indexed array used by CopyRangeElements (0x00898B60): a shared impl
// at +0 with a data table at +4 and a base index at +8 (inside the impl).
struct IndexedArray {
    void* impl; // +0x00
};
// One element copied by CopyRangeElements: three dwords, a sub-object at +0xC
// copied through 0x004047D0 and a tail dword at +0x28.
struct IterElem {
    uint32_t field0;  // +0x00
    uint32_t field4;  // +0x04
    uint32_t field8;  // +0x08
    uint32_t fieldC;  // +0x0C
    uint8_t  pad10[0x18]; // +0x10
    uint32_t field28; // +0x28
};
// The output handle of CopyRangeElements (EBX).
struct IterPair {
    void*    ptr;    // +0x00
    void*    field4; // +0x04 always cleared
    uint32_t index;  // +0x08
};
// 0x00EC29C4: role not established; passed as the context argument to 0x8885D0.
extern void* g_contextEC29C4; // 0x00EC29C4
// 3x3 matrix with a 0x10 row stride (the fourth column is unused). Both
// operands of MultiplyMatrix3x3 (0x008992E0) and the rotation built by
// BuildAxisAngleRotation (0x008995E0) use this layout.
struct Matrix3x3Padded {
    float m00; // +0x00
    float m01; // +0x04
    float m02; // +0x08
    uint8_t pad0C[4]; // +0x0C
    float m10; // +0x10
    float m11; // +0x14
    float m12; // +0x18
    uint8_t pad1C[4]; // +0x1C
    float m20; // +0x20
    float m21; // +0x24
    float m22; // +0x28
};
// 4x4 float matrix, row-major with a 0x10 row stride. Used by 0x005CAD00
// (record +0x00), 0x008998C0 (inverse, EDX) and 0x00899D20 (frame, EDI).
struct Matrix4f {
    float m00; // +0x00
    float m01; // +0x04
    float m02; // +0x08
    float m03; // +0x0C
    float m10; // +0x10
    float m11; // +0x14
    float m12; // +0x18
    float m13; // +0x1C
    float m20; // +0x20
    float m21; // +0x24
    float m22; // +0x28
    float m23; // +0x2C
    float m30; // +0x30
    float m31; // +0x34
    float m32; // +0x38
    float m33; // +0x3C
};
}
