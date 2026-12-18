// B12-render continuation 13: the per-type VFX frame kernel 0x005C7FA0.
//
// Sibling of 0x005C7A80 (BuildVfxTypeVerticesC) and 0x005C7460
// (BuildVfxTypeVerticesD): one pass over `count` indexed 0x134-byte records
// filling 0x64-byte output vertices, with two variants - the default path and,
// for params->kind294 == 4 or 5, a second path with the same stores in a
// different x87 order.  Unlike the BuildVfxTypeVertices kernels this one does
// not query geometry (no 0x00899460); it composes a 3x3 frame from two
// vectors (0x00899D20), inverts a 4x4 matrix (0x008998C0) and multiplies the
// vertex's 3x3 block by matrices (0x008992E0) after an optional column
// rotation (0x008990F0).  Returns the advanced vertex cursor.
//
// Every x87 instruction of the PE body is transcribed through X87Stack
// (X87Stack.h), keyed by the PE opcode byte (tools/draft_005C7FA0.txt is the
// authority for operand forms).  PE corrections over the lift's flat _fpN
// model:
//   * 5C8222 `fxch st(1)` between `faddp st(2)` and the [ecx-8] store is
//             missing from the lift;
//   * 5C822D/5C8246 and 5C8581/5C85A2 `fsubr st(1)`/`fsubr st(2)` are the
//             D8 E9 / D8 EA forms (st(0) = st(i) - st(0)), fsubrSt0;
//   * 5C8211/5C855F `fsubrp st(2)` is DE E0 (Intel FSUBRP:
//             st(2) = st(0) - st(2), pop), modelled by fsubrp(2);
//   * 5C8219/5C8563 `fmulp st(2)`/`fmulp st(1)`, 5C8220/5C856A `faddp st(2)`/
//             `faddp st(1)` are the DE pop forms;
//   * 5C8561 `fxch st(2)` between `fsubrp st(2)` and `fmulp st(1)` is present
//             in the PE (path B's colour lane, which the lift also shows).
// The two cursor increments per iteration are kept where the guest does them
// because the tail stores are addressed from the advanced cursor.
#include <cstdint>
#include "mkdx/render/VfxKernel.h"
#include "mkdx/render/X87Stack.h"
namespace render {
// In-batch helpers (MAPPING.tsv).  RotateMatrixColumnsNN take the angle on the
// stack and rotate the 3x3 part of the matrix in EDI (the record's +0x00
// matrix here).
void RotateMatrixColumns01(float angle);          // 0x008990F0
// self in ECX, inout in EAX: inout = inout * self (row-major, stride 0x10).
void MultiplyMatrix3x3(float* self, float* inout); // 0x008992E0
// matrix in EDX, inverted in place, returned in EAX.
void InvertMatrix4x4(float* matrix);              // 0x008998C0
// target in EAX, output matrix in EDI, `up` then `eye` on the stack.
void vfx_frame_from_two_vectors(float* target, float* out, const float* up,
                                const float* eye); // 0x00899D20
// PF after `test ah, 0x44`, as jp/jnp read it.
static bool test_parity(std::uint32_t status, std::uint32_t mask)
{
    return even_parity((status >> 8) & mask);
}
// @lift 005C7FA0
// @this ebx
// @class render::VfxTypeUpdateRecord
// @extra 0x0, 0x14 (rec->p00: `rd32((_r_ebx))` has no displacement, and
//      fild dword [ebx+0x14] is rdi32, which the checker does not count)
// @branches 12
// @indirect 0
// @cc custom (output vertex cursor in EAX, returned in EAX; ret 0x14 -
//      records [ebp+8], count [ebp+0xC], indices [ebp+0x10], context
//      [ebp+0x14], params [ebp+0x18])
//
// No RTTI name exists for the record, vertex or parameter types; the function
// name is a variant label in the BuildVfxTypeVertices family (it builds a frame
// and 3x3 products rather than a geometry query).  EBX is the source record,
// ESI the output cursor, ECX/EDX/EDI are reused inside the body.
void* BuildVfxTypeFrame(VfxKernelVertex* out, VfxTypeUpdateRecord* records,
                        int count, const int* indices, VfxKernelContext* ctx,
                        VfxKernelParams* params)
{
    X87Stack x;
    // Frame slots.  Path A (kind != 4/5) keeps the loop index in [ebp-8] and
    // the biased cursor in [ebp-0xC]; path B swaps the two.  [ebp-0x10],
    // [ebp-0x14] and [ebp-0x18] are reused as float scratch by both paths.
    float s10 = 0.0f;   // [ebp-0x10] (path B: saved rec->p04, then f30)
    float s14 = 0.0f;   // [ebp-0x14]
    float s18 = 0.0f;   // [ebp-0x18] (path A: saved rec->p04, then float scratch)
    float posX = 0.0f;  // [ebp-0x28]
    float posY = 0.0f;  // [ebp-0x24]
    float posZ = 0.0f;  // [ebp-0x20]
    float posW = 0.0f;  // [ebp-0x1C]
    // [ebp-0x38..-0x2C]: four floats passed to the frame builder as `eye`
    // (initialised to (0,1,0,0)); the 4-slot role is LIKELY from 0x00899D20.
    float eye[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float scratch[16];  // [ebp-0x7C..-0x40]: matrix handed to 0x008992E0/0x008998C0
    std::uint32_t status = 0;

    // [ebp-0xC] (path A) / [ebp-8] (path B): out + 0x48, the dword cursor used
    // for the [ecx-...] stores.  One vertex is 0x64 bytes = 25 floats.
    float* lane = reinterpret_cast<float*>(out) + 18;
    const float* p04 = nullptr; // rec->p04 used as a vec3 pointer by the diagonal

    if (params->kind294 == 4 || params->kind294 == 5) // 5C7FB7 / 5C7FC0 je
        goto path_b;
    if (count <= 0)                    // 5C7FC9 / 5C7FD4 jle (shared epilogue)
        return out;

    x.fldz();                          // 5C7FDA (persistent value)
    eye[0] = x.fst32();                 // 5C7FDF [ebp-0x38]
    x.fld1();                          // 5C7FE5
    eye[1] = x.fstp32();                // 5C7FE7 [ebp-0x34]
    eye[2] = x.fst32();                 // 5C7FEA [ebp-0x30]
    eye[3] = x.fst32();                 // 5C7FED [ebp-0x2c]

    for (int i = 0; i < count; ++i) {   // 5C82C6 jl / 5C861E jl
        // ---- record lanes into the vertex; the persistent value stays in st(0)
        VfxTypeUpdateRecord* rec = reinterpret_cast<VfxTypeUpdateRecord*>(
            reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5C7FF5-5C8004
        const float* mtx = reinterpret_cast<const float*>(
            static_cast<std::uintptr_t>(rec->p00)); // EDI = rec->p00 (4x4 matrix)
        x.fld(rec->f2C);               // 5C8007
        s10 = x.fstp32();              // 5C800F [ebp-0x10]
        x.fld(rec->f30);               // 5C8012
        s14 = x.fstp32();              // 5C8018 [ebp-0x14]
        p04 = reinterpret_cast<const float*>(
            static_cast<std::uintptr_t>(rec->p04)); // ECX, saved in [ebp-0x18]
        x.fld(rec->f28);               // 5C801B
        out->f00 = x.fstp32();         // 5C801E [esi]
        out->f04 = x.fst32();          // 5C8020 [eax-0x44]
        out->f08 = x.fst32();          // 5C8023 [eax-0x40]
        out->f0C = x.fst32();          // 5C8026 [eax-0x3c]
        out->f10 = x.fst32();          // 5C8029 [eax-0x38]
        x.fld(s10);                   // 5C802C
        out->f14 = x.fstp32();         // 5C802F [eax-0x34]
        out->f18 = x.fst32();          // 5C8032 [eax-0x30]
        out->f1C = x.fst32();          // 5C8035 [eax-0x2c]
        out->f20 = x.fst32();          // 5C8038 [eax-0x28]
        out->f24 = x.fst32();          // 5C803B [eax-0x24]
        x.fld(s14);                   // 5C803E
        out->f28 = x.fstp32();         // 5C8041 [eax-0x20]
        out->f2C = x.fst32();          // 5C8044 [eax-0x1c]

        // ---- optional column rotation of the +0x00 matrix -------------------
        x.fld(rec->f60);              // 5C8047
        s14 = x.fstp32();             // 5C804A [ebp-0x14]
        x.fld(s14);                   // 5C804D
        x.fldst(0);                   // 5C8050
        x.fldst(2);                   // 5C8052 (the persistent value)
        x.fucompp();                  // 5C8054
        status = x.fnstsw();          // 5C8056
        if (test_parity(status, 0x44)) { // 5C805B jnp
            x.fstp(1);                // 5C805E
            RotateMatrixColumns01(x.fstp32()); // 5C8060 / 5C8063
            x.fldz();                 // 5C8068
        } else {
            x.fstp(0);                // 5C806F
        }

        // ---- position = mtx(transposed read) * record position + translation
        x.fld(mtx[4]);                // 5C8071 [edi+0x10]
        x.fmulMem(rec->f8C);          // 5C8076
        x.fld(mtx[0]);                // 5C807C [edi]
        x.fmulMem(rec->f88);          // 5C807E
        x.faddp(1);                   // 5C8084
        x.fld(mtx[8]);                // 5C8086 [edi+0x20]
        x.fmulMem(rec->f90);          // 5C8089
        x.faddp(1);                   // 5C808F
        x.fld(mtx[12]);               // 5C8091 [edi+0x30]
        x.fmulMem(rec->f94);          // 5C8094
        x.faddp(1);                   // 5C809A
        posX = x.fstp32();            // 5C809C [ebp-0x28]
        x.fld(mtx[5]);                // 5C809F [edi+0x14]
        x.fmulMem(rec->f8C);          // 5C80A2
        x.fld(mtx[1]);                // 5C80A8 [edi+4]
        x.fmulMem(rec->f88);          // 5C80AB
        x.faddp(1);                   // 5C80B1
        x.fld(mtx[9]);                // 5C80B3 [edi+0x24]
        x.fmulMem(rec->f90);          // 5C80B6
        x.faddp(1);                   // 5C80BC
        x.fld(mtx[13]);               // 5C80BE [edi+0x34]
        x.fmulMem(rec->f94);          // 5C80C1
        x.faddp(1);                   // 5C80C7
        posY = x.fstp32();            // 5C80C9 [ebp-0x24]
        x.fld(mtx[6]);                // 5C80CC [edi+0x18]
        x.fmulMem(rec->f8C);          // 5C80CF
        x.fld(mtx[2]);                // 5C80D5 [edi+8]
        x.fmulMem(rec->f88);          // 5C80D8
        x.faddp(1);                   // 5C80DE
        x.fld(mtx[10]);               // 5C80E0 [edi+0x28]
        x.fmulMem(rec->f90);          // 5C80E3
        x.faddp(1);                   // 5C80E9
        x.fld(mtx[14]);               // 5C80EB [edi+0x38]
        x.fmulMem(rec->f94);          // 5C80EE
        x.faddp(1);                   // 5C80F4
        posZ = x.fstp32();            // 5C80F6 [ebp-0x20]
        x.fld(mtx[7]);                // 5C80F9 [edi+0x1c]
        x.fmulMem(rec->f8C);          // 5C80FC
        x.fld(mtx[3]);                // 5C8102 [edi+0xc]
        x.fmulMem(rec->f88);          // 5C8105
        x.faddp(1);                   // 5C810B
        x.fld(mtx[11]);               // 5C810D [edi+0x2c]
        x.fmulMem(rec->f90);          // 5C8110
        x.faddp(1);                   // 5C8116
        x.fld(mtx[15]);               // 5C8118 [edi+0x3c]
        x.fmulMem(rec->f94);          // 5C811B
        x.faddp(1);                   // 5C8121
        posW = x.fstp32();            // 5C8123 [ebp-0x1c]

        // ---- translation (+0x11C..+0x124), operand order as in the PE ------
        x.fld(posX);                  // 5C8126
        x.faddMem(rec->f11C);         // 5C8129
        posX = x.fstp32();            // 5C812F
        x.fld(rec->f120);             // 5C8132
        x.faddMem(posY);              // 5C8138
        posY = x.fstp32();            // 5C813B
        x.fld(rec->f124);             // 5C813E
        x.faddMem(posZ);              // 5C8144
        posZ = x.fstp32();            // 5C8147

        // ---- diagonal scale matrix from rec->p04 (vec3), off-diagonals = st(0)
        scratch[12] = x.fst32();       // 5C814A [ebp-0x4c]
        scratch[13] = x.fst32();       // 5C814D [ebp-0x48]
        scratch[14] = x.fst32();       // 5C8150 [ebp-0x44]
        x.fld1();                     // 5C8153
        scratch[15] = x.fstp32();      // 5C8155 [ebp-0x40]
        x.fld(p04[0]);                // 5C8158 [ecx]
        scratch[0] = x.fstp32();       // 5C815A [ebp-0x7c]
        scratch[1] = x.fst32();        // 5C815D
        scratch[2] = x.fst32();        // 5C8160
        scratch[3] = x.fst32();        // 5C8163
        scratch[4] = x.fst32();        // 5C8166 [ebp-0x6c]
        x.fld(p04[1]);                // 5C8169 [ecx+4]
        scratch[5] = x.fstp32();       // 5C816C [ebp-0x68]
        scratch[6] = x.fst32();        // 5C816F
        scratch[7] = x.fst32();        // 5C8172
        scratch[8] = x.fst32();        // 5C8175
        scratch[9] = x.fst32();        // 5C8178
        x.fld(p04[2]);                // 5C817B [ecx+8]
        scratch[10] = x.fstp32();      // 5C8181 [ebp-0x54]
        scratch[11] = x.fstp32();      // 5C8184 [ebp-0x50]
        MultiplyMatrix3x3(scratch, reinterpret_cast<float*>(out)); // 5C8187 (ECX, EAX)

        // ---- identity matrix, frame from two vectors, invert, multiply ------
        x.fld1();                     // 5C818C
        scratch[0] = x.fst32();        // 5C818E [ebp-0x7c]
        x.fldz();                     // 5C8194
        scratch[1] = x.fst32();        // 5C819A [ebp-0x78]
        scratch[2] = x.fst32();        // 5C819D
        scratch[3] = x.fst32();        // 5C81A3
        scratch[4] = x.fst32();        // 5C81A7
        scratch[6] = x.fst32();        // 5C81AD
        scratch[7] = x.fst32();        // 5C81B3
        scratch[8] = x.fst32();        // 5C81B6
        scratch[9] = x.fst32();        // 5C81B9
        scratch[11] = x.fst32();       // 5C81BC
        scratch[12] = x.fst32();       // 5C81BF
        scratch[13] = x.fst32();       // 5C81C2
        scratch[14] = x.fstp32();      // 5C81C5 [ebp-0x44]
        scratch[5] = x.fst32();        // 5C81C8 [ebp-0x68]
        scratch[10] = x.fst32();       // 5C81CB [ebp-0x54]
        scratch[15] = x.fstp32();      // 5C81CE [ebp-0x40]
        // 5C81D1: EAX = &position, EDI = scratch, pushes &eye (5C8196) then
        // &ctx->up28 (5C81A6).
        vfx_frame_from_two_vectors(&posX, scratch,
                                   reinterpret_cast<const float*>(
                                       reinterpret_cast<const std::uint8_t*>(ctx) + 0x28),
                                   eye);
        InvertMatrix4x4(scratch);      // 5C81D8 (EDX = scratch)
        MultiplyMatrix3x3(scratch, reinterpret_cast<float*>(out)); // 5C81E1

        // ---- position into the vertex --------------------------------------
        lane[-6] = posX;             // 5C81EF [ecx-0x18] = f30
        lane[-5] = posY;             // 5C81F8 [ecx-0x14] = f34
        lane[-4] = posZ;             // 5C81FE [ecx-0x10] = f38
        lane[-3] = posW;             // 5C8204 [ecx-0xc]  = f3C

        // ---- three colour lanes against the context vector -----------------
        x.fld(params->f78);           // 5C8207
        x.fld1();                     // 5C820A
        x.fldst(0);                   // 5C820F
        x.fsubrp(2);                  // 5C8211 DE E0
        x.fld(rec->fBC);              // 5C8213
        x.fmulp(2);                   // 5C8219
        x.fld(ctx->vec->x);           // 5C821B [eax]
        x.fmulMem(params->f78);       // 5C821D
        x.faddp(2);                   // 5C8220
        x.fxch(1);                    // 5C8222 (missing from the lift)
        lane[-2] = x.fstp32();         // 5C8224 [ecx-8] = f40
        x.fld(params->f78);           // 5C822A
        x.fsubrSt0(1);                // 5C822D D8 E9
        x.fmulMem(rec->fC0);          // 5C822F
        x.fld(ctx->vec->y);           // 5C8235 [eax+4]
        x.fmulMem(params->f78);       // 5C8238
        x.faddp(1);                   // 5C823B
        lane[-1] = x.fstp32();         // 5C823D [ecx-4] = f44
        x.fld(params->f78);           // 5C8243
        x.fsubrSt0(1);                // 5C8246 D8 E9
        x.fmulMem(rec->fC4);          // 5C8248
        x.fld(ctx->vec->z);           // 5C824E [eax+8]
        x.fmulMem(params->f78);       // 5C8251
        x.faddp(1);                   // 5C8254
        lane[0] = x.fstp32();          // 5C8256 [ecx] = f48

        // ---- mode70 == 1 lane ----------------------------------------------
        if (params->mode70 == 1) {     // 5C8258 / 5C825C jne
            x.fstp(0);                // 5C8262
            x.fld(params->f74);       // 5C8264
            x.fldz();                 // 5C8267
            x.fldst(0);               // 5C8269
            x.fucomp(2);              // 5C826B
            status = x.fnstsw();      // 5C826D
            x.fstp(1);                // 5C826F
            if (test_parity(status, 0x44)) { // 5C8274 jp
                x.fld(ctx->vec->w);   // 5C82DC [eax+0xc]
                x.fmulMem(rec->fC8);  // 5C82DF
                x.fmulMem(params->f74); // 5C82E5
            } else {
                x.fld(rec->fC8);      // 5C8276
            }
            x.fxch(1);                // 5C827C
        } else {
            x.fsubMem(params->f74);   // 5C82EA
            x.fmulMem(rec->fC8);      // 5C82F0
            x.fld(ctx->vec->w);       // 5C82F6 [eax+0xc]
            x.fmulMem(params->f74);   // 5C82F9
            x.faddp(1);               // 5C82FC
            s18 = x.fstp32();         // 5C82FE [ebp-0x18]
            x.fld(s18);               // 5C8301
            x.fldz();                 // 5C8304
        }
        x.fxch(1);                    // 5C8281
        lane[1] = x.fstp32();          // 5C8283 [ecx+4] = f4C

        // ---- tail lanes ----------------------------------------------------
        x.fld(rec->fCC);              // 5C8287
        lane += 25;                   // 5C828D ecx += 0x64
        lane[-23] = x.fstp32();        // 5C8290 [ecx-0x5C] = f50
        ++out;                        // 5C8293 esi += 0x64
        x.fld(rec->fD0);              // 5C8296
        lane[-22] = x.fstp32();        // 5C829F [ecx-0x58] = f54
        x.fld(rec->fD4);              // 5C82A5
        lane[-21] = x.fstp32();        // 5C82AB [ecx-0x54] -> vertex +0x58
        x.fld(rec->fD8);              // 5C82AE
        lane[-20] = x.fstp32();        // 5C82B4 [ecx-0x50] -> vertex +0x5C
        x.fild(rec->i14);             // 5C82B7
        x.fmulMem(g_vfxIntToFloat);   // 5C82BA [0xa178f8]
        lane[-19] = x.fstp32();        // 5C82C0 [ecx-0x4c] = f60
    }
    x.fstp(0);                        // 5C82CC
    return out;                       // 5C82D6 (ret 0x14)

path_b:
    if (count <= 0)                    // 5C8316 jle (shared epilogue)
        return out;
    x.fldz();                          // 5C831C (persistent value)
    lane = reinterpret_cast<float*>(out) + 18; // 5C831E / 5C8324 [ebp-8]
    eye[0] = x.fst32();                 // 5C8321 [ebp-0x38]
    x.fld1();                          // 5C8327
    eye[1] = x.fstp32();                // 5C8329 [ebp-0x34]
    eye[2] = x.fst32();                 // 5C832C [ebp-0x30]
    eye[3] = x.fst32();                 // 5C832F [ebp-0x2c]

    for (int i = 0; i < count; ++i) {
        VfxTypeUpdateRecord* rec = reinterpret_cast<VfxTypeUpdateRecord*>(
            reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5C8337-5C8346
        const float* mtx = reinterpret_cast<const float*>(
            static_cast<std::uintptr_t>(rec->p00)); // EDI = rec->p00
        x.fld(rec->f2C);               // 5C8349
        s18 = x.fstp32();             // 5C8351 [ebp-0x18]
        x.fld(rec->f30);               // 5C8354
        s14 = x.fstp32();             // 5C835A [ebp-0x14]
        p04 = reinterpret_cast<const float*>(
            static_cast<std::uintptr_t>(rec->p04)); // ECX, saved in [ebp-0x10]
        x.fld(rec->f28);               // 5C835D
        out->f00 = x.fstp32();         // 5C8360 [esi]
        out->f04 = x.fst32();          // 5C8362 [eax-0x44]
        out->f08 = x.fst32();          // 5C8365 [eax-0x40]
        out->f0C = x.fst32();          // 5C8368 [eax-0x3c]
        out->f10 = x.fst32();          // 5C836B [eax-0x38]
        x.fld(s18);                   // 5C836E
        out->f14 = x.fstp32();         // 5C8371 [eax-0x34]
        out->f18 = x.fst32();          // 5C8374 [eax-0x30]
        out->f1C = x.fst32();          // 5C8377 [eax-0x2c]
        out->f20 = x.fst32();          // 5C837A [eax-0x28]
        out->f24 = x.fst32();          // 5C837D [eax-0x24]
        x.fld(s14);                   // 5C8380
        out->f28 = x.fstp32();         // 5C8383 [eax-0x20]
        out->f2C = x.fst32();          // 5C8386 [eax-0x1c]

        // ---- optional column rotation of the +0x00 matrix -------------------
        x.fld(rec->f60);              // 5C8389
        s18 = x.fstp32();             // 5C838C [ebp-0x18]
        x.fld(s18);                   // 5C838F
        x.fldst(0);                   // 5C8392
        x.fldst(2);                   // 5C8394 (the persistent value)
        x.fucompp();                  // 5C8396
        status = x.fnstsw();          // 5C8398
        if (test_parity(status, 0x44)) { // 5C839D jnp
            x.fstp(1);                // 5C83A0
            RotateMatrixColumns01(x.fstp32()); // 5C83A2 / 5C83A5
            x.fldz();                 // 5C83AA
        } else {
            x.fstp(0);                // 5C83B1
        }

        // ---- position (records the operand order of this path) --------------
        x.fld(mtx[4]);                // 5C83B3 [edi+0x10]
        x.fmulMem(rec->f8C);          // 5C83B8
        x.fld(rec->f88);              // 5C83BE
        x.fmulMem(mtx[0]);            // 5C83C4 [edi]
        x.faddp(1);                   // 5C83C6
        x.fld(mtx[8]);                // 5C83C8 [edi+0x20]
        x.fmulMem(rec->f90);          // 5C83CB
        x.faddp(1);                   // 5C83D1
        x.fld(mtx[12]);               // 5C83D3 [edi+0x30]
        x.fmulMem(rec->f94);          // 5C83D6
        x.faddp(1);                   // 5C83DC
        posX = x.fstp32();            // 5C83DE [ebp-0x28]
        x.fld(mtx[5]);                // 5C83E1 [edi+0x14]
        x.fmulMem(rec->f8C);          // 5C83E4
        x.fld(rec->f88);              // 5C83EA
        x.fmulMem(mtx[1]);            // 5C83ED [edi+4]
        x.faddp(1);                   // 5C83F3
        x.fld(mtx[9]);                // 5C83F5 [edi+0x24]
        x.fmulMem(rec->f90);          // 5C83F8
        x.faddp(1);                   // 5C83FE
        x.fld(mtx[13]);               // 5C8400 [edi+0x34]
        x.fmulMem(rec->f94);          // 5C8403
        x.faddp(1);                   // 5C8409
        posY = x.fstp32();            // 5C840B [ebp-0x24]
        x.fld(mtx[6]);                // 5C840E [edi+0x18]
        x.fmulMem(rec->f8C);          // 5C8411
        x.fld(rec->f88);              // 5C8417
        x.fmulMem(mtx[2]);            // 5C841A [edi+8]
        x.faddp(1);                   // 5C8420
        x.fld(mtx[10]);               // 5C8422 [edi+0x28]
        x.fmulMem(rec->f90);          // 5C8425
        x.faddp(1);                   // 5C842B
        x.fld(mtx[14]);               // 5C842D [edi+0x38]
        x.fmulMem(rec->f94);          // 5C8430
        x.faddp(1);                   // 5C8436
        posZ = x.fstp32();            // 5C8438 [ebp-0x20]
        x.fld(mtx[7]);                // 5C843B [edi+0x1c]
        x.fmulMem(rec->f8C);          // 5C843E
        x.fld(rec->f88);              // 5C8444
        x.fmulMem(mtx[3]);            // 5C8447 [edi+0xc]
        x.faddp(1);                   // 5C844D
        x.fld(mtx[11]);               // 5C844F [edi+0x2c]
        x.fmulMem(rec->f90);          // 5C8452
        x.faddp(1);                   // 5C8458
        x.fld(mtx[15]);               // 5C845A [edi+0x3c]
        x.fmulMem(rec->f94);          // 5C845D
        x.faddp(1);                   // 5C8463
        posW = x.fstp32();            // 5C8465 [ebp-0x1c]

        // ---- translation, operand order as in the PE -----------------------
        x.fld(rec->f11C);             // 5C8468
        x.faddMem(posX);              // 5C846E
        posX = x.fstp32();            // 5C8471
        x.fld(rec->f120);             // 5C8474
        x.faddMem(posY);              // 5C847A
        posY = x.fstp32();            // 5C847D
        x.fld(rec->f124);             // 5C8480
        x.faddMem(posZ);              // 5C8486
        posZ = x.fstp32();            // 5C8489

        // ---- diagonal scale matrix from rec->p04 ---------------------------
        scratch[12] = x.fst32();       // 5C848C [ebp-0x4c]
        scratch[13] = x.fst32();       // 5C848F [ebp-0x48]
        scratch[14] = x.fst32();       // 5C8492 [ebp-0x44]
        x.fld1();                     // 5C8495
        scratch[15] = x.fstp32();      // 5C8497 [ebp-0x40]
        x.fld(p04[0]);                // 5C849A [ecx]
        scratch[0] = x.fstp32();       // 5C849C [ebp-0x7c]
        scratch[1] = x.fst32();        // 5C849F
        scratch[2] = x.fst32();        // 5C84A2
        scratch[3] = x.fst32();        // 5C84A5
        scratch[4] = x.fst32();        // 5C84A8 [ebp-0x6c]
        x.fld(p04[1]);                // 5C84AB [ecx+4]
        scratch[5] = x.fstp32();       // 5C84AE [ebp-0x68]
        scratch[6] = x.fst32();        // 5C84B1
        scratch[7] = x.fst32();        // 5C84B4
        scratch[8] = x.fst32();        // 5C84B7
        scratch[9] = x.fst32();        // 5C84BA
        x.fld(p04[2]);                // 5C84BD [ecx+8]
        scratch[10] = x.fstp32();      // 5C84C3 [ebp-0x54]
        scratch[11] = x.fstp32();      // 5C84C6 [ebp-0x50]
        MultiplyMatrix3x3(scratch, reinterpret_cast<float*>(out)); // 5C84C9

        // ---- identity matrix, frame, invert, multiply ----------------------
        x.fld1();                     // 5C84CE
        scratch[0] = x.fst32();        // 5C84D0 [ebp-0x7c]
        x.fldz();                     // 5C84D6
        scratch[1] = x.fst32();        // 5C84DC [ebp-0x78]
        scratch[2] = x.fst32();        // 5C84DF
        scratch[3] = x.fst32();        // 5C84E5
        scratch[4] = x.fst32();        // 5C84E9
        scratch[6] = x.fst32();        // 5C84EF
        scratch[7] = x.fst32();        // 5C84F5
        scratch[8] = x.fst32();        // 5C84F8
        scratch[9] = x.fst32();        // 5C84FB
        scratch[11] = x.fst32();       // 5C84FE
        scratch[12] = x.fst32();       // 5C8501
        scratch[13] = x.fst32();       // 5C8504
        scratch[14] = x.fstp32();      // 5C8507 [ebp-0x44]
        scratch[5] = x.fst32();        // 5C850A [ebp-0x68]
        scratch[10] = x.fst32();       // 5C850D [ebp-0x54]
        scratch[15] = x.fstp32();      // 5C8510 [ebp-0x40]
        vfx_frame_from_two_vectors(&posX, scratch,
                                   reinterpret_cast<const float*>(
                                       reinterpret_cast<const std::uint8_t*>(ctx) + 0x28),
                                   eye); // 5C8513
        InvertMatrix4x4(scratch);      // 5C851A (EDX = scratch)
        MultiplyMatrix3x3(scratch, reinterpret_cast<float*>(out)); // 5C8523

        // ---- position into the vertex --------------------------------------
        lane[-6] = posX;             // 5C8531 [ecx-0x18] = f30
        lane[-5] = posY;             // 5C8537 [ecx-0x14] = f34
        lane[-4] = posZ;             // 5C853D [ecx-0x10] = f38
        lane[-3] = posW;             // 5C8546 [ecx-0xc]  = f3C

        // ---- three colour lanes (path B's operand order) -------------------
        x.fld(rec->fBC);              // 5C8549
        x.fmulMem(rec->fC8);          // 5C854F
        x.fld(params->f78);           // 5C8558
        x.fld1();                     // 5C855B
        x.fldst(0);                   // 5C855D
        x.fsubrp(2);                  // 5C855F DE E0
        x.fxch(2);                    // 5C8561
        x.fmulp(1);                   // 5C8563
        x.fld(ctx->vec->x);           // 5C8565 [eax]
        x.fmulMem(params->f78);       // 5C8567
        x.faddp(1);                   // 5C856A
        lane[-2] = x.fstp32();         // 5C856C [ecx-8] = f40
        x.fld(rec->fC0);              // 5C8572
        x.fmulMem(rec->fC8);          // 5C8578
        x.fld(params->f78);           // 5C857E
        x.fsubrSt0(2);                // 5C8581 D8 EA
        x.fmulp(1);                   // 5C8583
        x.fld(ctx->vec->y);           // 5C8585 [eax+4]
        x.fmulMem(params->f78);       // 5C8588
        x.faddp(1);                   // 5C858B
        lane[-1] = x.fstp32();         // 5C858D [ecx-4] = f44
        x.fld(rec->fC4);              // 5C8593
        x.fmulMem(rec->fC8);          // 5C8599
        x.fld(params->f78);           // 5C859F
        x.fsubrSt0(2);                // 5C85A2 D8 EA
        x.fmulp(1);                   // 5C85A4
        x.fld(ctx->vec->z);           // 5C85A6 [eax+8]
        x.fmulMem(params->f78);       // 5C85A9
        x.faddp(1);                   // 5C85AC
        lane[0] = x.fstp32();          // 5C85AE [ecx] = f48

        // ---- mode70 == 1 lane ----------------------------------------------
        if (params->mode70 == 1) {     // 5C85B0 / 5C85B4 jne
            x.fstp(0);                // 5C85BA
            x.fld(params->f74);       // 5C85BC
            x.fldz();                 // 5C85BF
            x.fldst(0);               // 5C85C1
            x.fucomp(2);              // 5C85C3
            status = x.fnstsw();      // 5C85C5
            x.fstp(1);                // 5C85C7
            if (test_parity(status, 0x44)) { // 5C85CC jp
                x.fld(ctx->vec->w);   // 5C8634 [eax+0xc]
                x.fmulMem(rec->fC8);  // 5C8637
                x.fmulMem(params->f74); // 5C863D
            } else {
                x.fld(rec->fC8);      // 5C85CE
            }
            x.fxch(1);                // 5C85D4
        } else {
            x.fsubMem(params->f74);   // 5C8642
            x.fmulMem(rec->fC8);      // 5C8648
            x.fld(ctx->vec->w);       // 5C864E [eax+0xc]
            x.fmulMem(params->f74);   // 5C8651
            x.faddp(1);               // 5C8654
            s18 = x.fstp32();         // 5C8656 [ebp-0x18]
            x.fld(s18);               // 5C8659
            x.fldz();                 // 5C865C
        }
        x.fxch(1);                    // 5C85D9
        lane[1] = x.fstp32();          // 5C85DB [ecx+4] = f4C

        // ---- tail lanes ----------------------------------------------------
        x.fld(rec->fCC);              // 5C85DF
        lane += 25;                   // 5C85E5 ecx += 0x64
        lane[-23] = x.fstp32();        // 5C85E8 [ecx-0x5C] = f50
        ++out;                        // 5C85EB esi += 0x64
        x.fld(rec->fD0);              // 5C85EE
        lane[-22] = x.fstp32();        // 5C85F7 [ecx-0x58] = f54
        x.fld(rec->fD4);              // 5C85FD
        lane[-21] = x.fstp32();        // 5C8603 [ecx-0x54] -> vertex +0x58
        x.fld(rec->fD8);              // 5C8606
        lane[-20] = x.fstp32();        // 5C860C [ecx-0x50] -> vertex +0x5C
        x.fild(rec->i14);             // 5C860F
        x.fmulMem(g_vfxIntToFloat);   // 5C8612 [0xa178f8]
        lane[-19] = x.fstp32();        // 5C8618 [ecx-0x4c] = f60
    }
    x.fstp(0);                        // 5C8624
    return out;                       // 5C8626-5C862E (ret 0x14)
}
}
