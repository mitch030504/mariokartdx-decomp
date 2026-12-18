#pragma once
// B12-render continuation 8: layouts for the per-type VFX update kernel
// 0x005CAAB0 and its sibling kernels (record stride 0x134, output vertex
// stride 0x64).  All offsets are from the lift of 0x005CAAB0; field names are
// by role (LIKELY) - no RTTI name is available for any of these objects.
#include <stdint.h>
namespace render {
// Source record (stride 0x134) addressed through the caller's index array.
struct VfxTypeUpdateRecord {
    uint32_t p00;        // +0x00 word forwarded to geometry_query_leaf in EDX
    uint32_t p04;        // +0x04 second word; 005CA7D0 uses it as a float pointer
    uint8_t  pad08[0xC];  // +0x08
    int32_t  i14;        // +0x14 integer scaled into the last vertex lane
    uint8_t  pad18[0x10]; // +0x18
    float    f28;        // +0x28
    float    f2C;        // +0x2C
    float    f30;        // +0x30
    uint8_t  pad34[0x24]; // +0x34
    float    f58;        // +0x58 angle of rotation 1 (nonzero applies it)
    float    f5C;        // +0x5C angle of rotation 2
    float    f60;        // +0x60 angle of rotation 3 (005CAAB0), record field (005CA7D0)
    uint8_t  pad64[0x24]; // +0x64
    float    f88;        // +0x88
    float    f8C;        // +0x8C
    float    f90;        // +0x90
    float    f94;        // +0x94
    uint8_t  pad98[0x24]; // +0x98
    float    fBC;        // +0xBC
    float    fC0;        // +0xC0
    float    fC4;        // +0xC4
    float    fC8;        // +0xC8
    float    fCC;        // +0xCC
    float    fD0;        // +0xD0
    float    fD4;        // +0xD4
    float    fD8;        // +0xD8
    uint8_t  padDC[0x20]; // +0xDC
    float    fFC;        // +0xFC ground-hit reference point
    float    f100;       // +0x100
    float    f104;       // +0x104
    float    f108;       // +0x108
    float    f10C;       // +0x10C angle compared with the persistent x87 triple
    float    f110;       // +0x110
    float    f114;       // +0x114
    float    f118;       // +0x118
    float    f11C;       // +0x11C
    float    f120;       // +0x120
    float    f124;       // +0x124
};
// 3-float source vector reached through VfxKernelContext::vec.
struct VfxKernelVec3 {
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08
    float w; // +0x0C read by 005CA7D0's fourth blend lane
};
// [ebp+0x14]: context whose +0x38 is the source vector.
struct VfxKernelContext {
    uint8_t        pad00[0x38]; // +0x00
    VfxKernelVec3* vec;        // +0x38
};
// [ebp+0x18]: blend parameters.
struct VfxKernelParams {
    uint8_t pad00[0x70]; // +0x00
    int32_t mode70;     // +0x70 1 = alternate blend path
    float   f74;        // +0x74
    float   f78;        // +0x78 blend factor
    uint8_t pad7C[0x218]; // +0x7C
    int32_t kind294;    // +0x294 selects the 4/5 variant path (LIKELY a type word)
};
// Output vertex (stride 0x64) written through the EAX/ESI/EDI cursors.
struct VfxKernelVertex {
    float f00; // +0x00
    float f04; // +0x04
    float f08; // +0x08
    float f0C; // +0x0C
    float f10; // +0x10
    float f14; // +0x14
    float f18; // +0x18
    float f1C; // +0x1C
    float f20; // +0x20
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
    float f50; // +0x50
    float f54; // +0x54
    float f58; // +0x58
    float f5C; // +0x5C
    float f60; // +0x60
};
// Shared double constant 0x00A178F8 = 1.52587890625e-05 (1/65536): scales the
// integer +0x14 of the record into the last vertex lane.
extern double g_vfxIntToFloat; // 0x00A178F8
// 0x005CAAB0: build one 0x64-byte vertex per indexed record.  Output cursor in
// EAX, five stack arguments, ret 0x14.
void* BuildVfxTypeGeometry(VfxKernelVertex* out, VfxTypeUpdateRecord* records,
                           int count, int* indices, VfxKernelContext* ctx,
                           VfxKernelParams* params);
}
