// B12-render continuation 13: the VFX ground-hit query 0x005CB780.
//
// Sibling of 0x005CB050 (QueryVfxGroundHitC) with seven stack arguments and a
// longer tail: after the transformed position is built, the record's +0xFC..+
// 0x108 point decides the hit point, an orthogonal basis is built (acos thunk
// 0x008F1BD6, 0x004BE280), the vertex rows are projected on it and the same
// axis-angle (0x008995E0) + geometry query (0x00899460) sequence runs before
// the colour lanes.  Returns the advanced vertex cursor.
//
// Every x87 instruction of the PE body is transcribed through X87Stack
// (X87Stack.h), keyed by the PE opcode byte (tools/draft_005CB780.txt is the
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
void RotateMatrixColumns12(float angle); // 0x00898F90
void RotateMatrixColumns02(float angle); // 0x00899040
// out in EDI, axis in ESI, angle on the stack; returns a pointer in EAX.
void* BuildAxisAngleRotation(float* out, const float* axis, float angle); // 0x008995E0
void MultiplyMatrix3x3(float* self, float* inout); // 0x008992E0 (self ECX, inout EAX)
// Out-of-batch helpers (tools/externals.tsv).
void vec3_normalize(float* v);  // 0x004BE280
void geometry_query_leaf(void* a, void* b); // 0x00899460
float AcosThunk(float value);   // 0x008F1BD6: CRT acos thunk (st(0) in/out)
extern float g_float_992668; // 0x00992668
// PF after `test ah, <mask>`, as jp/jnp read it.
static bool test_parity(std::uint32_t status, std::uint32_t mask)
{
    return even_parity((status >> 8) & mask);
}
// @lift 005CB780
// @this edi
// @class render::VfxTypeUpdateRecord
// @extra 0x0, 0x14 (rec->p00: `rd32((_r_edi))` has no displacement, and
//      fild dword [edi+0x14] is rdi32, which the checker does not count)
// @branches 33
// @indirect 0
// @cc stdcall ret 0x1C - records [ebp+8], count [ebp+0xC], indices [ebp+0x10],
//      hit plane [ebp+0x14] (vec4 at +0x38..+0x44), context [ebp+0x18],
//      params [ebp+0x1C], output vertex cursor [ebp+0x20]; cursor returned
//      in EAX
//
// The symbol map offers no name for this query; the label follows the
// vfx_ground_hit_query_b proposal in tools/remaining.tsv (LIKELY).
void* QueryVfxGroundHitB(VfxKernelVertex* out, VfxTypeUpdateRecord* records,
                         int count, const int* indices, void* plane,
                         VfxKernelContext* ctx, VfxKernelParams* params)
{
    X87Stack x;
    std::uint32_t status = 0;

    // Named frame slots (ESP-relative in the guest, after `and esp,-8`).
    const VfxKernelVec3* vec = nullptr; // [esp+0xDC] ctx->vec
    VfxTypeUpdateRecord* rec = nullptr; // [esp+0xB4]
    std::uint32_t recP00 = 0;           // [esp+0x4C] record +0x00 (matrix pointer)
    int i = 0;                         // [esp+0xB8]
    float t0C = 0.0f;                   // [esp+0x0C]
    float t10 = 0.0f;                   // [esp+0x10]
    float t24 = 0.0f;                   // [esp+0x24]
    float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};    // [esp+0x3C..0x48]
    float hit[4] = {0.0f, 0.0f, 0.0f, 0.0f};    // [esp+0x14..0x20]
    float nrm[4] = {0.0f, 0.0f, 0.0f, 0.0f};    // [esp+0xCC..0xD8]
    float nrm2[4] = {0.0f, 0.0f, 0.0f, 0.0f};   // [esp+0xBC..0xC8]
    float axis[4] = {0.0f, 0.0f, 0.0f, 0.0f};   // [esp+0xF0..0xFC] (else: 0x100..)
    float cross[3] = {0.0f, 0.0f, 0.0f};        // [esp+0xE0..0xE8]
    float vecA[4] = {0.0f, 0.0f, 0.0f, 0.0f};   // [esp+0x50..0x5C]
    float planeVec[4] = {0.0f, 0.0f, 0.0f, 0.0f}; // [esp+0x2C..0x38]
    float proj[3] = {0.0f, 0.0f, 0.0f};         // [esp+0xA4..0xAC]
    float mtx[17];                             // [esp+0x60..0xA0]

    VfxKernelVertex* cursor = out;      // ESI
    float* lane = reinterpret_cast<float*>(out) + 18; // EBX = cursor + 0x48

    if (count <= 0)                    // 5CB7A1 / 5CB7A4 jle
        return cursor;

    x.fldz();                         // 5CB7AD
    vec = ctx->vec;                   // 5CB7AA / 5CB7AF
    x.fld1();                         // 5CB7B2
    x.fld1();                         // 5CB7B4
    for (;;) {
        if (i != 0)
            x.fxch(2);                // 5CB7C2: rotation of the triple on the back edge
        // ---- record, then the four-angle compare ---------------------------
        rec = reinterpret_cast<VfxTypeUpdateRecord*>(
            reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5CB7C7-5CB7D0
        recP00 = rec->p00;            // 5CB7E6 [esp+0x4C]
        x.fld(rec->f10C);             // 5CB7D3
        x.fldst(3);                   // 5CB7DB
        x.fucompp();                  // 5CB7E4
        status = x.fnstsw();          // 5CB7EA
        bool same = !test_parity(status, 0x44);
        if (same) {
            x.fld(rec->f110);         // 5CB7F1
            x.fldst(3);               // 5CB7F7
            x.fucompp();              // 5CB7F9
            status = x.fnstsw();      // 5CB7FB
            same = !test_parity(status, 0x44);
        }
        if (same) {
            x.fld(rec->f114);         // 5CB802
            x.fldst(3);               // 5CB808
            x.fucompp();              // 5CB80A
            status = x.fnstsw();      // 5CB80C
            same = !test_parity(status, 0x44);
        }
        if (same) {
            x.fld(rec->f118);         // 5CB813
            x.fldst(2);               // 5CB819
            x.fucompp();              // 5CB81B
            status = x.fnstsw();      // 5CB81D
            same = !test_parity(status, 0x44);
        }

        if (same) {
            // ---- fast path: fill the vertex matrix with the persistent value
            x.fxch(2);                // 5CB824
            out->f00 = x.fst32();     // 5CB826 [esi]
            out->f04 = x.fst32();     // 5CB828 [ebx-0x44]
            out->f08 = x.fst32();     // 5CB82B [ebx-0x40]
            out->f0C = x.fst32();     // 5CB82E [ebx-0x3c]
            out->f10 = x.fst32();     // 5CB831 [ebx-0x38]
            out->f14 = x.fst32();     // 5CB834 [ebx-0x34]
            out->f18 = x.fst32();     // 5CB837 [ebx-0x30]
            out->f1C = x.fst32();     // 5CB83A [ebx-0x2c]
            out->f20 = x.fst32();     // 5CB83D [ebx-0x28]
            out->f24 = x.fst32();     // 5CB840 [ebx-0x24]
            out->f28 = x.fst32();     // 5CB843 [ebx-0x20]
            out->f2C = x.fst32();     // 5CB846 [ebx-0x1c]
        } else {
            // ---- general path (L_005CB84E) ---------------------------------
            x.fstp(0);                // 5CB84E
            out->f00 = x.fst32();     // 5CB850 [esi]
            out->f14 = x.fst32();     // 5CB852 [ebx-0x34]
            out->f28 = x.fst32();     // 5CB855 [ebx-0x20]
            out->f3C = x.fstp32();    // 5CB858 [ebx-0xc]
            out->f04 = x.fst32();     // 5CB85B [ebx-0x44]
            out->f08 = x.fst32();     // 5CB85E [ebx-0x40]
            out->f0C = x.fst32();     // 5CB861 [ebx-0x3c]
            out->f10 = x.fst32();     // 5CB864 [ebx-0x38]
            out->f18 = x.fst32();     // 5CB867 [ebx-0x30]
            out->f1C = x.fst32();     // 5CB86A [ebx-0x2c]
            out->f20 = x.fst32();     // 5CB86D [ebx-0x28]
            out->f24 = x.fst32();     // 5CB870 [ebx-0x24]
            out->f2C = x.fst32();     // 5CB873 [ebx-0x1c]
            out->f30 = x.fst32();     // 5CB876 [ebx-0x18]
            out->f34 = x.fst32();     // 5CB879 [ebx-0x14]
            out->f38 = x.fst32();     // 5CB87C [ebx-0x10]
            x.fld(rec->f2C);          // 5CB87F
            t10 = x.fstp32();         // 5CB882 [esp+0x10]
            x.fld(rec->f30);          // 5CB886
            t24 = x.fstp32();         // 5CB889 [esp+0x24]
            x.fld(rec->f28);          // 5CB88D
            out->f00 = x.fstp32();    // 5CB890 [esi]
            out->f04 = x.fst32();     // 5CB892 [ebx-0x44]
            out->f08 = x.fst32();     // 5CB895 [ebx-0x40]
            out->f0C = x.fst32();     // 5CB898 [ebx-0x3c]
            out->f10 = x.fst32();     // 5CB89B [ebx-0x38]
            x.fld(t10);               // 5CB89E
            out->f14 = x.fstp32();    // 5CB8A2 [ebx-0x34]
            out->f18 = x.fst32();     // 5CB8A5 [ebx-0x30]
            out->f1C = x.fst32();     // 5CB8A8 [ebx-0x2c]
            out->f20 = x.fst32();     // 5CB8AB [ebx-0x28]
            out->f24 = x.fst32();     // 5CB8AE [ebx-0x24]
            x.fld(t24);               // 5CB8B1
            out->f28 = x.fstp32();    // 5CB8B5 [ebx-0x20]
            out->f2C = x.fst32();     // 5CB8B8 [ebx-0x1c]

            // ---- three optional column rotations ---------------------------
            x.fld(rec->f58);          // 5CB8BB
            t24 = x.fstp32();         // 5CB8BE [esp+0x24]
            x.fld(t24);               // 5CB8D0
            x.fldst(0);               // 5CB8D4
            x.fldst(2);               // 5CB8D6 (the persistent value)
            x.fucompp();              // 5CB8D8
            status = x.fnstsw();      // 5CB8DA
            if (test_parity(status, 0x44)) { // 5CB8DF jnp
                x.fstp(1);            // 5CB8E2
                RotateMatrixColumns12(x.fstp32()); // 5CB8E4 / 5CB8E7
                x.fldz();             // 5CB8EC
            } else {
                x.fstp(0);            // 5CB8F4
            }
            x.fld(rec->f5C);          // 5CB8C2
            t10 = x.fstp32();         // 5CB8C5 [esp+0x10]
            x.fld(t10);               // 5CB8F6
            x.fldst(0);               // 5CB8FA
            x.fldst(2);               // 5CB8FC
            x.fucompp();              // 5CB8FE
            status = x.fnstsw();      // 5CB900
            if (test_parity(status, 0x44)) { // 5CB905 jnp
                x.fstp(1);            // 5CB908
                RotateMatrixColumns02(x.fstp32()); // 5CB90A / 5CB90D
                x.fldz();             // 5CB912
            } else {
                x.fstp(0);            // 5CB91A
            }
            x.fld(rec->f60);          // 5CB8C9
            t0C = x.fstp32();         // 5CB8CC [esp+0xC]
            x.fld(t0C);               // 5CB91C
            x.fldst(0);               // 5CB920
            x.fucomp(2);              // 5CB922
            status = x.fnstsw();      // 5CB924
            x.fstp(1);                // 5CB926 (always)
            if (test_parity(status, 0x44)) // 5CB92B jnp
                RotateMatrixColumns01(x.fstp32()); // 5CB92E / 5CB931
            else
                x.fstp(0);            // 5CB93C

            // ---- position by the +0x00 matrix plus translation -------------
            const float* m = reinterpret_cast<const float*>(
                static_cast<std::uintptr_t>(recP00)); // ECX
            x.fld(m[4]);              // 5CB93E [ecx+0x10]
            x.fmulMem(rec->f8C);      // 5CB941
            x.fld(rec->f88);          // 5CB947
            x.fmulMem(m[0]);          // 5CB94D [ecx]
            x.faddp(1);               // 5CB94F
            x.fld(m[8]);              // 5CB951 [ecx+0x20]
            x.fmulMem(rec->f90);      // 5CB954
            x.faddp(1);               // 5CB95A
            x.fld(m[12]);             // 5CB95C [ecx+0x30]
            x.fmulMem(rec->f94);      // 5CB95F
            x.faddp(1);               // 5CB965
            pos[0] = x.fstp32();      // 5CB967 [esp+0x3C]
            x.fld(m[5]);              // 5CB96B [ecx+0x14]
            x.fmulMem(rec->f8C);      // 5CB96E
            x.fld(rec->f88);          // 5CB974
            x.fmulMem(m[1]);          // 5CB977 [ecx+4]
            x.faddp(1);               // 5CB97D
            x.fld(m[9]);              // 5CB97F [ecx+0x24]
            x.fmulMem(rec->f90);      // 5CB982
            x.faddp(1);               // 5CB988
            x.fld(m[13]);             // 5CB98A [ecx+0x34]
            x.fmulMem(rec->f94);      // 5CB98D
            x.faddp(1);               // 5CB993
            pos[1] = x.fstp32();      // 5CB995 [esp+0x40]
            x.fld(m[6]);              // 5CB999 [ecx+0x18]
            x.fmulMem(rec->f8C);      // 5CB99C
            x.fld(rec->f88);          // 5CB9A2
            x.fmulMem(m[2]);          // 5CB9A5 [ecx+8]
            x.faddp(1);               // 5CB9AB
            x.fld(m[10]);             // 5CB9AD [ecx+0x28]
            x.fmulMem(rec->f90);      // 5CB9B0
            x.faddp(1);               // 5CB9B6
            x.fld(m[14]);             // 5CB9B8 [ecx+0x38]
            x.fmulMem(rec->f94);      // 5CB9BB
            x.faddp(1);               // 5CB9C1
            pos[2] = x.fstp32();      // 5CB9C3 [esp+0x44]
            x.fld(m[7]);              // 5CB9C7 [ecx+0x1c]
            x.fmulMem(rec->f8C);      // 5CB9CA
            x.fld(rec->f88);          // 5CB9D0
            x.fmulMem(m[3]);          // 5CB9D3 [ecx+0xc]
            x.faddp(1);               // 5CB9D9
            x.fld(m[11]);             // 5CB9DB [ecx+0x2c]
            x.fmulMem(rec->f90);      // 5CB9DE
            x.faddp(1);               // 5CB9E4
            x.fld(m[15]);             // 5CB9E6 [ecx+0x3c]
            x.fmulMem(rec->f94);      // 5CB9E9
            x.faddp(1);               // 5CB9EF
            pos[3] = x.fstp32();      // 5CB9F1 [esp+0x48]
            x.fld(rec->f11C);         // 5CB9F5
            x.faddMem(pos[0]);        // 5CB9FB
            pos[0] = x.fstp32();      // 5CB9FF
            x.fld(rec->f120);         // 5CBA07
            x.faddMem(pos[1]);        // 5CBA11
            pos[1] = x.fstp32();      // 5CBA1D
            x.fld(rec->f124);         // 5CBA25
            x.faddMem(pos[2]);        // 5CBA2F
            pos[2] = x.fstp32();      // 5CBA33

            // ---- hit point against +0xFC..+0x108 ---------------------------
            hit[0] = pos[0];          // 5CBA03 / 5CBA0D [esp+0x14]
            hit[1] = pos[1];          // 5CBA15 / 5CBA19 [esp+0x18]
            hit[2] = pos[2];          // 5CBA21 / 5CBA2B [esp+0x1C]
            hit[3] = pos[3];          // 5CBA2B? [esp+0x20] (5CBA37)
            x.fld(pos[0]);            // 5CBA3B [esp+0x3c]
            x.fldst(0);               // 5CBA43
            x.fld(rec->fFC);          // 5CBA45
            x.fucompp();              // 5CBA4B
            status = x.fnstsw();      // 5CBA4D
            bool atPoint = !test_parity(status, 0x44);
            if (atPoint) {
                x.fld(pos[1]);        // 5CBA54
                x.fld(rec->f100);     // 5CBA58
                x.fucompp();          // 5CBA5E
                status = x.fnstsw();  // 5CBA60
                atPoint = !test_parity(status, 0x44);
            }
            if (atPoint) {
                x.fld(pos[2]);        // 5CBA67
                x.fld(rec->f104);     // 5CBA6B
                x.fucompp();          // 5CBA71
                status = x.fnstsw();  // 5CBA73
                atPoint = !test_parity(status, 0x44);
            }
            if (atPoint) {
                x.fld(pos[3]);        // 5CBA7A
                x.fld(rec->f108);     // 5CBA7E
                x.fucompp();          // 5CBA84
                status = x.fnstsw();  // 5CBA86
                atPoint = !test_parity(status, 0x44);
            }
            if (atPoint) {
                x.fstp(0);            // 5CBA93
                hit[0] = rec->f10C;   // 5CBAA1 [esp+0x14]
                hit[1] = rec->f110;   // 5CBAAB [esp+0x18]
                hit[2] = rec->f114;   // 5CBAAF [esp+0x1C]
                hit[3] = rec->f118;   // 5CBAB3 [esp+0x20]
            } else {
                // 5CBAB9: hit = position - +0xFC..+0x104 (st(0) is the
                // duplicated position component of the failed test)
                x.fsubMem(rec->fFC);  // 5CBAB9
                hit[0] = x.fstp32();  // 5CBABF [esp+0x14]
                x.fld(hit[1]);        // 5CBAC3 [esp+0x18]
                x.fsubMem(rec->f100); // 5CBAC7
                hit[1] = x.fstp32();  // 5CBACD [esp+0x18]
                x.fld(hit[2]);        // 5CBAD1 [esp+0x1c]
                x.fsubMem(rec->f104); // 5CBAD5
                hit[2] = x.fstp32();  // 5CBADB [esp+0x1c]
            }

            // ---- normalize the delta and build a basis ---------------------
            vec3_normalize(hit);      // 5CBAE3 (ESI = &hit)
            x.fld(hit[1]);            // 5CBAE8 [esp+0x18]
            x.fldst(0);               // 5CBAEC
            x.fldz();                 // 5CBAEE
            x.fmul(1);                // 5CBAF0 fmul st(1), st(0)
            x.fld(hit[2]);            // 5CBAF2 [esp+0x1c]
            x.fldst(0);               // 5CBAF6
            x.fsubSt0(3);             // 5CBAF8 fsub st(3)
            nrm[0] = x.fstp32();       // 5CBAFA [esp+0xcc]
            x.fld(hit[0]);            // 5CBB08 [esp+0x14]
            x.fldst(0);               // 5CBB13
            x.fmulSt0(3);             // 5CBB15 fmul st(3)
            x.fxch(2);                // 5CBB17
            x.fmulp(3);               // 5CBB19
            x.fldst(1);               // 5CBB1B
            x.fsubSt0(3);             // 5CBB1D fsub st(3)
            nrm[1] = x.fstp32();       // 5CBB1F [esp+0xd0]
            x.fsubp(3);               // 5CBB34
            x.fxch(2);                // 5CBB36
            nrm[2] = x.fstp32();       // 5CBB38 [esp+0xd4]
            x.fld1();                 // 5CBB46
            nrm[3] = x.fst32();        // 5CBB4F [esp+0xd8]
            x.fxch(3);                // 5CBB5D
            x.faddp(2);               // 5CBB5F
            x.faddp(1);               // 5CBB68
            t0C = x.fstp32();         // 5CBB6A [esp+0xC]
            x.fld(t0C);               // 5CBB6E
            x.fld(g_double_A17868);   // 5CBB72 qword
            x.fsubrSt0(1);            // 5CBB78
            t0C = x.fstp32();         // 5CBB7A
            x.fld(t0C);               // 5CBB7E
            x.fldz();                 // 5CBB82
            x.fcom(1);                // 5CBB84
            status = x.fnstsw();      // 5CBB86
            x.fstp(1);                // 5CBB88
            if (test_parity(status, 0x41)) { // 5CBB8D jp
                x.fstp(1);            // 5CBB93
                x.fld(g_float_992668); // 5CBB95
            } else {
                x.fxch(1);            // 5CBB8F
            }
            t10 = x.fstp32();         // 5CBB9B [esp+0x10]
            x.fld(t10);               // 5CBB9F
            x.fld(g_hermite1);        // 5CBBA3 qword
            x.fsubrSt0(1);            // 5CBBA9
            t0C = x.fstp32();         // 5CBBAB
            x.fld(t0C);               // 5CBBAF
            x.fcomp(2);               // 5CBBB3
            status = x.fnstsw();      // 5CBBB5
            x.fstp(1);                // 5CBBB7
            if ((status >> 8) & 1)     // 5CBBB9 test ah,1 / 5CBBBC jne
                x.fstp(1);            // 5CBBC2
            else
                x.fstp(0);            // 5CBBBE
            t10 = x.fstp32();         // 5CBBC4 [esp+0x10]
            x.fld(t10);               // 5CBBC8
            // 5CBBCC: acos reads st(0) and leaves its result on st(0).
            (void)AcosThunk(static_cast<float>(x.st(0)));
            t0C = x.fstp32();         // 5CBBD1 [esp+0xC]
            x.fld(t0C);               // 5CBBD5
            t10 = x.fstp32();         // 5CBBD9 [esp+0x10]

            // ---- second cross/dot block ------------------------------------
            x.fld(nrm[0]);            // 5CBBDD [esp+0xcc]
            x.fld(nrm[1]);            // 5CBBE4 [esp+0xd0]
            x.fld(nrm[2]);            // 5CBBEB [esp+0xd4]
            x.fldst(1);               // 5CBBF2
            x.fmulp(2);               // 5CBBF4
            x.fldst(2);               // 5CBBF6
            x.fmulp(3);               // 5CBBF8
            x.fxch(1);                // 5CBBFA
            x.faddp(2);               // 5CBBFC
            x.fmul(0);                // 5CBBFE fmul st(0), st(0)
            x.faddp(1);               // 5CBC00
            t0C = x.fstp32();         // 5CBC02 [esp+0xC]

            // ---- first axis-angle matrix -----------------------------------
            x.fld(t0C);               // 5CBC06
            x.fldz();                 // 5CBC0A
            x.fldst(0);               // 5CBC0C
            x.fucomp(2);              // 5CBC0E
            status = x.fnstsw();      // 5CBC10
            x.fstp(1);                // 5CBC12
            if (test_parity(status, 0x44)) { // 5CBC17 jnp
                // ---- parity: normalized basis axis, matrix, call ----------
                x.fstp(0);            // 5CBC24
                // axis[0..3] at [esp+0xF0..0xFC] came from 5CBB0C/5CBB2D/
                // 5CBB48/5CBB61 (the cross-product copies above).
                axis[0] = nrm2[0];
                axis[1] = nrm2[1];
                axis[2] = nrm2[2];
                axis[3] = nrm2[3];
                vec3_normalize(axis); // 5CBC26 (ESI = &axis)
                x.fld1();             // 5CBC2B
                mtx[0] = x.fst32();   // 5CBC2D pre-push [esp+0x60]
                x.fldz();             // 5CBC32
                mtx[1] = x.fst32();   // 5CBC36 [esp+0x68]
                mtx[2] = x.fst32();   // 5CBC3E [esp+0x6c]
                mtx[3] = x.fst32();   // 5CBC42 [esp+0x70]
                mtx[4] = x.fst32();   // 5CBC46 [esp+0x74]
                mtx[6] = x.fst32();   // 5CBC4A [esp+0x7c]
                mtx[7] = x.fst32();   // 5CBC4E [esp+0x80]
                mtx[8] = x.fst32();   // 5CBC55 [esp+0x84]
                mtx[9] = x.fst32();   // 5CBC5C [esp+0x88]
                mtx[11] = x.fst32();  // 5CBC63 [esp+0x90]
                mtx[12] = x.fst32();  // 5CBC6A [esp+0x94]
                mtx[13] = x.fst32();  // 5CBC71 [esp+0x98]
                mtx[14] = x.fstp32(); // 5CBC78 [esp+0x9c]
                mtx[5] = x.fst32();   // 5CBC7F [esp+0x78]
                mtx[10] = x.fst32();  // 5CBC83 [esp+0x8c]
                mtx[15] = x.fstp32(); // 5CBC8A [esp+0xa0]
                x.fld(hit[0]);       // 5CBC91 [esp+0x14]
                BuildAxisAngleRotation(mtx, axis, x.fstp32()); // 5CBC95 / 5CBC98
                geometry_query_leaf(cursor, cursor); // 5CBCA5, EDX = returned matrix
            } else {
                // ---- no parity: the other axis slot ----------------------
                axis[0] = x.fst32();  // 5CBCAF pre-push [esp+0x100]
                axis[1] = x.fst32();  // 5CBCB7 post-push [esp+0x108]
                x.fld1();            // 5CBCC5
                axis[2] = x.fst32();  // 5CBCCB [esp+0x10c]
                axis[3] = x.fst32();  // 5CBCD2 [esp+0x110]
                mtx[0] = x.fst32();   // 5CBCD9 [esp+0x64]
                mtx[5] = x.fst32();   // 5CBCDD [esp+0x78]
                mtx[10] = x.fst32();  // 5CBCE1 [esp+0x8c]
                mtx[15] = x.fstp32(); // 5CBCE8 [esp+0xa0]
                mtx[1] = x.fst32();   // 5CBCEF [esp+0x68]
                mtx[2] = x.fst32();   // 5CBCF3 [esp+0x6c]
                mtx[3] = x.fst32();   // 5CBCF7 [esp+0x70]
                mtx[4] = x.fst32();   // 5CBCFB [esp+0x74]
                mtx[6] = x.fst32();   // 5CBCFF [esp+0x7c]
                mtx[7] = x.fst32();   // 5CBD03 [esp+0x80]
                mtx[8] = x.fst32();   // 5CBD0A [esp+0x84]
                mtx[9] = x.fst32();   // 5CBD11 [esp+0x88]
                mtx[11] = x.fst32();  // 5CBD18 [esp+0x90]
                mtx[12] = x.fst32();  // 5CBD1F [esp+0x94]
                mtx[13] = x.fst32();  // 5CBD26 [esp+0x98]
                mtx[14] = x.fstp32(); // 5CBD2D [esp+0x9c]
                x.fld(hit[0]);       // 5CBD34 [esp+0x14]
                BuildAxisAngleRotation(mtx, axis, x.fstp32()); // 5CBD38 / 5CBD3B
                geometry_query_leaf(cursor, cursor); // 5CBD48, EDX = returned matrix
            }

        // ---- project the vertex rows on the basis (L_005CBD51) --------------
        // [esp+0x50..0x5C] = vecA, normalised at 5CBD99.
        x.fld(out->f10);         // 5CBD51 [ebx-0x38]
        x.fldz();                // 5CBD54
        x.fmul(1);               // 5CBD56 fmul st(1), st(0)
        x.fld(out->f00);         // 5CBD58 [esi]
        x.fmulSt0(1);            // 5CBD5E fmul st(1)
        x.faddp(2);              // 5CBD60
        x.fld(out->f20);         // 5CBD62 [ebx-0x28]
        x.faddp(2);              // 5CBD65
        x.fxch(1);               // 5CBD67
        vecA[0] = x.fstp32();     // 5CBD69 [esp+0x50]
        x.fld(out->f04);         // 5CBD6D [ebx-0x44]
        x.fmulSt0(1);            // 5CBD70 fmul st(1)
        x.fld(out->f14);         // 5CBD72 [ebx-0x34]
        x.fmulSt0(2);            // 5CBD75 fmul st(2)
        x.faddp(1);              // 5CBD77
        x.faddMem(out->f24);     // 5CBD79 [ebx-0x24]
        vecA[1] = x.fstp32();     // 5CBD7C [esp+0x54]
        x.fld(out->f08);         // 5CBD80 [ebx-0x40]
        x.fmulSt0(1);            // 5CBD83 fmul st(1)
        x.fld(out->f18);         // 5CBD85 [ebx-0x30]
        x.fmulp(2);              // 5CBD88
        x.faddp(1);              // 5CBD8A
        x.faddMem(out->f28);     // 5CBD8C [ebx-0x20]
        vecA[2] = x.fstp32();     // 5CBD8F [esp+0x58]
        x.fld1();                // 5CBD93
        vecA[3] = x.fstp32();     // 5CBD95 [esp+0x5C]
        vec3_normalize(vecA);    // 5CBD99 / 5CBD9E

        // ---- rejection of vecA against the normalized hit vector ------------
        x.fld(vecA[0]);          // 5CBD9E [esp+0x50]
        x.fldst(0);              // 5CBDA2
        x.fld(hit[0]);           // 5CBDA8 [esp+0x14]
        x.fldst(0);              // 5CBDB0
        x.fmulp(2);              // 5CBDB6
        x.fld(vecA[1]);          // 5CBDBF [esp+0x54]
        x.fldst(0);              // 5CBDCA
        x.fmulMem(hit[1]);       // 5CBDD0 [esp+0x18]
        x.faddp(3);              // 5CBDE2
        x.fld(vecA[2]);          // 5CBDE4 [esp+0x58]
        x.fldst(0);              // 5CBDE8
        x.fmulMem(hit[2]);       // 5CBDEA [esp+0x1c]
        x.faddp(4);              // 5CBDEE
        x.fxch(3);               // 5CBDF0
        t0C = x.fstp32();        // 5CBDF2 [esp+0xC]
        x.fld(t0C);              // 5CBDF6
        x.fldst(0);              // 5CBDFA
        x.fmulp(3);              // 5CBDFC
        x.fxch(2);               // 5CBDFE
        proj[0] = x.fstp32();     // 5CBE00 [esp+0xA4]
        x.fldst(1);              // 5CBE07
        x.fmulMem(proj[1]);      // 5CBE09 [esp+0xA8]
        proj[1] = x.fstp32();     // 5CBE10 [esp+0xA8]
        x.fld(proj[2]);          // 5CBE17 [esp+0xAC]
        x.fmulp(2);              // 5CBE1E
        x.fxch(1);               // 5CBE20
        proj[2] = x.fstp32();     // 5CBE22 [esp+0xAC]
        x.fld(proj[0]);          // 5CBE29 [esp+0xA4]
        x.fsubp(3);              // 5CBE30
        x.fxch(2);               // 5CBE32
        vecA[0] = x.fstp32();     // 5CBE34 [esp+0x50]
        x.fld(proj[1]);          // 5CBE38 [esp+0xA8]
        x.fsubp(2);              // 5CBE3F
        x.fxch(1);               // 5CBE41
        vecA[1] = x.fstp32();     // 5CBE43 [esp+0x54]
        x.fsubMem(proj[2]);      // 5CBE47 [esp+0xAC]
        vecA[2] = x.fstp32();     // 5CBE4E [esp+0x58]
        vec3_normalize(vecA);    // 5CBE52

        // ---- plane vector minus the position, normalized -------------------
        planeVec[0] = *(const float*)((const std::uint8_t*)plane + 0x38); // 5CBE60
        planeVec[1] = *(const float*)((const std::uint8_t*)plane + 0x3C); // 5CBE67
        planeVec[2] = *(const float*)((const std::uint8_t*)plane + 0x40); // 5CBE6B
        planeVec[3] = *(const float*)((const std::uint8_t*)plane + 0x44); // 5CBE7E
        x.fld(planeVec[0]);      // 5CBE6F [esp+0x2c]
        x.fsubMem(pos[0]);       // 5CBE76 [esp+0x3c]
        planeVec[0] = x.fstp32(); // 5CBE82
        x.fld(planeVec[1]);      // 5CBE86 [esp+0x30]
        x.fsubMem(pos[1]);       // 5CBE8A [esp+0x40]
        planeVec[1] = x.fstp32(); // 5CBE8E
        x.fld(planeVec[2]);      // 5CBE92 [esp+0x34]
        x.fsubMem(pos[2]);       // 5CBE96 [esp+0x44]
        planeVec[2] = x.fstp32(); // 5CBE9A
        vec3_normalize(planeVec); // 5CBE9E / 5CBEA3

        // ---- second rejection (vecA against planeVec) ----------------------
        x.fld(planeVec[0]);      // 5CBEA3 [esp+0x2c]
        x.fldst(0);              // 5CBEAB
        x.fld(hit[0]);           // 5CBEB1 [esp+0x14]
        x.fldst(0);              // 5CBEBC
        x.fmulp(2);              // 5CBEC5
        x.fld(planeVec[1]);      // 5CBECB [esp+0x30]
        x.fldst(0);              // 5CBED6
        x.fmulMem(hit[1]);       // 5CBEDF [esp+0x18]
        x.faddp(3);              // 5CBEE3
        x.fld(planeVec[2]);      // 5CBEE5 [esp+0x34]
        x.fldst(0);              // 5CBEE9
        x.fmulMem(hit[2]);       // 5CBEEB [esp+0x1c]
        x.faddp(4);              // 5CBEEF
        x.fxch(3);               // 5CBEF1
        t0C = x.fstp32();        // 5CBEF3 [esp+0xC]
        x.fld(t0C);              // 5CBEF7
        x.fldst(0);              // 5CBEFB
        x.fmulp(3);              // 5CBEFD
        x.fxch(2);               // 5CBEFF
        nrm2[0] = x.fstp32();     // 5CBF01 [esp+0xBC]
        x.fldst(1);              // 5CBF08
        x.fmulMem(nrm2[1]);      // 5CBF0A [esp+0xC0]
        nrm2[1] = x.fstp32();     // 5CBF11 [esp+0xC0]
        x.fld(nrm2[2]);          // 5CBF18 [esp+0xC4]
        x.fmulp(2);              // 5CBF1F
        x.fxch(1);               // 5CBF21
        nrm2[2] = x.fstp32();     // 5CBF23 [esp+0xC4]
        x.fld(nrm2[0]);          // 5CBF2A [esp+0xBC]
        x.fsubp(3);              // 5CBF31
        x.fxch(2);               // 5CBF33
        planeVec[0] = x.fstp32(); // 5CBF35 [esp+0x2c]
        x.fld(nrm2[1]);          // 5CBF39 [esp+0xC0]
        x.fsubp(2);              // 5CBF40
        x.fxch(1);               // 5CBF42
        planeVec[1] = x.fstp32(); // 5CBF44 [esp+0x30]
        x.fsubMem(nrm2[2]);      // 5CBF48 [esp+0xC4]
        planeVec[2] = x.fstp32(); // 5CBF4F [esp+0x34]
        vec3_normalize(planeVec); // 5CBF53

        // ---- dot of the two basis vectors, clamp and acos -----------------
        x.fld(vecA[0]);          // 5CBF58 [esp+0x50]
        x.fmulMem(planeVec[0]);  // 5CBF5C [esp+0x2c]
        x.fld(planeVec[1]);      // 5CBF60 [esp+0x30]
        x.fmulMem(vecA[1]);      // 5CBF64 [esp+0x54]
        x.faddp(1);              // 5CBF68
        x.fld(planeVec[2]);      // 5CBF6A [esp+0x34]
        x.fmulMem(vecA[2]);      // 5CBF6E [esp+0x58]
        x.faddp(1);              // 5CBF72
        t0C = x.fstp32();        // 5CBF74 [esp+0xC]
        x.fld(t0C);              // 5CBF78
        x.fld(g_double_A17868);  // 5CBF7C qword
        x.fsubrSt0(1);           // 5CBF82
        t0C = x.fstp32();        // 5CBF84
        x.fld(t0C);              // 5CBF88
        x.fldz();                // 5CBF8C
        x.fcom(1);               // 5CBF8E
        status = x.fnstsw();     // 5CBF90
        x.fstp(1);               // 5CBF92
        if (test_parity(status, 0x41)) { // 5CBF97 jp
            x.fstp(1);           // 5CBF9D
            x.fld(g_float_992668); // 5CBF9F
        } else {
            x.fxch(1);           // 5CBF99
        }
        t10 = x.fstp32();        // 5CBFA5 [esp+0x10]
        x.fld(t10);              // 5CBFA9
        x.fld(g_hermite1);       // 5CBFAD qword
        x.fsubrSt0(1);           // 5CBFB3
        t0C = x.fstp32();        // 5CBFB5
        x.fld(t0C);              // 5CBFB9
        x.fcomp(2);              // 5CBFBD
        status = x.fnstsw();     // 5CBFBF
        x.fstp(1);               // 5CBFC1
        if (!((status >> 8) & 1)) { // 5CBFC3 test ah,1 / 5CBFC6 jne
            x.fstp(0);           // 5CBFC8
            x.fld1();            // 5CBFCA
        }
        t10 = x.fstp32();        // 5CBFCC [esp+0x10]
        x.fld(t10);              // 5CBFD0
        // 5CBFD4: acos reads st(0) and leaves its result on st(0).
        (void)AcosThunk(static_cast<float>(x.st(0)));
        t0C = x.fstp32();        // 5CBFD9 [esp+0xC]
        x.fld(t0C);              // 5CBFDD
        t10 = x.fstp32();        // 5CBFE1 [esp+0x10]

        // ---- cross of vecA and planeVec -----------------------------------
        x.fld(planeVec[1]);      // 5CBFE5 [esp+0x30]
        x.fldst(0);              // 5CBFE9
        x.fld(vecA[2]);          // 5CBFEB [esp+0x58]
        x.fldst(0);              // 5CBFEF
        x.fmulp(2);              // 5CBFF1
        x.fld(planeVec[2]);      // 5CBFF3 [esp+0x34]
        x.fldst(0);              // 5CBFF7
        x.fld(vecA[1]);          // 5CBFF9 [esp+0x54]
        x.fldst(0);              // 5CBFFD
        x.fmulp(2);              // 5CBFFF
        x.fxch(4);               // 5CC001
        x.fsubrp(1);             // 5CC003
        cross[0] = x.fstp32();    // 5CC005 [esp+0xE0]
        x.fld(vecA[0]);          // 5CC00C [esp+0x50]
        x.fldst(0);              // 5CC010
        x.fmulp(2);              // 5CC012
        x.fld(planeVec[0]);      // 5CC014 [esp+0x2c]
        x.fldst(0);              // 5CC018
        x.fmulp(4);              // 5CC01A
        x.fxch(2);               // 5CC01C
        x.fsubrp(3);             // 5CC01E
        x.fxch(2);               // 5CC020
        cross[1] = x.fstp32();    // 5CC022 [esp+0xE4]
        x.fmulp(2);              // 5CC029
        x.fmulp(2);              // 5CC02B
        x.fsubrp(1);             // 5CC02D
        cross[2] = x.fstp32();    // 5CC02F [esp+0xE8]

        // ---- hit depth along the basis -------------------------------------
        x.fld(cross[1]);         // 5CC036 [esp+0xE4]
        x.fmulMem(hit[1]);       // 5CC03D [esp+0x18]
        x.fld(hit[0]);           // 5CC041 [esp+0x14]
        x.fmulMem(cross[0]);     // 5CC045 [esp+0xE0]
        x.faddp(1);              // 5CC04C
        x.fld(cross[2]);         // 5CC04E [esp+0xE8]
        x.fmulMem(hit[2]);       // 5CC055 [esp+0x1c]
        x.faddp(1);              // 5CC059
        t0C = x.fstp32();        // 5CC05B [esp+0xC]
        x.fld(t0C);              // 5CC05F
        x.fldz();                // 5CC063
        x.fcom(1);               // 5CC065
        status = x.fnstsw();     // 5CC067
        x.fstp(1);               // 5CC069
        if (!test_parity(status, 0x5)) { // 5CC06E jp
            x.fld(t10);          // 5CC070 [esp+0x10]
            x.fchs();            // 5CC074
            t10 = x.fstp32();    // 5CC076 [esp+0x10]
        }

        // ---- second axis-angle matrix and 3x3 product ----------------------
        x.fld1();                // 5CC07A
        mtx[0] = x.fst32();      // 5CC07D pre-push [esp+0x64] -> pre 0x60
        mtx[5] = x.fst32();      // 5CC085 [esp+0x78]
        mtx[10] = x.fstp32();    // 5CC08D [esp+0x8c]
        mtx[1] = x.fst32();      // 5CC094 [esp+0x68]
        mtx[2] = x.fst32();      // 5CC098 [esp+0x6c]
        mtx[3] = x.fst32();      // 5CC09C [esp+0x70]
        mtx[4] = x.fst32();      // 5CC0A0 [esp+0x74]
        mtx[6] = x.fst32();      // 5CC0A4 [esp+0x7c]
        mtx[7] = x.fst32();      // 5CC0A8 [esp+0x80]
        mtx[8] = x.fst32();      // 5CC0AF [esp+0x84]
        mtx[9] = x.fst32();      // 5CC0B6 [esp+0x88]
        mtx[11] = x.fstp32();    // 5CC0BD [esp+0x90]
        x.fld(t10);             // 5CC0C4 [esp+0x14] post-push = [esp+0x10]
        BuildAxisAngleRotation(mtx, hit, x.fstp32()); // 5CC0C8 / 5CC0CB
        x.fldz();               // 5CC0D0
        mtx[11] = x.fst32();     // 5CC0D6 [esp+0x90]
        mtx[12] = x.fst32();     // 5CC0DF [esp+0x94]
        mtx[13] = x.fstp32();    // 5CC0E6 [esp+0x98]
        x.fld1();               // 5CC0ED
        mtx[14] = x.fstp32();    // 5CC0EF [esp+0x9c]
        MultiplyMatrix3x3(mtx, reinterpret_cast<float*>(cursor)); // 5CC0F6 (ECX, EAX)

        // ---- vertex +0x30..0x3C, geometry query, translation ---------------
        x.fld(rec->f8C);        // 5CC102 [esi+0x8c]
        t0C = x.fstp32();        // 5CC10C [esp+0xC]
        x.fld(rec->f90);        // 5CC111
        t24 = x.fstp32();       // 5CC118 pre-push [esp+0x24]
        x.fld(rec->f88);        // 5CC11C
        out->f30 = x.fstp32();   // 5CC122 [ebx-0x18]
        x.fld(t0C);             // 5CC125
        out->f34 = x.fstp32();   // 5CC129 [ebx-0x14]
        x.fld(t24);             // 5CC12C
        out->f38 = x.fstp32();   // 5CC130 [ebx-0x10]
        x.fld1();               // 5CC133
        out->f3C = x.fstp32();   // 5CC135 [ebx-0xc]
        geometry_query_leaf(rec, rec); // 5CC138, EDX = rec->p00
        x.fld(rec->f120);       // 5CC13D
        t0C = x.fstp32();        // 5CC143 [esp+0xC]
        x.fld(rec->f124);       // 5CC14E
        t24 = x.fstp32();        // 5CC156 [esp+0x24]
        x.fld(out->f30);        // 5CC15A [ebx-0x18]
        x.faddMem(rec->f11C);   // 5CC15D
        out->f30 = x.fstp32();   // 5CC167 [ebx-0x18]
        x.fld(out->f34);        // 5CC16A [ebx-0x14]
        x.faddMem(t0C);         // 5CC16D [esp+0xC]
        out->f34 = x.fstp32();   // 5CC171 [ebx-0x14]
        x.fld(t24);             // 5CC174 [esp+0x24]
        x.faddMem(out->f38);    // 5CC178 [ebx-0x10]
        out->f38 = x.fstp32();   // 5CC17B [ebx-0x10]
        x.fld1();               // 5CC17E
        out->f3C = x.fst32();    // 5CC180 [ebx-0xc]
        x.fld1();               // 5CC183
        x.fldz();               // 5CC185
        x.fxch(1);              // 5CC187
        x.fxch(2);              // 5CC189
        x.fxch(1);              // 5CC18B

        }

        // ---- shared tail (L_005CC18D): colour lanes and vertex tail ---------
        x.fld(params->f78);      // 5CC190 [ecx+0x78]
        x.fsubrSt0(3);           // 5CC19A
        x.fmulMem(rec->fBC);     // 5CC19C [edi+0xbc]
        x.fld(params->f78);      // 5CC1A2
        x.fmulMem(vec->x);       // 5CC1A5 [eax]
        x.faddp(1);              // 5CC1A7
        out->f40 = x.fstp32();   // 5CC1A9 [ebx-8]
        x.fld(params->f78);      // 5CC1AC
        x.fsubrSt0(3);           // 5CC1AF
        x.fmulMem(rec->fC0);     // 5CC1B1 [edi+0xc0]
        x.fld(vec->y);           // 5CC1B7 [eax+4]
        x.fmulMem(params->f78);  // 5CC1BA
        x.faddp(1);              // 5CC1BD
        out->f44 = x.fstp32();   // 5CC1BF [ebx-4]
        x.fld(params->f78);      // 5CC1C2
        x.fsubrSt0(3);           // 5CC1C5
        x.fmulMem(rec->fC4);     // 5CC1C7
        x.fld(params->f78);      // 5CC1CD
        x.fmulMem(vec->z);       // 5CC1D0 [eax+8]
        x.faddp(1);              // 5CC1D3
        out->f48 = x.fstp32();   // 5CC1D5 [ebx]
        if (params->mode70 == 1) { // 5CC1D7 / 5CC1DB jne
            x.fld(params->f74);  // 5CC1DD
            x.fldst(1);          // 5CC1E0
            x.fucompp();         // 5CC1E2
            status = x.fnstsw(); // 5CC1E4
            if (test_parity(status, 0x44)) { // 5CC1E9 jp
                x.fld(vec->w);   // 5CC1F9 [eax+0xc]
                x.fmulMem(rec->fC8); // 5CC1FC
                x.fmulMem(params->f74); // 5CC202
            } else {
                x.fld(rec->fC8); // 5CC1EB
            }
        } else {
            x.fld(params->f74);  // 5CC207
            x.fsubrSt0(3);       // 5CC210
            x.fmulMem(rec->fC8); // 5CC212
            x.fld(vec->w);       // 5CC218 [eax+0xc]
            x.fmulMem(params->f74); // 5CC21B
            x.faddp(1);          // 5CC21E
            t0C = x.fstp32();    // 5CC220 [esp+0xC]
            x.fld(t0C);          // 5CC224
        }
        out->f4C = x.fstp32();    // 5CC228 [ebx+4]
        ++i;                     // 5CC22B inc edx
        x.fld(rec->fCC);         // 5CC22C
        lane[2] = x.fstp32();     // 5CC235 [ebx+8] = f50 (ebx not advanced yet)
        ++cursor;                // 5CC232 esi += 0x64
        lane += 25;              // 5CC238 ebx += 0x64
        x.fld(rec->fD0);         // 5CC23B
        lane[-22] = x.fstp32();   // 5CC248 [ebx-0x58] = f54
        x.fld(rec->fD4);         // 5CC24F
        lane[-21] = x.fstp32();   // 5CC255 [ebx-0x54] = f58
        x.fld(rec->fD8);         // 5CC258
        lane[-20] = x.fstp32();   // 5CC25E [ebx-0x50] = f5C
        x.fild(rec->i14);        // 5CC261
        x.fmulMem(g_vfxIntToFloat); // 5CC264 [0xa178f8]
        lane[-19] = x.fstp32();   // 5CC26A [ebx-0x4c] = f60
        if (i >= count)          // 5CC26D / 5CC270 jl
            break;
    }
    x.fstp(0);                   // 5CC276
    x.fstp(0);                   // 5CC278
    x.fstp(0);                   // 5CC27A
    return cursor;               // 5CC27C-5CC284 (ret 0x1c)
}
}
