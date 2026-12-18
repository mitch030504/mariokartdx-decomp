// B12-render continuation 10: 004D8830 (vfx_particle_billboard_update_c),
// the reference instantiation of the particle billboard update template.
//
// The x87 chain is transcribed one instruction at a time through X87Stack
// (X87Stack.h) with every operand form read from the PE disassembly, never
// from the lift's flat _fpN model (the only differences to 004D7DE0
// are the two swapped fadd operands at 4D7F2C/4D7F35): the lift drops the `fxch st(2)` at
// 4D81E0 and the `fxch st(1)` at 4D8225, and it prints the D8 C9/D8 CB forms
// (`fmul st(0),st(i)`) as if they wrote st(i).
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
// @lift 004D8830
// @this ebx
// @class render::BillboardVertexQuad
// @extra 0x0   (f00 is read/written through [ebx] with no +0xNN displacement)
// @branches 16
// @indirect 0
// @cc custom (matrix ECX, rows EAX, incoming EDX this body never writes;
//      vertex EBX = [ebp+0xC], type EDI = [ebp+0x10], scale [ebp+0x14],
//      particle ESI = [ebp+0x18], position out [ebp+8]; ret)
//
// Updates one billboard vertex from one particle record. The position is the
// matrix (ECX) times the particle slot (+0x78..+0x84) plus the outgoing
// position; the anchor is the rows matrix (EAX) times the vertex +0x1C
// vector. A point-line distance decides whether the angle block runs; the
// angle comes from the type's +0x80 field or its +0x84 curve and rotates the
// vertex +0x0C axis into a basis (0x00898D00 + 0x008995E0), which reorients
// the position delta; the result is normalised and scaled into +0x3C and the
// vertex translation is folded into the outgoing position.
void BillboardVertexQuad::UpdateC(VfxParticleRecord* p, BillboardTypeDesc* type,
                                  float* outPos, const BillboardScaleSource* scaleSrc,
                                  const BillboardRegRows* rows, const Matrix4* m,
                                  const Vec3* edxOrigin)
{
    X87Stack x;
    if (type->enabled2D == 0)                     // 4D7DF5 cmp byte [edi+0x2d],0
        return;                                  // 4D7DF9 je 4D8272

    do { // the jumps to 4D823B skip the rest of the body

    // ---- 4D7DFF-4D7E73: position = matrix * particle slot -----------------
    x.fld(m->m[1][0]);                            // 4D7DFF fld [ecx+0x10]
    x.fmulMem(p->f7C);                            // 4D7E02 fmul [esi+0x7c]
    x.fld(m->m[0][0]);                            // 4D7E05 fld [ecx]
    x.fmulMem(p->f78);                            // 4D7E07
    x.faddp(1);                                  // 4D7E0A
    x.fld(m->m[2][0]);                            // 4D7E0C
    x.fmulMem(p->f80);                            // 4D7E0F
    x.faddp(1);                                  // 4D7E15
    x.fld(m->m[3][0]);                            // 4D7E17
    x.fmulMem(p->f84);                            // 4D7E1A
    x.faddp(1);                                  // 4D7E20
    float posX = x.fstp32();                      // 4D7E22 fstp [ebp-0x24]
    x.fld(m->m[1][1]);                            // 4D7E25
    x.fmulMem(p->f7C);                            // 4D7E28
    x.fld(m->m[0][1]);                            // 4D7E2B
    x.fmulMem(p->f78);                            // 4D7E2E
    x.faddp(1);                                  // 4D7E31
    x.fld(m->m[2][1]);                            // 4D7E33
    x.fmulMem(p->f80);                            // 4D7E36
    x.faddp(1);                                  // 4D7E3C
    x.fld(m->m[3][1]);                            // 4D7E3E
    x.fmulMem(p->f84);                            // 4D7E41
    x.faddp(1);                                  // 4D7E47
    float posY = x.fstp32();                      // 4D7E49 fstp [ebp-0x20]
    x.fld(m->m[1][2]);                            // 4D7E4C
    x.fmulMem(p->f7C);                            // 4D7E4F
    x.fld(m->m[0][2]);                            // 4D7E52
    x.fmulMem(p->f78);                            // 4D7E55
    x.faddp(1);                                  // 4D7E58
    x.fld(m->m[2][2]);                            // 4D7E5A
    x.fmulMem(p->f80);                            // 4D7E5D
    x.faddp(1);                                  // 4D7E63
    x.fld(m->m[3][2]);                            // 4D7E65
    x.fmulMem(p->f84);                            // 4D7E6B
    x.faddp(1);                                  // 4D7E71
    float posZ = x.fstp32();                      // 4D7E73 fstp [ebp-0x1c]
    x.fld(outPos[0]);                            // 4D7E76 fld [ecx], ecx = [ebp+8]
    x.faddMem(posX);                             // 4D7E78
    posX = x.fstp32();                           // 4D7E7B
    x.fld(posY);                                // 4D7E7E
    x.faddMem(outPos[1]);                        // 4D7E81
    posY = x.fstp32();                           // 4D7E84
    x.fld(posZ);                                // 4D7E87
    x.faddMem(outPos[2]);                        // 4D7E8A
    posZ = x.fstp32();                           // 4D7E8D
    x.fld1();                                    // 4D7E90
    float posW = x.fstp32();                      // 4D7E92 fstp [ebp-0x18]

    // ---- 4D7E95-4D7F20: anchor = rows matrix * vertex +0x1C vector --------
    x.fld(rows->m[1][0]);                         // 4D7E95 fld [eax+0x50]
    x.fmulMem(f20);                              // 4D7E98 fmul [ebx+0x20]
    x.fld(rows->m[0][0]);                         // 4D7E9B
    x.fmulMem(f1C);                              // 4D7E9E
    x.faddp(1);                                  // 4D7EA1
    x.fld(rows->m[2][0]);                         // 4D7EA3
    x.fmulMem(f24);                              // 4D7EA6
    x.faddp(1);                                  // 4D7EA9
    x.fld(rows->m[3][0]);                         // 4D7EAB
    x.fmulMem(f28);                              // 4D7EAE
    x.faddp(1);                                  // 4D7EB1
    float anchorX = x.fstp32();                   // 4D7EB3 fstp [ebp-0x34]
    x.fld(rows->m[0][1]);                         // 4D7EB6 fld [eax+0x44]
    x.fmulMem(f1C);                              // 4D7EB9
    x.fld(rows->m[1][1]);                         // 4D7EBC fld [eax+0x54]
    x.fmulMem(f20);                              // 4D7EBF
    x.faddp(1);                                  // 4D7EC2
    x.fld(rows->m[2][1]);                         // 4D7EC4
    x.fmulMem(f24);                              // 4D7EC7
    x.faddp(1);                                  // 4D7ECA
    x.fld(rows->m[3][1]);                         // 4D7ECC
    x.fmulMem(f28);                              // 4D7ECF
    x.faddp(1);                                  // 4D7ED2
    float anchorY = x.fstp32();                   // 4D7ED4 fstp [ebp-0x30]
    x.fld(rows->m[0][2]);                         // 4D7ED7 fld [eax+0x48]
    x.fmulMem(f1C);                              // 4D7EDA
    x.fld(rows->m[1][2]);                         // 4D7EDD fld [eax+0x58]
    x.fmulMem(f20);                              // 4D7EE0
    x.faddp(1);                                  // 4D7EE3
    x.fld(rows->m[2][2]);                         // 4D7EE5
    x.fmulMem(f24);                              // 4D7EE8
    x.faddp(1);                                  // 4D7EEB
    x.fld(rows->m[3][2]);                         // 4D7EED
    x.fmulMem(f28);                              // 4D7EF0
    x.faddp(1);                                  // 4D7EFA
    float anchorZ = x.fstp32();                   // 4D7EFC fstp [ebp-0x2c]
    x.fld(rows->m[0][3]);                         // 4D7EFF fld [eax+0x4c]
    x.fmulMem(f1C);                              // 4D7F02
    x.fld(rows->m[1][3]);                         // 4D7F05 fld [eax+0x5c]
    x.fmulMem(f20);                              // 4D7F08
    x.faddp(1);                                  // 4D7F0B
    x.fld(rows->m[2][3]);                         // 4D7F0D
    x.fmulMem(f24);                              // 4D7F10
    x.faddp(1);                                  // 4D7F13
    x.fld(rows->m[3][3]);                         // 4D7F15
    x.fmulMem(f28);                              // 4D7F1B
    x.faddp(1);                                  // 4D7F1E
    x.fstp32();                                  // 4D7F20 fstp [ebp-0x28] (never read)

    // ---- 4D7F23-4D7F3B: position += vertex translation -------------------
    x.fld(f2C);                                  // 4D7F23
    x.faddMem(posX);                             // 4D7F26
    posX = x.fstp32();                           // 4D7F29
    x.fld(f30);                                  // 4D7F2C (operand order differs from 004D7DE0)
    x.faddMem(posY);                             // 4D7F2F
    posY = x.fstp32();                           // 4D7F32
    x.fld(f34);                                  // 4D7F35 (operand order differs from 004D7DE0)
    x.faddMem(posZ);                             // 4D7F38
    posZ = x.fstp32();                           // 4D7F3B

    // ---- 4D7F3E: squared distance from the anchor line -------------------
    // ECX = &anchor, EAX = &vertex +0x0C, &position pushed; EDX is an incoming
    // register the body never writes, so the exact argument assignment of
    // 0x004BF4A0 at this call site is NOT established.
    float distSq = PointLineDistanceSq(
        reinterpret_cast<const Vec3*>(&anchorX),
        reinterpret_cast<const Vec3*>(&posX), edxOrigin); // 4D7F3E
    x.fld(distSq);                               // 4D7F49 fld [ebp-8]
    x.fldst(0);                                  // 4D7F4C
    x.fldz();                                    // 4D7F4E
    x.fucompp();                                 // 4D7F50
    std::uint32_t status = x.fnstsw();            // 4D7F52
    if (test_parity(status, 0x44)) {              // 4D7F54/57 jnp -> 4D8239
        x.fstp(0);                               // 4D8239
        break;                               // 4D823B
    }
    if (type->sel90 != 0) {                       // 4D7F5D cmp [edi+0x90],0
        x.fld(f08);                              // 4D7F66
        x.fmulSt0(0);                            // 4D7F69 fmul st(0),st(0)
        x.fcompp();                              // 4D7F6B
        status = x.fnstsw();                     // 4D7F6D
        if ((status >> 8) & 0x41)                 // 4D7F6F/72 jne -> 4D823B
            break;
    } else {
        x.fstp(0);                               // 4D7F7A
    }

    // ---- 4D7F7C-4D8102: angle block ---------------------------------------
    x.fld(p->f08);                               // 4D7F80 fld [esi+8]
    x.fld1();                                    // 4D7F83
    x.fsubrp(1);                                 // 4D7F85 st(1) = st(0) - st(1)
    float angleT = x.fstp32();                    // 4D7F87 fstp [ebp-0x14]
    x.fld(angleT);                               // 4D7F8A
    if (type->flag7D != 0) {                      // 4D7F7C/8D je 4D7FC0
        if (type->mode78 == 0) {                  // 4D7F8F
            x.fld(type->f80);                    // 4D7F95
            x.faddMem(f04);                      // 4D7F9B
            x.faddMem(f00);                      // 4D7F9E
            f00 = x.fstp32();                    // 4D7FA0
            x.fstp(0);                           // 4D7FED
        } else if (type->mode78 == 1) {           // 4D7FA2
            float t = x.fstp32();                // 4D7FAF fstp [esp]
            x.fld(vfx_curve_eval(type->curve84, t)); // 4D7FB2 call 0x4C3FD0
            x.faddMem(f04);                      // 4D7FB7
            x.faddMem(f00);                      // 4D7FBA
            f00 = x.fstp32();                    // 4D7FBC
        } else {
            x.fstp(0);                           // 4D7FED
        }
    } else {
        if (type->mode78 == 0) {                  // 4D7FC0
            x.fld(type->f80);                    // 4D7FC6
            x.faddMem(f04);                      // 4D7FCC
            f00 = x.fstp32();                    // 4D7FCF
            x.fstp(0);                           // 4D7FED
        } else if (type->mode78 == 1) {           // 4D7FD1
            float t = x.fstp32();                // 4D7FDE fstp [esp]
            x.fld(vfx_curve_eval(type->curve84, t)); // 4D7FE1 call 0x4C3FD0
            x.faddMem(f04);                      // 4D7FE6
            f00 = x.fstp32();                    // 4D7FE9
        } else {
            x.fstp(0);                           // 4D7FED
        }
    }

    // ---- 4D7FEF: copy the transform record when +0x5C == 1 ---------------
    if (type->sel5C == 1) {                       // 4D7FEF/FF3
        x.fld(angleT);                           // 4D7FF5
        float value = x.fstp32();                 // 4D7FFC fstp [esp]
        // EDI is loaded with the hidden return buffer [ebp-0x44] before the
        // call (4D7FFF) and restored after it.
        QuadFloats* q = render_object_helper_004D4490(type->rec70, value); // 4D8002
        f0C = q->v0;                             // 4D800C
        f10 = q->v1;                             // 4D8012
        f14 = q->v2;                             // 4D8018
        f18 = q->v3;                             // 4D801E
    }
    if (billboard_vertex_probe_004BEA30(&f0C) != 0) // 4D8021/24/29/2B
        break;

    // ---- 4D8031-4D80D9: fade clamp ---------------------------------------
    x.fld(type->f8C);                            // 4D8031
    x.fldz();                                    // 4D8037
    x.fldst(0);                                  // 4D8039
    x.fucomp(2);                                 // 4D803B
    status = x.fnstsw();                         // 4D803D
    x.fstp(1);                                   // 4D803F
    if (!test_parity(status, 0x44)) {             // 4D8041/44 jnp -> 4D80DB
        x.fstp(0);                               // 4D804A
        x.fld(f00);                              // 4D804D
        x.fcompMem(g_fadeThreshold);             // 4D804F fcomp qword [0xA176A0]
        status = x.fnstsw();                     // 4D8055
        x.fld(distSq);                           // 4D8057
        float arg = x.fstp32();                  // 4D805A fstp [esp]
        float len = VectorLength(arg);           // 4D8062 / 4D8099
        x.fld(len);                              // the float return in st(0)
        x.fmulMem(type->f8C);                    // 4D8067 / 4D809E
        float denom = x.fstp32();                // 4D806D / 4D80A4
        x.fld(denom);                           // 4D8070 / 4D80A7
        x.fld1();                               // 4D8073 / 4D80AA
        x.fdivrp(1);                            // 4D8075 / 4D80AC
        float inv = x.fstp32();                  // 4D8077 / 4D80AE
        x.fld(inv);                             // 4D807A / 4D80B1
        x.fmulMem(f00);                         // 4D807D / 4D80B4
        float scaled = x.fstp32();               // 4D807F / 4D80B6
        x.fld(scaled);                          // 4D8082 / 4D80B9
        float v = x.fstp32();                    // 4D8085 / 4D80BC fstp [esp]
        float clamped;
        if (((status >> 8) & 0x41) == 0)         // 4D805D/60 jne -> 4D8099
            clamped = MinFloat(g_fadeClampMax, v);          // 4D8092
        else
            clamped = fpu_sub_f32_004C2070(g_fadeClampMin, v); // 4D80C9
        x.fld(clamped);                         // the float return in st(0)
        float back = x.fstp32();                 // 4D80CE fstp [ebp-8]
        x.fld(back);                            // 4D80D4
        f00 = x.fstp32();                       // 4D80D7
        x.fldz();                               // 4D80D9
    }

    // ---- 4D80DB-4D8102: +0x7C selects the +0x18 normalisation ------------
    x.fld1();                                    // 4D80DF
    float factor = x.fstp32();                    // 4D80E1 fstp [ebp-8]
    if (type->flag7C != 0) {                      // 4D80E4 je 4D8102
        x.fld(p->f18);                           // 4D80E6 fld [esi+0x18]
        x.fldst(1);                              // 4D80E9
        x.fucompp();                             // 4D80EB
        status = x.fnstsw();                     // 4D80ED
        if (test_parity(status, 0x44)) {          // 4D80EF/80F2 jnp -> 4D80FD
            factor = x.fstp32();                 // 4D80FD (the +0.0 left above)
        } else {
            x.fstp(0);                           // 4D80F4
            x.fld(p->f18);                       // 4D80F6
            x.fld1();                            // 4D80F9
            x.fdivrp(1);                         // 4D80FB
            factor = x.fstp32();                 // 4D80FD
        }
    } else {
        x.fstp(0);                               // 4D8102
    }

    // ---- 4D8104-4D8171: angle, basis, delta -------------------------------
    x.fld(f00);                                  // 4D8104
    x.fmulMem(factor);                           // 4D810C
    x.fmulMem(scaleSrc->f18);                            // 4D810F [ebp+0x14]
    float angle = x.fstp32();                     // 4D8112
    Matrix4 basis;
    build_billboard_basis_00898D00(&basis);       // 4D8115 call 0x898D00 (ECX = &basis)
    x.fld(angle);                                // 4D811D
    float savedPos[4] = {posX, posY, posZ, posW}; // 4D8126/39/3C/3F
    BuildAxisAngleRotation(reinterpret_cast<Matrix4x3*>(&basis),
                           reinterpret_cast<const Vec3*>(&f0C), angle); // 4D8142
    x.fld(posX);                                 // 4D8147
    x.fld(anchorX);                              // 4D814A
    x.fldst(0);                                  // 4D814D
    x.fsubp(2);                                  // 4D814F st(2) = st(2) - st(0)
    x.fxch(1);                                   // 4D8151 (missing from the lift)
    posX = x.fstp32();                           // 4D8153
    x.fld(posY);                                 // 4D8156
    x.fld(anchorY);                              // 4D8159
    x.fldst(0);                                  // 4D815C
    x.fsubp(2);                                  // 4D815E
    x.fxch(1);                                   // 4D8160 (missing from the lift)
    posY = x.fstp32();                           // 4D8162
    x.fld(posZ);                                 // 4D8165
    x.fld(anchorZ);                              // 4D8168
    x.fldst(0);                                  // 4D816B
    x.fsubp(2);                                  // 4D816D
    x.fxch(1);                                   // 4D816F (missing from the lift)
    posZ = x.fstp32();                           // 4D8171

    // ---- 4D8174-4D81F4: basis * delta + anchor ---------------------------
    x.fld(posX);                                 // 4D8174
    float savedX = x.fst32();                     // 4D8177 fst [ebp-0xc]
    x.fld(posY);                                 // 4D817A
    float savedY = x.fst32();                     // 4D817D fst [ebp-0x10]
    x.fld(basis.m[1][0]);                         // 4D8180 fld [ebp-0x74]
    x.fmulSt0(1);                                // 4D8183 fmul st(1)
    x.fld(basis.m[0][0]);                         // 4D8185 fld [ebp-0x84]
    x.fmulp(3);                                  // 4D818B
    x.faddp(2);                                  // 4D818D
    x.fld(basis.m[2][0]);                         // 4D818F fld [ebp-0x64]
    x.fld(posZ);                                 // 4D8192
    x.fldst(0);                                  // 4D8195
    x.fmulp(2);                                  // 4D8197
    x.fxch(3);                                   // 4D8199 (missing from the lift)
    x.faddp(1);                                  // 4D819B
    x.faddMem(basis.m[3][0]);                     // 4D819D fadd [ebp-0x54]
    posX = x.fstp32();                           // 4D81A0
    x.fmulMem(basis.m[1][1]);                     // 4D81A3 fmul [ebp-0x70]
    x.fld(basis.m[0][1]);                        // 4D81A6 fld [ebp-0x80]
    x.fld(savedX);                               // 4D81A9 fld [ebp-0xc]
    x.fldst(0);                                  // 4D81AC
    x.fmulp(2);                                  // 4D81AE
    x.fxch(2);                                   // 4D81B0 (missing from the lift)
    x.faddp(1);                                  // 4D81B2
    x.fld(basis.m[2][1]);                         // 4D81B4 fld [ebp-0x60]
    x.fmulSt0(3);                                // 4D81B7 fmul st(3)
    x.faddp(1);                                  // 4D81B9
    x.faddMem(basis.m[3][1]);                     // 4D81BB fadd [ebp-0x50]
    posY = x.fstp32();                           // 4D81BE
    x.fld(basis.m[1][2]);                         // 4D81C1 fld [ebp-0x6c]
    x.fmulMem(savedY);                           // 4D81C4 fmul [ebp-0x10]
    x.fld(basis.m[0][2]);                         // 4D81C7 fld [ebp-0x7c]
    x.fmulp(2);                                  // 4D81CA
    x.faddp(1);                                  // 4D81CC
    x.fld(basis.m[2][2]);                         // 4D81CE fld [ebp-0x5c]
    x.fmulp(2);                                  // 4D81D1
    x.faddp(1);                                  // 4D81D3
    x.faddMem(basis.m[3][2]);                     // 4D81D5 fadd [ebp-0x4c]
    posZ = x.fstp32();                           // 4D81D8
    x.fld(posX);                                 // 4D81DB
    x.faddp(3);                                  // 4D81DE
    x.fxch(2);                                   // 4D81E0 (missing from the lift)
    posX = x.fstp32();                           // 4D81E2
    x.faddMem(posY);                             // 4D81E5
    posY = x.fstp32();                           // 4D81EE
    x.faddMem(posZ);                             // 4D81F1
    posZ = x.fstp32();                           // 4D81F4

    // ---- 4D81F7-4D8234: write the rotation offset and scale --------------
    x.fld(posX);                                 // 4D81F7
    x.fsubMem(savedPos[0]);                      // 4D81FA fsub [ebp-0x44]
    f3C = x.fstp32();                             // 4D81FD
    x.fld(posY);                                 // 4D81FF
    x.fsubMem(savedPos[1]);                      // 4D8202
    f40 = x.fstp32();                             // 4D8205
    x.fld(posZ);                                 // 4D8208
    x.fsubMem(savedPos[2]);                      // 4D820B
    f44 = x.fstp32();                             // 4D820E
    if (type->flag7D != 0) {                      // 4D8211 (edx = [ebp+0x10])
        vec3_normalize(&f3C);                     // 4D8217 call 0x4BE280 (ESI = &f3C)
        x.fld(f3C);                              // 4D821C
        x.fld(factor);                           // 4D821E
        x.fldst(0);                              // 4D8221
        x.fmulp(2);                              // 4D8223
        x.fxch(1);                               // 4D8225 (missing from the lift)
        f3C = x.fstp32();                        // 4D8227
        x.fld(f40);                              // 4D8229
        x.fmulSt0(1);                            // 4D822C fmul st(1)
        f40 = x.fstp32();                        // 4D822E
        x.fmulMem(f44);                          // 4D8231
        f44 = x.fstp32();                        // 4D8234
    }

} while (0);

    // ---- 4D823B-4D826F: fold the vertex translation into the position ----
    x.fld(f2C);                                  // 4D823B
    x.faddMem(f3C);                              // 4D8241
    f2C = x.fstp32();                             // 4D8244
    x.fld(f40);                                  // 4D8247
    x.faddMem(f30);                              // 4D824A
    f30 = x.fstp32();                             // 4D824D
    x.fld(f44);                                  // 4D8250
    x.faddMem(f34);                              // 4D8253
    f34 = x.fstp32();                             // 4D8256
    x.fld(outPos[0]);                            // 4D8259
    x.faddMem(f2C);                              // 4D825B
    outPos[0] = x.fstp32();                       // 4D825E
    x.fld(f30);                                  // 4D8260
    x.faddMem(outPos[1]);                        // 4D8263
    outPos[1] = x.fstp32();                       // 4D8266
    x.fld(f34);                                  // 4D8269
    x.faddMem(outPos[2]);                        // 4D826C
    outPos[2] = x.fstp32();                       // 4D826F
}
}
