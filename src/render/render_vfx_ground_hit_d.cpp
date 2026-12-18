// B12-render continuation 15: VFX ground-hit query D 0x005C8670.
//
// Third sibling of the ground-hit query family (005CB050, 005CB780): the same
// per-record loop - compare the record's +0x10C..+0x118 against the persistent
// x87 triple, fill the vertex matrix, transform the position, test it against
// +0xFC..+0x108, normalize the hit vector, build a basis, project it and run
// the axis-angle matrix + geometry query - followed by the colour lanes and the
// lane stores.  Two loop copies share the body: the default copy (kind294 not
// 4/5, record in EDI, lane cursor in EBX) and the kind294 4/5 copy (record in
// EBX, lane cursor in ECX, cursor in ESI).  The second copy is the one that
// inlines the three optional column rotations; the first calls the mode
// dispatch helper instead.
//
// Every x87 instruction of the PE body is transcribed through X87Stack
// (X87Stack.h), keyed by the PE opcode byte (tools/draft_005C8670.txt is the
// authority for operand forms).  The lift's flat _fpN model renumbers after
// every pop, so its operand indices are not read; the D8/DC/DE register forms
// follow the opcode bytes (fsubSt0, fmulSt0, fsubp, fsubrp, fmulp).
#include <cstdint>
#include "mkdx/render/RenderGlobals.h"
#include "mkdx/render/VfxCurve.h"
#include "mkdx/render/VfxKernel.h"
#include "mkdx/render/X87Stack.h"
namespace render {
// In-batch helpers (MAPPING.tsv).
void RotateMatrixColumns01(float angle); // 0x008990F0
void RotateOrientationPairs(float angle); // 0x00898F90
void RotateMatrixColumns02(float angle); // 0x00899040
// out in EDI, axis in ESI, angle on the stack; returns a pointer in EAX.
void* BuildAxisAngleRotation(float* out, const float* axis, float angle); // 0x008995E0
void MultiplyMatrix3x3(float* self, float* inout); // 0x008992E0 (self ECX, inout EAX)
// Matrix in ESI; the three angles are the stack arguments.
void vfx_mode_dispatch(float a0, float a1, float a2); // 0x00899210
// Vector in ESI; two stack words (the angle) follow.
void vfx_ground_hit_dispatch(const float* vec, float a, float b); // 0x00899400
// Out-of-batch helpers (tools/externals.tsv).
float* vec3_normalize(float* v);        // 0x004BE280 (returns its argument)
void geometry_query_leaf(void* a, void* b); // 0x00899460
float AcosThunk(float value);           // 0x008F1BD6: CRT acos thunk (st(0) in/out)
float AngleDeltaWrap(float a, float b, float scale); // 0x004C1FC0
extern float g_float_992668; // 0x00992668
// PF after `test ah, <mask>`, as jp/jnp read it.
static bool test_parity(std::uint32_t status, std::uint32_t mask)
{
    return even_parity((status >> 8) & mask);
}
// @lift 005C8670
// @this none (all arguments on the stack)
// @class render::VfxTypeUpdateRecord
// @extra 0x0 (rec->p00: `rd32((_r_edi))` has no displacement), 0x14 (fild dword
//      [edi+0x14], which the checker does not count)
// @branches 33
// @indirect 0
// @cc ret 0x1C (seven stack arguments) - records [ebp+8], count [ebp+0xC],
//      indices [ebp+0x10], context [ebp+0x14], params [ebp+0x18], output vertex
//      cursor [ebp+0x1C]; [ebp+0x20] is never read; the advanced cursor is
//      returned in EAX
//
// Name from tools/remaining.tsv (vfx_ground_hit_query_d, LIKELY).
void* QueryVfxGroundHitD(VfxKernelVertex* out, VfxTypeUpdateRecord* records,
                         int count, const int* indices, VfxKernelContext* ctx,
                         VfxKernelParams* params, std::uint32_t arg20)
{
    (void)arg20;
    X87Stack x;
    std::uint32_t status = 0;

    if (params->kind294 == 4 || params->kind294 == 5) {
        // ===================================================================
        // Second copy (L_005C8C0B): record in EBX, lane cursor in ECX, output
        // cursor in ESI ([esp+0x18]).
        // ===================================================================
        int i = 0;                          // [esp+0x44]
        if (count <= 0)                     // 5C8C17 jle
            return out;
        const VfxKernelVec3* vec = ctx->vec; // [esp+0xBC] = [ebp+0x14]->+0x38
        x.fldz();                           // 5C8C20
        x.fld1();                           // 5C8C25
        x.fld1();                           // 5C8C27
        VfxKernelVertex* cursor = out;      // ESI
        float* lane = reinterpret_cast<float*>(out) + 18; // ECX = out + 0x48; [esp+0x20]
        float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};         // [esp+0x24..0x30]
        float hit[4] = {0.0f, 0.0f, 0.0f, 0.0f};         // [esp+0x34..0x40]
        float nrm[3] = {0.0f, 0.0f, 0.0f};               // [esp+0x4C..0x54]
        float mtx[24] = {0};                             // [esp+0x5C..0xB8]
        float t10 = 0.0f, t14 = 0.0f, t1C = 0.0f;        // [esp+0x10/0x14/0x1C]
        float t = 0.0f;
        for (;;) {
            if (i != 0)
                x.fxch(2);                                  // 5C8C39 (loop-head rotation)
            VfxTypeUpdateRecord* rec = reinterpret_cast<VfxTypeUpdateRecord*>(
                reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5C8C3B-5C8C4B (EBX)
            const std::uint32_t recP00 = rec->p00;           // [esp+0x48] (EDI, 5C8C54/5C8C58)
            const float* m = reinterpret_cast<const float*>(
                static_cast<std::uintptr_t>(recP00));        // EDI = the +0x00 matrix

            // ---- four-angle compare against the persistent triple ----------
            x.fld(rec->f10C);                               // 5C8C4E
            x.fldst(3);                                     // 5C8C56
            x.fucompp();                                    // 5C8C5C
            status = x.fnstsw();                            // 5C8C5E
            bool same = !test_parity(status, 0x44);
            if (same) {
                x.fld(rec->f110);                           // 5C8C65
                x.fldst(3);                                 // 5C8C6B
                x.fucompp();                                // 5C8C6D
                status = x.fnstsw();                        // 5C8C6F
                same = !test_parity(status, 0x44);
            }
            if (same) {
                x.fld(rec->f114);                           // 5C8C76
                x.fldst(3);                                 // 5C8C7C
                x.fucompp();                                // 5C8C7E
                status = x.fnstsw();                        // 5C8C80
                same = !test_parity(status, 0x44);
            }
            if (same) {
                x.fld(rec->f118);                           // 5C8C87
                x.fldst(2);                                 // 5C8C8D
                x.fucompp();                                // 5C8C8F
                status = x.fnstsw();                        // 5C8C91
                same = !test_parity(status, 0x44);
            }

            if (same) {
                // ---- fast path (5C8C98) -----------------------------------
                x.fxch(2);                                  // 5C8C98
                cursor->f00 = x.fst32();                    // 5C8C9A [esi]
                cursor->f04 = x.fst32();                    // 5C8C9C [ecx-0x44]
                cursor->f08 = x.fst32();                    // 5C8C9F [ecx-0x40]
                cursor->f0C = x.fst32();                    // 5C8CA2 [ecx-0x3c]
                cursor->f10 = x.fst32();                    // 5C8CA5 [ecx-0x38]
                cursor->f14 = x.fst32();                    // 5C8CA8 [ecx-0x34]
                cursor->f18 = x.fst32();                    // 5C8CAB [ecx-0x30]
                cursor->f1C = x.fst32();                    // 5C8CAE [ecx-0x2c]
                cursor->f20 = x.fst32();                    // 5C8CB1 [ecx-0x28]
                cursor->f24 = x.fst32();                    // 5C8CB4 [ecx-0x24]
                cursor->f28 = x.fst32();                    // 5C8CB7 [ecx-0x20]
                cursor->f2C = x.fst32();                    // 5C8CBA [ecx-0x1c]
            } else {
                // ---- general path (L_005C8CC2) -----------------------------
                x.fstp(0);                                  // 5C8CC2
                cursor->f00 = x.fst32();                    // 5C8CC4 [esi]
                cursor->f14 = x.fst32();                    // 5C8CC6 [ecx-0x34]
                cursor->f28 = x.fst32();                    // 5C8CC9 [ecx-0x20]
                cursor->f3C = x.fstp32();                   // 5C8CCC [ecx-0xc]
                cursor->f04 = x.fst32();                    // 5C8CCF [ecx-0x44]
                cursor->f08 = x.fst32();                    // 5C8CD2 [ecx-0x40]
                cursor->f0C = x.fst32();                    // 5C8CD5 [ecx-0x3c]
                cursor->f10 = x.fst32();                    // 5C8CD8 [ecx-0x38]
                cursor->f18 = x.fst32();                    // 5C8CDB [ecx-0x30]
                cursor->f1C = x.fst32();                    // 5C8CDE [ecx-0x2c]
                cursor->f20 = x.fst32();                    // 5C8CE1 [ecx-0x28]
                cursor->f24 = x.fst32();                    // 5C8CE4 [ecx-0x24]
                cursor->f2C = x.fst32();                    // 5C8CE7 [ecx-0x1c]
                cursor->f30 = x.fst32();                    // 5C8CEA [ecx-0x18]
                cursor->f34 = x.fst32();                    // 5C8CED [ecx-0x14]
                cursor->f38 = x.fst32();                    // 5C8CF0 [ecx-0x10]

                // ---- rec +0x28..0x30 over the persistent value -------------
                x.fld(rec->f2C);                            // 5C8CF3
                t14 = x.fstp32();                           // 5C8CF6 -> [esp+0x14]
                x.fld(rec->f30);                            // 5C8CFA
                t1C = x.fstp32();                           // 5C8CFD -> [esp+0x1C]
                x.fld(rec->f28);                            // 5C8D01
                cursor->f00 = x.fstp32();                   // 5C8D04
                cursor->f04 = x.fst32();                    // 5C8D06
                cursor->f08 = x.fst32();                    // 5C8D09
                cursor->f0C = x.fst32();                    // 5C8D0C
                cursor->f10 = x.fst32();                    // 5C8D0F
                x.fld(t14);                                // 5C8D12 [esp+0x14]
                cursor->f14 = x.fstp32();                   // 5C8D16
                cursor->f18 = x.fst32();                    // 5C8D19
                cursor->f1C = x.fst32();                    // 5C8D1C
                cursor->f20 = x.fst32();                    // 5C8D1F
                cursor->f24 = x.fst32();                    // 5C8D22
                x.fld(t1C);                                // 5C8D25 [esp+0x1C]
                cursor->f28 = x.fstp32();                   // 5C8D29
                cursor->f2C = x.fst32();                    // 5C8D2C
                // ---- three optional column rotations -----------------------
                x.fld(rec->f58);                           // 5C8D2F
                t1C = x.fstp32();                          // 5C8D32 [esp+0x1C]
                x.fld(rec->f5C);                           // 5C8D36
                t10 = x.fstp32();                          // 5C8D39 [esp+0x10]
                x.fld(rec->f60);                           // 5C8D3D
                t14 = x.fstp32();                          // 5C8D40 [esp+0x14]
                x.fld(t14);                                // 5C8D44
                x.fldst(0);                                // 5C8D48
                x.fldst(2);                                // 5C8D4A
                x.fucompp();                               // 5C8D4C
                status = x.fnstsw();                       // 5C8D4E
                if (test_parity(status, 0x44)) {            // 5C8D53 jnp skips
                    x.fstp(1);                             // 5C8D56
                    RotateOrientationPairs(x.fstp32());      // 5C8D58
                    x.fldz();                              // 5C8D60
                } else {
                    x.fstp(0);                             // 5C8D68
                }
                x.fld(t1C);                                // 5C8D6A
                x.fldst(0);                                // 5C8D6E
                x.fldst(2);                                // 5C8D70
                x.fucompp();                               // 5C8D72
                status = x.fnstsw();                       // 5C8D74
                if (test_parity(status, 0x44)) {            // 5C8D79 jnp skips
                    x.fstp(1);                             // 5C8D7C
                    RotateMatrixColumns02(x.fstp32());      // 5C8D7E
                    x.fldz();                              // 5C8D86
                } else {
                    x.fstp(0);                             // 5C8D8E
                }
                x.fld(t10);                                // 5C8D90
                x.fldst(0);                                // 5C8D94
                x.fucomp(2);                               // 5C8D96
                status = x.fnstsw();                       // 5C8D98
                x.fstp(1);                                 // 5C8D9A
                if (test_parity(status, 0x44))              // 5C8D9F jnp skips
                    RotateMatrixColumns01(x.fstp32());      // 5C8DA2
                else
                    x.fstp(0);                             // 5C8DAC

                // ---- transform the position by the +0x00 matrix ------------
                x.fld(m[4]);                               // 5C8DAE [edi+0x10]
                x.fmulMem(rec->f8C);                       // 5C8DB1
                x.fld(rec->f88);                           // 5C8DB7
                x.fmulMem(m[0]);                           // 5C8DBD [edi]
                x.faddp(1);                                // 5C8DBF
                x.fld(m[8]);                               // 5C8DC1 [edi+0x20]
                x.fmulMem(rec->f90);                       // 5C8DC4
                x.faddp(1);                                // 5C8DCA
                x.fld(m[12]);                              // 5C8DCC [edi+0x30]
                x.fmulMem(rec->f94);                       // 5C8DCF
                x.faddp(1);                                // 5C8DD5
                pos[0] = x.fstp32();                        // 5C8DD7 [esp+0x24]
                x.fld(m[5]);                               // 5C8DDB [edi+0x14]
                x.fmulMem(rec->f8C);                       // 5C8DDE
                x.fld(rec->f88);                           // 5C8DE4
                x.fmulMem(m[1]);                           // 5C8DE7 [edi+4]
                x.faddp(1);                                // 5C8DED
                x.fld(m[9]);                               // 5C8DEF [edi+0x24]
                x.fmulMem(rec->f90);                       // 5C8DF2
                x.faddp(1);                                // 5C8DF8
                x.fld(m[13]);                              // 5C8DFA [edi+0x34]
                x.fmulMem(rec->f94);                       // 5C8DFD
                x.faddp(1);                                // 5C8E03
                pos[1] = x.fstp32();                        // 5C8E05 [esp+0x28]
                x.fld(m[6]);                               // 5C8E09 [edi+0x18]
                x.fmulMem(rec->f8C);                       // 5C8E0C
                x.fld(rec->f88);                           // 5C8E12
                x.fmulMem(m[2]);                           // 5C8E15 [edi+8]
                x.faddp(1);                                // 5C8E1B
                x.fld(m[10]);                              // 5C8E1D [edi+0x28]
                x.fmulMem(rec->f90);                       // 5C8E20
                x.faddp(1);                                // 5C8E26
                x.fld(m[14]);                              // 5C8E28 [edi+0x38]
                x.fmulMem(rec->f94);                       // 5C8E2B
                x.faddp(1);                                // 5C8E31
                pos[2] = x.fstp32();                        // 5C8E33 [esp+0x2c]
                x.fld(m[7]);                               // 5C8E37 [edi+0x1c]
                x.fmulMem(rec->f8C);                       // 5C8E3A
                x.fld(rec->f88);                           // 5C8E40
                x.fmulMem(m[3]);                           // 5C8E43 [edi+0xc]
                x.faddp(1);                                // 5C8E49
                x.fld(m[11]);                              // 5C8E4B [edi+0x2c]
                x.fmulMem(rec->f90);                       // 5C8E4E
                x.faddp(1);                                // 5C8E54
                x.fld(m[15]);                              // 5C8E56 [edi+0x3c]
                x.fmulMem(rec->f94);                       // 5C8E59
                x.faddp(1);                                // 5C8E5F
                pos[3] = x.fstp32();                        // 5C8E61 [esp+0x30]

                // ---- add the record translation ----------------------------
                x.fld(rec->f11C);                          // 5C8E65
                x.faddMem(pos[0]);                         // 5C8E6B
                pos[0] = x.fstp32();                        // 5C8E6F
                x.fld(pos[1]);                             // 5C8E77
                x.faddMem(rec->f120);                       // 5C8E7F
                hit[0] = pos[0];                           // 5C8E7B [esp+0x34]
                pos[1] = x.fstp32();                        // 5C8E8D
                hit[3] = pos[3];                           // 5C8E89 [esp+0x40]
                hit[1] = pos[1];                           // 5C8E99 [esp+0x38]
                x.fld(pos[2]);                             // 5C8E95
                x.faddMem(rec->f124);                      // 5C8E9D
                pos[2] = x.fstp32();                        // 5C8EA3
                hit[2] = pos[2];                           // 5C8EAF [esp+0x3c]

                // ---- hit point against +0xFC..+0x108 -----------------------
                x.fld(pos[0]);                             // 5C8EAB [esp+0x24]
                x.fldst(0);                                // 5C8EB3
                x.fld(rec->fFC);                           // 5C8EB5
                x.fucompp();                               // 5C8EBB
                status = x.fnstsw();                       // 5C8EBD
                bool atPoint = !test_parity(status, 0x44);
                if (atPoint) {
                    x.fld(pos[1]);                         // 5C8EC4 [esp+0x28]
                    x.fld(rec->f100);                      // 5C8EC8
                    x.fucompp();                           // 5C8ECE
                    status = x.fnstsw();                   // 5C8ED0
                    atPoint = !test_parity(status, 0x44);
                }
                if (atPoint) {
                    x.fld(pos[2]);                         // 5C8ED7 [esp+0x2c]
                    x.fld(rec->f104);                      // 5C8EDB
                    x.fucompp();                           // 5C8EE1
                    status = x.fnstsw();                   // 5C8EE3
                    atPoint = !test_parity(status, 0x44);
                }
                if (atPoint) {
                    x.fld(pos[3]);                         // 5C8EEA [esp+0x30]
                    x.fld(rec->f108);                      // 5C8EEE
                    x.fucompp();                           // 5C8EF4
                    status = x.fnstsw();                   // 5C8EF6
                    atPoint = !test_parity(status, 0x44);
                }
                if (atPoint) {
                    x.fstp(0);                             // 5C8F03
                    hit[0] = rec->f10C;                    // 5C8EFD/5C8F11
                    hit[1] = rec->f110;                    // 5C8F05/5C8F1B
                    hit[2] = rec->f114;                    // 5C8F0B/5C8F1F
                    hit[3] = rec->f118;                    // 5C8F15/5C8F23
                } else {
                    x.fsubMem(rec->fFC);                   // 5C8F29
                    hit[0] = x.fstp32();                   // 5C8F2F
                    x.fld(hit[1]);                         // 5C8F33
                    x.fsubMem(rec->f100);                  // 5C8F37
                    hit[1] = x.fstp32();                   // 5C8F3D
                    x.fld(hit[2]);                         // 5C8F41
                    x.fsubMem(rec->f104);                  // 5C8F45
                    hit[2] = x.fstp32();                   // 5C8F4B
                }

                // ---- normalize the delta, build the basis -----------------
                vec3_normalize(hit);                       // 5C8F53 (ESI = &hit)
                x.fld(hit[1]);                             // 5C8F58 [esp+0x38]
                x.fldst(0);                                // 5C8F5C
                x.fldz();                                  // 5C8F5E
                x.fmul(1);                                 // 5C8F60 fmul st(1), st(0)
                x.fld(hit[2]);                             // 5C8F62 [esp+0x3c]
                x.fldst(0);                                // 5C8F66
                x.fsubSt0(3);                              // 5C8F68 fsub st(3)
                nrm[0] = x.fstp32();                        // 5C8F6A [esp+0x4c]
                x.fld(hit[0]);                             // 5C8F72 [esp+0x34]
                x.fldst(0);                                // 5C8F7A
                x.fmulSt0(3);                              // 5C8F7C fmul st(3)
                x.fxch(2);                                 // 5C8F7E
                x.fmulp(3);                                // 5C8F80
                x.fldst(1);                                // 5C8F82
                x.fsubSt0(3);                              // 5C8F84 fsub st(3)
                nrm[1] = x.fstp32();                        // 5C8F86 [esp+0x50]
                x.fsubp(3);                                // 5C8F92
                x.fxch(2);                                 // 5C8F94
                nrm[2] = x.fstp32();                        // 5C8F96 [esp+0x54]
                x.fld1();                                  // 5C8F9E
                mtx[22] = x.fst32();                        // 5C8FA4 [esp+0x58] (nrm[3] = 1.0)
                x.fxch(3);                                 // 5C8FAC
                x.faddp(2);                                // 5C8FAE
                x.faddp(1);                                // 5C8FB4
                t14 = x.fstp32();                          // 5C8FB6 [esp+0x14]
                x.fld(t14);                                // 5C8FBA
                x.fld(g_double_A17868);                    // 5C8FBE qword
                x.fsubrSt0(1);                             // 5C8FC4
                t14 = x.fstp32();                          // 5C8FC6
                x.fld(t14);                                // 5C8FCA
                x.fldz();                                  // 5C8FCE
                x.fcom(1);                                 // 5C8FD0
                status = x.fnstsw();                       // 5C8FD2
                x.fstp(1);                                 // 5C8FD4
                if (test_parity(status, 0x41)) {            // 5C8FD9 jp
                    x.fstp(1);                             // 5C8FDF
                    x.fld(g_float_992668);                 // 5C8FE1
                } else {
                    x.fxch(1);                             // 5C8FDB
                }
                t10 = x.fstp32();                          // 5C8FE7 [esp+0x10]
                x.fld(t10);                                // 5C8FEB
                x.fld(g_hermite1);                         // 5C8FEF qword
                x.fsubrSt0(1);                             // 5C8FF5
                t14 = x.fstp32();                          // 5C8FF7
                x.fld(t14);                                // 5C8FFB
                x.fcomp(2);                                // 5C8FFF
                status = x.fnstsw();                       // 5C9001
                x.fstp(1);                                 // 5C9003
                if ((status >> 8) & 1)                      // 5C9008 jne
                    x.fstp(1);                             // 5C900E
                else
                    x.fstp(0);                             // 5C900A
                t10 = x.fstp32();                          // 5C9010
                x.fld(t10);                                // 5C9014
                // 5C9019: acos reads st(0) and leaves its result on st(0).
                (void)AcosThunk(static_cast<float>(x.st(0)));
                t14 = x.fstp32();                          // 5C901D [esp+0x14]
                x.fld(t14);                                // 5C9021
                t10 = x.fstp32();                          // 5C9025 [esp+0x10]

                // ---- squared length of the basis vector -------------------
                x.fld(nrm[0]);                             // 5C9029 [esp+0x4c]
                x.fld(nrm[1]);                             // 5C902D [esp+0x50]
                x.fld(nrm[2]);                             // 5C9031 [esp+0x54]
                x.fldst(1);                                // 5C9035
                x.fmulp(2);                                // 5C9037
                x.fldst(2);                                // 5C9039
                x.fmulp(3);                                // 5C903B
                x.fxch(1);                                 // 5C903D
                x.faddp(2);                                // 5C903F
                x.fmul(0);                                 // 5C9041 fmul st(0), st(0)
                x.faddp(1);                                // 5C9043
                float len2 = x.fstp32();                    // 5C9045 [esp+0x14]
                x.fld(len2);                               // 5C9049
                x.fldz();                                  // 5C904D
                x.fldst(0);                                // 5C904F
                x.fucomp(2);                               // 5C9051
                status = x.fnstsw();                       // 5C9053
                x.fstp(1);                                 // 5C9055
                if (test_parity(status, 0x44)) {            // 5C905A jnp leaves
                    // ---- basis matrix from the normalized vector ----------
                    x.fstp(0);                             // 5C9064
                    x.fld1();                              // 5C906B
                    mtx[8] = x.fst32();                     // 5C906D [esp+0x7c]
                    x.fldz();                              // 5C9072
                    mtx[9] = x.fst32();                     // 5C9076 [esp+0x84]
                    mtx[10] = x.fst32();                    // 5C9084 [esp+0x88]
                    mtx[11] = x.fst32();                    // 5C908B [esp+0x8c]
                    mtx[12] = x.fst32();                    // 5C9092 [esp+0x90]
                    mtx[14] = x.fst32();                    // 5C9099 [esp+0x98]
                    mtx[15] = x.fst32();                    // 5C90A0 [esp+0x9c]
                    mtx[16] = x.fst32();                    // 5C90A7 [esp+0xa0]
                    mtx[17] = x.fst32();                    // 5C90AE [esp+0xa4]
                    mtx[19] = x.fst32();                    // 5C90B5 [esp+0xac]
                    mtx[20] = x.fst32();                    // 5C90BC [esp+0xb0]
                    mtx[21] = x.fst32();                    // 5C90C3 [esp+0xb4]
                    mtx[22] = x.fstp32();                   // 5C90CA [esp+0xb8]
                    mtx[13] = x.fst32();                    // 5C90D1 [esp+0x94]
                    mtx[18] = x.fst32();                    // 5C90D8 [esp+0xa8]
                    mtx[23] = x.fstp32();                   // 5C90DF [esp+0xbc]
                    x.fld(t14);                            // 5C90E6
                    (void)x.fstp32();                      // 5C90EA [esp] argument
                    // 5C90F2-5C90FA: ESI = &mtx[8], EDX = EAX, and the dword
                    // at [esp+0x14] is pushed twice; the helper's argument
                    // convention is not established (tools/externals.tsv).
                    geometry_query_leaf(&mtx[8], &mtx[8]);
                } else {
                    // ---- axis-angle matrix and rotation -------------------
                    mtx[0] = x.fst32();                     // 5C9104 [esp+0x5c]
                    mtx[2] = x.fst32();                     // 5C9109 [esp+0x64]
                    x.fld1();                              // 5C9111
                    mtx[9] = x.fst32();                     // 5C911A [esp+0x68]
                    mtx[14] = x.fst32();                    // 5C911E [esp+0x6c]
                    mtx[19] = x.fst32();                    // 5C9122 [esp+0x80]
                    mtx[13] = x.fst32();                    // 5C9129 [esp+0x94]
                    mtx[18] = x.fst32();                    // 5C9130 [esp+0xa8]
                    mtx[23] = x.fstp32();                   // 5C9137 [esp+0xbc]
                    mtx[10] = x.fst32();                    // 5C913E [esp+0x84]
                    mtx[11] = x.fst32();                    // 5C9145 [esp+0x88]
                    mtx[12] = x.fst32();                    // 5C914C [esp+0x8c]
                    mtx[13] = x.fst32();                    // 5C9153 [esp+0x90]
                    mtx[15] = x.fst32();                    // 5C915A [esp+0x98]
                    mtx[16] = x.fst32();                    // 5C9161 [esp+0x9c]
                    mtx[17] = x.fst32();                    // 5C9168 [esp+0xa0]
                    mtx[18] = x.fst32();                    // 5C916F [esp+0xa4]
                    mtx[20] = x.fst32();                    // 5C9176 [esp+0xac]
                    mtx[21] = x.fst32();                    // 5C917D [esp+0xb0]
                    mtx[22] = x.fst32();                    // 5C9184 [esp+0xb4]
                    mtx[23] = x.fstp32();                   // 5C918B [esp+0xb8]
                    x.fld(t14);                            // 5C9192
                    (void)x.fstp32();                      // 5C9196 [esp] argument
                    // 5C919E-5C91AB: the cursor is pushed twice; out in EDI
                    // (&mtx[8]), axis in ESI (&mtx[0]).
                    BuildAxisAngleRotation(&mtx[8], &mtx[0],
                                           static_cast<float>(x.st(0)));
                }
                // ---- vertex +0x30..0x3C, geometry query, translation -------
                x.fld(rec->f8C);                            // 5C91AF
                float f8C = x.fstp32();                     // 5C91BD [esp+0x14]
                x.fld(rec->f90);                            // 5C91C1
                float f90 = x.fstp32();                     // 5C91C8 [esp+0x1C]
                x.fld(rec->f88);                            // 5C91CD
                cursor->f30 = x.fstp32();                   // 5C91D3 [esi-0x18]
                x.fld(f8C);                                // 5C91D6 [esp+0x1c]
                cursor->f34 = x.fstp32();                   // 5C91DA [esi-0x14]
                x.fld(f90);                                // 5C91DD [esp+0x24]
                cursor->f38 = x.fstp32();                   // 5C91E1 [esi-0x10]
                x.fld1();                                  // 5C91E4
                cursor->f3C = x.fstp32();                   // 5C91E6 [esi-0xc]
                // 5C91C7/5C91CC pushed the lane twice; EDX = rec->p00.
                geometry_query_leaf(cursor, cursor);       // 5C91E9
                x.fld(rec->f120);                           // 5C91EE
                float f120 = x.fstp32();                    // 5C91F4 [esp+0x48]
                x.fld(rec->f124);                           // 5C91FB
                float f124 = x.fstp32();                    // 5C9203 [esp+0x14]
                x.fld(cursor->f30);                        // 5C9207
                x.faddMem(rec->f11C);                      // 5C920A
                cursor->f30 = x.fstp32();                   // 5C9210
                x.fld(f120);                               // 5C9213 [esp+0x48]
                x.faddMem(cursor->f34);                    // 5C9217
                cursor->f34 = x.fstp32();                   // 5C921A
                x.fld(f124);                               // 5C921D [esp+0x14]
                x.faddMem(cursor->f38);                    // 5C9221
                cursor->f38 = x.fstp32();                   // 5C9224
                x.fld1();                                  // 5C9227
                cursor->f3C = x.fst32();                    // 5C9229
                x.fld1();                                  // 5C922C
                x.fldz();                                  // 5C9232
                x.fxch(1);                                 // 5C9234
                x.fxch(2);                                 // 5C9236
                x.fxch(1);                                 // 5C9238

                // ---- colour lanes (L_005C923A) ----------------------------
                x.fld(rec->fBC);                           // 5C923A
                x.fmulMem(rec->fC8);                       // 5C9247
                x.fld(params->f78);                        // 5C924D
                x.fsubrSt0(4);                             // 5C9250
                x.fmulp(1);                                // 5C9252
                x.fld(vec->x);                             // 5C9254 [eax]
                x.fmulMem(params->f78);                    // 5C9256
                x.faddp(1);                                // 5C9259
                cursor->f40 = x.fstp32();                   // 5C925B [ecx-8]
                x.fld(rec->fC0);                           // 5C925E
                x.fmulMem(rec->fC8);                       // 5C9264
                x.fld(params->f78);                        // 5C926A
                x.fsubrSt0(4);                             // 5C926D
                x.fmulp(1);                                // 5C926F
                x.fld(vec->y);                             // 5C9271 [eax+4]
                x.fmulMem(params->f78);                    // 5C9274
                x.faddp(1);                                // 5C9277
                cursor->f44 = x.fstp32();                   // 5C9279 [ecx-4]
                x.fld(rec->fC4);                           // 5C927C
                x.fmulMem(rec->fC8);                       // 5C9282
                x.fld(params->f78);                        // 5C9288
                x.fsubrSt0(4);                             // 5C928B
                x.fmulp(1);                                // 5C928D
                x.fld(vec->z);                             // 5C928F [eax+8]
                x.fmulMem(params->f78);                    // 5C9292
                x.faddp(1);                                // 5C9295
                cursor->f48 = x.fstp32();                   // 5C9297 [ecx]
                if (params->mode70 == 1) {                  // 5C9299
                    x.fld(params->f74);                    // 5C929F
                    x.fldst(1);                            // 5C92A2
                    x.fucompp();                           // 5C92A4
                    status = x.fnstsw();                   // 5C92A6
                    if (test_parity(status, 0x44)) {         // 5C92AB jp
                        x.fld(vec->w);                     // 5C92BB [eax+0xc]
                        x.fmulMem(rec->fC8);               // 5C92BE
                        x.fmulMem(params->f74);            // 5C92C4
                    } else {
                        x.fld(rec->fC8);                   // 5C92AD
                    }
                } else {
                    x.fld(params->f74);                    // 5C92C9
                    x.fsubrSt0(3);                         // 5C92D2
                    x.fmulMem(rec->fC8);                   // 5C92D4
                    x.fld(vec->w);                         // 5C92DA [eax+0xc]
                    x.fmulMem(params->f74);                // 5C92DD
                    x.faddp(1);                            // 5C92E0
                    t = x.fstp32();                        // 5C92E2 [esp+0x48]
                    x.fld(t);                              // 5C92E6
                }
                cursor->f4C = x.fstp32();                   // 5C92EE [ecx+4]
                ++i;                                       // 5C92F7
                x.fld(rec->fCC);                           // 5C92F1
                cursor->f50 = x.fstp32();                   // 5C92F8 [ecx+8]
                x.fld(rec->fD0);                           // 5C92FE
                lane += 25;                                // 5C9304 ecx += 0x64
                lane[-22] = x.fstp32();                     // 5C9307 [ecx-0x58] = f54
                x.fld(rec->fD4);                           // 5C930E
                lane[-21] = x.fstp32();                     // 5C9318 [ecx-0x54] = f58
                x.fld(rec->fD8);                           // 5C931F
                lane[-20] = x.fstp32();                     // 5C9325 [ecx-0x50] = f5C
                x.fild(rec->i14);                          // 5C9328
                x.fmulMem(g_vfxIntToFloat);                // 5C932B [0xa178f8]
                lane[-19] = x.fstp32();                     // 5C9331 [ecx-0x4c] = f60
                if (i >= count)                            // 5C9334 / 5C9337 jl
                    break;
                ++cursor;                                  // 5C92FB esi += 0x64
                lane = reinterpret_cast<float*>(cursor) + 18; // 5C9304 ecx += 0x64
            }
        }
        x.fstp(0);                                         // 5C933D
        x.fstp(0);                                         // 5C933F
        x.fstp(0);                                         // 5C9341
        return cursor;                                     // 5C9343 (ret 0x1c)
    } else {
        // ===================================================================
        // First copy (L_005C86C9): record in EDI, lane cursor in EBX, output
        // cursor in [esp+0x18].
        // ===================================================================
        int i = 0;                          // [esp+0x44]
        if (count <= 0)                     // 5C86AC jle
            return out;
        const VfxKernelVec3* vec = ctx->vec; // [esp+0x14] = [ebp+0x14]->+0x38
        x.fldz();                           // 5C86B5
        x.fld1();                           // 5C86BA
        x.fld1();                           // 5C86BC
        VfxKernelVertex* cursor = out;      // [esp+0x18]
        float* lane = reinterpret_cast<float*>(out) + 18; // EBX = out + 0x48
        for (;;) {
            if (i != 0)
                x.fxch(2);                                  // 5C86C7 (loop-head rotation)
            VfxTypeUpdateRecord* rec = reinterpret_cast<VfxTypeUpdateRecord*>(
                reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5C86C9-5C86D5
            const std::uint32_t recP00 = rec->p00;           // [esp+0x1C]
            const float* m = reinterpret_cast<const float*>(
                static_cast<std::uintptr_t>(recP00));        // ESI = rec->p00 matrix

            // ---- four-angle compare against the persistent triple ----------
            x.fld(rec->f10C);                               // 5C86D8
            x.fldst(3);                                     // 5C86E0
            x.fucompp();                                    // 5C86E6
            status = x.fnstsw();                            // 5C86E8
            bool same = !test_parity(status, 0x44);
            if (same) {
                x.fld(rec->f110);                           // 5C86EF
                x.fldst(3);                                 // 5C86F5
                x.fucompp();                                // 5C86F7
                status = x.fnstsw();                        // 5C86F9
                same = !test_parity(status, 0x44);
            }
            if (same) {
                x.fld(rec->f114);                           // 5C8700
                x.fldst(3);                                 // 5C8706
                x.fucompp();                                // 5C8708
                status = x.fnstsw();                        // 5C870A
                same = !test_parity(status, 0x44);
            }
            if (same) {
                x.fld(rec->f118);                           // 5C8711
                x.fldst(2);                                 // 5C8717
                x.fucompp();                                // 5C8719
                status = x.fnstsw();                        // 5C871B
                same = !test_parity(status, 0x44);
            }

            float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};         // [esp+0x24..0x30]
            float hit[4] = {0.0f, 0.0f, 0.0f, 0.0f};         // [esp+0x34..0x40]
            float nrm[3] = {0.0f, 0.0f, 0.0f};               // [esp+0x4C..0x54]
            float mtx[17] = {0};                             // [esp+0x60..0xA0]
            (void)mtx;

            if (same) {
                // ---- fast path: the vertex matrix is the persistent value --
                x.fxch(2);                                  // 5C8726
                cursor->f00 = x.fst32();                       // 5C8728 [eax]
                cursor->f04 = x.fst32();                       // 5C872A [ebx-0x44]
                cursor->f08 = x.fst32();                       // 5C872D [ebx-0x40]
                cursor->f0C = x.fst32();                       // 5C8730 [ebx-0x3c]
                cursor->f10 = x.fst32();                       // 5C8733 [ebx-0x38]
                cursor->f14 = x.fst32();                       // 5C8736 [ebx-0x34]
                cursor->f18 = x.fst32();                       // 5C8739 [ebx-0x30]
                cursor->f1C = x.fst32();                       // 5C873C [ebx-0x2c]
                cursor->f20 = x.fst32();                       // 5C873F [ebx-0x28]
                cursor->f24 = x.fst32();                       // 5C8742 [ebx-0x24]
                cursor->f28 = x.fst32();                       // 5C8745 [ebx-0x20]
                cursor->f2C = x.fst32();                       // 5C8748 [ebx-0x1c]
            } else {
                // ---- general path (L_005C8750) -----------------------------
                x.fstp(0);                                  // 5C8754
                cursor->f00 = x.fst32();                       // 5C8756 [eax]
                cursor->f14 = x.fst32();                       // 5C875B [ebx-0x34]
                cursor->f28 = x.fst32();                       // 5C875E [ebx-0x20]
                cursor->f3C = x.fstp32();                      // 5C8761 [ebx-0xc]
                cursor->f04 = x.fst32();                       // 5C8764 [ebx-0x44]
                cursor->f08 = x.fst32();                       // 5C8767 [ebx-0x40]
                cursor->f0C = x.fst32();                       // 5C876A [ebx-0x3c]
                cursor->f10 = x.fst32();                       // 5C876D [ebx-0x38]
                cursor->f18 = x.fst32();                       // 5C8770 [ebx-0x30]
                cursor->f1C = x.fst32();                       // 5C8773 [ebx-0x2c]
                cursor->f20 = x.fst32();                       // 5C8776 [ebx-0x28]
                cursor->f24 = x.fst32();                       // 5C8779 [ebx-0x24]
                cursor->f2C = x.fst32();                       // 5C877C [ebx-0x1c]
                cursor->f30 = x.fst32();                       // 5C877F [ebx-0x18]
                cursor->f34 = x.fst32();                       // 5C8782 [ebx-0x14]
                cursor->f38 = x.fst32();                       // 5C8785 [ebx-0x10]

                // ---- rec +0x28..0x30 over the persistent value --------------
                x.fld(rec->f2C);                            // 5C8788
                float t1C = x.fstp32();                     // 5C878B -> [esp+0x1C]
                x.fld(rec->f30);                            // 5C878F
                float t2C = x.fstp32();                     // 5C8792 -> [esp+0x2C]
                x.fld(rec->f28);                            // 5C8796
                cursor->f00 = x.fstp32();                   // 5C8799
                cursor->f04 = x.fst32();                       // 5C879B
                cursor->f08 = x.fst32();                       // 5C879E
                cursor->f0C = x.fst32();                       // 5C87A1
                cursor->f10 = x.fst32();                       // 5C87A4
                x.fld(t1C);                                // 5C87A7 [esp+0x1C]
                cursor->f14 = x.fstp32();                      // 5C87AB
                cursor->f18 = x.fst32();                       // 5C87AE
                cursor->f1C = x.fst32();                       // 5C87B1
                cursor->f20 = x.fst32();                       // 5C87B4
                cursor->f24 = x.fst32();                       // 5C87B7
                x.fld(t2C);                                // 5C87BA [esp+0x2C]
                cursor->f28 = x.fstp32();                      // 5C87BE
                cursor->f2C = x.fstp32();                      // 5C87C1

                // ---- mode dispatch with the three record angles ------------
                x.fld(rec->f60);                            // 5C87C4
                float a2 = x.fstp32();                      // 5C87C7 -> [esp+8]
                x.fld(rec->f5C);                            // 5C87CB
                float a1 = x.fstp32();                      // 5C87CE -> [esp+4]
                x.fld(rec->f58);                            // 5C87D2
                float a0 = x.fstp32();                      // 5C87D5 -> [esp]
                vfx_mode_dispatch(a0, a1, a2);              // 5C87D8, matrix in ESI

                // ---- transform the position by the +0x00 matrix ------------
                x.fld(m[4]);                               // 5C87DD [esi+0x10]
                x.fmulMem(rec->f8C);                        // 5C87E0
                x.fld(m[0]);                               // 5C87E6 [esi]
                x.fmulMem(rec->f88);                        // 5C87E8
                x.faddp(1);                                // 5C87EE
                x.fld(m[8]);                               // 5C87F0 [esi+0x20]
                x.fmulMem(rec->f90);                        // 5C87F3
                x.faddp(1);                                // 5C87F9
                x.fld(m[12]);                              // 5C87FB [esi+0x30]
                x.fmulMem(rec->f94);                        // 5C87FE
                x.faddp(1);                                // 5C8804
                pos[0] = x.fstp32();                        // 5C8806 [esp+0x24]
                x.fld(m[5]);                               // 5C880A [esi+0x14]
                x.fmulMem(rec->f8C);                        // 5C880D
                x.fld(m[1]);                               // 5C8813 [esi+4]
                x.fmulMem(rec->f88);                        // 5C8816
                x.faddp(1);                                // 5C881C
                x.fld(m[9]);                               // 5C881E [esi+0x24]
                x.fmulMem(rec->f90);                        // 5C8821
                x.faddp(1);                                // 5C8827
                x.fld(m[13]);                              // 5C8829 [esi+0x34]
                x.fmulMem(rec->f94);                        // 5C882C
                x.faddp(1);                                // 5C8832
                pos[1] = x.fstp32();                        // 5C8834 [esp+0x28]
                x.fld(m[6]);                               // 5C8838 [esi+0x18]
                x.fmulMem(rec->f8C);                        // 5C883B
                x.fld(m[2]);                               // 5C8841 [esi+8]
                x.fmulMem(rec->f88);                        // 5C8844
                x.faddp(1);                                // 5C884A
                x.fld(m[10]);                              // 5C884C [esi+0x28]
                x.fmulMem(rec->f90);                        // 5C884F
                x.faddp(1);                                // 5C8855
                x.fld(m[14]);                              // 5C8857 [esi+0x38]
                x.fmulMem(rec->f94);                        // 5C885A
                x.faddp(1);                                // 5C8860
                pos[2] = x.fstp32();                        // 5C8862 [esp+0x2c]
                x.fld(m[7]);                               // 5C8866 [esi+0x1c]
                x.fmulMem(rec->f8C);                        // 5C8869
                x.fld(m[3]);                               // 5C886F [esi+0xc]
                x.fmulMem(rec->f88);                        // 5C8872
                x.faddp(1);                                // 5C8878
                x.fld(m[11]);                              // 5C887A [esi+0x2c]
                x.fmulMem(rec->f90);                        // 5C887D
                x.faddp(1);                                // 5C8883
                x.fld(m[15]);                              // 5C8885 [esi+0x3c]
                x.fmulMem(rec->f94);                        // 5C8888
                x.faddp(1);                                // 5C888E
                pos[3] = x.fstp32();                        // 5C8890 [esp+0x30]

                // ---- add the record translation ----------------------------
                x.fld(rec->f11C);                          // 5C8894
                x.faddMem(pos[0]);                         // 5C889A
                pos[0] = x.fstp32();                        // 5C889E
                x.fld(pos[1]);                             // 5C88A6
                x.faddMem(rec->f120);                       // 5C88AE
                hit[0] = pos[0];                           // 5C88AA [esp+0x34]
                pos[1] = x.fstp32();                        // 5C88BC
                hit[3] = pos[3];                           // 5C88B8 [esp+0x40]
                hit[1] = pos[1];                           // 5C88C8 [esp+0x38]
                x.fld(pos[2]);                             // 5C88C4
                x.faddMem(rec->f124);                      // 5C88CC
                pos[2] = x.fstp32();                        // 5C88D2
                hit[2] = pos[2];                           // 5C88DE [esp+0x3c]

                // ---- hit point against +0xFC..+0x108 -----------------------
                x.fld(pos[0]);                             // 5C88DA [esp+0x24]
                x.fldst(0);                                // 5C88E2
                x.fld(rec->fFC);                           // 5C88E4
                x.fucompp();                               // 5C88EA
                status = x.fnstsw();                       // 5C88EC
                bool atPoint = !test_parity(status, 0x44);
                if (atPoint) {
                    x.fld(pos[1]);                         // 5C88F3 [esp+0x28]
                    x.fld(rec->f100);                      // 5C88F7
                    x.fucompp();                           // 5C88FD
                    status = x.fnstsw();                   // 5C88FF
                    atPoint = !test_parity(status, 0x44);
                }
                if (atPoint) {
                    x.fld(pos[2]);                         // 5C8906 [esp+0x2c]
                    x.fld(rec->f104);                      // 5C890A
                    x.fucompp();                           // 5C8910
                    status = x.fnstsw();                   // 5C8912
                    atPoint = !test_parity(status, 0x44);
                }
                if (atPoint) {
                    x.fld(pos[3]);                         // 5C8919 [esp+0x30]
                    x.fld(rec->f108);                      // 5C891D
                    x.fucompp();                           // 5C8923
                    status = x.fnstsw();                   // 5C8925
                    atPoint = !test_parity(status, 0x44);
                }
                if (atPoint) {
                    x.fstp(0);                             // 5C8932
                    hit[0] = rec->f10C;                    // 5C892C/5C8940 [esp+0x34]
                    hit[1] = rec->f110;                    // 5C8934/5C894A [esp+0x38]
                    hit[2] = rec->f114;                    // 5C893A/5C894E [esp+0x3c]
                    hit[3] = rec->f118;                    // 5C8944/5C8952 [esp+0x40]
                } else {
                    x.fsubMem(rec->fFC);                   // 5C8958
                    hit[0] = x.fstp32();                   // 5C895E
                    x.fld(hit[1]);                         // 5C8962
                    x.fsubMem(rec->f100);                  // 5C8966
                    hit[1] = x.fstp32();                   // 5C896C
                    x.fld(hit[2]);                         // 5C8970
                    x.fsubMem(rec->f104);                  // 5C8974
                    hit[2] = x.fstp32();                   // 5C897A
                }

                // ---- normalize the delta, build the basis -----------------
                vec3_normalize(hit);                       // 5C8982 (ESI = &hit)
                x.fld(hit[1]);                             // 5C8987 [esp+0x38]
                x.fldst(0);                                // 5C898B
                x.fldz();                                  // 5C8990
                x.fmul(1);                                 // 5C8992 fmul st(1), st(0)
                x.fld(hit[2]);                             // 5C8994 [esp+0x48] = +0x3C with the 0xC argument area
                x.fldst(0);                                // 5C8998
                x.fsubSt0(3);                              // 5C899A fsub st(3)
                nrm[0] = x.fstp32();                        // 5C899C [esp+0x58] -> 0x4C
                x.fld(hit[0]);                             // 5C89A4 [esp+0x40] -> 0x34
                x.fldst(0);                                // 5C89AC
                x.fmulSt0(3);                              // 5C89AE fmul st(3)
                x.fxch(2);                                 // 5C89B0
                x.fmulp(3);                                // 5C89B2
                x.fldst(1);                                // 5C89B4
                x.fsubSt0(3);                              // 5C89B6
                nrm[1] = x.fstp32();                        // 5C89B8 -> 0x50
                x.fsubp(3);                                // 5C89C4
                x.fxch(2);                                 // 5C89C6
                nrm[2] = x.fstp32();                        // 5C89C8 -> 0x54
                x.fld1();                                  // 5C89D0
                float basis3 = x.fst32();                   // 5C89D6 [esp+0x64] = basis[3]
                float arg8 = x.fstp32();                    // 5C89DE [esp+8]
                x.fld(g_float_992668);                     // 5C89E2
                float arg4 = x.fstp32();                    // 5C89EC [esp+4]
                x.fxch(2);                                 // 5C89F0
                x.faddp(1);                                // 5C89F2
                x.faddp(1);                                // 5C89F4
                float dot = x.fstp32();                     // 5C89F6 [esp+0x1C]
                x.fld(dot);                                // 5C89FA
                float arg0 = x.fstp32();                    // 5C89FE [esp]
                // 5C8A01 wraps the angle, 5C8A09 takes the acos; both leave
                // their result on st(0).
                (void)AngleDeltaWrap(arg0, arg4, arg8);
                (void)AcosThunk(static_cast<float>(x.st(0)));
                float t10 = x.fstp32();                     // 5C8A0E [esp+0x10]
                x.fld(t10);                                // 5C8A12
                float t20 = x.fstp32();                     // 5C8A16 [esp+0x20]

                // ---- squared length of the basis vector -------------------
                x.fld(nrm[1]);                             // 5C8A1A [esp+0x50]
                x.fld(nrm[0]);                             // 5C8A1E [esp+0x4c]
                x.fld(nrm[2]);                             // 5C8A22 [esp+0x54]
                x.fldst(1);                                // 5C8A26
                x.fmulp(2);                                // 5C8A28
                x.fldst(2);                                // 5C8A2A
                x.fmulp(3);                                // 5C8A2C
                x.fxch(1);                                 // 5C8A2E
                x.faddp(2);                                // 5C8A30
                x.fmul(0);                                 // 5C8A32 fmul st(0), st(0)
                x.faddp(1);                                // 5C8A34
                float len2 = x.fstp32();                    // 5C8A36 [esp+0x10]

                x.fld(len2);                               // 5C8A3A
                x.fldz();                                  // 5C8A3E
                x.fldst(0);                                // 5C8A40
                x.fucomp(2);                               // 5C8A42
                status = x.fnstsw();                       // 5C8A44
                x.fstp(1);                                 // 5C8A46
                if (test_parity(status, 0x44)) {            // 5C8A4B jnp leaves
                    x.fstp(0);                             // 5C8A51
                    float* basis = vec3_normalize(&nrm[1]); // 5C8A4D ESI = [esp+0x5C]
                    (void)basis;
                    x.fld(t20);                            // 5C8A58 [esp+0x20]
                    float angle = x.fstp32();               // 5C8A61 [esp]
                    // 5C8A65: ESI = EAX (the normalize return with the low
                    // half overwritten by the fnstsw above - kept as the
                    // stale value the lift shows).
                    vfx_ground_hit_dispatch(reinterpret_cast<float*>(
                        static_cast<std::uintptr_t>(reinterpret_cast<std::uintptr_t>(basis) & 0xFFFF0000u) |
                        status), angle, angle);             // 5C8A8C
                } else {
                    mtx[3] = x.fst32();                    // 5C8A6D [esp+0x6c]
                    mtx[4] = x.fstp32();                   // 5C8A71 [esp+0x70]
                    x.fld1();                              // 5C8A76
                    mtx[5] = x.fst32();                     // 5C8A7C [esp+0x78] after push
                    mtx[6] = x.fstp32();                    // 5C8A80 [esp+0x7c]
                    x.fld(t20);                            // 5C8A84 [esp+0x24] = [esp+0x20]
                    float angle = x.fstp32();               // 5C8A88 [esp]
                    vfx_ground_hit_dispatch(reinterpret_cast<float*>(cursor), angle, angle); // 5C8A8C
                }

                // ---- second matrix block and geometry query ---------------
                x.fld(rec->f8C);                           // 5C8A91
                float f8C = x.fstp32();                     // 5C8A9B [esp+0x10]
                x.fld(rec->f90);                           // 5C8A9F
                float f90 = x.fstp32();                     // 5C8AA9 [esp+0x20]
                x.fld(rec->f88);                           // 5C8AAE
                cursor->f30 = x.fstp32();                      // 5C8AB5 [ebx-0x18]
                x.fld(t10);                            // 5C8AB8 [esp+0x18]
                cursor->f34 = x.fstp32();                   // 5C8ABC -> f34
                x.fld(t20);                            // 5C8ABF [esp+0x28]
                cursor->f38 = x.fstp32();                   // 5C8AC3 -> f38
                x.fld1();                                  // 5C8AC6
                cursor->f3C = x.fstp32();                      // 5C8AC8 [ebx-0xc]
                geometry_query_leaf(cursor, cursor);       // 5C8ACB (EDX = rec->p00)
                x.fld(rec->f120);                           // 5C8AD0
                float f120 = x.fstp32();                    // 5C8AD6 -> [esp+0x1C]
                x.fld(rec->f124);                           // 5C8ADE
                float f124 = x.fstp32();                    // 5C8AE7 -> [esp+0x10]
                x.fld(cursor->f30);                           // 5C8AEB [ebx-0x18]
                x.faddMem(rec->f11C);                       // 5C8AEE
                cursor->f30 = x.fstp32();                      // 5C8AF4
                x.fld(cursor->f34);                           // 5C8AF7 [ebx-0x14]
                x.faddMem(f120);                           // 5C8AFA [esp+0x1C]
                cursor->f34 = x.fstp32();                      // 5C8AFE
                x.fld(f124);                               // 5C8B01 [esp+0x10]
                x.faddMem(cursor->f38);                       // 5C8B05 [ebx-0x10]
                cursor->f38 = x.fstp32();                      // 5C8B08
                x.fld1();                                  // 5C8B0B
                cursor->f3C = x.fst32();                       // 5C8B0D
                x.fld1();                                  // 5C8B10
                x.fldz();                                  // 5C8B12
                x.fxch(1);                                 // 5C8B14
                x.fxch(2);                                 // 5C8B16
                x.fxch(1);                                 // 5C8B18
                (void)f8C;
                (void)f90;
                (void)basis3;
            }

            // ---- shared tail (L_005C8B1A): colour lanes and vertex tail -----
            x.fld(params->f78);                            // 5C8B1A [edx+0x78]
            x.fsubrSt0(3);                                 // 5C8B21
            x.fmulMem(rec->fBC);                           // 5C8B23
            x.fld(vec->x);                                 // 5C8B29 [eax] = ctx->vec
            x.fmulMem(params->f78);                        // 5C8B2B
            x.faddp(1);                                    // 5C8B2E
            cursor->f40 = x.fstp32();                          // 5C8B30 [ebx-8]
            x.fld(params->f78);                            // 5C8B33
            x.fsubrSt0(3);                                 // 5C8B36
            x.fmulMem(rec->fC0);                           // 5C8B38
            x.fld(vec->y);                                 // 5C8B3E [eax+4]
            x.fmulMem(params->f78);                        // 5C8B41
            x.faddp(1);                                    // 5C8B44
            cursor->f44 = x.fstp32();                          // 5C8B46 [ebx-4]
            x.fld(params->f78);                            // 5C8B49
            x.fsubrSt0(3);                                 // 5C8B4C
            x.fmulMem(rec->fC4);                           // 5C8B4E
            x.fld(params->f78);                            // 5C8B54
            x.fmulMem(vec->z);                             // 5C8B57 [eax+8]
            x.faddp(1);                                    // 5C8B5A
            cursor->f48 = x.fstp32();                          // 5C8B5C [ebx]
            if (params->mode70 == 1) {                     // 5C8B5E
                x.fld(params->f74);                        // 5C8B64
                x.fldst(1);                                // 5C8B67
                x.fucompp();                               // 5C8B69
                status = x.fnstsw();                       // 5C8B6B
                if (!test_parity(status, 0x44)) {           // 5C8B70 jp
                    x.fld(rec->fC8);                       // 5C8B72
                } else {
                    x.fld(vec->w);                         // 5C8B80 [eax+0xc]
                    x.fmulMem(rec->fC8);                   // 5C8B83
                    x.fmulMem(params->f74);                // 5C8B89
                }
            } else {
                x.fld(params->f74);                        // 5C8B8E
                x.fsubrSt0(3);                             // 5C8B97
                x.fmulMem(rec->fC8);                       // 5C8B99
                x.fld(vec->w);                             // 5C8B9F [eax+0xc]
                x.fmulMem(params->f74);                    // 5C8BA2
                x.faddp(1);                                // 5C8BA5
                float t = x.fstp32();                      // 5C8BA7 [esp+0x1C]
                x.fld(t);                                  // 5C8BAB
            }
            cursor->f4C = x.fstp32();                        // 5C8BAF [ebx+4]
            ++i;                                           // 5C8BBD
            x.fld(rec->fCC);                               // 5C8BB7
            lane[2] = x.fstp32();                           // 5C8BBE [ebx+8] = f50
            lane += 25;                                    // 5C8BC1 ebx += 0x64
            x.fld(rec->fD0);                               // 5C8BC4
            lane[-22] = x.fstp32();                         // 5C8BCE [ebx-0x58] = f54
            x.fld(rec->fD4);                               // 5C8BD1
            lane[-21] = x.fstp32();                         // 5C8BD7 [ebx-0x54] = f58
            x.fld(rec->fD8);                               // 5C8BDA
            lane[-20] = x.fstp32();                         // 5C8BE0 [ebx-0x50] = f5C
            x.fild(rec->i14);                              // 5C8BE3
            x.fmulMem(g_vfxIntToFloat);                    // 5C8BE6 [0xa178f8]
            lane[-19] = x.fstp32();                         // 5C8BEC [ebx-0x4c] = f60
            if (i >= count)                                // 5C8BEF / 5C8BF2 jl
                break;
            ++cursor;                                      // 5C8BB2 [esp+0x18] += 0x64
            lane = reinterpret_cast<float*>(cursor) + 18;   // ebx back to cursor + 0x48
        }
        x.fstp(0);                                         // 5C8BFC
        x.fstp(0);                                         // 5C8BFE
        x.fstp(0);                                         // 5C8C00
        return cursor;
    }
}
}
