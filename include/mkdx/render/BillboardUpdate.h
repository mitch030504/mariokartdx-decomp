#pragma once
// B12-render continuation 10: the vfx particle billboard update family.
//
// Eight guest functions are one template body compiled eight times:
//   004D7DE0  vfx_particle_billboard_update_d
//   004D8830  vfx_particle_billboard_update_c
//   005D8030  vfx_particle_billboard_update_f
//   005D8B30  vfx_particle_billboard_update_e
//   005D93F0  vfx_particle_billboard_update_b
//   005D74E0  vfx_particle_billboard_update
//   004C5710  vfx_particle_billboard_update_h
//   004C5ED0  vfx_particle_billboard_update_g
// The variants differ only in which 4-float slot of the particle record they
// read and in the two scalar fields read around it; the instruction stream is
// otherwise identical (verified by diffing the PE disassembly of each pair,
// see SELFCHECK-fragment.md).
//
// The 4x4 matrix types are the guest's own column-major layout, the one
// 008995E0 (render::Matrix4x3::BuildAxisAngleRotation) writes: consecutive
// floats are one column, so [base + column*0x10 + row*4] is m[column][row].
#include <stdint.h>
#include "mkdx/render/VfxCurve.h"
namespace render {
struct VfxParticleRecord;
struct BillboardTypeDesc;
struct BillboardScaleSource;
// Column-major 4x4 float matrix, m[column][row].
struct Matrix4 {
    float m[4][4]; // +0x00
};
// The 4x4 block read through EAX: it starts at +0x40 of the owner record.
struct BillboardRegRows {
    uint8_t pad00[0x40]; // +0x00
    float   m[4][4];    // +0x40
};
// The output vertex updated through EBX (0x4C bytes).
struct BillboardVertexQuad {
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
    uint8_t pad48[4]; // +0x48 (never accessed)

    // The eight instantiations of the update template (catalog names in the
    // MAPPING symbol column).
    void Update(VfxParticleRecord* p, BillboardTypeDesc* type, float* outPos,
                const BillboardScaleSource* scaleSrc, const BillboardRegRows* rows,
                const Matrix4* m, const Vec3* edxOrigin);  // 005D74E0 vfx_particle_billboard_update
    void UpdateB(VfxParticleRecord* p, BillboardTypeDesc* type, float* outPos,
                 float scale, const BillboardRegRows* rows, const Matrix4* m,
                 const Vec3* edxOrigin); // 005D93F0 ..._b
    void UpdateC(VfxParticleRecord* p, BillboardTypeDesc* type, float* outPos,
                 const BillboardScaleSource* scaleSrc, const BillboardRegRows* rows,
                 const Matrix4* m, const Vec3* edxOrigin); // 004D8830 ..._c
    void UpdateD(VfxParticleRecord* p, BillboardTypeDesc* type, float* outPos,
                 float scale, const BillboardRegRows* rows, const Matrix4* m,
                 const Vec3* edxOrigin); // 004D7DE0 ..._d
    void UpdateE(VfxParticleRecord* p, BillboardTypeDesc* type, float* outPos,
                 const BillboardScaleSource* scaleSrc, const BillboardRegRows* rows,
                 const Matrix4* m, const Vec3* edxOrigin); // 005D8B30 ..._e
    void UpdateF(VfxParticleRecord* p, BillboardTypeDesc* type, float* outPos,
                 float scale, const BillboardRegRows* rows, const Matrix4* m,
                 const Vec3* edxOrigin); // 005D8030 ..._f
    void UpdateG(VfxParticleRecord* p, BillboardTypeDesc* type, float* outPos,
                 const BillboardScaleSource* scaleSrc, const BillboardRegRows* rows,
                 const Matrix4* m, const Vec3* edxOrigin); // 004C5ED0 ..._g
    void UpdateH(VfxParticleRecord* p, BillboardTypeDesc* type, float* outPos,
                 float scale, const BillboardRegRows* rows, const Matrix4* m,
                 const Vec3* edxOrigin); // 004C5710 ..._h
};
// The particle record read through ESI. Four 4-float slots (+0x40, +0x64,
// +0x78, +0x88) exist and each update variant reads exactly one of them; the
// slot index also selects which scalar fields the variant reads. The fields
// are named by offset because the slot roles are not established.
struct VfxParticleRecord {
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
    float   f48; // +0x48
    float f4C; // +0x4C
    float f50; // +0x50
    float f54; // +0x54
    float f58; // +0x58
    float f5C; // +0x5C
    float f60; // +0x60
    float f64; // +0x64
    float f68; // +0x68
    float f6C; // +0x6C
    float f70; // +0x70
    float f74; // +0x74
    float f78; // +0x78
    float f7C; // +0x7C
    float f80; // +0x80
    float f84; // +0x84
    float f88; // +0x88
    float f8C; // +0x8C
    float f90; // +0x90
    float f94; // +0x94
};
// The per-type descriptor read through EDI. The selectors +0x78/+0x7C/+0x7D
// gate the angle block, +0x5C gates the transform-record copy, +0x90 the
// length test and +0x8C the fade divisor.
struct BillboardTypeDesc {
    uint8_t pad00[0x2D]; // +0x00
    uint8_t enabled2D;  // +0x2D update enable
    uint8_t pad2E[0x2E]; // +0x2E
    int32_t sel5C;      // +0x5C copy the +0x70 record when 1
    uint8_t pad60[0x10]; // +0x60
    float   rec70[4];   // +0x70 record handed to 0x004D4490
    int32_t mode78;     // +0x78 angle source (0 field, 1 curve, other none)
    uint8_t flag7C;     // +0x7C gates the +0x18 normalisation
    uint8_t flag7D;     // +0x7D gates the angle block
    float   f80;        // +0x80 angle offset
    float   curve84[2]; // +0x84 curve handle for 0x004C3FD0
    float   f8C;        // +0x8C fade divisor
    int32_t sel90;      // +0x90 length test enable
};
// [ebp+0x14] in the four "second" instantiations: only +0x18 is read (the
// angle scale), so the argument is a pointer, not the float the other four
// receive.
struct BillboardScaleSource {
    uint8_t pad00[0x18]; // +0x00
    float   f18;        // +0x18
};
// 0x00A176A0 = 0.0 double compared against the vertex +0x00.
extern double g_fadeThreshold; // 0x00A176A0
extern float  g_fadeClampMax;  // 0x00A1794C +FLT_MAX
extern float  g_fadeClampMin;  // 0x00A179B8 -FLT_MAX
}
