// B12-render continuation 16: VFX ground-hit query 0x005C9350 (complete).
//
// The largest of the ground-hit queries, and the closest sibling of
// 005CB780: the loop transforms the record position, tests it against the
// record's +0xFC..+0x108 reference point, normalizes the hit vector, builds
// two orthogonal bases, projects the vertex rows on them, runs the
// axis-angle matrix and the geometry query, then writes the colour lanes.
// It has two copies of the loop: the default one (record ESI, matrix EDI,
// cursor EDX, lane EBX) and the kind294 4/5 one at L_005C9C97 (record EDI,
// matrix ESI, cursor and lane EBX/EDX handled inside).  Both copies are
// reconstructed here; the second one inlines the three column rotations
// (0x8990F0 / 0x898F90 / 0x899040, applied only when the record angle differs
// from the persistent value) where the first calls the mode dispatch
// (0x899210), and it runs the axis-angle matrix + geometry query on both arms
// of its squared-length test.
//
// Every x87 instruction of the PE body is transcribed through X87Stack
// (X87Stack.h), keyed by the PE opcode byte (tools/draft_005C9350.txt is the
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
void RotateMatrixColumns01(float angle); // 0x008990F0 render::Matrix4x3
void RotateMatrixColumns12(float angle); // 0x00898F90
void RotateMatrixColumns02(float angle); // 0x00899040 render::Matrix4x3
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
void RotateOrientationPairs(float angle); // 0x00898F90 render::TypeUpdateState (this in ESI)
// @lift 005C9350
// @this none (all arguments on the stack)
// @class render::VfxTypeUpdateRecord
// @extra 0x0 (rec->p00: `rd32((_r_esi))` has no displacement), 0x14 (fild dword
//      [esi+0x14], which the checker does not count)
// @branches 37
// @indirect 0
// @cc ret 0x20 (eight stack arguments) - records [ebp+8], count [ebp+0xC],
//      indices [ebp+0x10], plane [ebp+0x14] (vec4 at +0x38..+0x44), context
//      [ebp+0x18], params [ebp+0x1C], output cursor [ebp+0x20]; [ebp+0x24] is
//      never read; the advanced cursor is returned in EAX
//
// Name from tools/remaining.tsv (vfx_ground_hit_query, LIKELY).
void* QueryVfxGroundHit(VfxKernelVertex* out, VfxTypeUpdateRecord* records,
                        int count, const int* indices, void* plane,
                        VfxKernelContext* ctx, VfxKernelParams* params,
                        std::uint32_t arg24)
{
    (void)arg24;
    X87Stack x;
    std::uint32_t status = 0;

    if (params->kind294 == 4 || params->kind294 == 5) {
        // ===================================================================
        // Second copy (L_005C9C97): the same per-record loop with the record
        // in EDI and the +0x00 matrix in ESI; the three column rotations are
        // inlined and applied conditionally (5C9DD0) instead of the mode
        // dispatch of the first copy.
        // ===================================================================
        int i = 0;                          // [esp+0x44]
        if (count <= 0)                     // 5C9CA3 jle L_005CA7B9
            return out;                     // EDX at entry
        const VfxKernelVec3* vec = ctx->vec; // 5C9CAE EAX = [ebp+0x18]->+0x38
        x.fldz();                           // 5C9CAC
        x.fld1();                           // 5C9CB1
        x.fld1();                           // 5C9CB3
        // 5C9CB5 [esp+0x114] = vec (spilled; reloaded at 5CA6BA).
        VfxKernelVertex* cursor = out;      // EDX
        for (;;) {
            if (i != 0)
                x.fxch(2);                  // 5C9CC1 (loop-head rotation)
            VfxTypeUpdateRecord* r = reinterpret_cast<VfxTypeUpdateRecord*>(
                reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5C9CC3-5C9CD3 (EDI)
            const float* m2 = reinterpret_cast<const float*>(
                static_cast<std::uintptr_t>(r->p00)); // 5C9CDC ESI; [esp+0x58]
            // 5C9CE0 [esp+0x14] = r (spilled; reloaded at 5CA629).
            float s10 = 0.0f;               // [esp+0x10]
            float s18 = 0.0f;               // [esp+0x18]
            float s30 = 0.0f;               // [esp+0x30]

            // ---- four-angle compare against the persistent triple ----------
            x.fld(r->f10C);                 // 5C9CD6 [edi+0x10c]
            x.fldst(3);                     // 5C9CDE
            x.fucompp();                    // 5C9CE4
            status = x.fnstsw();            // 5C9CEA
            bool same2 = !test_parity(status, 0x44); // 5C9CEF jp L_005C9D4E
            if (same2) {
                x.fld(r->f110);             // 5C9CF1
                x.fldst(3);                 // 5C9CF7
                x.fucompp();                // 5C9CF9
                status = x.fnstsw();        // 5C9CFB
                same2 = !test_parity(status, 0x44);
            }
            if (same2) {
                x.fld(r->f114);             // 5C9D02
                x.fldst(3);                 // 5C9D08
                x.fucompp();                // 5C9D0A
                status = x.fnstsw();        // 5C9D0C
                same2 = !test_parity(status, 0x44);
            }
            if (same2) {
                x.fld(r->f118);             // 5C9D13
                x.fldst(2);                 // 5C9D19
                x.fucompp();                // 5C9D1B
                status = x.fnstsw();        // 5C9D1D
                same2 = !test_parity(status, 0x44);
            }

            if (same2) {
                // ---- fast path: the vertex matrix is the persistent value --
                x.fxch(2);                  // 5C9D24
                cursor->f00 = x.fst32();    // 5C9D26 [edx]
                cursor->f04 = x.fst32();    // 5C9D28 [ebx-0x44]
                cursor->f08 = x.fst32();    // 5C9D2B [ebx-0x40]
                cursor->f0C = x.fst32();    // 5C9D2E [ebx-0x3c]
                cursor->f10 = x.fst32();    // 5C9D31 [ebx-0x38]
                cursor->f14 = x.fst32();    // 5C9D34 [ebx-0x34]
                cursor->f18 = x.fst32();    // 5C9D37 [ebx-0x30]
                cursor->f1C = x.fst32();    // 5C9D3A [ebx-0x2c]
                cursor->f20 = x.fst32();    // 5C9D3D [ebx-0x28]
                cursor->f24 = x.fst32();    // 5C9D40 [ebx-0x24]
                cursor->f28 = x.fst32();    // 5C9D43 [ebx-0x20]
                cursor->f2C = x.fst32();    // 5C9D46 [ebx-0x1c]
                // 5C9D49 jmp L_005CA6B4 (the lane section below).
            } else {
                // ---- general path (L_005C9D4E) -----------------------------
                x.fstp(0);                  // 5C9D4E
                cursor->f00 = x.fst32();    // 5C9D50 [edx]
                cursor->f14 = x.fst32();    // 5C9D52 [ebx-0x34]
                cursor->f28 = x.fst32();    // 5C9D55 [ebx-0x20]
                cursor->f3C = x.fstp32();   // 5C9D58 [ebx-0xc]
                cursor->f04 = x.fst32();    // 5C9D5B [ebx-0x44]
                cursor->f08 = x.fst32();    // 5C9D5E [ebx-0x40]
                cursor->f0C = x.fst32();    // 5C9D61 [ebx-0x3c]
                cursor->f10 = x.fst32();    // 5C9D64 [ebx-0x38]
                cursor->f18 = x.fst32();    // 5C9D67 [ebx-0x30]
                cursor->f1C = x.fst32();    // 5C9D6A [ebx-0x2c]
                cursor->f20 = x.fst32();    // 5C9D6D [ebx-0x28]
                cursor->f24 = x.fst32();    // 5C9D70 [ebx-0x24]
                cursor->f2C = x.fst32();    // 5C9D73 [ebx-0x1c]
                cursor->f30 = x.fst32();    // 5C9D76 [ebx-0x18]
                cursor->f34 = x.fst32();    // 5C9D79 [ebx-0x14]
                cursor->f38 = x.fst32();    // 5C9D7C [ebx-0x10]

                // ---- rec +0x28..0x30 over the persistent value --------------
                x.fld(r->f2C);             // 5C9D7F [edi+0x2c]
                s10 = x.fstp32();          // 5C9D82 [esp+0x10]
                x.fld(r->f30);             // 5C9D86 [edi+0x30]
                s30 = x.fstp32();          // 5C9D89 [esp+0x30]
                x.fld(r->f28);             // 5C9D8D [edi+0x28]
                cursor->f00 = x.fstp32();  // 5C9D90 [edx]
                cursor->f04 = x.fst32();   // 5C9D92
                cursor->f08 = x.fst32();   // 5C9D95
                cursor->f0C = x.fst32();   // 5C9D98
                cursor->f10 = x.fst32();   // 5C9D9B
                x.fld(s10);               // 5C9D9E [esp+0x10]
                cursor->f14 = x.fstp32();  // 5C9DA2
                cursor->f18 = x.fst32();   // 5C9DA5
                cursor->f1C = x.fst32();   // 5C9DA8
                cursor->f20 = x.fst32();   // 5C9DAB
                cursor->f24 = x.fst32();   // 5C9DAE
                x.fld(s30);               // 5C9DB1 [esp+0x30]
                cursor->f28 = x.fstp32();  // 5C9DB5
                cursor->f2C = x.fst32();   // 5C9DB8 [ebx-0x1c] (fst, keeps)

                // ---- conditional column rotations -------------------------
                // Each block compares one record angle with the persistent
                // value and calls the rotation only when they differ (the
                // jnp skips the call when the compare is exactly equal).
                x.fld(r->f58);            // 5C9DBB [edi+0x58]
                s30 = x.fstp32();         // 5C9DBE [esp+0x30]
                x.fld(r->f5C);            // 5C9DC2 [edi+0x5c]
                s18 = x.fstp32();         // 5C9DC5 [esp+0x18]
                x.fld(r->f60);            // 5C9DC9 [edi+0x60]
                s10 = x.fstp32();         // 5C9DCC [esp+0x10]
                x.fld(s10);               // 5C9DD0 [esp+0x10]
                x.fldst(0);               // 5C9DD4
                x.fldst(2);               // 5C9DD6
                x.fucompp();              // 5C9DD8
                status = x.fnstsw();      // 5C9DDA
                if (test_parity(status, 0x44)) { // 5C9DDF jnp L_005C9DFA
                    x.fstp(1);            // 5C9DE2
                    RotateMatrixColumns01(x.fstp32()); // 5C9DE6 [esp]; 5C9DE9 call 0x8990f0
                    x.fldz();             // 5C9DEE
                    // 5C9DF0/5C9DF4 restore EDX ([esp+0x2C]) and ESI ([esp+0x58]).
                } else {
                    x.fstp(0);            // 5C9DFA
                }
                x.fld(s30);               // 5C9DFC [esp+0x30]
                x.fldst(0);               // 5C9E00
                x.fldst(2);               // 5C9E02
                x.fucompp();              // 5C9E04
                status = x.fnstsw();      // 5C9E06
                if (test_parity(status, 0x44)) { // 5C9E0B jnp L_005C9E26
                    x.fstp(1);            // 5C9E0E
                    RotateOrientationPairs(x.fstp32()); // 5C9E12 [esp]; 5C9E15 call 0x898f90
                    x.fldz();             // 5C9E1A
                    // 5C9E1C/5C9E20 restore EDX and ESI.
                } else {
                    x.fstp(0);            // 5C9E26
                }
                x.fld(s18);               // 5C9E28 [esp+0x18]
                x.fldst(0);               // 5C9E2C
                x.fucomp(2);              // 5C9E2E
                status = x.fnstsw();      // 5C9E30
                x.fstp(1);                // 5C9E32
                if (test_parity(status, 0x44)) { // 5C9E37 jnp L_005C9E4A
                    RotateMatrixColumns02(x.fstp32()); // 5C9E3C [esp]; 5C9E3F call 0x899040
                } else {
                    x.fstp(0);            // 5C9E4A
                }

                // ---- transform the position by the +0x00 matrix -----------
                // ESI = the record's +0x00 matrix, EDI = the record.
                float pos0 = 0.0f, pos1 = 0.0f, pos2 = 0.0f, pos3 = 0.0f; // [esp+0x48..0x54]
                float hit[4] = {0.0f, 0.0f, 0.0f, 0.0f};  // [esp+0x1C..0x28]
                x.fld(m2[4]);                      // 5C9E4C [esi+0x10]
                x.fmulMem(r->f8C);                 // 5C9E4F [edi+0x8c]
                x.fld(m2[0]);                      // 5C9E55 [esi]
                x.fmulMem(r->f88);                 // 5C9E5B
                x.faddp(1);                        // 5C9E5D
                x.fld(m2[8]);                      // 5C9E5F [esi+0x20]
                x.fmulMem(r->f90);                 // 5C9E62
                x.faddp(1);                        // 5C9E68
                x.fld(m2[12]);                     // 5C9E6A [esi+0x30]
                x.fmulMem(r->f94);                 // 5C9E6D
                x.faddp(1);                        // 5C9E73
                pos0 = x.fstp32();                 // 5C9E75 [esp+0x48]
                x.fld(m2[5]);                      // 5C9E79 [esi+0x14]
                x.fmulMem(r->f8C);                 // 5C9E7C
                x.fld(m2[1]);                      // 5C9E82 [esi+4]
                x.fmulMem(r->f88);                 // 5C9E85
                x.faddp(1);                        // 5C9E8B
                x.fld(m2[9]);                      // 5C9E8D [esi+0x24]
                x.fmulMem(r->f90);                 // 5C9E90
                x.faddp(1);                        // 5C9E96
                x.fld(m2[13]);                     // 5C9E98 [esi+0x34]
                x.fmulMem(r->f94);                 // 5C9E9B
                x.faddp(1);                        // 5C9EA1
                pos1 = x.fstp32();                 // 5C9EA3 [esp+0x4c]
                x.fld(m2[6]);                      // 5C9EA7 [esi+0x18]
                x.fmulMem(r->f8C);                 // 5C9EAA
                x.fld(m2[2]);                      // 5C9EB0 [esi+8]
                x.fmulMem(r->f88);                 // 5C9EB3
                x.faddp(1);                        // 5C9EB9
                x.fld(m2[10]);                     // 5C9EBB [esi+0x28]
                x.fmulMem(r->f90);                 // 5C9EBE
                x.faddp(1);                        // 5C9EC4
                x.fld(m2[14]);                     // 5C9EC6 [esi+0x38]
                x.fmulMem(r->f94);                 // 5C9EC9
                x.faddp(1);                        // 5C9ECF
                pos2 = x.fstp32();                 // 5C9ED1 [esp+0x50]
                x.fld(m2[7]);                      // 5C9ED5 [esi+0x1c]
                x.fmulMem(r->f8C);                 // 5C9ED8
                x.fld(m2[3]);                      // 5C9EDE [esi+0xc]
                x.fmulMem(r->f88);                 // 5C9EE1
                x.faddp(1);                        // 5C9EE7
                x.fld(m2[11]);                     // 5C9EE9 [esi+0x2c]
                x.fmulMem(r->f90);                 // 5C9EEC
                x.faddp(1);                        // 5C9EF2
                x.fld(m2[15]);                     // 5C9EF4 [esi+0x3c]
                x.fmulMem(r->f94);                 // 5C9EF7
                x.faddp(1);                        // 5C9EFD
                pos3 = x.fstp32();                 // 5C9EFF [esp+0x54]

                // ---- add the record translation ----------------------------
                x.fld(r->f11C);                    // 5C9F03
                x.faddMem(pos0);                   // 5C9F09 [esp+0x48]
                pos0 = x.fstp32();                 // 5C9F0D
                hit[0] = pos0;                     // 5C9F11/5C9F19 [esp+0x1c]
                x.fld(pos1);                       // 5C9F15 [esp+0x4c]
                x.faddMem(r->f120);                // 5C9F1D
                hit[3] = pos3;                     // 5C9F23/5C9F27 [esp+0x28]
                pos1 = x.fstp32();                 // 5C9F2B [esp+0x4c]
                hit[1] = pos1;                     // 5C9F2F/5C9F37 [esp+0x20]
                x.fld(pos2);                       // 5C9F33 [esp+0x50]
                x.faddMem(r->f124);                // 5C9F3B
                pos2 = x.fstp32();                 // 5C9F41 [esp+0x50]
                hit[2] = pos2;                     // 5C9F45/5C9F4D [esp+0x24]

                // ---- hit point against +0xFC..+0x108 -----------------------
                x.fld(pos0);                       // 5C9F49 [esp+0x48]
                x.fldst(0);                        // 5C9F51
                x.fld(r->fFC);                     // 5C9F53 [edi+0xfc]
                x.fucompp();                       // 5C9F59
                status = x.fnstsw();               // 5C9F5B
                bool atPoint2 = !test_parity(status, 0x44); // 5C9F60 jp L_005C9FC7
                if (atPoint2) {
                    x.fld(pos1);                   // 5C9F62 [esp+0x4c]
                    x.fld(r->f100);                // 5C9F66 [edi+0x100]
                    x.fucompp();                   // 5C9F6C
                    status = x.fnstsw();           // 5C9F6E
                    atPoint2 = !test_parity(status, 0x44);
                }
                if (atPoint2) {
                    x.fld(pos2);                   // 5C9F75 [esp+0x50]
                    x.fld(r->f104);                // 5C9F79 [edi+0x104]
                    x.fucompp();                   // 5C9F7F
                    status = x.fnstsw();           // 5C9F81
                    atPoint2 = !test_parity(status, 0x44);
                }
                if (atPoint2) {
                    x.fld(pos3);                   // 5C9F88 [esp+0x54]
                    x.fld(r->f108);                // 5C9F8C [edi+0x108]
                    x.fucompp();                   // 5C9F92
                    status = x.fnstsw();           // 5C9F94
                    atPoint2 = !test_parity(status, 0x44);
                }
                if (atPoint2) {
                    x.fstp(0);                     // 5C9FA1
                    hit[0] = r->f10C;              // 5C9F9B/5C9FAF
                    hit[1] = r->f110;              // 5C9FA3/5C9FB9
                    hit[2] = r->f114;              // 5C9FA9/5C9FBD
                    hit[3] = r->f118;              // 5C9FB3/5C9FC1
                } else {
                    x.fsubMem(r->fFC);             // 5C9FC7 [edi+0xfc]
                    hit[0] = x.fstp32();           // 5C9FCD [esp+0x1c]
                    x.fld(hit[1]);                 // 5C9FD1 [esp+0x20]
                    x.fsubMem(r->f100);            // 5C9FD5 [edi+0x100]
                    hit[1] = x.fstp32();           // 5C9FDB [esp+0x20]
                    x.fld(hit[2]);                 // 5C9FDF [esp+0x24]
                    x.fsubMem(r->f104);            // 5C9FE3 [edi+0x104]
                    hit[2] = x.fstp32();           // 5C9FE9 [esp+0x24]
                }

                // ---- normalize the delta, build the basis -----------------
                vec3_normalize(hit);                       // 5C9FF1 (ESI = &hit[0])
                float nrm[4] = {0.0f, 0.0f, 0.0f, 0.0f};   // [esp+0x90..0x9C]
                x.fld(hit[1]);                             // 5C9FF6 [esp+0x20]
                x.fldst(0);                                // 5C9FFA
                x.fldz();                                  // 5C9FFC
                x.fmul(1);                                 // 5C9FFE fmul st(1), st(0)
                x.fld(hit[2]);                             // 5CA000 [esp+0x24]
                x.fldst(0);                                // 5CA004
                x.fsubSt0(3);                              // 5CA006 fsub st(3)
                nrm[0] = x.fstp32();                        // 5CA008 [esp+0x90]
                x.fld(hit[0]);                             // 5CA016 [esp+0x1c]
                x.fldst(0);                                // 5CA021
                x.fmulSt0(3);                              // 5CA023 fmul st(3)
                x.fxch(2);                                 // 5CA025
                x.fmulp(3);                                // 5CA027
                x.fldst(1);                                // 5CA029
                x.fsubSt0(3);                              // 5CA02B fsub st(3)
                nrm[1] = x.fstp32();                        // 5CA02D [esp+0x94]
                x.fsubp(3);                                // 5CA042
                x.fxch(2);                                 // 5CA044
                nrm[2] = x.fstp32();                        // 5CA046 [esp+0x98]
                x.fld1();                                  // 5CA054
                nrm[3] = x.fst32();                         // 5CA05D [esp+0x9c] (fst)
                x.fxch(3);                                 // 5CA06B
                x.faddp(2);                                // 5CA06D
                x.faddp(1);                                // 5CA076
                s10 = x.fstp32();                          // 5CA078 [esp+0x10]

                // ---- wrap the angle inline and take acos -------------------
                // The wrap is 0x004C1FC0 inlined: subtract the two shared
                // doubles at 0xA17868 / 0xA176D0 (g_double_A17868 /
                // g_hermite1 in RenderGlobals.h / VfxCurve.h) and fold with
                // g_float_992668.
                x.fld(s10);                                // 5CA07C [esp+0x10]
                x.fld(g_double_A17868);                    // 5CA080 qword [0xa17868]
                x.fsubrSt0(1);                             // 5CA086
                s10 = x.fstp32();                          // 5CA088 [esp+0x10]
                x.fld(s10);                                // 5CA08C
                x.fldz();                                  // 5CA090
                x.fcom(1);                                 // 5CA092
                status = x.fnstsw();                       // 5CA094
                x.fstp(1);                                 // 5CA096
                if (!test_parity(status, 0x41)) {           // 5CA09B jp L_005CA0A1
                    x.fxch(1);                             // 5CA09D (not in the lift)
                } else {
                    x.fstp(1);                             // 5CA0A1
                    x.fld(g_float_992668);                 // 5CA0A3 [0x992668]
                }
                s18 = x.fstp32();                          // 5CA0A9 [esp+0x18]
                x.fld(s18);                                // 5CA0AD [esp+0x18]
                x.fld(g_hermite1);                         // 5CA0B1 qword [0xa176d0]
                x.fsubrSt0(1);                             // 5CA0B7
                s10 = x.fstp32();                          // 5CA0B9 [esp+0x10]
                x.fld(s10);                                // 5CA0BD [esp+0x10]
                x.fcomp(2);                                // 5CA0C1 fcomp st(2)
                status = x.fnstsw();                       // 5CA0C3
                x.fstp(1);                                 // 5CA0C5
                if (!((status >> 8) & 1u)) {                // 5CA0C7 test ah, 1 (C0)
                    x.fstp(0);                             // 5CA0CC
                } else {
                    x.fstp(1);                             // 5CA0D0
                }
                s18 = x.fstp32();                          // 5CA0D2 [esp+0x18]
                x.fld(s18);                                // 5CA0D6 [esp+0x18]
                (void)AcosThunk(static_cast<float>(x.st(0))); // 5CA0DA call 0x8f1bd6
                s10 = x.fstp32();                          // 5CA0DF [esp+0x10]
                x.fld(s10);                                // 5CA0E3 [esp+0x10]
                s18 = x.fstp32();                          // 5CA0E7 [esp+0x18]

                // ---- squared length of the basis vector -------------------
                x.fld(nrm[1]);                             // 5CA0EB [esp+0x94]
                x.fld(nrm[0]);                             // 5CA0F2 [esp+0x90]
                x.fld(nrm[2]);                             // 5CA0F9 [esp+0x98]
                x.fldst(1);                                // 5CA100
                x.fmulp(2);                                // 5CA102
                x.fldst(2);                                // 5CA104
                x.fmulp(3);                                // 5CA106
                x.fxch(1);                                 // 5CA108
                x.faddp(2);                                // 5CA10A
                x.fmul(0);                                 // 5CA10C fmul st(0), st(0)
                x.faddp(1);                                // 5CA10E
                s10 = x.fstp32();                          // 5CA110 [esp+0x10]
                x.fld(s10);                                // 5CA114 [esp+0x10]
                x.fldz();                                  // 5CA118
                x.fldst(0);                                // 5CA11A
                x.fucomp(2);                               // 5CA11C
                status = x.fnstsw();                       // 5CA11E
                x.fstp(1);                                 // 5CA120

                float axisLow[4] = {0.0f, 0.0f, 0.0f, 0.0f}; // [esp+0xF4..0x100] (first arm)
                float axis[4] = {0.0f, 0.0f, 0.0f, 0.0f};    // [esp+0x104..0x110] (second arm)
                float mtxC[16] = {0};                        // [esp+0xA0..0xDC]

                if (test_parity(status, 0x44)) {            // 5CA125 jnp L_005CA1D5
                    // ---- first arm (L_005CA12B): normalized axis at 0xF4 ---
                    x.fstp(0);                             // 5CA132
                    vec3_normalize(axisLow);               // 5CA12B/5CA134 (ESI = [esp+0xF4])
                    x.fld1();                              // 5CA139
                    mtxC[0] = x.fst32();                    // 5CA13B [esp+0xa0]
                    x.fldz();                              // 5CA143
                    mtxC[1] = x.fst32();                    // 5CA147 [esp+0xa8] -> 0xa4
                    mtxC[2] = x.fst32();                    // 5CA155 [esp+0xac] -> 0xa8
                    mtxC[3] = x.fst32();                    // 5CA15C [esp+0xb0] -> 0xac
                    mtxC[4] = x.fst32();                    // 5CA163 [esp+0xb4] -> 0xb0
                    mtxC[6] = x.fst32();                    // 5CA16A [esp+0xbc] -> 0xb8
                    mtxC[7] = x.fst32();                    // 5CA171 [esp+0xc0] -> 0xbc
                    mtxC[8] = x.fst32();                    // 5CA178 [esp+0xc4] -> 0xc0
                    mtxC[9] = x.fst32();                    // 5CA17F [esp+0xc8] -> 0xc4
                    mtxC[11] = x.fst32();                   // 5CA186 [esp+0xd0] -> 0xcc
                    mtxC[12] = x.fst32();                   // 5CA18D [esp+0xd4] -> 0xd0
                    mtxC[13] = x.fst32();                   // 5CA194 [esp+0xd8] -> 0xd4
                    mtxC[14] = x.fstp32();                  // 5CA19B [esp+0xdc] -> 0xd8
                    mtxC[5] = x.fst32();                    // 5CA1A2 [esp+0xb8] -> 0xb4
                    mtxC[10] = x.fst32();                   // 5CA1A9 [esp+0xcc] -> 0xc8
                    mtxC[15] = x.fstp32();                  // 5CA1B0 [esp+0xe0] -> 0xdc
                    x.fld(s18);                            // 5CA1B7 [esp+0x1c] -> 0x18
                    float ang = x.fstp32();                 // 5CA1BB [esp] argument
                    BuildAxisAngleRotation(&mtxC[0], axisLow, ang); // 5CA1BE (EDI = 0xA0, ESI = 0xF4)
                    // 5CA1C3 ESI = [esp+0x2C] (cursor), EDX = EAX.
                    geometry_query_leaf(cursor, cursor);   // 5CA1C7/5CA1C8 pushes, 5CA1CB call
                    // 5CA1D0 jmp L_005CA28F.
                } else {
                    // ---- second arm (L_005CA1D5): axis at 0x104 -------------
                    axis[0] = x.fst32();                    // 5CA1D5 [esp+0x104]
                    axis[1] = x.fst32();                    // 5CA1DD [esp+0x10C] -> 0x108
                    x.fld1();                              // 5CA1EB
                    axis[2] = x.fst32();                    // 5CA1F4 [esp+0x110] -> 0x10C
                    axis[3] = x.fst32();                    // 5CA1FB [esp+0x114] -> 0x110
                    mtxC[0] = x.fst32();                    // 5CA202 [esp+0xa4] -> 0xa0
                    mtxC[5] = x.fst32();                    // 5CA209 [esp+0xb8] -> 0xb4
                    mtxC[10] = x.fst32();                   // 5CA210 [esp+0xcc] -> 0xc8
                    mtxC[15] = x.fstp32();                  // 5CA217 [esp+0xe0] -> 0xdc
                    mtxC[1] = x.fst32();                    // 5CA21E [esp+0xa8] -> 0xa4
                    mtxC[2] = x.fst32();                    // 5CA225 [esp+0xac] -> 0xa8
                    mtxC[3] = x.fst32();                    // 5CA22C [esp+0xb0] -> 0xac
                    mtxC[4] = x.fst32();                    // 5CA233 [esp+0xb4] -> 0xb0
                    mtxC[6] = x.fst32();                    // 5CA23A [esp+0xbc] -> 0xb8
                    mtxC[7] = x.fst32();                    // 5CA241 [esp+0xc0] -> 0xbc
                    mtxC[8] = x.fst32();                    // 5CA248 [esp+0xc4] -> 0xc0
                    mtxC[9] = x.fst32();                    // 5CA24F [esp+0xc8] -> 0xc4
                    mtxC[11] = x.fst32();                   // 5CA256 [esp+0xd0] -> 0xcc
                    mtxC[12] = x.fst32();                   // 5CA25D [esp+0xd4] -> 0xd0
                    mtxC[13] = x.fst32();                   // 5CA264 [esp+0xd8] -> 0xd4
                    mtxC[14] = x.fstp32();                  // 5CA26B [esp+0xdc] -> 0xd8
                    x.fld(s18);                            // 5CA272 [esp+0x1c] -> 0x18
                    float ang = x.fstp32();                 // 5CA276 [esp] argument
                    BuildAxisAngleRotation(&mtxC[0], axis, ang); // 5CA279 (EDI = 0xA0, ESI = 0x104)
                    geometry_query_leaf(cursor, cursor);   // 5CA282/5CA283 pushes, 5CA286 call
                    // 5CA28B ESI = [esp+0x2C] (cursor).
                }

                // ---- project the vertex rows on the basis -----------------
                // ESI = cursor ([esp+0x2C]) at L_005CA28F.
                float tmp[4] = {0.0f, 0.0f, 0.0f, 0.0f};   // [esp+0x5C..0x68]
                float s34 = 0.0f, s38 = 0.0f, s3C = 0.0f;   // [esp+0x34..0x3C]
                float s70 = 0.0f, s74 = 0.0f, s78 = 0.0f;   // [esp+0x70..0x78]
                float s80 = 0.0f, s84 = 0.0f, s88 = 0.0f;   // [esp+0x80..0x88]
                float sE4 = 0.0f, sE8 = 0.0f, sEC = 0.0f;   // [esp+0xE4..0xEC]
                // 5CA2E4/5CA2F8/5CA30C spill hit[0..2] through EDI/ECX/EDX for
                // the memory operands below; 5CA306/5CA312 spill hit[3]
                // ([esp+0x7C], dead).  Same for 5CA3BF..5CA3F2 below.
                s70 = hit[0];                              // 5CA2E4/5CA2FE [esp+0x70]
                s74 = hit[1];                              // 5CA2EA/5CA2F8 [esp+0x74]
                s78 = hit[2];                              // 5CA2F0/5CA30C [esp+0x78]
                x.fld(cursor->f10);                        // 5CA28F [ebx-0x38]
                x.fldz();                                  // 5CA292
                x.fmul(1);                                 // 5CA294 fmul st(1), st(0)
                x.fld(cursor->f00);                        // 5CA296 [esi]
                // 5CA298 ESI = [esp+0x5C] (tmp).
                x.fmulSt0(1);                              // 5CA29C fmul st(1)
                x.faddp(2);                                // 5CA29E
                x.fld(cursor->f20);                        // 5CA2A0 [ebx-0x28]
                x.faddp(2);                                // 5CA2A3
                x.fxch(1);                                 // 5CA2A5
                tmp[0] = x.fstp32();                        // 5CA2A7 [esp+0x5c]
                x.fld(cursor->f04);                        // 5CA2AB [ebx-0x44]
                x.fmulSt0(1);                              // 5CA2AE fmul st(1)
                x.fld(cursor->f14);                        // 5CA2B0 [ebx-0x34]
                x.fmulSt0(2);                              // 5CA2B3 fmul st(2)
                x.faddp(1);                                // 5CA2B5
                x.faddMem(cursor->f24);                    // 5CA2B7 [ebx-0x24]
                tmp[1] = x.fstp32();                        // 5CA2BA [esp+0x60]
                x.fld(cursor->f08);                        // 5CA2BE [ebx-0x40]
                x.fmulSt0(1);                              // 5CA2C1 fmul st(1)
                x.fld(cursor->f18);                        // 5CA2C3 [ebx-0x30]
                x.fmulp(2);                                // 5CA2C6
                x.faddp(1);                                // 5CA2C8
                x.faddMem(cursor->f28);                    // 5CA2CA [ebx-0x20]
                tmp[2] = x.fstp32();                        // 5CA2CD [esp+0x64]
                x.fld1();                                  // 5CA2D1
                tmp[3] = x.fstp32();                        // 5CA2D3 [esp+0x68]
                vec3_normalize(tmp);                       // 5CA2D7 (ESI = [esp+0x5C])

                // ---- cross tmp with hit, first block ----------------------
                x.fld(hit[1]);                             // 5CA2DC [esp+0x20]
                x.fld(tmp[1]);                             // 5CA2E0 [esp+0x60]
                x.fldst(0);                                // 5CA2E8
                x.fmulp(2);                                // 5CA2EE
                x.fld(tmp[0]);                             // 5CA2F4 [esp+0x5c]
                x.fldst(0);                                // 5CA2FC
                x.fld(hit[0]);                             // 5CA302 [esp+0x1c]
                x.fldst(0);                                // 5CA30A
                x.fmulp(2);                                // 5CA310
                x.fxch(4);                                 // 5CA316
                x.faddp(1);                                // 5CA318
                x.fld(hit[2]);                             // 5CA31A [esp+0x24]
                x.fld(tmp[2]);                             // 5CA31E [esp+0x64]
                x.fldst(0);                                // 5CA322
                x.fmulp(2);                                // 5CA324
                x.fxch(2);                                 // 5CA326
                x.faddp(1);                                // 5CA328
                s10 = x.fstp32();                          // 5CA32A [esp+0x10]
                x.fld(s10);                                // 5CA32E
                x.fldst(0);                                // 5CA332
                x.fmulp(5);                                // 5CA334
                x.fxch(4);                                 // 5CA336
                s70 = x.fstp32();                          // 5CA338 [esp+0x70]
                x.fld(s74);                                // 5CA33C [esp+0x74] (= hit[1])
                x.fmulSt0(4);                              // 5CA340 fmul st(4)
                s74 = x.fstp32();                          // 5CA342 [esp+0x74]
                x.fld(s78);                                // 5CA346 [esp+0x78] (= hit[2])
                x.fmulp(4);                                // 5CA34A
                x.fxch(3);                                 // 5CA34C
                s78 = x.fstp32();                          // 5CA34E [esp+0x78]
                x.fsubMem(s70);                            // 5CA352
                tmp[0] = x.fstp32();                        // 5CA356 [esp+0x5c]
                x.fsubMem(s74);                            // 5CA35A
                tmp[1] = x.fstp32();                        // 5CA35E [esp+0x60]
                x.fsubMem(s78);                            // 5CA362
                tmp[2] = x.fstp32();                        // 5CA366 [esp+0x64]
                vec3_normalize(tmp);                       // 5CA36A (ESI = [esp+0x5C])

                // ---- plane vector minus position --------------------------
                s34 = *(const float*)((const std::uint8_t*)plane + 0x38); // 5CA372/5CA378
                s38 = *(const float*)((const std::uint8_t*)plane + 0x3C); // 5CA375/5CA37F
                s3C = *(const float*)((const std::uint8_t*)plane + 0x40); // 5CA37C/5CA386
                // 5CA383/5CA396 [esp+0x40] = plane +0x44 (never read as x87).
                x.fld(s34);                                // 5CA38A [esp+0x34]
                // 5CA38E ESI = [esp+0x34].
                x.fsubMem(pos0);                           // 5CA392 [esp+0x48]
                s34 = x.fstp32();                          // 5CA39A [esp+0x34]
                x.fld(s38);                                // 5CA39E [esp+0x38]
                x.fsubMem(pos1);                           // 5CA3A2 [esp+0x4c]
                s38 = x.fstp32();                          // 5CA3A6 [esp+0x38]
                x.fld(s3C);                                // 5CA3AA [esp+0x3c]
                x.fsubMem(pos2);                           // 5CA3AE [esp+0x50]
                s3C = x.fstp32();                          // 5CA3B2 [esp+0x3c]
                vec3_normalize(&s34);                      // 5CA3B6 (ESI = [esp+0x34])

                // ---- cross the basis with the plane vector, second block --
                s84 = hit[1];                              // 5CA3BF/5CA3CD [esp+0x84]
                s88 = hit[2];                              // 5CA3C7/5CA3E7 [esp+0x88]
                x.fld(hit[1]);                             // 5CA3BB [esp+0x20]
                x.fld(s38);                                // 5CA3C3 [esp+0x38]
                x.fldst(0);                                // 5CA3CB
                x.fmulp(2);                                // 5CA3D4
                x.fld(s34);                                // 5CA3DD [esp+0x34]
                x.fldst(0);                                // 5CA3E5
                x.fld(hit[0]);                             // 5CA3EE [esp+0x1c]
                x.fldst(0);                                // 5CA3F9
                x.fmulp(2);                                // 5CA3FB
                x.fxch(4);                                 // 5CA3FD
                x.faddp(1);                                // 5CA3FF
                x.fld(hit[2]);                             // 5CA401 [esp+0x24]
                x.fld(s3C);                                // 5CA405 [esp+0x3c]
                x.fldst(0);                                // 5CA409
                x.fmulp(2);                                // 5CA40B
                x.fxch(2);                                 // 5CA40D
                x.faddp(1);                                // 5CA40F
                s10 = x.fstp32();                          // 5CA411 [esp+0x10]
                x.fld(s10);                                // 5CA415
                x.fldst(0);                                // 5CA419
                x.fmulp(5);                                // 5CA41B
                x.fxch(4);                                 // 5CA41D
                s80 = x.fstp32();                          // 5CA41F [esp+0x80]
                x.fld(s84);                                // 5CA426 [esp+0x84] (= hit[1])
                x.fmulSt0(4);                              // 5CA42D fmul st(4)
                s84 = x.fstp32();                          // 5CA42F [esp+0x84]
                x.fld(s88);                                // 5CA436 [esp+0x88] (= hit[2])
                x.fmulp(4);                                // 5CA43D
                x.fxch(3);                                 // 5CA43F
                s88 = x.fstp32();                          // 5CA441 [esp+0x88]
                x.fsubMem(s80);                            // 5CA448
                s34 = x.fstp32();                          // 5CA44F [esp+0x34]
                x.fsubMem(s84);                            // 5CA453
                s38 = x.fstp32();                          // 5CA45A [esp+0x38]
                x.fsubMem(s88);                            // 5CA45E
                s3C = x.fstp32();                          // 5CA465 [esp+0x3c]
                vec3_normalize(&s34);                      // 5CA469 (ESI = [esp+0x34])

                // ---- dot of the two basis vectors, wrap and acos ----------
                x.fld(s38);                                // 5CA46E [esp+0x38]
                x.fmulMem(tmp[1]);                         // 5CA472 [esp+0x60]
                x.fld(tmp[0]);                             // 5CA476 [esp+0x5c]
                x.fmulMem(s34);                            // 5CA47A [esp+0x34]
                x.faddp(1);                                // 5CA47E
                x.fld(s3C);                                // 5CA480 [esp+0x3c]
                x.fmulMem(tmp[2]);                         // 5CA484 [esp+0x64]
                x.faddp(1);                                // 5CA488
                s10 = x.fstp32();                          // 5CA48A [esp+0x10]
                x.fld(s10);                                // 5CA48E
                x.fld(g_double_A17868);                    // 5CA492 qword [0xa17868]
                x.fsubrSt0(1);                             // 5CA498
                s10 = x.fstp32();                          // 5CA49A [esp+0x10]
                x.fld(s10);                                // 5CA49E
                x.fldz();                                  // 5CA4A2
                x.fcom(1);                                 // 5CA4A4
                status = x.fnstsw();                       // 5CA4A6
                x.fstp(1);                                 // 5CA4A8
                if (!test_parity(status, 0x41)) {           // 5CA4AD jp L_005CA4B3
                    x.fxch(1);                             // 5CA4AF (not in the lift)
                } else {
                    x.fstp(1);                             // 5CA4B3
                    x.fld(g_float_992668);                 // 5CA4B5 [0x992668]
                }
                s18 = x.fstp32();                          // 5CA4BB [esp+0x18]
                x.fld(s18);                                // 5CA4BF
                x.fld(g_hermite1);                         // 5CA4C3 qword [0xa176d0]
                x.fsubrSt0(1);                             // 5CA4C9
                s10 = x.fstp32();                          // 5CA4CB [esp+0x10]
                x.fld(s10);                                // 5CA4CF
                x.fcomp(2);                                // 5CA4D3 fcomp st(2)
                status = x.fnstsw();                       // 5CA4D5
                x.fstp(1);                                 // 5CA4D7
                if (!((status >> 8) & 1u)) {                // 5CA4DC jne L_005CA4E2 (C0)
                    x.fstp(0);                             // 5CA4DE
                    x.fld1();                              // 5CA4E0
                }
                s18 = x.fstp32();                          // 5CA4E2 [esp+0x18]
                x.fld(s18);                                // 5CA4E6
                (void)AcosThunk(static_cast<float>(x.st(0))); // 5CA4EA call 0x8f1bd6
                s10 = x.fstp32();                          // 5CA4EF [esp+0x10]
                x.fld(s10);                                // 5CA4F3
                float s6C = x.fstp32();                     // 5CA4F7 [esp+0x6c]

                // ---- cross of the basis vectors ---------------------------
                x.fld(s38);                                // 5CA4FB [esp+0x38]
                x.fldst(0);                                // 5CA4FF
                x.fld(tmp[2]);                             // 5CA501 [esp+0x64]
                x.fldst(0);                                // 5CA505
                x.fmulp(2);                                // 5CA507
                x.fld(s3C);                                // 5CA509 [esp+0x3c]
                x.fldst(0);                                // 5CA50D
                x.fld(tmp[1]);                             // 5CA50F [esp+0x60]
                x.fldst(0);                                // 5CA513
                x.fmulp(2);                                // 5CA515
                x.fxch(4);                                 // 5CA517
                x.fsubrp(1);                               // 5CA519
                sE4 = x.fstp32();                          // 5CA51B [esp+0xe4]
                x.fld(tmp[0]);                             // 5CA522 [esp+0x5c]
                x.fldst(0);                                // 5CA526
                x.fmulp(2);                                // 5CA528
                x.fld(s34);                                // 5CA52A [esp+0x34]
                x.fldst(0);                                // 5CA52E
                x.fmulp(4);                                // 5CA530
                x.fxch(2);                                 // 5CA532
                x.fsubrp(3);                               // 5CA534
                x.fxch(2);                                 // 5CA536
                sE8 = x.fstp32();                          // 5CA538 [esp+0xe8]
                x.fmulp(2);                                // 5CA53F
                x.fmulp(2);                                // 5CA541
                x.fsubrp(1);                               // 5CA543
                sEC = x.fstp32();                          // 5CA545 [esp+0xec]

                // ---- hit depth along the basis ----------------------------
                x.fld(hit[1]);                             // 5CA54C [esp+0x20]
                x.fmulMem(sE8);                            // 5CA550
                x.fld(sE4);                                // 5CA557
                x.fmulMem(hit[0]);                         // 5CA55E [esp+0x1c]
                x.faddp(1);                                // 5CA562
                x.fld(hit[2]);                             // 5CA564 [esp+0x24]
                x.fmulMem(sEC);                            // 5CA568
                x.faddp(1);                                // 5CA56F
                s10 = x.fstp32();                          // 5CA571 [esp+0x10]
                x.fld(s10);                                // 5CA575
                x.fldz();                                  // 5CA579
                x.fcom(1);                                 // 5CA57B
                status = x.fnstsw();                       // 5CA57D
                x.fstp(1);                                 // 5CA57F
                if (!even_parity((status >> 8) & 5)) {      // 5CA584 jp L_005CA590
                    x.fld(s6C);                            // 5CA586
                    x.fchs();                              // 5CA58A
                    s6C = x.fstp32();                      // 5CA58C
                }

                // ---- axis-angle matrix and MultiplyMatrix3x3 --------------
                x.fld1();                                  // 5CA590
                mtxC[0] = x.fst32();                        // 5CA593 [esp+0xa4] -> 0xa0
                mtxC[5] = x.fst32();                        // 5CA59E [esp+0xb8] -> 0xb4
                mtxC[10] = x.fstp32();                      // 5CA5AC [esp+0xcc] -> 0xc8
                mtxC[1] = x.fst32();                        // 5CA5B3 [esp+0xa8] -> 0xa4
                mtxC[2] = x.fst32();                        // 5CA5BA [esp+0xac] -> 0xa8
                mtxC[3] = x.fst32();                        // 5CA5C1 [esp+0xb0] -> 0xac
                mtxC[4] = x.fst32();                        // 5CA5C8 [esp+0xb4] -> 0xb0
                mtxC[6] = x.fst32();                        // 5CA5CF [esp+0xbc] -> 0xb8
                mtxC[7] = x.fst32();                        // 5CA5D6 [esp+0xc0] -> 0xbc
                mtxC[8] = x.fst32();                        // 5CA5DD [esp+0xc4] -> 0xc0
                mtxC[9] = x.fst32();                        // 5CA5E4 [esp+0xc8] -> 0xc4
                mtxC[11] = x.fstp32();                      // 5CA5EB [esp+0xd0] -> 0xcc
                x.fld(s6C);                                // 5CA5F2 [esp+0x70] -> 0x6c
                float ang = x.fstp32();                     // 5CA5F6 [esp] argument
                BuildAxisAngleRotation(&mtxC[0], &hit[0], ang); // 5CA5F9 (out EDI = 0xA0, axis ESI = [esp+0x20] -> hit)
                x.fldz();                                  // 5CA5FE
                mtxC[11] = x.fst32();                       // 5CA604 [esp+0xd0] -> 0xcc
                mtxC[12] = x.fst32();                       // 5CA60D [esp+0xd4] -> 0xd0
                mtxC[13] = x.fstp32();                      // 5CA614 [esp+0xd8] -> 0xd4
                x.fld1();                                  // 5CA61B
                mtxC[14] = x.fstp32();                      // 5CA61D [esp+0xdc] -> 0xd8
                MultiplyMatrix3x3(&mtxC[0], reinterpret_cast<float*>(cursor)); // 5CA624 (ECX = 0xA0, EAX = cursor)

                // ---- vertex colour lanes, then the geometry query ----------
                // 5CA629 reloads ESI with the record ([esp+0x14]).
                x.fld(r->f8C);                             // 5CA62D [esi+0x8c]
                s10 = x.fstp32();                          // 5CA637 [esp+0x10]
                x.fld(r->f90);                             // 5CA63C [esi+0x90]
                s38 = x.fstp32();                          // 5CA643 [esp+0x38]
                x.fld(r->f88);                             // 5CA647 [esi+0x88]
                cursor->f30 = x.fstp32();                   // 5CA64D [ebx-0x18]
                x.fld(s18);                                // 5CA650 [esp+0x18]
                cursor->f34 = x.fstp32();                   // 5CA654 [ebx-0x14]
                x.fld(s38);                                // 5CA657 [esp+0x38]
                cursor->f38 = x.fstp32();                   // 5CA65B [ebx-0x10]
                x.fld1();                                  // 5CA65E
                cursor->f3C = x.fstp32();                   // 5CA660 [ebx-0xc]
                x.fld(r->f120);                            // 5CA668 [esi+0x120]
                s10 = x.fstp32();                          // 5CA66E [esp+0x10]
                x.fld(r->f124);                            // 5CA675 [esi+0x124]
                s30 = x.fstp32();                          // 5CA67F [esp+0x30]
                x.fld(cursor->f30);                        // 5CA685 [ebx-0x18]
                x.faddMem(r->f11C);                        // 5CA688 [esi+0x11c]
                cursor->f30 = x.fstp32();                   // 5CA68E [ebx-0x18]
                x.fld(s10);                                // 5CA691 [esp+0x10]
                x.faddMem(cursor->f34);                    // 5CA695 [ebx-0x14]
                cursor->f34 = x.fstp32();                   // 5CA698 [ebx-0x14]
                x.fld(s30);                                // 5CA69B [esp+0x30]
                x.faddMem(cursor->f38);                    // 5CA69F [ebx-0x10]
                cursor->f38 = x.fstp32();                   // 5CA6A2 [ebx-0x10]
                x.fld1();                                  // 5CA6A5
                cursor->f3C = x.fst32();                    // 5CA6A7 [ebx-0xc] (fst, keeps)
                x.fld1();                                  // 5CA6AA
                x.fldz();                                  // 5CA6AC
                x.fxch(1);                                 // 5CA6AE
                x.fxch(2);                                 // 5CA6B0
                x.fxch(1);                                 // 5CA6B2

                // ---- lane write L_005CA6B4 (both copies jump here) --------
                // ECX = params, EDI = the record, EAX = ctx->vec ([esp+0x114],
                // loaded at 5CA6BA).
                x.fld(r->fBC);                             // 5CA6B4 [edi+0xbc]
                x.fmulMem(r->fC8);                         // 5CA6C1 [edi+0xc8]
                x.fld(params->f78);                        // 5CA6C7 [ecx+0x78]
                x.fsubrSt0(4);                             // 5CA6CA fsubr st(4)
                x.fmulp(1);                                // 5CA6CC
                x.fld(vec->x);                             // 5CA6CE [eax]
                x.fmulMem(params->f78);                    // 5CA6D0 [ecx+0x78]
                x.faddp(1);                                // 5CA6D3
                cursor->f40 = x.fstp32();                   // 5CA6D5 [ebx-8]
                x.fld(r->fC0);                             // 5CA6D8 [edi+0xc0]
                x.fmulMem(r->fC8);                         // 5CA6DE
                x.fld(params->f78);                        // 5CA6E4 [ecx+0x78]
                x.fsubrSt0(4);                             // 5CA6E7 fsubr st(4)
                x.fmulp(1);                                // 5CA6E9
                x.fld(vec->y);                             // 5CA6EB [eax+4]
                x.fmulMem(params->f78);                    // 5CA6EE
                x.faddp(1);                                // 5CA6F1
                cursor->f44 = x.fstp32();                   // 5CA6F3 [ebx-4]
                x.fld(r->fC4);                             // 5CA6F6 [edi+0xc4]
                x.fmulMem(r->fC8);                         // 5CA6FC
                x.fld(params->f78);                        // 5CA702 [ecx+0x78]
                x.fsubrSt0(4);                             // 5CA705 fsubr st(4)
                x.fmulp(1);                                // 5CA707
                x.fld(vec->z);                             // 5CA709 [eax+8]
                x.fmulMem(params->f78);                    // 5CA70C
                x.faddp(1);                                // 5CA70F
                cursor->f48 = x.fstp32();                   // 5CA711 [ebx]
                if (params->mode70 == 1) {                  // 5CA713 cmp [ecx+0x70], 1
                    x.fld(params->f74);                    // 5CA719 [ecx+0x74]
                    x.fldst(1);                            // 5CA71C
                    x.fucompp();                           // 5CA71E
                    status = x.fnstsw();                   // 5CA720
                    if (!test_parity(status, 0x44)) {       // 5CA725 jp L_005CA72F
                        x.fld(r->fC8);                     // 5CA727 [edi+0xc8]
                    } else {
                        x.fld(vec->w);                     // 5CA735 [eax+0xc]
                        x.fmulMem(r->fC8);                 // 5CA738
                        x.fmulMem(params->f74);            // 5CA73E
                    }
                } else {                                    // L_005CA743
                    x.fld(params->f74);                    // 5CA743 [ecx+0x74]
                    x.fsubrSt0(3);                         // 5CA74C fsubr st(3)
                    x.fmulMem(r->fC8);                     // 5CA74E
                    x.fld(vec->w);                         // 5CA754 [eax+0xc]
                    x.fmulMem(params->f74);                // 5CA757
                    x.faddp(1);                            // 5CA75A
                    s10 = x.fstp32();                      // 5CA75C [esp+0x10]
                    x.fld(s10);                            // 5CA760
                }
                // ---- L_005CA764: lane store and loop ----------------------
                cursor->f4C = x.fstp32();                   // 5CA768 [ebx+4]
                x.fld(r->fCC);                             // 5CA76B [edi+0xcc]
                cursor->f50 = x.fstp32();                   // 5CA772 [ebx+8]
                // 5CA775 edx += 0x64 and 5CA77E ebx += 0x64 advance the vertex
                // and lane pointers first; the [ebx-0x58..-0x4C] stores below
                // are this vertex's +0x54..+0x60.
                x.fld(r->fD0);                             // 5CA778 [edi+0xd0]
                cursor->f54 = x.fstp32();                   // 5CA781 [ebx-0x58]
                x.fld(r->fD4);                             // 5CA788 [edi+0xd4]
                cursor->f58 = x.fstp32();                   // 5CA792 [ebx-0x54]
                x.fld(r->fD8);                             // 5CA795 [edi+0xd8]
                cursor->f5C = x.fstp32();                   // 5CA79B [ebx-0x50]
                x.fild(r->i14);                            // 5CA79E fild [edi+0x14]
                x.fmulMem(g_vfxIntToFloat);                // 5CA7A1 qword [0xa178f8]
                cursor->f60 = x.fstp32();                   // 5CA7A7 [ebx-0x4c]
                ++cursor;                                  // 5CA775/5CA78E [esp+0x2C]
                ++i;                                       // 5CA771/5CA784 [esp+0x44]
                if (i >= count)                            // 5CA7AA cmp eax, [ebp+0xc]
                    break;                                 // 5CA7AD jl L_005C9CC1
            }
        }
        // 5CA7B3/5CA7B5/5CA7B7 unwinds the persistent triple.
        x.fstp(0);                                          // 5CA7B3
        x.fstp(0);                                          // 5CA7B5
        x.fstp(0);                                          // 5CA7B7
        return cursor;                                     // 5CA7B9 (ret 0x20, EDX)
    } else {
        // ===================================================================
        // First copy (L_005C93AC).
        // ===================================================================
        int i = 0;                          // [esp+0x6C]
        if (count <= 0)                     // 5C938F jle
            return out;
        const VfxKernelVec3* vec = ctx->vec; // [esp+0x10] = [ebp+0x18]->+0x38
        x.fldz();                           // 5C9398
        x.fld1();                           // 5C939D
        x.fld1();                           // 5C939F
        VfxKernelVertex* cursor = out;       // EDX = [ebp+0x20]; [esp+0x2C]
        float* lane = reinterpret_cast<float*>(out) + 18; // EBX = out + 0x48
        (void)lane;
        (void)vec;
        for (;;) {
            if (i != 0)
                x.fxch(2);                                  // 5C93AA (loop-head rotation)
            VfxTypeUpdateRecord* rec = reinterpret_cast<VfxTypeUpdateRecord*>(
                reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5C93AC-5C93BC (ESI)
            const std::uint32_t recP00 = rec->p00;           // EDI -> [esp+0x30]
            const float* m = reinterpret_cast<const float*>(
                static_cast<std::uintptr_t>(recP00));        // EDI = the +0x00 matrix
            float hit[4] = {0.0f, 0.0f, 0.0f, 0.0f};         // [esp+0x1C..0x28]
            float nrm[4] = {0.0f, 0.0f, 0.0f, 0.0f};         // [esp+0x90..0x9C]
            float axis[4] = {0.0f, 0.0f, 0.0f, 0.0f};         // [esp+0x104..0x110]
            float mtxC[25] = {0};                             // [esp+0xA0..0x104]
            float tmp[16] = {0};                              // [esp+0x5C..0x98] cross scratch
            float t5C = 0.0f, t60 = 0.0f, t64 = 0.0f;         // [esp+0x5C/0x60/0x64]
            float t1C = 0.0f, t20 = 0.0f, t24 = 0.0f;         // [esp+0x1C/0x20/0x24]
            float t34 = 0.0f, t38 = 0.0f, t3C = 0.0f, t40 = 0.0f; // [esp+0x34..0x40]
            float t70 = 0.0f, t74 = 0.0f, t78 = 0.0f;         // [esp+0x70..0x78]
            float t58 = 0.0f;                                 // [esp+0x58]
            float tE4 = 0.0f, tE8 = 0.0f, tEC = 0.0f;         // [esp+0xE4..0xEC]
            float t = 0.0f;
            float t80 = 0.0f, t84 = 0.0f, t88 = 0.0f;         // [esp+0x80/0x84/0x88]
            float t4C = 0.0f;                                 // [esp+0x4C] (aliases pos1)
            float t30 = 0.0f;                                 // [esp+0x30] (aliases recP00)
            float mtx[24] = {0};                             // [esp+0xA4..0x114]
            (void)mtx;
            (void)mtxC;
            (void)t20;
            (void)t40;

            // ---- four-angle compare against the persistent triple ----------
            x.fld(rec->f10C);                               // 5C93BF
            x.fldst(3);                                     // 5C93C7
            x.fucompp();                                    // 5C93CD
            status = x.fnstsw();                            // 5C93D3
            bool same = !test_parity(status, 0x44);
            if (same) {
                x.fld(rec->f110);                           // 5C93DA
                x.fldst(3);                                 // 5C93E0
                x.fucompp();                                // 5C93E2
                status = x.fnstsw();                        // 5C93E4
                same = !test_parity(status, 0x44);
            }
            if (same) {
                x.fld(rec->f114);                           // 5C93EB
                x.fldst(3);                                 // 5C93F1
                x.fucompp();                                // 5C93F3
                status = x.fnstsw();                        // 5C93F5
                same = !test_parity(status, 0x44);
            }
            if (same) {
                x.fld(rec->f118);                           // 5C93FC
                x.fldst(2);                                 // 5C9402
                x.fucompp();                                // 5C9404
                status = x.fnstsw();                        // 5C9406
                same = !test_parity(status, 0x44);
            }

            if (same) {
                // ---- fast path: the vertex matrix is the persistent value --
                x.fxch(2);                                  // 5C940D
                cursor->f00 = x.fst32();                    // 5C940F [edx]
                cursor->f04 = x.fst32();                    // 5C9411 [ebx-0x44]
                cursor->f08 = x.fst32();                    // 5C9414 [ebx-0x40]
                cursor->f0C = x.fst32();                    // 5C9417 [ebx-0x3c]
                cursor->f10 = x.fst32();                    // 5C941A [ebx-0x38]
                cursor->f14 = x.fst32();                    // 5C941D [ebx-0x34]
                cursor->f18 = x.fst32();                    // 5C9420 [ebx-0x30]
                cursor->f1C = x.fst32();                    // 5C9423 [ebx-0x2c]
                cursor->f20 = x.fst32();                    // 5C9426 [ebx-0x28]
                cursor->f24 = x.fst32();                    // 5C9429 [ebx-0x24]
                cursor->f28 = x.fst32();                    // 5C942C [ebx-0x20]
                cursor->f2C = x.fst32();                    // 5C942F [ebx-0x1c]
            } else {
                // ---- general path (L_005C9437) -----------------------------
                x.fstp(0);                                  // 5C9437
                cursor->f00 = x.fst32();                    // 5C943C [edx]
                cursor->f14 = x.fst32();                    // 5C9440 [ebx-0x34]
                cursor->f28 = x.fst32();                    // 5C9443 [ebx-0x20]
                cursor->f3C = x.fstp32();                   // 5C9446 [ebx-0xc]
                cursor->f04 = x.fst32();                    // 5C9449 [ebx-0x44]
                cursor->f08 = x.fst32();                    // 5C944C [ebx-0x40]
                cursor->f0C = x.fst32();                    // 5C944F [ebx-0x3c]
                cursor->f10 = x.fst32();                    // 5C9452 [ebx-0x38]
                cursor->f18 = x.fst32();                    // 5C9455 [ebx-0x30]
                cursor->f1C = x.fst32();                    // 5C9458 [ebx-0x2c]
                cursor->f20 = x.fst32();                    // 5C945B [ebx-0x28]
                cursor->f24 = x.fst32();                    // 5C945E [ebx-0x24]
                cursor->f2C = x.fst32();                    // 5C9461 [ebx-0x1c]
                cursor->f30 = x.fst32();                    // 5C9464 [ebx-0x18]
                cursor->f34 = x.fst32();                    // 5C9467 [ebx-0x14]
                cursor->f38 = x.fst32();                    // 5C946A [ebx-0x10]

                // ---- rec +0x28..0x30 over the persistent value -------------
                x.fld(rec->f2C);                            // 5C946D
                float t20 = x.fstp32();                     // 5C9470 [esp+0x20]
                x.fld(rec->f30);                            // 5C9474
                float t50 = x.fstp32();                     // 5C9477 [esp+0x50]
                x.fld(rec->f28);                            // 5C947B
                cursor->f00 = x.fstp32();                   // 5C947E
                cursor->f04 = x.fst32();                    // 5C9480
                cursor->f08 = x.fst32();                    // 5C9483
                cursor->f0C = x.fst32();                    // 5C9486
                cursor->f10 = x.fst32();                    // 5C9489
                x.fld(t20);                                // 5C948C [esp+0x20]
                cursor->f14 = x.fstp32();                   // 5C9490
                cursor->f18 = x.fst32();                    // 5C9493
                cursor->f1C = x.fst32();                    // 5C9496
                cursor->f20 = x.fst32();                    // 5C9499
                cursor->f24 = x.fst32();                    // 5C949C
                x.fld(t50);                                // 5C949F [esp+0x50]
                cursor->f28 = x.fstp32();                   // 5C94A3
                cursor->f2C = x.fstp32();                   // 5C94A6

                // ---- mode dispatch with the three record angles ------------
                x.fld(rec->f60);                            // 5C94A9
                float a2 = x.fstp32();                      // 5C94AC [esp+8]
                x.fld(rec->f5C);                            // 5C94B0
                float a1 = x.fstp32();                      // 5C94B3 [esp+4]
                x.fld(rec->f58);                            // 5C94B7
                float a0 = x.fstp32();                      // 5C94BA [esp]
                vfx_mode_dispatch(a0, a1, a2);              // 5C94BD, matrix in EDI

                // ---- transform the position by the +0x00 matrix ------------
                x.fld(m[4]);                               // 5C94C2 [edi+0x10]
                x.fmulMem(rec->f8C);                       // 5C94C5
                x.fld(m[0]);                               // 5C94CB [edi]
                x.fmulMem(rec->f88);                       // 5C94CD
                x.faddp(1);                                // 5C94D3
                x.fld(m[8]);                               // 5C94D5 [edi+0x20]
                x.fmulMem(rec->f90);                       // 5C94D8
                x.faddp(1);                                // 5C94DE
                x.fld(m[12]);                              // 5C94E0 [edi+0x30]
                x.fmulMem(rec->f94);                       // 5C94E3
                x.faddp(1);                                // 5C94E9
                float pos0 = x.fstp32();                    // 5C94EB [esp+0x48]
                x.fld(m[5]);                               // 5C94EF [edi+0x14]
                x.fmulMem(rec->f8C);                       // 5C94F2
                x.fld(m[1]);                               // 5C94F8 [edi+4]
                x.fmulMem(rec->f88);                       // 5C94FB
                x.faddp(1);                                // 5C9501
                x.fld(m[9]);                               // 5C9503 [edi+0x24]
                x.fmulMem(rec->f90);                       // 5C9506
                x.faddp(1);                                // 5C950C
                x.fld(m[13]);                              // 5C950E [edi+0x34]
                x.fmulMem(rec->f94);                       // 5C9511
                x.faddp(1);                                // 5C9517
                float pos1 = x.fstp32();                    // 5C9519 [esp+0x4c]
                x.fld(m[6]);                               // 5C951D [edi+0x18]
                x.fmulMem(rec->f8C);                       // 5C9520
                x.fld(m[2]);                               // 5C9526 [edi+8]
                x.fmulMem(rec->f88);                       // 5C9529
                x.faddp(1);                                // 5C952F
                x.fld(m[10]);                              // 5C9531 [edi+0x28]
                x.fmulMem(rec->f90);                       // 5C9534
                x.faddp(1);                                // 5C953A
                x.fld(m[14]);                              // 5C953C [edi+0x38]
                x.fmulMem(rec->f94);                       // 5C953F
                x.faddp(1);                                // 5C9545
                float pos2 = x.fstp32();                    // 5C9547 [esp+0x50]
                x.fld(m[7]);                               // 5C954B [edi+0x1c]
                x.fmulMem(rec->f8C);                       // 5C954E
                x.fld(m[3]);                               // 5C9554 [edi+0xc]
                x.fmulMem(rec->f88);                       // 5C9557
                x.faddp(1);                                // 5C955D
                x.fld(m[11]);                              // 5C955F [edi+0x2c]
                x.fmulMem(rec->f90);                       // 5C9562
                x.faddp(1);                                // 5C9568
                x.fld(m[15]);                              // 5C956A [edi+0x3c]
                x.fmulMem(rec->f94);                       // 5C956D
                x.faddp(1);                                // 5C9573
                float pos3 = x.fstp32();                    // 5C9575 [esp+0x54]

                // ---- add the record translation ----------------------------
                x.fld(rec->f11C);                          // 5C9579
                x.faddMem(pos0);                           // 5C957F
                pos0 = x.fstp32();                         // 5C9583 [esp+0x48]
                hit[0] = pos0;                             // 5C9587/958F [esp+0x1C]
                x.fld(pos1);                               // 5C958B
                x.faddMem(rec->f120);                      // 5C9593
                hit[3] = pos3;                             // 5C9599/959D [esp+0x28]
                pos1 = x.fstp32();                         // 5C95A1 [esp+0x4c]
                hit[1] = pos1;                             // 5C95A5/95AD [esp+0x20]
                x.fld(pos2);                               // 5C95A9
                x.faddMem(rec->f124);                      // 5C95B1
                pos2 = x.fstp32();                         // 5C95B7 [esp+0x50]
                hit[2] = pos2;                             // 5C95BB/95C3 [esp+0x24]

                // ---- hit point against +0xFC..+0x108 -----------------------
                x.fld(pos0);                               // 5C95BF [esp+0x48]
                x.fldst(0);                                // 5C95C7
                x.fld(rec->fFC);                           // 5C95C9
                x.fucompp();                               // 5C95CF
                status = x.fnstsw();                       // 5C95D1
                bool atPoint = !test_parity(status, 0x44);
                if (atPoint) {
                    x.fld(pos1);                           // 5C95D8 [esp+0x4c]
                    x.fld(rec->f100);                      // 5C95DC
                    x.fucompp();                           // 5C95E2
                    status = x.fnstsw();                   // 5C95E4
                    atPoint = !test_parity(status, 0x44);
                }
                if (atPoint) {
                    x.fld(pos2);                           // 5C95EB [esp+0x50]
                    x.fld(rec->f104);                      // 5C95EF
                    x.fucompp();                           // 5C95F5
                    status = x.fnstsw();                   // 5C95F7
                    atPoint = !test_parity(status, 0x44);
                }
                if (atPoint) {
                    x.fld(pos3);                           // 5C95FE [esp+0x54]
                    x.fld(rec->f108);                      // 5C9602
                    x.fucompp();                           // 5C9608
                    status = x.fnstsw();                   // 5C960A
                    atPoint = !test_parity(status, 0x44);
                }
                if (atPoint) {
                    x.fstp(0);                             // 5C9617
                    hit[0] = rec->f10C;                    // 5C9611/9625
                    hit[1] = rec->f110;                    // 5C9619/962F
                    hit[2] = rec->f114;                    // 5C961F/9633
                    hit[3] = rec->f118;                    // 5C9629/9637
                } else {
                    x.fsubMem(rec->fFC);                   // 5C963D
                    hit[0] = x.fstp32();                   // 5C9643
                    x.fld(hit[1]);                         // 5C9647
                    x.fsubMem(rec->f100);                  // 5C964B
                    hit[1] = x.fstp32();                   // 5C9651
                    x.fld(hit[2]);                         // 5C9655
                    x.fsubMem(rec->f104);                  // 5C9659
                    hit[2] = x.fstp32();                   // 5C965F
                }

                // ---- normalize the delta, build the basis -----------------
                vec3_normalize(hit);                       // 5C9663 (ESI = &hit)
                x.fld(hit[1]);                             // 5C966C [esp+0x20]
                x.fldst(0);                                // 5C9670
                x.fldz();                                  // 5C9675
                x.fmul(1);                                 // 5C9677 fmul st(1), st(0)
                x.fld(hit[2]);                             // 5C9679 [esp+0x30] with the 0xC argument area -> 0x24
                x.fldst(0);                                // 5C967D
                x.fsubSt0(3);                              // 5C967F fsub st(3)
                nrm[0] = x.fstp32();                        // 5C9681 [esp+0x9c] -> 0x90
                x.fld(hit[0]);                             // 5C968F [esp+0x28] -> 0x1c
                x.fldst(0);                                // 5C969A
                x.fmulSt0(3);                              // 5C969C fmul st(3)
                x.fxch(2);                                 // 5C969E
                x.fmulp(3);                                // 5C96A0
                x.fldst(1);                                // 5C96A2
                x.fsubSt0(3);                              // 5C96A4
                nrm[1] = x.fstp32();                        // 5C96A6 [esp+0xA0] -> 0x94
                x.fsubp(3);                                // 5C96BB
                x.fxch(2);                                 // 5C96BD
                nrm[2] = x.fstp32();                        // 5C96BF [esp+0xA4] -> 0x98
                x.fld1();                                  // 5C96CD
                nrm[3] = x.fst32();                         // 5C96D6 [esp+0xA8] -> 0x9c
                x.fstp32();                                // 5C96E4 [esp+8] argument
                x.fld(g_float_992668);                     // 5C96E8 [0x992668]
                x.fstp32();                                // 5C96F5 [esp+4] argument
                x.fxch(2);                                 // 5C96F9
                x.faddp(1);                                // 5C96FB
                x.faddp(1);                                // 5C96FD
                float dot = x.fstp32();                     // 5C96FF [esp+0x20]
                x.fld(dot);                                // 5C9703
                float arg0 = x.fstp32();                    // 5C9707 [esp]
                // 5C970A wraps the angle, 5C9712 takes the acos; both leave
                // their result on st(0).
                (void)AngleDeltaWrap(arg0, g_float_992668, 1.0f);
                (void)AcosThunk(static_cast<float>(x.st(0)));
                float t14 = x.fstp32();                     // 5C9717 [esp+0x14]
                x.fld(t14);                                // 5C971B
                float t44 = x.fstp32();                     // 5C971F [esp+0x44]
                // ---- squared length of the basis vector -------------------
                x.fld(nrm[0]);                             // 5C9723 [esp+0x90]
                x.fld(nrm[1]);                             // 5C972A [esp+0x94]
                x.fld(nrm[2]);                             // 5C9731 [esp+0x98]
                x.fldst(1);                                // 5C9738
                x.fmulp(2);                                // 5C973A
                x.fldst(2);                                // 5C973C
                x.fmulp(3);                                // 5C973E
                x.fxch(1);                                 // 5C9740
                x.faddp(2);                                // 5C9742
                x.fmul(0);                                 // 5C9744 fmul st(0), st(0)
                x.faddp(1);                                // 5C9746
                t14 = x.fstp32();                           // 5C9748
                x.fld(t14);                                // 5C974C
                x.fldz();                                  // 5C9750
                x.fldst(0);                                // 5C9752
                x.fucomp(2);                               // 5C9754
                status = x.fnstsw();                       // 5C9756
                x.fstp(1);                                 // 5C9758
                if (test_parity(status, 0x44)) {            // 5C975D jnp leaves
                    x.fstp(0);                             // 5C9766
                    (void)vec3_normalize(axis);            // 5C975F ESI = [esp+0x104]
                    x.fld(t44);                            // 5C976D [esp+0x44]
                    float t = x.fstp32();                   // 5C9776 [esp]
                    vfx_ground_hit_dispatch(axis, t, t);    // 5C97B0 (ESI = EAX)
                } else {
                    mtxC[21] = x.fst32();          // 5C9782 [esp+0xf4]
                    mtxC[22] = x.fstp32();         // 5C9789 [esp+0xf8]
                    x.fld1();                      // 5C9791
                    mtxC[23] = x.fst32();          // 5C979A [esp+0x100]
                    mtxC[24] = x.fstp32();         // 5C97A1 [esp+0x104] -> 0x100
                    x.fld(t44);                    // 5C97A8 [esp+0x48] -> 0x44
                    float t = x.fstp32();           // 5C97AC [esp]
                    vfx_ground_hit_dispatch(axis, t, t); // 5C97B0, cursor pushed
                }

                // ---- project the vertex rows (L_005C97B5) -----------------
                x.fld(cursor->f00);                        // 5C97B9 [eax]
                x.fldz();                                  // 5C97BF
                x.fmul(1);                                 // 5C97C1 fmul st(1), st(0)
                x.fld(cursor->f10);                        // 5C97C3 [ebx-0x38]
                x.fmulSt0(1);                              // 5C97C6 fmul st(0), st(1)
                x.faddp(2);                                // 5C97C8
                x.fld(cursor->f20);                        // 5C97CA [ebx-0x28]
                x.faddp(2);                                // 5C97CD
                x.fxch(1);                                 // 5C97CF
                tmp[0] = x.fstp32();                       // 5C97D1 [esp+0x5c]
                x.fld(cursor->f14);                        // 5C97D5 [ebx-0x34]
                x.fmulSt0(1);                              // 5C97D8 fmul st(0), st(1)
                x.fld(cursor->f04);                        // 5C97DA [ebx-0x44]
                x.fmulSt0(2);                              // 5C97DD fmul st(0), st(2)
                x.faddp(1);                                // 5C97DF
                x.faddMem(cursor->f24);                    // 5C97E1 [ebx-0x24]
                tmp[1] = x.fstp32();                       // 5C97E4 [esp+0x60]
                x.fld(cursor->f18);                        // 5C97E8 [ebx-0x30]
                x.fmulSt0(1);                              // 5C97EB fmul st(0), st(1)
                x.fld(cursor->f08);                        // 5C97ED [ebx-0x40]
                x.fmulp(2);                                // 5C97F0
                x.faddp(1);                                // 5C97F2
                x.faddMem(cursor->f28);                    // 5C97F4 [ebx-0x20]
                tmp[2] = x.fstp32();                       // 5C97F7 [esp+0x64]
                x.fld1();                                  // 5C97FB
                tmp[3] = x.fstp32();                       // 5C97FD [esp+0x68]
                vec3_normalize(tmp);                       // 5C9802 (ESI = [esp+0x5C])

                // ---- first cross/dot block --------------------------------
                x.fld(t60);                                // 5C9806 [esp+0x60]
                x.fldst(0);                                // 5C980A
                x.fmulMem(hit[1]);                         // 5C9810 [esp+0x20]
                x.fld(t5C);                                // 5C9818 [esp+0x5c]
                x.fldst(0);                                // 5C9820
                x.fld(hit[0]);                             // 5C9829 [esp+0x1c]
                x.fldst(0);                                // 5C9834
                x.fmulp(2);                                // 5C983A
                x.fxch(3);                                 // 5C9843
                x.faddp(1);                                // 5C984C
                x.fld(t64);                                // 5C984E [esp+0x64]
                x.fldst(0);                                // 5C9852
                x.fmulMem(hit[2]);                         // 5C9854
                x.faddp(2);                                // 5C9858
                x.fxch(1);                                 // 5C985A [esp+0x24]
                t = x.fstp32();                            // 5C985C [esp+0x14]
                x.fld(t);                                  // 5C9860
                x.fldst(0);                                // 5C9864
                x.fmulp(4);                                // 5C9866
                x.fxch(3);                                 // 5C9868
                t80 = x.fstp32();                          // 5C986A [esp+0x80]
                x.fldst(2);                                // 5C9871
                x.fmulMem(t84);                            // 5C9873 [esp+0x84]
                t84 = x.fstp32();                          // 5C987A
                x.fld(t88);                                // 5C9881 [esp+0x88]
                x.fmulp(3);                                // 5C9888
                x.fxch(2);                                 // 5C988A
                t88 = x.fstp32();                          // 5C988C
                x.fsubMem(t80);                            // 5C9893 [esp+0x80]
                t5C = x.fstp32();                          // 5C989A [esp+0x5c]
                x.fld(t84);                                // 5C989E [esp+0x84]
                x.fsubp(2);                                // 5C98A5
                x.fxch(1);                                 // 5C98A7
                t60 = x.fstp32();                          // 5C98A9 [esp+0x60]
                x.fsubMem(t88);                            // 5C98AD [esp+0x88]
                t64 = x.fstp32();                          // 5C98B4 [esp+0x64]
                vec3_normalize(tmp);                       // 5C98BD (plane - pos; pushed ret 5C98BD)
                // ---- plane vector minus position --------------------------
                t34 = *(const float*)((const std::uint8_t*)plane + 0x38); // 5C98C6
                t38 = *(const float*)((const std::uint8_t*)plane + 0x3C); // 5C98CD
                t3C = *(const float*)((const std::uint8_t*)plane + 0x40); // 5C98DC
                t40 = *(const float*)((const std::uint8_t*)plane + 0x44); // 5C98E4
                x.fld(t34);                                // 5C98D1
                x.fsubMem(pos0);                           // 5C98D8
                t34 = x.fstp32();                          // 5C98E8
                x.fld(t38);                                // 5C98EC
                x.fsubMem(pos1);                           // 5C98F0
                t38 = x.fstp32();                          // 5C98F4
                x.fld(t3C);                                // 5C98F8
                x.fsubMem(pos2);                           // 5C98FC
                t3C = x.fstp32();                          // 5C9900
                vec3_normalize(&t34);                      // 5C9909 (pushed ret 5C9909)
                // ---- second cross block -----------------------------------
                x.fld(t38);                                // 5C9909 [esp+0x38]
                x.fldst(0);                                // 5C9911
                x.fmulMem(t20);                            // 5C9917 [esp+0x20]
                x.fld(t34);                                // 5C991F
                x.fldst(0);                                // 5C9927
                x.fld(t1C);                                // 5C992D
                x.fldst(0);                                // 5C9935
                x.fmulp(2);                                // 5C993B
                x.fxch(3);                                 // 5C993D
                x.faddp(1);                                // 5C993F
                x.fld(t3C);                                // 5C9941
                x.fldst(0);                                // 5C9945
                x.fmulMem(t24);                            // 5C9947
                x.faddp(2);                                // 5C994B
                x.fxch(1);                                 // 5C994D
                t = x.fstp32();                            // 5C994F [esp+0x14]
                x.fld(t);                                  // 5C9953
                x.fldst(0);                                // 5C9957
                x.fmulp(4);                                // 5C9959
                x.fxch(3);                                 // 5C995B
                t70 = x.fstp32();                          // 5C995D [esp+0x70]
                x.fld(t74);                                // 5C9961 [esp+0x74]
                x.fmulSt0(3);                              // 5C9965 fmul st(0), st(3)
                t74 = x.fstp32();                          // 5C9967
                x.fld(t78);                                // 5C996B [esp+0x78]
                x.fmulp(3);                                // 5C996F
                x.fxch(2);                                 // 5C9971
                t78 = x.fstp32();                          // 5C9973
                x.fsubMem(t70);                            // 5C9977
                t34 = x.fstp32();                          // 5C997B [esp+0x34]
                x.fld(t74);                                // 5C997F
                x.fsubp(2);                                // 5C9983
                x.fxch(1);                                 // 5C9985
                t38 = x.fstp32();                          // 5C9987
                x.fsubMem(t78);                            // 5C998B
                t3C = x.fstp32();                          // 5C998F
                vec3_normalize(&t70);                      // 5C9998 (pushed ret 5C9998)

                // ---- dot of the two basis vectors, wrap and acos -----------
                x.fld1();                                  // 5C9998
                t = x.fstp32();                            // 5C999D [esp+8]
                x.fld(g_float_992668);                     // 5C99A1
                t = x.fstp32();                            // 5C99A7 [esp+4]
                x.fld(t44);                                // 5C99AB [esp+0x44]
                x.fmulMem(t60);                            // 5C99AF [esp+0x6C] -> 0x60
                x.fld(t5C);                                // 5C99B3 [esp+0x68] -> 0x5C
                x.fmulMem(t34);                            // 5C99B7 [esp+0x40] -> 0x34
                x.faddp(1);                                // 5C99BB
                x.fld(pos2);                               // 5C99BD [esp+0x48] -> 0x3C
                x.fmulMem(t64);                            // 5C99C1 [esp+0x70] -> 0x64
                x.faddp(1);                                // 5C99C5
                t = x.fstp32();                            // 5C99C7 [esp+0x20]
                x.fld(t);                                  // 5C99CB
                t = x.fstp32();                            // 5C99CF [esp] argument
                // 5C99D2 wraps the angle, 5C99DA takes the acos; both leave
                // their result on st(0).
                (void)AngleDeltaWrap(t, g_float_992668, 1.0f);
                (void)AcosThunk(static_cast<float>(x.st(0)));
                t14 = x.fstp32();                          // 5C99DF [esp+0x14]
                x.fld(t14);                                // 5C99E3
                t58 = x.fstp32();                          // 5C99E7 [esp+0x58]

                // ---- cross of the two basis vectors ------------------------
                x.fld(t38);                                // 5C99EB [esp+0x38]
                x.fldst(0);                                // 5C99EF
                x.fld(t64);                                // 5C99F1 [esp+0x64]
                x.fldst(0);                                // 5C99F5
                x.fmulp(2);                                // 5C99F7
                x.fld(t3C);                                // 5C99F9 [esp+0x3c]
                x.fldst(0);                                // 5C99FD
                x.fld(t60);                                // 5C99FF [esp+0x60]
                x.fldst(0);                                // 5C9A03
                x.fmulp(2);                                // 5C9A05
                x.fxch(4);                                 // 5C9A07
                x.fsubrp(1);                               // 5C9A09
                tE4 = x.fstp32();                          // 5C9A0B [esp+0xe4]
                x.fld(t5C);                                // 5C9A12 [esp+0x5c]
                x.fldst(0);                                // 5C9A16
                x.fmulp(2);                                // 5C9A18
                x.fld(t34);                                // 5C9A1A [esp+0x34]
                x.fldst(0);                                // 5C9A1E
                x.fmulp(4);                                // 5C9A20
                x.fxch(2);                                 // 5C9A22
                x.fsubrp(3);                               // 5C9A24
                x.fxch(2);                                 // 5C9A26
                tE8 = x.fstp32();                          // 5C9A28 [esp+0xe8]
                x.fmulp(2);                                // 5C9A2F
                x.fmulp(2);                                // 5C9A31
                x.fsubrp(1);                               // 5C9A33
                tEC = x.fstp32();                          // 5C9A35 [esp+0xec]

                // ---- hit depth along the basis -----------------------------
                x.fld(tE8);                                // 5C9A3C [esp+0xe8]
                x.fmulMem(t20);                            // 5C9A43 [esp+0x20]
                x.fld(tE4);                                // 5C9A47 [esp+0xe4]
                x.fmulMem(t1C);                            // 5C9A4E [esp+0x1c]
                x.faddp(1);                                // 5C9A52
                x.fld(tEC);                                // 5C9A54 [esp+0xec]
                x.fmulMem(t24);                            // 5C9A5B [esp+0x24]
                x.faddp(1);                                // 5C9A5F
                t14 = x.fstp32();                          // 5C9A61 [esp+0x14]
                x.fld(t14);                                // 5C9A65
                x.fldz();                                  // 5C9A69
                x.fcom(1);                                 // 5C9A6B
                status = x.fnstsw();                       // 5C9A6D
                x.fstp(1);                                 // 5C9A6F
                if (!even_parity((status >> 8) & 5)) {      // 5C9A74 jp
                    x.fld(t58);                            // 5C9A76 [esp+0x58]
                    x.fchs();                              // 5C9A7A
                    t58 = x.fstp32();                      // 5C9A7C
                }

                // ---- axis-angle matrix and geometry query -----------------
                x.fld1();                                  // 5C9A80
                mtxC[0] = x.fst32();                        // 5C9A83 [esp+0xa4] -> 0xA0
                mtxC[5] = x.fst32();                        // 5C9A8E [esp+0xb8] -> 0xB4
                mtxC[10] = x.fstp32();                      // 5C9A9C [esp+0xcc] -> 0xC8
                mtxC[1] = x.fst32();                        // 5C9AA3 [esp+0xa8] -> 0xA4
                mtxC[2] = x.fst32();                        // 5C9AAA [esp+0xac] -> 0xA8
                mtxC[3] = x.fst32();                        // 5C9AB1 [esp+0xb0] -> 0xAC
                mtxC[4] = x.fst32();                        // 5C9AB8 [esp+0xb4] -> 0xB0
                mtxC[6] = x.fst32();                        // 5C9ABF [esp+0xbc] -> 0xB8
                mtxC[7] = x.fst32();                        // 5C9AC6 [esp+0xc0] -> 0xBC
                mtxC[8] = x.fst32();                        // 5C9ACD [esp+0xc4] -> 0xC0
                mtxC[9] = x.fst32();                        // 5C9AD4 [esp+0xc8] -> 0xC4
                mtxC[11] = x.fstp32();                      // 5C9ADB [esp+0xd0] -> 0xCC
                x.fld(t58);                                // 5C9AE2 [esp+0x5c] -> 0x58
                t = x.fstp32();                            // 5C9AE6 [esp]
                BuildAxisAngleRotation(&mtxC[0], &hit[0], t); // 5C9AE9 (out EDI = 0xA0, axis ESI = 0x1C)
                x.fldz();                                  // 5C9AEE
                mtxC[11] = x.fst32();                       // 5C9AF4 [esp+0xd0] -> 0xCC
                mtxC[12] = x.fst32();                       // 5C9AFD [esp+0xd4] -> 0xD0
                mtxC[13] = x.fstp32();                      // 5C9B04 [esp+0xd8] -> 0xD4
                x.fld1();                                  // 5C9B0B
                mtxC[14] = x.fstp32();                      // 5C9B0D [esp+0xdc] -> 0xD8
                MultiplyMatrix3x3(&mtxC[0], reinterpret_cast<float*>(cursor)); // 5C9B16 (ECX, EAX)

                // ---- vertex colour lanes, then the geometry query ----------
                // 5C9B19 reloads ESI with the record ([esp+0x18]) and EDX with
                // [esp+0x30] (the +0x00 matrix pointer); EDX is reloaded with
                // the vertex cursor from [esp+0x2C] at 5C9B6B before any use.
                x.fld(rec->f8C);                            // 5C9B1D [esi+0x8c]
                t14 = x.fstp32();                           // 5C9B27 [esp+0x14]
                x.fld(rec->f90);                            // 5C9B2C [esi+0x90]
                t4C = x.fstp32();                           // 5C9B33 [esp+0x4c]
                x.fld(rec->f88);                            // 5C9B37 [esi+0x88]
                cursor->f30 = x.fstp32();                   // 5C9B3D [ebx-0x18]
                x.fld(hit[0]);                              // 5C9B40 [esp+0x1c]
                cursor->f34 = x.fstp32();                   // 5C9B44 [ebx-0x14]
                x.fld(t4C);                                 // 5C9B47 [esp+0x4c]
                cursor->f38 = x.fstp32();                   // 5C9B4B [ebx-0x10]
                x.fld1();                                   // 5C9B4E
                cursor->f3C = x.fstp32();                   // 5C9B50 [ebx-0xc]
                // 5C9B2B/5C9B32 push EAX (= the cursor) twice; ESI = &cursor->
                // f30, EDI is untouched.
                geometry_query_leaf(cursor, cursor);        // 5C9B53
                x.fld(rec->f120);                           // 5C9B58 [esi+0x120]
                t30 = x.fstp32();                           // 5C9B5E [esp+0x30]
                // 5C9B62 ECX = [ebp+0x1c] (params).
                x.fld(rec->f124);                           // 5C9B65 [esi+0x124]
                t14 = x.fstp32();                           // 5C9B6F [esp+0x14]
                x.fld(rec->f11C);                           // 5C9B73 [esi+0x11c]
                x.faddMem(cursor->f30);                     // 5C9B79 [ebx-0x18]
                cursor->f30 = x.fstp32();                   // 5C9B7C [ebx-0x18]
                x.fld(t30);                                 // 5C9B7F [esp+0x30]
                x.faddMem(cursor->f34);                     // 5C9B83 [ebx-0x14]
                cursor->f34 = x.fstp32();                   // 5C9B86 [ebx-0x14]
                x.fld(t14);                                 // 5C9B89 [esp+0x14]
                x.faddMem(cursor->f38);                     // 5C9B8D [ebx-0x10]
                cursor->f38 = x.fstp32();                   // 5C9B90 [ebx-0x10]
                x.fld1();                                   // 5C9B93
                cursor->f3C = x.fst32();                    // 5C9B95 [ebx-0xc] (fst, keeps)
                x.fld1();                                   // 5C9B98
                x.fldz();                                   // 5C9B9A
                x.fxch(1);                                  // 5C9B9C
                x.fxch(2);                                  // 5C9B9E
                x.fxch(1);                                  // 5C9BA0

                // ---- common tail L_005C9BA2 (both copies jump here) -------
                // ECX = params, EAX = ctx->vec, ESI = rec; the persistent
                // triple is the bottom of the three live x87 slots.
                x.fld(params->f78);                         // 5C9BA2 [ecx+0x78]
                x.fsubrSt0(3);                              // 5C9BA9 fsubr st(3)
                x.fmulMem(rec->fBC);                        // 5C9BAB [esi+0xbc]
                x.fld(vec->x);                              // 5C9BB1 [eax]
                x.fmulMem(params->f78);                     // 5C9BB3 [ecx+0x78]
                x.faddp(1);                                 // 5C9BB6
                cursor->f40 = x.fstp32();                   // 5C9BB8 [ebx-8]
                x.fld(params->f78);                         // 5C9BBB [ecx+0x78]
                x.fsubrSt0(3);                              // 5C9BBE fsubr st(3)
                x.fmulMem(rec->fC0);                        // 5C9BC0 [esi+0xc0]
                x.fld(vec->y);                              // 5C9BC6 [eax+4]
                x.fmulMem(params->f78);                     // 5C9BC9 [ecx+0x78]
                x.faddp(1);                                 // 5C9BCC
                cursor->f44 = x.fstp32();                   // 5C9BCE [ebx-4]
                x.fld(params->f78);                         // 5C9BD1 [ecx+0x78]
                x.fsubrSt0(3);                              // 5C9BD4 fsubr st(3)
                x.fmulMem(rec->fC4);                        // 5C9BD6 [esi+0xc4]
                x.fld(params->f78);                         // 5C9BDC [ecx+0x78]
                x.fmulMem(vec->z);                          // 5C9BDF [eax+8]
                x.faddp(1);                                 // 5C9BE2
                cursor->f48 = x.fstp32();                   // 5C9BE4 [ebx]

                // ---- alternate blend path, selected by params->mode70 -------
                if (params->mode70 == 1) {                  // 5C9BE6 cmp [ecx+0x70], 1
                    x.fld(params->f74);                     // 5C9BEC [ecx+0x74]
                    x.fldst(1);                             // 5C9BEF
                    x.fucompp();                            // 5C9BF1
                    status = x.fnstsw();                    // 5C9BF3
                    if (!test_parity(status, 0x44)) {        // 5C9BF8 jp L_005C9C02
                        x.fld(rec->fC8);                    // 5C9BFA [esi+0xc8]
                    } else {                                // 5C9C00 jmp L_005C9C37
                        x.fld(vec->w);                      // 5C9C08 [eax+0xc]
                        x.fmulMem(rec->fC8);                // 5C9C0B [esi+0xc8]
                        x.fmulMem(params->f74);             // 5C9C11 [ecx+0x74]
                    }
                } else {                                    // L_005C9C16
                    x.fld(params->f74);                     // 5C9C16 [ecx+0x74]
                    x.fsubrSt0(3);                          // 5C9C1F fsubr st(3)
                    x.fmulMem(rec->fC8);                    // 5C9C21 [esi+0xc8]
                    x.fld(vec->w);                          // 5C9C27 [eax+0xc]
                    x.fmulMem(params->f74);                 // 5C9C2A [ecx+0x74]
                    x.faddp(1);                             // 5C9C2D
                    t30 = x.fstp32();                       // 5C9C2F [esp+0x30]
                    x.fld(t30);                             // 5C9C33 [esp+0x30]
                }

                // ---- lane tail L_005C9C37 ---------------------------------
                cursor->f4C = x.fstp32();                   // 5C9C3B [ebx+4]
                x.fld(rec->fCC);                            // 5C9C3E [esi+0xcc]
                cursor->f50 = x.fstp32();                   // 5C9C45 [ebx+8]
                // 5C9C48 edx += 0x64 and 5C9C51 ebx += 0x64 advance the vertex
                // and lane pointers before the remaining stores, so the
                // [ebx-0x58..-0x4C] operands are this vertex's +0x54..+0x60.
                x.fld(rec->fD0);                            // 5C9C4B [esi+0xd0]
                cursor->f54 = x.fstp32();                   // 5C9C54 [ebx-0x58]
                x.fld(rec->fD4);                            // 5C9C5B [esi+0xd4]
                cursor->f58 = x.fstp32();                   // 5C9C65 [ebx-0x54]
                x.fld(rec->fD8);                            // 5C9C68 [esi+0xd8]
                cursor->f5C = x.fstp32();                   // 5C9C6E [ebx-0x50]
                x.fild(rec->i14);                           // 5C9C71 fild [esi+0x14]
                x.fmulMem(g_vfxIntToFloat);                 // 5C9C74 qword [0xa178f8]
                cursor->f60 = x.fstp32();                   // 5C9C7A [ebx-0x4c]
                ++cursor;                                  // 5C9C48/5C9C61 [esp+0x2C]
                ++i;                                       // 5C9C44/5C9C57 [esp+0x6C]
                if (i >= count)                            // 5C9C7D cmp eax, [ebp+0xc]
                    break;                                 // 5C9C80 jl L_005C93AA
            }
        }
        // 5C9C86/5C9C8A/5C9C8C unwinds the persistent triple.
        x.fstp(0);                                          // 5C9C86
        x.fstp(0);                                          // 5C9C8A
        x.fstp(0);                                          // 5C9C8C
        return cursor;                                     // 5C9C88 (ret 0x20)
    }
}
}
