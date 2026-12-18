// B12-render continuation 13: the VFX ground-hit query 0x005CB050.
//
// One pass over `count` indexed 0x134-byte records and 0x64-byte output
// vertices.  For each record the persistent x87 triple is compared against
// the record's +0x10C..+0x118 angles: when all four match, the vertex matrix
// is filled with the persistent value and the position/geometry block is
// skipped; otherwise the +0x58/+0x5C/+0x60 angles drive optional column
// rotations (0x00898F90, 0x00899040, 0x008990F0) and the +0x00 matrix
// transforms the +0x88 position block plus the +0x11C..+0x124 translation.
// The transformed position is compared with +0xFC..+0x108; a mismatch forms a
// delta vector that 0x004BE280 normalizes and an orthogonal basis is built
// from it (acos thunk 0x008F1BD6, two more 0x004BE280 normalizations) before
// 0x008995E0 builds an axis-angle matrix and 0x00899460 runs the geometry
// query.  The tail writes three colour lanes blended against ctx->vec with
// params->f78 and the +0xCC..+0xD8 block plus record->i14 / 65536 into the
// vertex.  Returns the advanced vertex cursor.
//
// Every x87 instruction of the PE body is transcribed through X87Stack
// (X87Stack.h), keyed by the PE opcode byte (tools/draft_005CB050.txt is the
// authority for operand forms).  PE corrections over the lift's flat _fpN
// model:
//   * 5CB08F, 5CB0EE, 5CB3DB, 5CB3F4, 5CB40F, 5CB67A/5CB67C/5CB67E `fxch`
//     are missing from the lift (the draft keeps them);
//   * 5CB2CD-5CB309 the position copies into [esp+0x34..0x40] are integer
//     moves (mov dword), not x87 ops;
//   * 5CB3C2/5CB3E1 `fsub st(3)` are D8 forms with st(0) as destination
//     (fsubSt0), 5CB3BA `fmul st(1), st(0)` and 5CB3D9 `fmul st(3)` likewise
//     (fmul / fmulSt0);
//   * 5CB3DD `fmulp st(3)` and 5CB3F2 `fsubp st(3)` are the DE pop forms;
//   * 5CB461 `fcomp st(2)` and 5CB4B7 `fucomp st(2)` pop one register.
// The `push ecx` before each 0x008995E0 call shifts the frame by one dword;
// matrix slot k is the post-push [esp+0x60+4k] (pre-push [esp+0x5C+4k]).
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
// out in EDI, axis in ESI, angle on the stack; returns a value in EAX whose
// role is not established (handed to the geometry query in EDX).
void* BuildAxisAngleRotation(float* out, const float* axis, float angle); // 0x008995E0
// Out-of-batch helpers (tools/externals.tsv).
void vec3_normalize(float* v); // 0x004BE280: normalizes the vec3 at the pointer
void geometry_query_leaf(void* a, void* b); // 0x00899460: cursor twice, EDX = word
// 0x008F1BD6: CRT acos thunk (notes/call_named.tsv: thunk_ciacos_008F1BD6).
// Argument on st(0), result on st(0).
float AcosThunk(float value);
extern float g_float_992668; // 0x00992668
// PF after `test ah, <mask>`, as jp/jnp read it.
static bool test_parity(std::uint32_t status, std::uint32_t mask)
{
    return even_parity((status >> 8) & mask);
}
// @lift 005CB050
// @this edi
// @class render::VfxTypeUpdateRecord
// @extra 0x0, 0x14 (rec->p00: `rd32((_r_edi))` has no displacement, and
//      fild dword [edi+0x14] is rdi32, which the checker does not count)
// @branches 29
// @indirect 0
// @cc stdcall ret 0x18 - records [ebp+8], count [ebp+0xC], indices [ebp+0x10],
//      context [ebp+0x14], params [ebp+0x18], output vertex cursor [ebp+0x1C];
//      the cursor is returned in EAX
//
// The symbol map offers no name for this query; the label follows the
// vfx_ground_hit_query_c proposal in tools/remaining.tsv (LIKELY).
void* QueryVfxGroundHitC(VfxKernelVertex* out, VfxTypeUpdateRecord* records,
                         int count, const int* indices, VfxKernelContext* ctx,
                         VfxKernelParams* params)
{
    X87Stack x;
    std::uint32_t status = 0;

    // Named frame slots (ESP-relative in the guest, after `and esp,-8`).
    const VfxKernelVec3* vec = nullptr; // [esp+0x9C] ctx->vec
    VfxTypeUpdateRecord* rec = nullptr; // [esp+0x48]
    std::uint32_t recP00 = 0;           // [esp+0x20] record +0x00 (matrix pointer)
    float t10 = 0.0f;                   // [esp+0x10]
    float t14 = 0.0f;                   // [esp+0x14]
    float t18 = 0.0f;                   // [esp+0x18]
    float pos[4] = {0.0f, 0.0f, 0.0f, 0.0f};   // [esp+0x24..0x30]
    float delta[4] = {0.0f, 0.0f, 0.0f, 0.0f}; // [esp+0x34..0x40]
    float s4C = 0.0f;                   // [esp+0x4C]
    float s50 = 0.0f;                   // [esp+0x50]
    float s54 = 0.0f;                   // [esp+0x54]
    float s58 = 0.0f;                   // [esp+0x58]
    // [esp+0x60..0x9C] post-push ([esp+0x5C..0x98] pre-push): the matrix handed
    // to BuildAxisAngleRotation (out in EDI).
    float mtx[16];
    // [esp+0xB0..0xBC] pre-push (parity path) / [esp+0xA4..0xB0] post-push
    // (else path): the 4-float axis handed to BuildAxisAngleRotation (ESI).
    float axis[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    int i = 0;                         // [esp+0x44]

    VfxKernelVertex* cursor = out;      // ESI
    float* lane = reinterpret_cast<float*>(out) + 18; // EBX = cursor + 0x48

    if (count <= 0)                    // 5CB06E / 5CB071 jle
        return cursor;

    x.fldz();                         // 5CB07A
    vec = ctx->vec;                   // 5CB077 / 5CB07C
    x.fld1();                         // 5CB07F
    x.fld1();                         // 5CB081
    for (;;) {
        if (i != 0)
            x.fxch(2);                // 5CB08F: rotation of the triple on the back edge
        // ---- record, then the four-angle compare ---------------------------
        rec = reinterpret_cast<VfxTypeUpdateRecord*>(
            reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5CB091-5CB09D
        recP00 = rec->p00;            // 5CB0B0 [esp+0x20]
        x.fld(rec->f10C);             // 5CB0A0
        x.fldst(3);                   // 5CB0A8
        x.fucompp();                  // 5CB0AE
        status = x.fnstsw();          // 5CB0B4
        bool same = !test_parity(status, 0x44);
        if (same) {
            x.fld(rec->f110);         // 5CB0BB
            x.fldst(3);               // 5CB0C1
            x.fucompp();              // 5CB0C3
            status = x.fnstsw();      // 5CB0C5
            same = !test_parity(status, 0x44);
        }
        if (same) {
            x.fld(rec->f114);         // 5CB0CC
            x.fldst(3);               // 5CB0D2
            x.fucompp();              // 5CB0D4
            status = x.fnstsw();      // 5CB0D6
            same = !test_parity(status, 0x44);
        }
        if (same) {
            x.fld(rec->f118);         // 5CB0DD
            x.fldst(2);               // 5CB0E3
            x.fucompp();              // 5CB0E5
            status = x.fnstsw();      // 5CB0E7
            same = !test_parity(status, 0x44);
        }

        if (same) {
            // ---- fast path: fill the vertex matrix with the persistent value
            x.fxch(2);                // 5CB0EE (missing from the lift)
            out->f00 = x.fst32();     // 5CB0F0 [esi]
            out->f04 = x.fst32();     // 5CB0F2 [ebx-0x44]
            out->f08 = x.fst32();     // 5CB0F5 [ebx-0x40]
            out->f0C = x.fst32();     // 5CB0F8 [ebx-0x3c]
            out->f10 = x.fst32();     // 5CB0FB [ebx-0x38]
            out->f14 = x.fst32();     // 5CB0FE [ebx-0x34]
            out->f18 = x.fst32();     // 5CB101 [ebx-0x30]
            out->f1C = x.fst32();     // 5CB104 [ebx-0x2c]
            out->f20 = x.fst32();     // 5CB107 [ebx-0x28]
            out->f24 = x.fst32();     // 5CB10A [ebx-0x24]
            out->f28 = x.fst32();     // 5CB10D [ebx-0x20]
            out->f2C = x.fst32();     // 5CB110 [ebx-0x1c]
        } else {
            // ---- general path (L_005CB118) ---------------------------------
            x.fstp(0);                // 5CB118
            out->f00 = x.fst32();     // 5CB11A [esi]
            out->f14 = x.fst32();     // 5CB11C [ebx-0x34]
            out->f28 = x.fst32();     // 5CB11F [ebx-0x20]
            out->f3C = x.fstp32();    // 5CB122 [ebx-0xc]
            out->f04 = x.fst32();     // 5CB125 [ebx-0x44]
            out->f08 = x.fst32();     // 5CB128 [ebx-0x40]
            out->f0C = x.fst32();     // 5CB12B [ebx-0x3c]
            out->f10 = x.fst32();     // 5CB12E [ebx-0x38]
            out->f18 = x.fst32();     // 5CB131 [ebx-0x30]
            out->f1C = x.fst32();     // 5CB134 [ebx-0x2c]
            out->f20 = x.fst32();     // 5CB137 [ebx-0x28]
            out->f24 = x.fst32();     // 5CB13A [ebx-0x24]
            out->f2C = x.fst32();     // 5CB13D [ebx-0x1c]
            out->f30 = x.fst32();     // 5CB140 [ebx-0x18]
            out->f34 = x.fst32();     // 5CB143 [ebx-0x14]
            out->f38 = x.fst32();     // 5CB146 [ebx-0x10]
            x.fld(rec->f2C);          // 5CB149
            t14 = x.fstp32();         // 5CB14C [esp+0x14]
            x.fld(rec->f30);          // 5CB150
            t18 = x.fstp32();         // 5CB153 [esp+0x18]
            x.fld(rec->f28);          // 5CB157
            out->f00 = x.fstp32();    // 5CB15A [esi]
            out->f04 = x.fst32();     // 5CB15C [ebx-0x44]
            out->f08 = x.fst32();     // 5CB15F [ebx-0x40]
            out->f0C = x.fst32();     // 5CB162 [ebx-0x3c]
            out->f10 = x.fst32();     // 5CB165 [ebx-0x38]
            x.fld(t14);               // 5CB168
            out->f14 = x.fstp32();    // 5CB16C [ebx-0x34]
            out->f18 = x.fst32();     // 5CB16F [ebx-0x30]
            out->f1C = x.fst32();     // 5CB172 [ebx-0x2c]
            out->f20 = x.fst32();     // 5CB175 [ebx-0x28]
            out->f24 = x.fst32();     // 5CB178 [ebx-0x24]
            x.fld(t18);               // 5CB17B
            out->f28 = x.fstp32();    // 5CB17F [ebx-0x20]
            out->f2C = x.fst32();     // 5CB182 [ebx-0x1c]

            // ---- three optional column rotations ---------------------------
            x.fld(rec->f58);          // 5CB185
            t18 = x.fstp32();         // 5CB188 [esp+0x18]
            x.fld(t18);               // 5CB19A
            x.fldst(0);               // 5CB19E
            x.fldst(2);               // 5CB1A0 (the persistent value)
            x.fucompp();              // 5CB1A2
            status = x.fnstsw();      // 5CB1A4
            if (test_parity(status, 0x44)) { // 5CB1A9 jnp
                x.fstp(1);            // 5CB1AC
                RotateMatrixColumns12(x.fstp32()); // 5CB1AE / 5CB1B1
                x.fldz();             // 5CB1B6
            } else {
                x.fstp(0);            // 5CB1BE
            }
            x.fld(rec->f5C);          // 5CB18C
            t14 = x.fstp32();         // 5CB18F [esp+0x14]
            x.fld(t14);               // 5CB1C0
            x.fldst(0);               // 5CB1C4
            x.fldst(2);               // 5CB1C6
            x.fucompp();              // 5CB1C8
            status = x.fnstsw();      // 5CB1CA
            if (test_parity(status, 0x44)) { // 5CB1CF jnp
                x.fstp(1);            // 5CB1D2
                RotateMatrixColumns02(x.fstp32()); // 5CB1D4 / 5CB1D7
                x.fldz();             // 5CB1DC
            } else {
                x.fstp(0);            // 5CB1E4
            }
            x.fld(rec->f60);          // 5CB193
            t10 = x.fstp32();         // 5CB196 [esp+0x10]
            x.fld(t10);               // 5CB1E6
            x.fldst(0);               // 5CB1EA
            x.fucomp(2);              // 5CB1EC
            status = x.fnstsw();      // 5CB1EE
            x.fstp(1);                // 5CB1F0 (always, unlike the first two)
            if (test_parity(status, 0x44)) // 5CB1F5 jnp
                RotateMatrixColumns01(x.fstp32()); // 5CB1F8 / 5CB1FB
            else
                x.fstp(0);            // 5CB206

            // ---- position by the +0x00 matrix plus translation -------------
            const float* m = reinterpret_cast<const float*>(
                static_cast<std::uintptr_t>(recP00)); // ECX
            x.fld(m[4]);              // 5CB208 [ecx+0x10]
            x.fmulMem(rec->f8C);      // 5CB20B
            x.fld(rec->f88);          // 5CB211
            x.fmulMem(m[0]);          // 5CB217 [ecx]
            x.faddp(1);               // 5CB219
            x.fld(m[8]);              // 5CB21B [ecx+0x20]
            x.fmulMem(rec->f90);      // 5CB21E
            x.faddp(1);               // 5CB224
            x.fld(m[12]);             // 5CB226 [ecx+0x30]
            x.fmulMem(rec->f94);      // 5CB229
            x.faddp(1);               // 5CB22F
            pos[0] = x.fstp32();      // 5CB231 [esp+0x24]
            x.fld(m[5]);              // 5CB235 [ecx+0x14]
            x.fmulMem(rec->f8C);      // 5CB238
            x.fld(rec->f88);          // 5CB23E
            x.fmulMem(m[1]);          // 5CB241 [ecx+4]
            x.faddp(1);               // 5CB247
            x.fld(m[9]);              // 5CB249 [ecx+0x24]
            x.fmulMem(rec->f90);      // 5CB24C
            x.faddp(1);               // 5CB252
            x.fld(m[13]);             // 5CB254 [ecx+0x34]
            x.fmulMem(rec->f94);      // 5CB257
            x.faddp(1);               // 5CB25D
            pos[1] = x.fstp32();      // 5CB25F [esp+0x28]
            x.fld(m[6]);              // 5CB263 [ecx+0x18]
            x.fmulMem(rec->f8C);      // 5CB266
            x.fld(rec->f88);          // 5CB26C
            x.fmulMem(m[2]);          // 5CB26F [ecx+8]
            x.faddp(1);               // 5CB275
            x.fld(m[10]);             // 5CB277 [ecx+0x28]
            x.fmulMem(rec->f90);      // 5CB27A
            x.faddp(1);               // 5CB280
            x.fld(m[14]);             // 5CB282 [ecx+0x38]
            x.fmulMem(rec->f94);      // 5CB285
            x.faddp(1);               // 5CB28B
            pos[2] = x.fstp32();      // 5CB28D [esp+0x2c]
            x.fld(m[7]);              // 5CB291 [ecx+0x1c]
            x.fmulMem(rec->f8C);      // 5CB294
            x.fld(rec->f88);          // 5CB29A
            x.fmulMem(m[3]);          // 5CB29D [ecx+0xc]
            x.faddp(1);               // 5CB2A3
            x.fld(m[11]);             // 5CB2A5 [ecx+0x2c]
            x.fmulMem(rec->f90);      // 5CB2A8
            x.faddp(1);               // 5CB2AE
            x.fld(m[15]);             // 5CB2B0 [ecx+0x3c]
            x.fmulMem(rec->f94);      // 5CB2B3
            x.faddp(1);               // 5CB2B9
            pos[3] = x.fstp32();      // 5CB2BB [esp+0x30]
            x.fld(rec->f11C);         // 5CB2BF
            x.faddMem(pos[0]);        // 5CB2C5
            pos[0] = x.fstp32();      // 5CB2C9
            x.fld(rec->f120);         // 5CB2D1
            x.faddMem(pos[1]);        // 5CB2DB
            pos[1] = x.fstp32();      // 5CB2E7
            x.fld(rec->f124);         // 5CB2EF
            x.faddMem(pos[2]);        // 5CB2F9
            pos[2] = x.fstp32();      // 5CB2FD

            // ---- delta against +0xFC..+0x108 -------------------------------
            delta[0] = pos[0];        // 5CB2CD / 5CB2D7 [esp+0x34]
            delta[3] = pos[3];        // 5CB2DF / 5CB2E3 [esp+0x40]
            delta[1] = pos[1];        // 5CB2EB / 5CB2F5 [esp+0x38]
            delta[2] = pos[2];        // 5CB301 / 5CB309 [esp+0x3c]
            x.fld(pos[0]);            // 5CB305 [esp+0x24]
            x.fldst(0);               // 5CB30D
            x.fld(rec->fFC);          // 5CB30F
            x.fucompp();              // 5CB315
            status = x.fnstsw();      // 5CB317
            bool hit = !test_parity(status, 0x44);
            if (hit) {
                x.fld(pos[1]);        // 5CB31E
                x.fld(rec->f100);     // 5CB322
                x.fucompp();          // 5CB328
                status = x.fnstsw();  // 5CB32A
                hit = !test_parity(status, 0x44);
            }
            if (hit) {
                x.fld(pos[2]);        // 5CB331
                x.fld(rec->f104);     // 5CB335
                x.fucompp();          // 5CB33B
                status = x.fnstsw();  // 5CB33D
                hit = !test_parity(status, 0x44);
            }
            if (hit) {
                x.fld(pos[3]);        // 5CB344
                x.fld(rec->f108);     // 5CB348
                x.fucompp();          // 5CB34E
                status = x.fnstsw();  // 5CB350
                hit = !test_parity(status, 0x44);
            }
            if (hit) {
                // already at the target: take the record's +0x10C..+0x118
                x.fstp(0);            // 5CB35D
                delta[0] = rec->f10C; // 5CB357 / 5CB36B [esp+0x34]
                delta[1] = rec->f110; // 5CB35F / 5CB375 [esp+0x38]
                delta[2] = rec->f114; // 5CB365 / 5CB379 [esp+0x3c]
                delta[3] = rec->f118; // 5CB36F / 5CB37D [esp+0x40]
            } else {
                // 5CB383: delta = position - +0xFC..+0x104 (st(0) is the
                // duplicated position component of the failed test)
                x.fsubMem(rec->fFC);  // 5CB383
                delta[0] = x.fstp32(); // 5CB389 [esp+0x34]
                x.fld(delta[1]);      // 5CB38D [esp+0x38]
                x.fsubMem(rec->f100); // 5CB391
                delta[1] = x.fstp32(); // 5CB397 [esp+0x38]
                x.fld(delta[2]);      // 5CB39B [esp+0x3c]
                x.fsubMem(rec->f104); // 5CB39F
                delta[2] = x.fstp32(); // 5CB3A5 [esp+0x3c]
            }

            // ---- normalize the delta and build the orthogonal basis --------
            vec3_normalize(delta);    // 5CB3A9 / 5CB3AD (ESI = &delta)
            x.fld(delta[1]);          // 5CB3B2 [esp+0x38]
            x.fldst(0);               // 5CB3B6
            x.fldz();                 // 5CB3B8
            x.fmul(1);                // 5CB3BA fmul st(1), st(0)
            x.fld(delta[2]);          // 5CB3BC [esp+0x3c]
            x.fldst(0);               // 5CB3C0
            x.fsubSt0(3);             // 5CB3C2 fsub st(3)
            s4C = x.fstp32();         // 5CB3C4 [esp+0x4c]
            x.fld(delta[0]);          // 5CB3CC [esp+0x34]
            x.fldst(0);               // 5CB3D7
            x.fmulSt0(3);             // 5CB3D9 fmul st(3)
            x.fxch(2);                // 5CB3DB
            x.fmulp(3);               // 5CB3DD
            x.fldst(1);               // 5CB3DF
            x.fsubSt0(3);             // 5CB3E1 fsub st(3)
            s50 = x.fstp32();         // 5CB3E3 [esp+0x50]
            x.fsubp(3);               // 5CB3F2
            x.fxch(2);                // 5CB3F4
            s54 = x.fstp32();         // 5CB3F6 [esp+0x54]
            x.fld1();                 // 5CB3FE
            s58 = x.fst32();          // 5CB407 [esp+0x58]
            x.fxch(3);                // 5CB40F
            x.faddp(2);               // 5CB411
            x.faddp(1);               // 5CB41A
            t10 = x.fstp32();         // 5CB41C [esp+0x10]

            // ---- clamp and acos --------------------------------------------
            x.fld(t10);               // 5CB420
            x.fld(g_double_A17868);   // 5CB424 qword
            x.fsubrSt0(1);            // 5CB42A
            t10 = x.fstp32();         // 5CB42C
            x.fld(t10);               // 5CB430
            x.fldz();                 // 5CB434
            x.fcom(1);                // 5CB436
            status = x.fnstsw();      // 5CB438
            x.fstp(1);                // 5CB43A
            if (test_parity(status, 0x41)) { // 5CB43F jp
                x.fstp(1);            // 5CB445
                x.fld(g_float_992668); // 5CB447
            } else {
                x.fxch(1);            // 5CB441
            }
            t14 = x.fstp32();         // 5CB44D [esp+0x14]
            x.fld(t14);               // 5CB451
            x.fld(g_hermite1);        // 5CB455 qword
            x.fsubrSt0(1);            // 5CB45B
            t10 = x.fstp32();         // 5CB45D
            x.fld(t10);               // 5CB461
            x.fcomp(2);               // 5CB465
            status = x.fnstsw();      // 5CB467
            x.fstp(1);                // 5CB469
            if ((status >> 8) & 1)     // 5CB46B test ah,1 / 5CB46E jne
                x.fstp(1);            // 5CB474
            else
                x.fstp(0);            // 5CB470
            t14 = x.fstp32();         // 5CB476 [esp+0x14]
            x.fld(t14);               // 5CB47A
            // 5CB47E: acos reads st(0) and leaves its result on st(0).
            (void)AcosThunk(static_cast<float>(x.st(0)));
            t10 = x.fstp32();         // 5CB483 [esp+0x10]
            x.fld(t10);               // 5CB487
            t14 = x.fstp32();         // 5CB48B [esp+0x14]

            // ---- second cross/dot block ------------------------------------
            x.fld(s4C);               // 5CB48F [esp+0x4c]
            x.fld(s50);               // 5CB493 [esp+0x50]
            x.fld(s54);               // 5CB497 [esp+0x54]
            x.fldst(1);               // 5CB49B
            x.fmulp(2);               // 5CB49D
            x.fldst(2);               // 5CB49F
            x.fmulp(3);               // 5CB4A1
            x.fxch(1);                // 5CB4A3
            x.faddp(2);               // 5CB4A5
            x.fmul(0);                // 5CB4A7 fmul st(0), st(0)
            x.faddp(1);               // 5CB4A9
            t10 = x.fstp32();         // 5CB4AB [esp+0x10]

            // ---- decide the matrix path ------------------------------------
            x.fld(t10);               // 5CB4AF
            x.fldz();                 // 5CB4B3
            x.fldst(0);               // 5CB4B5
            x.fucomp(2);              // 5CB4B7
            status = x.fnstsw();      // 5CB4B9
            x.fstp(1);                // 5CB4BB
            if (!test_parity(status, 0x44)) { // 5CB4C0 jnp
                // ---- else path (L_005CB555): identity-ish matrix -----------
                axis[0] = x.fst32();   // 5CB555 pre-push [esp+0xa0]
                axis[1] = x.fst32();   // 5CB55D post-push [esp+0xa8]
                x.fld1();             // 5CB56B (after the push of the angle)
                axis[2] = x.fst32();   // 5CB571 [esp+0xac]
                axis[3] = x.fst32();   // 5CB578 [esp+0xb0]
                mtx[0] = x.fst32();    // 5CB57F [esp+0x60]
                mtx[5] = x.fst32();    // 5CB583 [esp+0x74]
                mtx[10] = x.fst32();   // 5CB587 [esp+0x88]
                mtx[15] = x.fstp32();  // 5CB58E [esp+0x9c]
                mtx[1] = x.fst32();    // 5CB595 [esp+0x64]
                mtx[2] = x.fst32();    // 5CB599 [esp+0x68]
                mtx[3] = x.fst32();    // 5CB59D [esp+0x6c]
                mtx[4] = x.fst32();    // 5CB5A1 [esp+0x70]
                mtx[6] = x.fst32();    // 5CB5A5 [esp+0x78]
                mtx[7] = x.fst32();    // 5CB5A9 [esp+0x7c]
                mtx[8] = x.fst32();    // 5CB5AD [esp+0x80]
                mtx[9] = x.fst32();    // 5CB5B4 [esp+0x84]
                mtx[11] = x.fst32();   // 5CB5BB [esp+0x8c]
                mtx[12] = x.fst32();   // 5CB5C2 [esp+0x90]
                mtx[13] = x.fst32();   // 5CB5C9 [esp+0x94]
                mtx[14] = x.fstp32();  // 5CB5D0 [esp+0x98]
                x.fld(t14);            // 5CB5D7 [esp+0x18] post-push = [esp+0x14]
                BuildAxisAngleRotation(mtx, axis, x.fstp32()); // 5CB5DB / 5CB5DE
                                                // (the 5CB55C push is overwritten)
                geometry_query_leaf(cursor, cursor); // 5CB5EB, EDX = returned matrix
            } else {
                // ---- parity path (5CB4C6): normalized axis ----------------
                // 5CB3D0/5CB3EB/5CB400/5CB413 copied the computed vector to
                // [esp+0xB0..0xBC]; ESI = that address, so it is axis[0..3].
                axis[0] = s4C;
                axis[1] = s50;
                axis[2] = s54;
                axis[3] = s58;
                x.fstp(0);            // 5CB4CD
                vec3_normalize(axis); // 5CB4CF (ESI = &axis)
                x.fld1();             // 5CB4D4
                mtx[0] = x.fst32();    // 5CB4D6 pre-push [esp+0x5c]
                x.fldz();             // 5CB4DB (after the push of the angle)
                mtx[1] = x.fst32();    // 5CB4DF [esp+0x64]
                mtx[2] = x.fst32();    // 5CB4E7 [esp+0x68]
                mtx[3] = x.fst32();    // 5CB4EB [esp+0x6c]
                mtx[4] = x.fst32();    // 5CB4EF [esp+0x70]
                mtx[6] = x.fst32();    // 5CB4F3 [esp+0x78]
                mtx[7] = x.fst32();    // 5CB4F7 [esp+0x7c]
                mtx[8] = x.fst32();    // 5CB4FB [esp+0x80]
                mtx[9] = x.fst32();    // 5CB502 [esp+0x84]
                mtx[11] = x.fst32();   // 5CB509 [esp+0x8c]
                mtx[12] = x.fst32();   // 5CB510 [esp+0x90]
                mtx[13] = x.fst32();   // 5CB517 [esp+0x94]
                mtx[14] = x.fstp32();  // 5CB51E [esp+0x98]
                mtx[5] = x.fst32();    // 5CB525 [esp+0x74]
                mtx[10] = x.fst32();   // 5CB529 [esp+0x88]
                mtx[15] = x.fstp32();  // 5CB530 [esp+0x9c]
                x.fld(t14);            // 5CB537 [esp+0x18] post-push = [esp+0x14]
                BuildAxisAngleRotation(mtx, axis, x.fstp32()); // 5CB53B / 5CB53E
                geometry_query_leaf(cursor, cursor); // 5CB54B, EDX = returned matrix
            }
            // ---- vertex +0x30..0x3C from the record's +0x88 block ----------
            x.fld(rec->f8C);          // 5CB5F8 (ESI = record)
            t10 = x.fstp32();         // 5CB602 [esp+0x10]
            x.fld(rec->f90);          // 5CB607
            t18 = x.fstp32();         // 5CB60E pre-push [esp+0x18]
            x.fld(rec->f88);          // 5CB612
            out->f30 = x.fstp32();    // 5CB618 [ebx-0x18]
            x.fld(t10);               // 5CB61B
            out->f34 = x.fstp32();    // 5CB61F [ebx-0x14]
            x.fld(t18);               // 5CB622
            out->f38 = x.fstp32();    // 5CB626 [ebx-0x10]
            x.fld1();                 // 5CB629
            out->f3C = x.fstp32();    // 5CB62B [ebx-0xc]
            geometry_query_leaf(rec, rec); // 5CB62E, EDX = rec->p00
            x.fld(rec->f120);         // 5CB633
            t10 = x.fstp32();         // 5CB639 [esp+0x10]
            x.fld(rec->f124);         // 5CB641
            t18 = x.fstp32();         // 5CB649 [esp+0x18]
            x.fld(rec->f11C);         // 5CB64D
            x.faddMem(out->f30);      // 5CB653 [ebx-0x18]
            out->f30 = x.fstp32();     // 5CB65A [ebx-0x18]
            x.fld(out->f34);          // 5CB65D [ebx-0x14]
            x.faddMem(t10);           // 5CB660 [esp+0x10]
            out->f34 = x.fstp32();     // 5CB664 [ebx-0x14]
            x.fld(t18);               // 5CB667 [esp+0x18]
            x.faddMem(out->f38);      // 5CB66B [ebx-0x10]
            out->f38 = x.fstp32();     // 5CB66E [ebx-0x10]
            x.fld1();                 // 5CB671
            out->f3C = x.fst32();      // 5CB673 [ebx-0xc]
            x.fld1();                 // 5CB676
            x.fldz();                 // 5CB678
            x.fxch(1);                // 5CB67A
            x.fxch(2);                // 5CB67C
            x.fxch(1);                // 5CB67E
        }

        // ---- shared tail (L_005CB680): colour lanes and vertex tail ---------
        x.fld(params->f78);           // 5CB683 [ecx+0x78]
        x.fsubrSt0(3);                // 5CB68D
        x.fmulMem(rec->fBC);          // 5CB68F
        x.fld(vec->x);                // 5CB695 [eax]
        x.fmulMem(params->f78);       // 5CB697
        x.faddp(1);                   // 5CB69A
        out->f40 = x.fstp32();        // 5CB69C [ebx-8]
        x.fld(params->f78);           // 5CB69F
        x.fsubrSt0(3);                // 5CB6A2
        x.fmulMem(rec->fC0);          // 5CB6A4
        x.fld(vec->y);                // 5CB6AA [eax+4]
        x.fmulMem(params->f78);       // 5CB6AD
        x.faddp(1);                   // 5CB6B0
        out->f44 = x.fstp32();        // 5CB6B2 [ebx-4]
        x.fld(params->f78);           // 5CB6B5
        x.fsubrSt0(3);                // 5CB6B8
        x.fmulMem(rec->fC4);          // 5CB6BA
        x.fld(params->f78);           // 5CB6C0
        x.fmulMem(vec->z);            // 5CB6C3 [eax+8]
        x.faddp(1);                   // 5CB6C6
        out->f48 = x.fstp32();        // 5CB6C8 [ebx]
        if (params->mode70 == 1) {     // 5CB6CA / 5CB6CE jne
            x.fld(params->f74);       // 5CB6D0
            x.fldst(1);               // 5CB6D3
            x.fucompp();              // 5CB6D5
            status = x.fnstsw();      // 5CB6D7
            if (test_parity(status, 0x44)) { // 5CB6DC jp
                x.fld(vec->w);        // 5CB6EC [eax+0xc]
                x.fmulMem(rec->fC8);  // 5CB6EF
                x.fmulMem(params->f74); // 5CB6F5
            } else {
                x.fld(rec->fC8);      // 5CB6DE
            }
        } else {
            x.fld(params->f74);       // 5CB6FA
            x.fsubrSt0(3);            // 5CB703
            x.fmulMem(rec->fC8);      // 5CB705
            x.fld(vec->w);            // 5CB70B [eax+0xc]
            x.fmulMem(params->f74);   // 5CB70E
            x.faddp(1);               // 5CB711
            t10 = x.fstp32();         // 5CB713 [esp+0x10]
            x.fld(t10);               // 5CB717
        }
        out->f4C = x.fstp32();        // 5CB71B [ebx+4]
        ++i;                          // 5CB71E inc edx
        x.fld(rec->fCC);              // 5CB71F
        lane[2] = x.fstp32();          // 5CB728 [ebx+8] = f50
        ++cursor;                     // 5CB725 esi += 0x64
        lane += 25;                   // 5CB72B ebx += 0x64
        x.fld(rec->fD0);              // 5CB72E
        lane[-22] = x.fstp32();        // 5CB738 [ebx-0x58] = f54
        x.fld(rec->fD4);              // 5CB73F
        lane[-21] = x.fstp32();        // 5CB745 [ebx-0x54] = f58
        x.fld(rec->fD8);              // 5CB748
        lane[-20] = x.fstp32();        // 5CB74E [ebx-0x50] = f5C
        x.fild(rec->i14);             // 5CB751
        x.fmulMem(g_vfxIntToFloat);   // 5CB754 [0xa178f8]
        lane[-19] = x.fstp32();        // 5CB75A [ebx-0x4c] = f60
        if (i >= count)               // 5CB75D cmp / 5CB760 jl
            break;
    }
    x.fstp(0);                        // 5CB766
    x.fstp(0);                        // 5CB768
    x.fstp(0);                        // 5CB76A
    return cursor;                    // 5CB76C-5CB774 (ret 0x18)
}
}
