// B12-render continuation 12: the per-type VFX vertex builder 0x005C7A80.
//
// Sibling of 0x005CA7D0 (005CAAB0/005CAD00): one pass over `count` indexed
// 0x134-byte records filling 0x64-byte output vertices.  Two variants share
// the body: the default path and, for params->kind294 == 4 or 5, a second path
// with the same stores in a different x87 order.  Each record goes through
// three optional column-rotation calls (+0x60 -> 0x008990F0,
// +0x58 -> 0x00898F90, +0x5C -> 0x00899040), a geometry-query call
// (0x00899460) on the +0x88 position block translated by +0x11C..+0x124,
// three colour lanes blended between the record's +0xBC..+0xC8 tints and the
// context vector (+0x38) with params->f78, and the +0xCC..+0xD8 tail plus
// record->i14 * 1/65536.  Returns the advanced vertex cursor.
//
// Every x87 instruction of the PE body is transcribed through X87Stack
// (X87Stack.h), keyed by the PE opcode byte.  PE corrections over the lift's
// flat _fpN model (draft in tools/draft_005C7A80.txt):
//   * 5C7C2D  `fxch st(1)` between `faddp st(2)` and the [edi-8] store is
//             missing from the lift;
//   * 5C7E94  `fxch st(2)` between `fsubrp st(2)` and `fmulp st(1)` is
//             missing from the lift;
//   * 5C7C35/5C7C4B `fsubr st(1)` is the D8 E9 form (st(0) = st(1) - st(0)),
//             transcribed as fsubrSt0(1);
//   * 5C7EB1/5C7ECF `fsubr st(2)` is the D8 EA form (st(0) = st(2) - st(0)),
//             transcribed as fsubrSt0(2);
//   * 5C7C1C/5C7E92 `fsubrp st(2)` is DE E2 (Intel FSUBRP:
//             st(2) = st(0) - st(2), pop), modelled by fsubrp(2);
//   * 5C7C24/5C7E96 `fmulp st(2)`/`fmulp st(1)` and 5C7C2B `faddp st(2)` are
//             the DE pop forms.
// The tail stores are written in PE order; only the two cursor increments
// (5C7C8B/5C7C99 and 5C7F0B/5C7F19) are moved to the end of the iteration -
// they feed nothing in between, so the stored values are unchanged.
#include <cstdint>
#include "mkdx/render/VfxKernel.h"
#include "mkdx/render/X87Stack.h"
namespace render {
// In-batch helpers (MAPPING.tsv), all taking the angle on the stack.
void RotateMatrixColumns01(float angle); // 0x008990F0
void RotateMatrixColumns12(float angle); // 0x00898F90 (MAPPING also lists an
                                        //      unmerged alias RotateOrientationPairs)
void RotateMatrixColumns02(float angle); // 0x00899040
// Out-of-batch geometry helper (tools/externals.tsv geometry_query_leaf).
// The guest pushes the vertex cursor twice and passes a record word in EDX.
void geometry_query_leaf(VfxKernelVertex* a, VfxKernelVertex* b); // 0x00899460
// PF after `test ah, 0x44`, as jp/jnp read it.
static bool test_parity(std::uint32_t status, std::uint32_t mask)
{
    return even_parity((status >> 8) & mask);
}
// @lift 005C7A80
// @this ebx
// @class render::VfxTypeUpdateRecord
// @extra 0x14   (fild dword [ebx+0x14]: the checker does not count rdi32)
// @branches 16
// @indirect 0
// @cc custom (output vertex cursor in EAX, returned in EAX; ret 0x14 -
//      records [ebp+8], count [ebp+0xC], indices [ebp+0x10], context
//      [ebp+0x14], params [ebp+0x18])
//
// No RTTI name exists for the record, vertex or parameter types; the name is
// a variant label in the same family as BuildVfxTypeVertices (005CA7D0) and
// BuildVfxTypeVerticesB (005CAD00).  EBX is the source record, EDI is the
// output cursor biased by +0x48 ([ebp-4] keeps the unbiased cursor), ESI is
// the parameter block and ECX the current unbiased cursor.
void* BuildVfxTypeVerticesC(VfxKernelVertex* out, VfxTypeUpdateRecord* records,
                            int count, const int* indices, VfxKernelContext* ctx,
                            VfxKernelParams* params)
{
    X87Stack x;
    // Frame slots.  Path A (kind != 4/5) uses s0C/s10/s14 and vecA ([ebp-0x18]);
    // path B (kind == 4/5) uses s18/s14 and vecB ([ebp-0xC]) - the same four
    // dwords, with different roles in each path.
    float s0C = 0.0f;
    float s10 = 0.0f;
    float s14 = 0.0f;
    float s18 = 0.0f;
    const VfxKernelVec3* vecA = nullptr; // path A [ebp-0x18]: context vector
    const VfxKernelVec3* vecB = nullptr; // path B [ebp-0xC]: context vector
    std::uint32_t status = 0;

    VfxKernelVertex* cursor = out;      // [ebp-4]
    VfxTypeUpdateRecord* rec = nullptr; // EBX, the current record

    if (params->kind294 == 4 || params->kind294 == 5) // 5C7A9C / 5C7AA5 je
        goto path_b;
    if (count <= 0)                     // 5C7AB6 jle
        return cursor;

    x.fldz();                          // 5C7ABF (persistent value, kept in st(0))
    vecA = ctx->vec;                   // 5C7AC1/5C7AC4 [ebp-0x18] = [ebp+0x14]->+0x38
    // 5C7AC7 add edi, 0x48: the stores below are addressed through EDI = cursor+0x48

    for (int i = 0; i < count; ++i) {   // 5C7CC9 jl / 5C7F49 jl
        rec = reinterpret_cast<VfxTypeUpdateRecord*>(
            reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5C7AD5-5C7ADE
        // ---- record lanes into the vertex; the persistent value stays in st(0)
        x.fld(rec->f2C);               // 5C7AE1
        s0C = x.fstp32();              // 5C7AE6
        x.fld(rec->f30);               // 5C7AEC
        s10 = x.fstp32();              // 5C7AEF
        x.fld(rec->f28);               // 5C7AF2
        cursor->f00 = x.fstp32();      // 5C7AF5 [ecx]
        cursor->f04 = x.fst32();       // 5C7AF7 [edi-0x44]
        cursor->f08 = x.fst32();       // 5C7AFA [edi-0x40]
        cursor->f0C = x.fst32();       // 5C7AFD [edi-0x3c]
        cursor->f10 = x.fst32();       // 5C7B00 [edi-0x38]
        x.fld(s0C);                   // 5C7B03
        cursor->f14 = x.fstp32();      // 5C7B06 [edi-0x34]
        cursor->f18 = x.fst32();       // 5C7B09 [edi-0x30]
        cursor->f1C = x.fst32();       // 5C7B0C [edi-0x2c]
        cursor->f20 = x.fst32();       // 5C7B0F [edi-0x28]
        cursor->f24 = x.fst32();       // 5C7B12 [edi-0x24]
        x.fld(s10);                   // 5C7B15
        cursor->f28 = x.fstp32();      // 5C7B18 [edi-0x20]
        cursor->f2C = x.fst32();       // 5C7B1B [edi-0x1c]

        // ---- three optional column rotations (angle != 0 test) -------------
        x.fld(rec->f60);              // 5C7B1E
        s10 = x.fstp32();             // 5C7B21
        x.fld(s10);                   // 5C7B24
        x.fldst(0);                   // 5C7B27
        x.fldst(2);                   // 5C7B29 (the persistent value)
        x.fucompp();                  // 5C7B2B
        status = x.fnstsw();          // 5C7B2D
        if (test_parity(status, 0x44)) { // 5C7B32 jnp
            x.fstp(1);                // 5C7B35
            RotateMatrixColumns01(x.fstp32()); // 5C7B39/5C7B3C
            x.fldz();                 // 5C7B41
        } else {
            x.fstp(0);                // 5C7B4B
        }
        x.fld(rec->f58);              // 5C7B4D
        s10 = x.fstp32();             // 5C7B50
        x.fld(s10);                   // 5C7B53
        x.fldst(0);                   // 5C7B56
        x.fldst(2);                   // 5C7B58
        x.fucompp();                  // 5C7B5A
        status = x.fnstsw();          // 5C7B5C
        if (test_parity(status, 0x44)) { // 5C7B61 jnp
            x.fstp(1);                // 5C7B64
            RotateMatrixColumns12(x.fstp32()); // 5C7B68/5C7B6B
            x.fldz();                 // 5C7B70
        } else {
            x.fstp(0);                // 5C7B7A
        }
        x.fld(rec->f5C);              // 5C7B7C
        s10 = x.fstp32();             // 5C7B7F
        x.fld(s10);                   // 5C7B82
        x.fldst(0);                   // 5C7B85
        x.fucomp(2);                  // 5C7B87
        status = x.fnstsw();          // 5C7B89
        x.fstp(1);                    // 5C7B8B (always, unlike the first two)
        if (test_parity(status, 0x44)) // 5C7B90 jnp
            RotateMatrixColumns02(x.fstp32()); // 5C7B95/5C7B98
        else
            x.fstp(0);                // 5C7BA5

        // ---- position block, then the geometry query -----------------------
        x.fld(rec->f8C);              // 5C7BA7
        s10 = x.fstp32();             // 5C7BB0
        x.fld(rec->f90);              // 5C7BB4
        s0C = x.fstp32();             // 5C7BBB
        x.fld(rec->f88);              // 5C7BBE
        cursor->f30 = x.fstp32();      // 5C7BC4 [edi-0x18]
        x.fld(s10);                   // 5C7BC7
        cursor->f34 = x.fstp32();      // 5C7BCA [edi-0x14]
        x.fld(s0C);                   // 5C7BCD
        cursor->f38 = x.fstp32();      // 5C7BD0 [edi-0x10]
        x.fld1();                     // 5C7BD3
        cursor->f3C = x.fstp32();      // 5C7BD5 [edi-0xc]
        geometry_query_leaf(cursor, cursor); // 5C7BD8, EDX = [ebx] (the record word)

        // ---- translation ---------------------------------------------------
        x.fld(rec->f120);             // 5C7BDD
        s14 = x.fstp32();             // 5C7BE3
        x.fld(rec->f124);             // 5C7BE9
        s10 = x.fstp32();             // 5C7BEF
        x.fld(rec->f11C);             // 5C7BF2
        x.faddMem(cursor->f30);       // 5C7BF8
        cursor->f30 = x.fstp32();      // 5C7BFB
        x.fld(cursor->f34);           // 5C7BFE
        x.faddMem(s14);               // 5C7C01
        cursor->f34 = x.fstp32();      // 5C7C04
        x.fld(s10);                   // 5C7C07
        x.faddMem(cursor->f38);       // 5C7C0A
        cursor->f38 = x.fstp32();      // 5C7C0D
        x.fld1();                     // 5C7C10
        cursor->f3C = x.fstp32();      // 5C7C12

        // ---- three colour lanes against the context vector -----------------
        x.fld(params->f78);           // 5C7C15
        x.fld1();                     // 5C7C18
        x.fldst(0);                   // 5C7C1A
        x.fsubrp(2);                  // 5C7C1C DE E2
        x.fld(rec->fBC);              // 5C7C1E
        x.fmulp(2);                   // 5C7C24
        x.fld(vecA->x);               // 5C7C26 [eax]
        x.fmulMem(params->f78);       // 5C7C28
        x.faddp(2);                   // 5C7C2B
        x.fxch(1);                    // 5C7C2D (missing from the lift)
        cursor->f40 = x.fstp32();      // 5C7C2F [edi-8]
        x.fld(params->f78);           // 5C7C32
        x.fsubrSt0(1);                // 5C7C35 D8 E9
        x.fmulMem(rec->fC0);          // 5C7C37
        x.fld(vecA->y);               // 5C7C3D [eax+4]
        x.fmulMem(params->f78);       // 5C7C40
        x.faddp(1);                   // 5C7C43
        cursor->f44 = x.fstp32();      // 5C7C45 [edi-4]
        x.fld(params->f78);           // 5C7C48
        x.fsubrSt0(1);                // 5C7C4B D8 E9
        x.fmulMem(rec->fC4);          // 5C7C4D
        x.fld(params->f78);           // 5C7C53
        x.fmulMem(vecA->z);           // 5C7C56 [eax+8]
        x.faddp(1);                   // 5C7C59
        cursor->f48 = x.fstp32();      // 5C7C5B [edi]

        // ---- fourth lane: mode-dependent blend ------------------------------
        if (params->mode70 == 1) {    // 5C7C5D cmp / 5C7C61 jne
            x.fstp(0);                // 5C7C67
            x.fld(params->f74);       // 5C7C69
            x.fldz();                 // 5C7C6C
            x.fldst(0);               // 5C7C6E
            x.fucomp(2);              // 5C7C70
            status = x.fnstsw();      // 5C7C72
            x.fstp(1);                // 5C7C74
            if (test_parity(status, 0x44)) { // 5C7C79 jp 5C7CDD
                x.fld(vecA->w);       // 5C7CE3 [edx+0xc]
                x.fmulMem(rec->fC8);  // 5C7CE6
                x.fmulMem(params->f74); // 5C7CEC
            } else {
                x.fld(rec->fC8);      // 5C7C7B
            }
            x.fxch(1);                // 5C7C81
        } else {
            x.fsubMem(params->f74);   // 5C7CF1
            x.fmulMem(rec->fC8);      // 5C7CFA
            x.fld(vecA->w);           // 5C7D00 [ecx+0xc]
            x.fmulMem(params->f74);   // 5C7D03
            x.faddp(1);               // 5C7D06
            s14 = x.fstp32();         // 5C7D08
            x.fld(s14);               // 5C7D0B
            x.fldz();                 // 5C7D0E
        }
        x.fxch(1);                    // 5C7C86
        cursor->f4C = x.fstp32();      // 5C7C88 [edi+4]

        // ---- tail lanes ----------------------------------------------------
        x.fld(rec->fCC);              // 5C7C8F
        cursor->f50 = x.fstp32();      // 5C7C96 [edi+8]
        x.fld(rec->fD0);              // 5C7C9C
        cursor->f54 = x.fstp32();      // 5C7CA5 [edi-0x58] after edi += 0x64
        x.fld(rec->fD4);              // 5C7CA8
        cursor->f58 = x.fstp32();      // 5C7CAE [edi-0x54]
        x.fld(rec->fD8);              // 5C7CB1
        cursor->f5C = x.fstp32();      // 5C7CB7 [edi-0x50]
        x.fild(rec->i14);             // 5C7CBA
        x.fmulMem(g_vfxIntToFloat);   // 5C7CBD
        cursor->f60 = x.fstp32();      // 5C7CC3 [edi-0x4c]
        ++cursor;                     // 5C7C8B/5C7C99 cursor bookkeeping
    }
    x.fstp(0);                        // 5C7CCF
    return cursor;                    // 5C7CD1 [ebp-4]

path_b:
    if (count <= 0)                    // 5C7D20 jle
        return cursor;
    x.fldz();                          // 5C7D29 (persistent value)
    vecB = ctx->vec;                   // 5C7D2B/5C7D2E [ebp-0xC] = [ebp+0x14]->+0x38
    // 5C7D31 add edi, 0x48: stores are addressed through EDI = cursor+0x48

    for (int i = 0; i < count; ++i) {   // 5C7F46 jl (5C7D36 reloads ecx = [ebp-4])
        rec = reinterpret_cast<VfxTypeUpdateRecord*>(
            reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5C7D3F-5C7D48
        x.fld(rec->f2C);               // 5C7D4B
        s18 = x.fstp32();              // 5C7D50
        x.fld(rec->f30);               // 5C7D56
        s14 = x.fstp32();              // 5C7D59
        x.fld(rec->f28);               // 5C7D5C
        cursor->f00 = x.fstp32();      // 5C7D5F [ecx]
        cursor->f04 = x.fst32();       // 5C7D61 [edi-0x44]
        cursor->f08 = x.fst32();       // 5C7D64 [edi-0x40]
        cursor->f0C = x.fst32();       // 5C7D67 [edi-0x3c]
        cursor->f10 = x.fst32();       // 5C7D6A [edi-0x38]
        x.fld(s18);                   // 5C7D6D
        cursor->f14 = x.fstp32();      // 5C7D70 [edi-0x34]
        cursor->f18 = x.fst32();       // 5C7D73 [edi-0x30]
        cursor->f1C = x.fst32();       // 5C7D76 [edi-0x2c]
        cursor->f20 = x.fst32();       // 5C7D79 [edi-0x28]
        cursor->f24 = x.fst32();       // 5C7D7C [edi-0x24]
        x.fld(s14);                   // 5C7D7F
        cursor->f28 = x.fstp32();      // 5C7D82 [edi-0x20]
        cursor->f2C = x.fst32();       // 5C7D85 [edi-0x1c]

        // ---- three optional column rotations -------------------------------
        x.fld(rec->f60);              // 5C7D88
        s18 = x.fstp32();             // 5C7D8B
        x.fld(s18);                   // 5C7D8E
        x.fldst(0);                   // 5C7D91
        x.fldst(2);                   // 5C7D93
        x.fucompp();                  // 5C7D95
        status = x.fnstsw();          // 5C7D97
        if (test_parity(status, 0x44)) { // 5C7D9C jnp
            x.fstp(1);                // 5C7D9F
            RotateMatrixColumns01(x.fstp32()); // 5C7DA3/5C7DA6
            x.fldz();                 // 5C7DAB
        } else {
            x.fstp(0);                // 5C7DB5
        }
        x.fld(rec->f58);              // 5C7DB7
        s18 = x.fstp32();             // 5C7DBA
        x.fld(s18);                   // 5C7DBD
        x.fldst(0);                   // 5C7DC0
        x.fldst(2);                   // 5C7DC2
        x.fucompp();                  // 5C7DC4
        status = x.fnstsw();          // 5C7DC6
        if (test_parity(status, 0x44)) { // 5C7DCB jnp
            x.fstp(1);                // 5C7DCE
            RotateMatrixColumns12(x.fstp32()); // 5C7DD2/5C7DD5
            x.fldz();                 // 5C7DDA
        } else {
            x.fstp(0);                // 5C7DE4
        }
        x.fld(rec->f5C);              // 5C7DE6
        s18 = x.fstp32();             // 5C7DE9
        x.fld(s18);                   // 5C7DEC
        x.fldst(0);                   // 5C7DEF
        x.fucomp(2);                  // 5C7DF1
        status = x.fnstsw();          // 5C7DF3
        x.fstp(1);                    // 5C7DF5
        if (test_parity(status, 0x44)) // 5C7DFA jnp
            RotateMatrixColumns02(x.fstp32()); // 5C7DFF/5C7E02
        else
            x.fstp(0);                // 5C7E0F

        // ---- position block and geometry query -----------------------------
        x.fld(rec->f8C);              // 5C7E11
        s18 = x.fstp32();             // 5C7E1A
        x.fld(rec->f90);              // 5C7E1E
        s14 = x.fstp32();             // 5C7E25
        x.fld(rec->f88);              // 5C7E28
        cursor->f30 = x.fstp32();      // 5C7E2E [edi-0x18]
        x.fld(s18);                   // 5C7E31
        cursor->f34 = x.fstp32();      // 5C7E34 [edi-0x14]
        x.fld(s14);                   // 5C7E37
        cursor->f38 = x.fstp32();      // 5C7E3A [edi-0x10]
        x.fld1();                     // 5C7E3D
        cursor->f3C = x.fstp32();      // 5C7E3F [edi-0xc]
        geometry_query_leaf(cursor, cursor); // 5C7E42, EDX = [ebx] (the record word)

        // ---- translation ---------------------------------------------------
        x.fld(rec->f120);             // 5C7E47
        s18 = x.fstp32();             // 5C7E4D
        x.fld(rec->f124);             // 5C7E53
        s14 = x.fstp32();             // 5C7E59
        x.fld(cursor->f30);           // 5C7E5C [edi-0x18]
        x.faddMem(rec->f11C);         // 5C7E5F
        cursor->f30 = x.fstp32();      // 5C7E65
        x.fld(cursor->f34);           // 5C7E68
        x.faddMem(s18);               // 5C7E6B
        cursor->f34 = x.fstp32();      // 5C7E6E
        x.fld(cursor->f38);           // 5C7E71
        x.faddMem(s14);               // 5C7E74
        cursor->f38 = x.fstp32();      // 5C7E77
        x.fld1();                     // 5C7E7A
        cursor->f3C = x.fstp32();      // 5C7E7C

        // ---- three colour lanes against the context vector -----------------
        x.fld(rec->fBC);              // 5C7E7F
        x.fmulMem(rec->fC8);          // 5C7E85
        x.fld(params->f78);           // 5C7E8B
        x.fld1();                     // 5C7E8E
        x.fldst(0);                   // 5C7E90
        x.fsubrp(2);                  // 5C7E92 DE E2
        x.fxch(2);                    // 5C7E94 (missing from the lift)
        x.fmulp(1);                   // 5C7E96
        x.fld(params->f78);           // 5C7E98
        x.fmulMem(vecB->x);           // 5C7E9B [eax]
        x.faddp(1);                   // 5C7E9D
        cursor->f40 = x.fstp32();      // 5C7E9F [edi-8]
        x.fld(rec->fC0);              // 5C7EA2
        x.fmulMem(rec->fC8);          // 5C7EA8
        x.fld(params->f78);           // 5C7EAE
        x.fsubrSt0(2);                // 5C7EB1 D8 EA
        x.fmulp(1);                   // 5C7EB3
        x.fld(vecB->y);               // 5C7EB5 [eax+4]
        x.fmulMem(params->f78);       // 5C7EB8
        x.faddp(1);                   // 5C7EBB
        cursor->f44 = x.fstp32();      // 5C7EBD [edi-4]
        x.fld(rec->fC4);              // 5C7EC0
        x.fmulMem(rec->fC8);          // 5C7EC6
        x.fld(params->f78);           // 5C7ECC
        x.fsubrSt0(2);                // 5C7ECF D8 EA
        x.fmulp(1);                   // 5C7ED1
        x.fld(vecB->z);               // 5C7ED3 [eax+8]
        x.fmulMem(params->f78);       // 5C7ED6
        x.faddp(1);                   // 5C7ED9
        cursor->f48 = x.fstp32();      // 5C7EDB [edi]

        // ---- fourth lane ---------------------------------------------------
        if (params->mode70 == 1) {    // 5C7EDD cmp / 5C7EE1 jne
            x.fstp(0);                // 5C7EE7
            x.fld(params->f74);       // 5C7EE9
            x.fldz();                 // 5C7EEC
            x.fldst(0);               // 5C7EEE
            x.fucomp(2);              // 5C7EF0
            status = x.fnstsw();      // 5C7EF2
            x.fstp(1);                // 5C7EF4
            if (test_parity(status, 0x44)) { // 5C7EF9 jp 5C7F5D
                x.fld(vecB->w);       // 5C7F63 [ecx+0xc]
                x.fmulMem(rec->fC8);  // 5C7F66
                x.fmulMem(params->f74); // 5C7F6C
            } else {
                x.fld(rec->fC8);      // 5C7EFB
            }
            x.fxch(1);                // 5C7F01
        } else {
            x.fsubMem(params->f74);   // 5C7F71
            x.fmulMem(rec->fC8);      // 5C7F7A
            x.fld(vecB->w);           // 5C7F80 [eax+0xc]
            x.fmulMem(params->f74);   // 5C7F83
            x.faddp(1);               // 5C7F86
            s18 = x.fstp32();         // 5C7F88
            x.fld(s18);               // 5C7F8B
            x.fldz();                 // 5C7F8E
        }
        x.fxch(1);                    // 5C7F06
        cursor->f4C = x.fstp32();      // 5C7F08 [edi+4]

        // ---- tail lanes ----------------------------------------------------
        x.fld(rec->fCC);              // 5C7F0F
        cursor->f50 = x.fstp32();      // 5C7F16 [edi+8]
        x.fld(rec->fD0);              // 5C7F1C
        cursor->f54 = x.fstp32();      // 5C7F25 [edi-0x58]
        x.fld(rec->fD4);              // 5C7F28
        cursor->f58 = x.fstp32();      // 5C7F2E [edi-0x54]
        x.fld(rec->fD8);              // 5C7F31
        cursor->f5C = x.fstp32();      // 5C7F37 [edi-0x50]
        x.fild(rec->i14);             // 5C7F3A
        x.fmulMem(g_vfxIntToFloat);   // 5C7F3D
        cursor->f60 = x.fstp32();      // 5C7F43 [edi-0x4c]
        ++cursor;                     // 5C7F0B/5C7F19 cursor bookkeeping
    }
    x.fstp(0);                        // 5C7F4F
    return cursor;                    // 5C7F51
}
}
