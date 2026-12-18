// B12-render continuation 10: 004C5ED0 (vfx_particle_billboard_update_g),
// the 0x64-slot instantiation of the particle billboard update template.
//
// The x87 chain is transcribed one instruction at a time through X87Stack
// (X87Stack.h) with every operand form read from the PE disassembly, never
// from the lift's flat _fpN model: the lift drops the `fxch st(1)` at
// 0x4C5A65/0x4C5A74/0x4C5A83. Structurally this variant differs from
// 004D7DE0: the angle input is a literal zero left on the x87 stack by the
// distance-parity block (not `1 - particle+NN`), and the basis multiply is
// scheduled differently.
#include <cstdint>
#include "mkdx/render/Billboard.h"
#include "mkdx/render/BillboardUpdate.h"
#include "mkdx/render/SceneState.h"
#include "mkdx/render/X87Stack.h"
namespace render {
double g_fadeThreshold; // 0x00A176A0
float g_fadeClampMax;   // 0x00A1794C
float g_fadeClampMin;   // 0x00A179B8
// In-batch/out-of-batch edges (MAPPING.tsv, tools/externals.tsv).
float PointLineDistanceSq(const Vec3* origin, const Vec3* point, const Vec3* dir); // 0x004BF4A0
float VectorLength(float v);                                     // 0x00410120
QuadFloats* render_object_helper_004D4490(void* record, float value); // 0x004D4490
float vfx_curve_eval(void* curve, float time);                    // 0x004C3FD0
float* vec3_normalize(float* v);                                  // 0x004BE280
float MinFloat(float a, float b);                                 // 0x004C2030
float fpu_sub_f32_004C2070(float a, float b);                     // 0x004C2070
uint8_t billboard_vertex_probe_004BEA30(float* vertexRow);        // 0x004BEA30
void build_billboard_basis_00898D00(Matrix4* out);                // 0x00898D00
Matrix4x3* BuildAxisAngleRotation(Matrix4x3* out, const Vec3* axis,
                                 float angle);                   // 0x008995E0
// The PF of `test ah, mask` after fnstsw, as jp/jnp read it.
static bool test_parity(std::uint32_t status, std::uint32_t mask)
{
    return even_parity((status >> 8) & mask);
}
// @lift 004C5ED0
// @this ebx
// @class render::BillboardVertexQuad
// @extra 0x0   (f00 is read/written through [ebx] with no +0xNN displacement)
// @branches 16
// @indirect 0
// @cc custom (matrix ECX, rows EAX, incoming EDX this body never writes;
//      vertex EBX = [ebp+0xC], type EDI = [ebp+0x10], scale [ebp+0x14],
//      particle ESI = [ebp+0x18], position out [ebp+8]; ret)
//
// See UpdateD (004D7DE0) for the block roles. This instantiation reads the
// particle slot +0x64..+0x70 and the particle scalar +0x04, and uses the
// zero left over from the distance check as the angle/curve input.
void BillboardVertexQuad::UpdateG(VfxParticleRecord* p, BillboardTypeDesc* type,
                                  float* outPos, const BillboardScaleSource* scaleSrc,
                                  const BillboardRegRows* rows, const Matrix4* m,
                                  const Vec3* edxOrigin)
{
    X87Stack x;
    if (type->enabled2D == 0)                     // 4C5725 cmp byte [edi+0x2d],0
        return;                                  // 4C5729 je 4C5B88

    do { // the jumps to 4C5B51 skip the rest of the body

    // ---- 4C572F-4C57AB: position = matrix * particle slot -----------------
    x.fld(m->m[1][0]);                            // 4C572F fld [ecx+0x10]
    x.fmulMem(p->f68);                            // 4C5732 fmul [esi+0x68]
    x.fld(m->m[0][0]);                            // 4C5735 fld [ecx]
    x.fmulMem(p->f64);                            // 4C5737 fmul [esi+0x64]
    x.faddp(1);                                  // 4C573A
    x.fld(m->m[2][0]);                            // 4C573C
    x.fmulMem(p->f6C);                            // 4C573F
    x.faddp(1);                                  // 4C5742
    x.fld(m->m[3][0]);                            // 4C5744
    x.fmulMem(p->f70);                            // 4C5747
    x.faddp(1);                                  // 4C574A
    float posX = x.fstp32();                      // 4C574C fstp [ebp-0x20]
    x.fld(m->m[1][1]);                            // 4C574F
    x.fmulMem(p->f68);                            // 4C5752
    x.fld(m->m[0][1]);                            // 4C5755
    x.fmulMem(p->f64);                            // 4C5758
    x.faddp(1);                                  // 4C575B
    x.fld(m->m[2][1]);                            // 4C575D
    x.fmulMem(p->f6C);                            // 4C5760
    x.faddp(1);                                  // 4C5763
    x.fld(m->m[3][1]);                            // 4C5765
    x.fmulMem(p->f70);                            // 4C5768
    x.faddp(1);                                  // 4C576B
    float posY = x.fstp32();                      // 4C576D fstp [ebp-0x1c]
    x.fld(m->m[1][2]);                            // 4C5770
    x.fmulMem(p->f68);                            // 4C5773
    x.fld(m->m[0][2]);                            // 4C5776
    x.fmulMem(p->f64);                            // 4C5779
    x.faddp(1);                                  // 4C577C
    x.fld(m->m[2][2]);                            // 4C577E
    x.fmulMem(p->f6C);                            // 4C5781
    x.faddp(1);                                  // 4C5784
    x.fld(m->m[3][2]);                            // 4C5786
    x.fmulMem(p->f70);                            // 4C578C
    x.faddp(1);                                  // 4C578F
    float posZ = x.fstp32();                      // 4C5791 fstp [ebp-0x18]
    x.fld(outPos[0]);                            // 4C5794 fld [ecx], ecx = [ebp+8]
    x.faddMem(posX);                             // 4C5796
    posX = x.fstp32();                           // 4C5799
    x.fld(posY);                                // 4C579C
    x.faddMem(outPos[1]);                        // 4C579F
    posY = x.fstp32();                           // 4C57A2
    x.fld(posZ);                                // 4C57A5
    x.faddMem(outPos[2]);                        // 4C57A8
    posZ = x.fstp32();                           // 4C57AB
    x.fld1();                                    // 4C57AE
    float posW = x.fstp32();                      // 4C57B0 fstp [ebp-0x14]

    // ---- 4C57B3-4C583E: anchor = rows matrix * vertex +0x1C vector --------
    x.fld(rows->m[1][0]);                         // 4C57B3 fld [eax+0x50]
    x.fmulMem(f20);                              // 4C57B6
    x.fld(rows->m[0][0]);                         // 4C57B9
    x.fmulMem(f1C);                              // 4C57BC
    x.faddp(1);                                  // 4C57BF
    x.fld(rows->m[2][0]);                         // 4C57C1
    x.fmulMem(f24);                              // 4C57C4
    x.faddp(1);                                  // 4C57C7
    x.fld(rows->m[3][0]);                         // 4C57C9
    x.fmulMem(f28);                              // 4C57CC
    x.faddp(1);                                  // 4C57CF
    float anchorX = x.fstp32();                   // 4C57D1 fstp [ebp-0x30]
    x.fld(rows->m[0][1]);                         // 4C57D4 fld [eax+0x44]
    x.fmulMem(f1C);                              // 4C57D7
    x.fld(rows->m[1][1]);                         // 4C57DA
    x.fmulMem(f20);                              // 4C57DD
    x.faddp(1);                                  // 4C57E0
    x.fld(rows->m[2][1]);                         // 4C57E2
    x.fmulMem(f24);                              // 4C57E5
    x.faddp(1);                                  // 4C57E8
    x.fld(rows->m[3][1]);                         // 4C57EA
    x.fmulMem(f28);                              // 4C57ED
    x.faddp(1);                                  // 4C57F0
    float anchorY = x.fstp32();                   // 4C57F2 fstp [ebp-0x2c]
    x.fld(rows->m[0][2]);                         // 4C57F5
    x.fmulMem(f1C);                              // 4C57F8
    x.fld(rows->m[1][2]);                         // 4C57FB
    x.fmulMem(f20);                              // 4C57FE
    x.faddp(1);                                  // 4C5801
    x.fld(rows->m[2][2]);                         // 4C5803
    x.fmulMem(f24);                              // 4C5806
    x.faddp(1);                                  // 4C5809
    x.fld(rows->m[3][2]);                         // 4C580B
    x.fmulMem(f28);                              // 4C580E
    x.faddp(1);                                  // 4C5811
    float anchorZ = x.fstp32();                   // 4C581A fstp [ebp-0x28]
    x.fld(rows->m[0][3]);                         // 4C581D fld [eax+0x4c]
    x.fmulMem(f1C);                              // 4C5820
    x.fld(rows->m[1][3]);                         // 4C5823
    x.fmulMem(f20);                              // 4C5826
    x.faddp(1);                                  // 4C5829
    x.fld(rows->m[2][3]);                         // 4C582B
    x.fmulMem(f24);                              // 4C582E
    x.faddp(1);                                  // 4C5831
    x.fld(rows->m[3][3]);                         // 4C5833
    x.fmulMem(f28);                              // 4C5839
    x.faddp(1);                                  // 4C583C
    x.fstp32();                                  // 4C583E fstp [ebp-0x24] (never read)

    // ---- 4C5841-4C5859: position += vertex translation -------------------
    x.fld(f2C);                                  // 4C5841
    x.faddMem(posX);                             // 4C5844
    posX = x.fstp32();                           // 4C5847
    x.fld(posY);                                 // 4C584A
    x.faddMem(f30);                              // 4C584D
    posY = x.fstp32();                           // 4C5850
    x.fld(posZ);                                 // 4C5853
    x.faddMem(f34);                              // 4C5856
    posZ = x.fstp32();                           // 4C5859

    // ---- 4C585C: squared distance from the anchor line -------------------
    // ECX = &anchor, EAX = &vertex +0x0C, &position pushed; EDX is an incoming
    // register the body never writes (argument assignment NOT established).
    float distSq = PointLineDistanceSq(
        reinterpret_cast<const Vec3*>(&anchorX),
        reinterpret_cast<const Vec3*>(&posX), edxOrigin); // 4C585C
    x.fld(distSq);                               // 4C5867 fld [ebp-8]
    x.fldst(0);                                  // 4C586A
    x.fldz();                                    // 4C586C
    x.fldst(0);                                  // 4C586E
    x.fucomp(2);                                 // 4C5870
    std::uint32_t status = x.fnstsw();            // 4C5872
    x.fstp(1);                                   // 4C5874
    if (test_parity(status, 0x44)) {              // 4C5876/79 jnp -> 4C5B4D
        x.fstp(1);                               // 4C5B4D
        x.fstp(0);                               // 4C5B4F
        break;                               // 4C5B51
    }
    if (type->sel90 != 0) {                       // 4C587F
        x.fld(f08);                              // 4C5888
        x.fmulSt0(0);                            // 4C588B
        x.fcomp(2);                              // 4C588D
        status = x.fnstsw();                     // 4C588F
        x.fstp(1);                               // 4C5891
        if ((status >> 8) & 0x41) {               // 4C5893/96 jne -> 4C5B4F
            x.fstp(0);                           // 4C5B4F
            break;                           // 4C5B51
        }
    } else {
        x.fstp(1);                               // 4C589E
    }

    // ---- 4C58A0-4C5900: angle block (the leftover zero is the input) ------
    if (type->flag7D != 0) {                      // 4C58A0
        if (type->mode78 == 0) {                  // 4C58A6
            x.fld(type->f80);                    // 4C58AC
            x.faddMem(f04);                      // 4C58B2
            x.faddMem(f00);                      // 4C58B5
            f00 = x.fstp32();                    // 4C58B7
        } else if (type->mode78 == 1) {           // 4C58B9
            float t = x.fstp32();                // 4C58C6 fstp [esp]
            x.fld(vfx_curve_eval(type->curve84, t)); // 4C58C9 call 0x4C3FD0
            x.faddMem(f04);                      // 4C58CE
            x.faddMem(f00);                      // 4C58D1
            f00 = x.fstp32();                    // 4C58FE fstp [ebx]
            x.fldz();                            // 4C5900
        }
    } else {
        if (type->mode78 == 0) {                  // 4C58D5
            x.fld(type->f80);                    // 4C58DB
            x.faddMem(f04);                      // 4C58E1
            f00 = x.fstp32();                    // 4C58E4
        } else if (type->mode78 == 1) {           // 4C58E6
            float t = x.fstp32();                // 4C58F3 fstp [esp]
            x.fld(vfx_curve_eval(type->curve84, t)); // 4C58F6 call 0x4C3FD0
            x.faddMem(f04);                      // 4C58FB
            f00 = x.fstp32();                    // 4C58FE fstp [ebx]
            x.fldz();                            // 4C5900
        }
    }

    // ---- 4C5902: copy the transform record when +0x5C == 1 ---------------
    if (type->sel5C == 1) {                       // 4C5902/06
        float value = x.fstp32();                // 4C590C fstp [esp]
        QuadFloats* q = render_object_helper_004D4490(type->rec70, value); // 4C5912
        f0C = q->v0;                             // 4C591C
        f10 = q->v1;                             // 4C5922
        f14 = q->v2;                             // 4C5928
        f18 = q->v3;                             // 4C592E
    } else {
        x.fstp(0);                               // 4C5933
    }
    if (billboard_vertex_probe_004BEA30(&f0C) != 0) // 4C5935/38/3D/3F
        break;                               // 4C5B51

    // ---- 4C5945-4C59ED: fade clamp ---------------------------------------
    x.fld(type->f8C);                            // 4C5945
    x.fldz();                                    // 4C594B
    x.fldst(0);                                  // 4C594D
    x.fucomp(2);                                 // 4C594F
    status = x.fnstsw();                         // 4C5951
    x.fstp(1);                                   // 4C5953
    if (!test_parity(status, 0x44)) {             // 4C5955/58 jnp -> 4C59EF
        x.fstp(0);                               // 4C595E
        x.fld(f00);                              // 4C5961
        x.fcompMem(g_fadeThreshold);             // 4C5963 fcomp qword [0xA176A0]
        status = x.fnstsw();                     // 4C5969
        x.fld(distSq);                           // 4C596B
        float arg = x.fstp32();                  // 4C596E fstp [esp]
        float len = VectorLength(arg);           // 4C5976 / 4C59AD
        x.fld(len);                              // the float return in st(0)
        x.fmulMem(type->f8C);                    // 4C597B / 4C59B2
        float denom = x.fstp32();                // 4C5981 / 4C59B8
        x.fld(denom);                           // 4C5984 / 4C59BB
        x.fld1();                               // 4C5987 / 4C59BE
        x.fdivrp(1);                            // 4C5989 / 4C59C0
        float inv = x.fstp32();                  // 4C598B / 4C59C2
        x.fld(inv);                             // 4C598E / 4C59C5
        x.fmulMem(f00);                         // 4C5991 / 4C59C8
        float scaled = x.fstp32();               // 4C5993 / 4C59CA
        x.fld(scaled);                          // 4C5996 / 4C59CD
        float v = x.fstp32();                    // 4C5999 / 4C59D0 fstp [esp]
        float clamped;
        if (((status >> 8) & 0x41) == 0)         // 4C5971/74 jne -> 4C59AD
            clamped = MinFloat(g_fadeClampMax, v);          // 4C59A6
        else
            clamped = fpu_sub_f32_004C2070(g_fadeClampMin, v); // 4C59DD
        x.fld(clamped);                         // the float return in st(0)
        float back = x.fstp32();                 // 4C59E2 fstp [ebp-8]
        x.fld(back);                            // 4C59E8
        f00 = x.fstp32();                       // 4C59EB
        x.fldz();                               // 4C59ED
    }

    // ---- 4C59EF-4C5A16: +0x7C selects the +0x04 normalisation ------------
    x.fld1();                                    // 4C59F3
    float factor = x.fstp32();                    // 4C59F5 fstp [ebp-8]
    if (type->flag7C != 0) {                      // 4C59F8 je 4C5A16
        x.fld(p->f04);                           // 4C59FA fld [esi+4]
        x.fldst(1);                              // 4C59FD
        x.fucompp();                             // 4C59FF
        status = x.fnstsw();                     // 4C5A01
        if (test_parity(status, 0x44)) {          // 4C5A03/06 jnp -> 4C5A11
            factor = x.fstp32();                 // 4C5A11 (the +0.0 left above)
        } else {
            x.fstp(0);                           // 4C5A08
            x.fld(p->f04);                       // 4C5A0A
            x.fld1();                            // 4C5A0D
            x.fdivrp(1);                         // 4C5A0F
            factor = x.fstp32();                 // 4C5A11
        }
    } else {
        x.fstp(0);                               // 4C5A16
    }

    // ---- 4C5A18-4C5A85: angle, basis, delta -------------------------------
    x.fld(f00);                                  // 4C5A18
    x.fmulMem(factor);                           // 4C5A20
    x.fmulMem(scaleSrc->f18);                    // 4C5A23 [ebp+0x14]+0x18
    float angle = x.fstp32();                     // 4C5A26
    Matrix4 basis;
    build_billboard_basis_00898D00(&basis);       // 4C5A29 call 0x898D00 (ECX = &basis)
    x.fld(angle);                                // 4C5A31
    float savedPos[4] = {posX, posY, posZ, posW}; // 4C5A3A/4D/50/53
    BuildAxisAngleRotation(reinterpret_cast<Matrix4x3*>(&basis),
                           reinterpret_cast<const Vec3*>(&f0C), angle); // 4C5A56
    x.fld(posX);                                 // 4C5A5B
    x.fld(anchorX);                              // 4C5A5E
    x.fldst(0);                                  // 4C5A61
    x.fsubp(2);                                  // 4C5A63 st(2) = st(2) - st(0)
    x.fxch(1);                                   // 4C5A65 (missing from the lift)
    posX = x.fstp32();                           // 4C5A67
    x.fld(posY);                                 // 4C5A6A
    x.fld(anchorY);                              // 4C5A6D
    x.fldst(0);                                  // 4C5A70
    x.fsubp(2);                                  // 4C5A72
    x.fxch(1);                                   // 4C5A74 (missing from the lift)
    posY = x.fstp32();                           // 4C5A76
    x.fld(posZ);                                 // 4C5A79
    x.fld(anchorZ);                              // 4C5A7C
    x.fldst(0);                                  // 4C5A7F
    x.fsubp(2);                                  // 4C5A81
    x.fxch(1);                                   // 4C5A83 (missing from the lift)
    posZ = x.fstp32();                           // 4C5A85

    // ---- 4C5A88-4C5AEC: basis * delta + anchor ---------------------------
    x.fld(posX);                                 // 4C5A88
    float savedX = x.fst32();                     // 4C5A8B fst [ebp-0xc]
    x.fld(posY);                                 // 4C5A8E
    float savedY = x.fst32();                     // 4C5A91 fst [ebp-0x10]
    x.fld(basis.m[1][0]);                         // 4C6257 fld [ebp-0x74]
    x.fmulSt0(1);                                // 4C625A fmul st(1)
    x.fld(basis.m[0][0]);                         // 4C625C fld [ebp-0x84]
    x.fmulp(3);                                  // 4C6262
    x.faddp(2);                                  // 4C6264
    x.fld(basis.m[2][0]);                         // 4C5AA3 fld [ebp-0x64]
    x.fld(posZ);                                 // 4C5AA6
    x.fldst(0);                                  // 4C5AA9
    x.fmulp(2);                                  // 4C5AAB
    x.fxch(3);                                   // 4C5AAD (missing from the lift)
    x.faddp(1);                                  // 4C5AAF
    x.faddMem(basis.m[3][0]);                     // 4C5AB1 fadd [ebp-0x54]
    posX = x.fstp32();                           // 4C5AB4
    x.fmulMem(basis.m[1][1]);                     // 4C5AB7 fmul [ebp-0x70]
    x.fld(basis.m[0][1]);                        // 4C5ABA fld [ebp-0x80]
    x.fld(savedX);                               // 4C5ABD fld [ebp-0xc]
    x.fldst(0);                                  // 4C5AC0
    x.fmulp(2);                                  // 4C5AC2
    x.fxch(2);                                   // 4C5AC4 (missing from the lift)
    x.faddp(1);                                  // 4C5AC6
    x.fld(basis.m[2][1]);                         // 4C5AC8 fld [ebp-0x60]
    x.fmulSt0(3);                                // 4C5ACB fmul st(3)
    x.faddp(1);                                  // 4C5ACD
    x.faddMem(basis.m[3][1]);                     // 4C5ACF fadd [ebp-0x50]
    posY = x.fstp32();                           // 4C5AD2
    x.fld(basis.m[1][2]);                         // 4C5AD5 fld [ebp-0x6c]
    x.fmulMem(savedY);                           // 4C5AD8 fmul [ebp-0x10]
    x.fld(basis.m[0][2]);                         // 4C5ADB fld [ebp-0x7c]
    x.fmulp(2);                                  // 4C5ADE
    x.faddp(1);                                  // 4C5AE0
    x.fld(basis.m[2][2]);                         // 4C5AE2 fld [ebp-0x5c]
    x.fmulp(2);                                  // 4C5AE5
    x.faddp(1);                                  // 4C5AE7
    x.faddMem(basis.m[3][2]);                     // 4C5AE9 fadd [ebp-0x4c]
    posZ = x.fstp32();                           // 4C5AEC
    x.fld(posX);                                 // 4C5AEF
    x.faddp(3);                                  // 4C5AF2
    x.fxch(2);                                   // 4C5AF4 (missing from the lift)
    posX = x.fstp32();                           // 4C5AF6
    x.faddMem(posY);                             // 4C5AF9
    posY = x.fstp32();                           // 4C5B02
    x.faddMem(posZ);                             // 4C5B05
    posZ = x.fstp32();                           // 4C5B08

    // ---- 4C5B0B-4C5B48: write the rotation offset and scale --------------
    x.fld(posX);                                 // 4C5B0B
    x.fsubMem(savedPos[0]);                      // 4C5B0E fsub [ebp-0x40]
    f3C = x.fstp32();                             // 4C5B11
    x.fld(posY);                                 // 4C5B13
    x.fsubMem(savedPos[1]);                      // 4C5B16
    f40 = x.fstp32();                             // 4C5B19
    x.fld(posZ);                                 // 4C5B1C
    x.fsubMem(savedPos[2]);                      // 4C5B1F
    f44 = x.fstp32();                             // 4C5B22
    if (type->flag7D != 0) {                      // 4C5B25 (edx = [ebp+0x10])
        vec3_normalize(&f3C);                     // 4C5B2B call 0x4BE280 (ESI = &f3C)
        x.fld(f3C);                              // 4C5B30
        x.fld(factor);                           // 4C5B32
        x.fldst(0);                              // 4C5B35
        x.fmulp(2);                              // 4C5B37
        x.fxch(1);                               // 4C5B39 (missing from the lift)
        f3C = x.fstp32();                        // 4C5B3B
        x.fld(f40);                              // 4C5B3D
        x.fmulSt0(1);                            // 4C5B40 fmul st(1)
        f40 = x.fstp32();                        // 4C5B42
        x.fmulMem(f44);                          // 4C5B45
        f44 = x.fstp32();                        // 4C5B48
    }

} while (0);

    // ---- 4C5B51-4C5B85: fold the vertex translation into the position ----
    x.fld(f2C);                                  // 4C5B51
    x.faddMem(f3C);                              // 4C5B57
    f2C = x.fstp32();                             // 4C5B5A
    x.fld(f40);                                  // 4C5B5D
    x.faddMem(f30);                              // 4C5B60
    f30 = x.fstp32();                             // 4C5B63
    x.fld(f44);                                  // 4C5B66
    x.faddMem(f34);                              // 4C5B69
    f34 = x.fstp32();                             // 4C5B6C
    x.fld(outPos[0]);                            // 4C5B6F
    x.faddMem(f2C);                              // 4C5B71
    outPos[0] = x.fstp32();                       // 4C5B74
    x.fld(f30);                                  // 4C5B76 (operand order)
    x.faddMem(outPos[1]);                        // 4C5B79
    outPos[1] = x.fstp32();                       // 4C5B7C
    x.fld(f34);                                  // 4C5B7F
    x.faddMem(outPos[2]);                        // 4C5B82
    outPos[2] = x.fstp32();                       // 4C5B85
}
}
