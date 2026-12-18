// B12-render continuation 12: the per-type VFX vertex builder 0x005C7460.
//
// Variant of 0x005C7A80 (render_vfx_type_vertices_c.cpp): six stack
// arguments plus a pointer in ECX, the source record in EDI and the output
// vertex cursor in EBX (+0x48) with the base cursor in [ebp+0x1C].  The same
// two-path split on params->kind294 (4/5) exists.  Per record it fills the
// vertex lanes, applies the optional +0x60 rotation (0x008990F0), multiplies
// the record +0x88 position by the +0x00 matrix, adds the +0x11C..+0x124
// translation, builds a matrix from the +0x04 scale and the current x87 top
// value, multiplies it into the vertex (0x008992E0) and issues the geometry
// query (0x00899460).  Three colour lanes blend the +0xBC..+0xC8 tints
// against ctx->vec with params->f78, then the +0xCC..+0xD8 tail and
// record->i14 * 1/65536 close the vertex.
//
// Every x87 instruction of the PE body is transcribed through X87Stack
// (X87Stack.h), keyed by the PE opcode byte; tools/draft_005C7460.txt is the
// opcode-keyed draft.  PE corrections over the lift's flat _fpN model:
//   * 5C7692 `fxch st(1)` between `faddp st(2)` and the [ebx-8] store is
//     missing from the lift;
//   * 5C7974 `fxch st(2)` between `fsubrp st(2)` and `fmulp st(1)` is
//     missing from the lift;
//   * 5C769A/5C76B0/5C7991/5C79AF `fsubr st(1)`/`fsubr st(2)` are the
//     D8 E9 / D8 EA forms (st(0) = st(i) - st(0)), transcribed as fsubrSt0;
//   * 5C7681/5C7972 `fsubrp st(2)` is DE E2 (Intel FSUBRP), fsubrp(2);
//   * 5C7689 `fmulp st(2)` and 5C7690 `faddp st(2)` are the DE pop forms.
// The tail stores keep PE order; only the two cursor increments at
// 5C76F0/5C76FE (and 5C79EB/5C79F9) move to the end of the iteration.
#include <cstdint>
#include "mkdx/render/SceneState.h"
#include "mkdx/render/VfxKernel.h"
#include "mkdx/render/X87Stack.h"
namespace render {
// In-batch helpers (MAPPING.tsv).
void RotateMatrixColumns01(float angle);                                  // 0x008990F0
void MultiplyMatrix3x3(const Matrix3x3Padded* self, Matrix3x3Padded* inout); // 0x008992E0
// Out-of-batch (tools/externals.tsv geometry_query_leaf): the guest pushes the
// vertex cursor twice and passes a word in EDX.
void geometry_query_leaf(VfxKernelVertex* a, VfxKernelVertex* b);         // 0x00899460
static bool test_parity(std::uint32_t status, std::uint32_t mask)
{
    return even_parity((status >> 8) & mask);
}
// @lift 005C7460
// @this edi
// @class render::VfxTypeUpdateRecord
// @extra 0x0 0x14 0x58 0x5C   (0x0/[edi] and 0x14/fild are not counted by the checker; 0x58/0x5C are the vertex fields cursor->f58/f5C, not record reads)
// @branches 12
// @indirect 0
// @cc custom (out cursor [ebp+0x1C] (returned in EAX), extra pointer in ECX;
//      ret 0x18 - records [ebp+8], count [ebp+0xC], indices [ebp+0x10],
//      context [ebp+0x14], params [ebp+0x18])
//
// Variant label in the same family as BuildVfxTypeVerticesC (005C7A80).  EDI
// is the source record, EBX the output cursor biased by +0x48, ESI the
// parameter block, EDX the unbiased cursor and ECX the record's +0x00 matrix.
void* BuildVfxTypeVerticesD(VfxKernelVertex* out, VfxTypeUpdateRecord* records,
                            int count, const int* indices, VfxKernelContext* ctx,
                            VfxKernelParams* params, void* argECX)
{
    X87Stack x;
    std::uint32_t status = 0;
    VfxKernelVertex* cursor = out;      // [ebp+0x1C]
    VfxTypeUpdateRecord* rec = nullptr; // EDI
    // [ebp-8]: argECX + 8, handed to 0x00899460 in EDX (role not established).
    const void* queryArg = reinterpret_cast<const std::uint8_t*>(argECX) + 8;
    (void)queryArg; // the EDX word of 0x00899460; not expressible in C++

    if (params->kind294 == 4 || params->kind294 == 5) { // 5C747D / 5C7486 je
        // ---------------- the 4/5 variant ---------------------------------
        if (count <= 0)                // 5C777C jle
            return cursor;
        x.fldz();                      // 5C7782 (persistent value)
        for (int i = 0; i < count; ++i) { // 5C7A29 jl
            float s18 = 0.0f;          // [ebp-0x18]
            float s14 = 0.0f;          // [ebp-0x14]
            const float* scaleSrc;     // [ebp-0xC]
            const Matrix4f* mat;       // [ebp-0x10]
            Matrix4f scratch;         // [ebp-0x68..-0x2C]
            float posX, posY, posZ, posW; // [ebp-0x28..-0x1C]

            rec = reinterpret_cast<VfxTypeUpdateRecord*>(
                reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5C7798-5C77A1
            x.fld(rec->f2C);           // 5C77A4
            scaleSrc = reinterpret_cast<const float*>(rec->p04); // 5C77A7 [ebp-0xC]
            s18 = x.fstp32();          // 5C77AA
            x.fld(rec->f30);           // 5C77B0
            mat = reinterpret_cast<const Matrix4f*>(rec->p00);   // 5C77B3 [ebp-0x10]
            s14 = x.fstp32();          // 5C77B5
            x.fld(rec->f28);           // 5C77BB
            cursor->f00 = x.fstp32();  // 5C77BE [edx]
            cursor->f04 = x.fst32();   // 5C77C0 [ebx-0x44]
            cursor->f08 = x.fst32();   // 5C77C3 [ebx-0x40]
            cursor->f0C = x.fst32();   // 5C77C6 [ebx-0x3c]
            cursor->f10 = x.fst32();   // 5C77C9 [ebx-0x38]
            x.fld(s18);               // 5C77CC
            cursor->f14 = x.fstp32();  // 5C77CF [ebx-0x34]
            cursor->f18 = x.fst32();   // 5C77D2 [ebx-0x30]
            cursor->f1C = x.fst32();   // 5C77D5 [ebx-0x2c]
            cursor->f20 = x.fst32();   // 5C77D8 [ebx-0x28]
            cursor->f24 = x.fst32();   // 5C77DB [ebx-0x24]
            x.fld(s14);               // 5C77DE
            cursor->f28 = x.fstp32();  // 5C77E1 [ebx-0x20]
            cursor->f2C = x.fst32();   // 5C77E4 [ebx-0x1c]

            // ---- optional +0x60 rotation ----------------------------------
            x.fld(rec->f60);          // 5C77E7
            s18 = x.fstp32();         // 5C77EA
            x.fld(s18);               // 5C77ED
            x.fldst(0);               // 5C77F0
            x.fldst(2);               // 5C77F2
            x.fucompp();              // 5C77F4
            status = x.fnstsw();      // 5C77F6
            if (test_parity(status, 0x44)) { // 5C77FB jnp
                x.fstp(1);            // 5C77FE
                RotateMatrixColumns01(x.fstp32()); // 5C7802/5C7805
                x.fldz();             // 5C780A
            } else {
                x.fstp(0);            // 5C7817
            }

            // ---- +0x00 matrix * record +0x88 position ----------------------
            x.fld(mat->m10);          // 5C7819 [ecx+0x10]
            x.fmulMem(rec->f8C);      // 5C781F
            x.fld(rec->f88);          // 5C7825
            x.fmulMem(mat->m00);      // 5C782B [ecx]
            x.faddp(1);               // 5C782D
            x.fld(mat->m20);          // 5C782F
            x.fmulMem(rec->f90);      // 5C7832
            x.faddp(1);               // 5C7838
            x.fld(mat->m30);          // 5C783A
            x.fmulMem(rec->f94);      // 5C783D
            x.faddp(1);               // 5C7843
            posX = x.fstp32();        // 5C7845
            x.fld(mat->m11);          // 5C7848 [ecx+0x14]
            x.fmulMem(rec->f8C);      // 5C784B
            x.fld(mat->m01);          // 5C7851 [ecx+4]
            x.fmulMem(rec->f88);      // 5C7854
            x.faddp(1);               // 5C785A
            x.fld(mat->m21);          // 5C785C
            x.fmulMem(rec->f90);      // 5C785F
            x.faddp(1);               // 5C7865
            x.fld(mat->m31);          // 5C7867
            x.fmulMem(rec->f94);      // 5C786A
            x.faddp(1);               // 5C7870
            posY = x.fstp32();        // 5C7872
            x.fld(mat->m12);          // 5C7875 [ecx+0x18]
            x.fmulMem(rec->f8C);      // 5C7878
            x.fld(mat->m02);          // 5C787E [ecx+8]
            x.fmulMem(rec->f88);      // 5C7881
            x.faddp(1);               // 5C7887
            x.fld(mat->m22);          // 5C7889
            x.fmulMem(rec->f90);      // 5C788C
            x.faddp(1);               // 5C7892
            x.fld(mat->m32);          // 5C7894
            x.fmulMem(rec->f94);      // 5C7897
            x.faddp(1);               // 5C789D
            posZ = x.fstp32();        // 5C789F
            x.fld(mat->m13);          // 5C78A2 [ecx+0x1C]
            x.fmulMem(rec->f8C);      // 5C78A5
            x.fld(mat->m03);          // 5C78AB [ecx+0xC]
            x.fmulMem(rec->f88);      // 5C78AE
            x.faddp(1);               // 5C78B4
            x.fld(mat->m23);          // 5C78B6
            x.fmulMem(rec->f90);      // 5C78B9
            x.faddp(1);               // 5C78BF
            x.fld(mat->m33);          // 5C78C1
            x.fmulMem(rec->f94);      // 5C78C7
            x.faddp(1);               // 5C78CD
            posW = x.fstp32();        // 5C78CF

            // ---- translation --------------------------------------------
            x.fld(rec->f11C);         // 5C78D2
            x.faddMem(posX);          // 5C78D8
            posX = x.fstp32();        // 5C78DB
            x.fld(rec->f120);         // 5C78DE
            x.faddMem(posY);          // 5C78E4
            posY = x.fstp32();        // 5C78E7
            x.fld(rec->f124);         // 5C78EA
            x.faddMem(posZ);          // 5C78F0
            posZ = x.fstp32();        // 5C78F3

            // ---- matrix from the +0x04 scale and the x87 top -------------
            scratch.m30 = x.fst32();   // 5C78F6 [ebp-0x38]
            scratch.m31 = x.fst32();   // 5C78F9
            scratch.m32 = x.fst32();   // 5C78FC
            x.fld1();                 // 5C78FF
            scratch.m33 = x.fstp32();  // 5C7901
            x.fld(scaleSrc[0]);       // 5C7904 [eax]
            scratch.m00 = x.fstp32();  // 5C7906
            scratch.m01 = x.fst32();   // 5C7909
            scratch.m02 = x.fst32();   // 5C790C
            scratch.m03 = x.fst32();   // 5C790F
            scratch.m10 = x.fst32();   // 5C7912
            x.fld(scaleSrc[1]);       // 5C7915 [eax+4]
            scratch.m11 = x.fstp32();  // 5C7918
            scratch.m12 = x.fst32();   // 5C791B
            scratch.m13 = x.fst32();   // 5C791E
            scratch.m20 = x.fst32();   // 5C7921
            scratch.m21 = x.fst32();   // 5C7924
            x.fld(scaleSrc[2]);       // 5C7927 [eax+8]
            scratch.m22 = x.fstp32();  // 5C792C
            scratch.m23 = x.fstp32();  // 5C792F
            MultiplyMatrix3x3(reinterpret_cast<Matrix3x3Padded*>(&scratch),
                              reinterpret_cast<Matrix3x3Padded*>(cursor)); // 5C7932
            geometry_query_leaf(cursor, cursor); // 5C793C, EDX = queryArg

            // ---- position into the vertex -------------------------------
            cursor->f30 = posX;       // 5C7941/5C794A [ebx-0x18]
            cursor->f34 = posY;       // 5C7944/5C7950 [ebx-0x14]
            cursor->f38 = posZ;       // 5C7947/5C7953 [ebx-0x10]
            cursor->f3C = posW;       // 5C794D/5C7959 [ebx-0xc]

            // ---- colour lanes -------------------------------------------
            const VfxKernelVec3* vec = ctx->vec; // 5C7956/5C7968
            x.fld(rec->fBC);          // 5C795C
            x.fmulMem(rec->fC8);      // 5C7962
            x.fld(params->f78);       // 5C796B
            x.fld1();                 // 5C796E
            x.fldst(0);               // 5C7970
            x.fsubrp(2);              // 5C7972 DE E2
            x.fxch(2);                // 5C7974 (missing from the lift)
            x.fmulp(1);               // 5C7976
            x.fld(vec->x);            // 5C7978 [eax]
            x.fmulMem(params->f78);   // 5C797A
            x.faddp(1);               // 5C797D
            cursor->f40 = x.fstp32();  // 5C797F [ebx-8]
            x.fld(rec->fC0);          // 5C7982
            x.fmulMem(rec->fC8);      // 5C7988
            x.fld(params->f78);       // 5C798E
            x.fsubrSt0(2);            // 5C7991 D8 EA
            x.fmulp(1);               // 5C7993
            x.fld(vec->y);            // 5C7995 [eax+4]
            x.fmulMem(params->f78);   // 5C7998
            x.faddp(1);               // 5C799B
            cursor->f44 = x.fstp32();  // 5C799D [ebx-4]
            x.fld(rec->fC4);          // 5C79A0
            x.fmulMem(rec->fC8);      // 5C79A6
            x.fld(params->f78);       // 5C79AC
            x.fsubrSt0(2);            // 5C79AF D8 EA
            x.fmulp(1);               // 5C79B1
            x.fld(vec->z);            // 5C79B3 [eax+8]
            x.fmulMem(params->f78);   // 5C79B6
            x.faddp(1);               // 5C79B9
            cursor->f48 = x.fstp32();  // 5C79BB [ebx]

            // ---- fourth lane --------------------------------------------
            if (params->mode70 == 1) { // 5C79BD/5C79C1
                x.fstp(0);            // 5C79C7
                x.fld(params->f74);   // 5C79C9
                x.fldz();             // 5C79CC
                x.fldst(0);           // 5C79CE
                x.fucomp(2);          // 5C79D0
                status = x.fnstsw();  // 5C79D2
                x.fstp(1);            // 5C79D4
                if (test_parity(status, 0x44)) { // 5C79D9 jp 5C7A3D
                    x.fld(vec->w);    // 5C7A40 [eax+0xc]
                    x.fmulMem(rec->fC8); // 5C7A43
                    x.fmulMem(params->f74); // 5C7A49
                } else {
                    x.fld(rec->fC8);  // 5C79DB
                }
                x.fxch(1);            // 5C79E1
            } else {
                x.fsubMem(params->f74); // 5C7A4E
                x.fmulMem(rec->fC8);  // 5C7A53
                x.fld(vec->w);        // 5C7A59 [ecx+0xc]
                x.fmulMem(params->f74); // 5C7A5C
                x.faddp(1);           // 5C7A5F
                s18 = x.fstp32();     // 5C7A61
                x.fld(s18);           // 5C7A64
                x.fldz();             // 5C7A67
            }
            x.fxch(1);                // 5C79E6
            cursor->f4C = x.fstp32();  // 5C79E8 [ebx+4]

            // ---- tail ---------------------------------------------------
            x.fld(rec->fCC);          // 5C79EF
            cursor->f50 = x.fstp32();  // 5C79F6 [ebx+8]
            x.fld(rec->fD0);          // 5C79FC
            cursor->f54 = x.fstp32();  // 5C7A05 [ebx-0x58] after ebx += 0x64
            x.fld(rec->fD4);          // 5C7A08
            cursor->f58 = x.fstp32();  // 5C7A0E [ebx-0x54]
            x.fld(rec->fD8);          // 5C7A11
            cursor->f5C = x.fstp32();  // 5C7A17 [ebx-0x50]
            x.fild(rec->i14);         // 5C7A1A
            x.fmulMem(g_vfxIntToFloat); // 5C7A1D
            cursor->f60 = x.fstp32();  // 5C7A23 [ebx-0x4c]
            ++cursor;                 // 5C79EB/5C79F9 cursor bookkeeping
        }
        x.fstp(0);                     // 5C7A2F
        return cursor;                 // 5C7A31
    }

    // -------------------- the default path --------------------------------
    if (count <= 0)                        // 5C7497 jle
        return cursor;
    x.fldz();                              // 5C749D (persistent value)
    for (int i = 0; i < count; ++i) {       // 5C772E jl
        float s0C = 0.0f;                  // [ebp-0xC]
        float s10 = 0.0f;                  // [ebp-0x10]
        const float* scaleSrc;             // [ebp-0x18]
        const Matrix4f* mat;               // [ebp-0x14]
        Matrix4f scratch;                  // [ebp-0x68..-0x2C]
        float posX, posY, posZ, posW;       // [ebp-0x28..-0x1C]

        rec = reinterpret_cast<VfxTypeUpdateRecord*>(
            reinterpret_cast<std::uint8_t*>(records) + indices[i] * 0x134); // 5C74B3-5C74BC
        x.fld(rec->f2C);                   // 5C74BF
        scaleSrc = reinterpret_cast<const float*>(rec->p04); // 5C74C2 [ebp-0x18]
        mat = reinterpret_cast<const Matrix4f*>(rec->p00);   // 5C74C5 [ebp-0x14]
        s0C = x.fstp32();                  // 5C74C7
        x.fld(rec->f30);                   // 5C74CA
        s10 = x.fstp32();                  // 5C74D0
        x.fld(rec->f28);                   // 5C74D6
        cursor->f00 = x.fstp32();          // 5C74D9 [edx]
        cursor->f04 = x.fst32();           // 5C74DB [ebx-0x44]
        cursor->f08 = x.fst32();           // 5C74DE [ebx-0x40]
        cursor->f0C = x.fst32();           // 5C74E1 [ebx-0x3c]
        cursor->f10 = x.fst32();           // 5C74E4 [ebx-0x38]
        x.fld(s0C);                       // 5C74E7
        cursor->f14 = x.fstp32();          // 5C74EA [ebx-0x34]
        cursor->f18 = x.fst32();           // 5C74ED [ebx-0x30]
        cursor->f1C = x.fst32();           // 5C74F0 [ebx-0x2c]
        cursor->f20 = x.fst32();           // 5C74F3 [ebx-0x28]
        cursor->f24 = x.fst32();           // 5C74F6 [ebx-0x24]
        x.fld(s10);                       // 5C74F9
        cursor->f28 = x.fstp32();          // 5C74FC [ebx-0x20]
        cursor->f2C = x.fst32();           // 5C74FF [ebx-0x1c]

        // ---- optional +0x60 rotation --------------------------------------
        x.fld(rec->f60);                  // 5C7502
        s10 = x.fstp32();                 // 5C7505
        x.fld(s10);                       // 5C7508
        x.fldst(0);                       // 5C750B
        x.fldst(2);                       // 5C750D
        x.fucompp();                      // 5C750F
        status = x.fnstsw();              // 5C7511
        if (test_parity(status, 0x44)) {   // 5C7516 jnp
            x.fstp(1);                    // 5C7519
            RotateMatrixColumns01(x.fstp32()); // 5C751D/5C7520
            x.fldz();                     // 5C7525
        } else {
            x.fstp(0);                    // 5C7532
        }

        // ---- +0x00 matrix * record +0x88 position --------------------------
        x.fld(mat->m10);                  // 5C7534 [ecx+0x10]
        x.fmulMem(rec->f8C);              // 5C753A
        x.fld(mat->m00);                  // 5C7540 [ecx]
        x.fmulMem(rec->f88);              // 5C7542
        x.faddp(1);                       // 5C7548
        x.fld(mat->m20);                  // 5C754A
        x.fmulMem(rec->f90);              // 5C754D
        x.faddp(1);                       // 5C7553
        x.fld(mat->m30);                  // 5C7555
        x.fmulMem(rec->f94);              // 5C7558
        x.faddp(1);                       // 5C755E
        posX = x.fstp32();                // 5C7560
        x.fld(mat->m01);                  // 5C7563 [ecx+4]
        x.fmulMem(rec->f88);              // 5C7566
        x.fld(mat->m11);                  // 5C756C [ecx+0x14]
        x.fmulMem(rec->f8C);              // 5C756F
        x.faddp(1);                       // 5C7575
        x.fld(mat->m21);                  // 5C7577
        x.fmulMem(rec->f90);              // 5C757A
        x.faddp(1);                       // 5C7580
        x.fld(mat->m31);                  // 5C7582
        x.fmulMem(rec->f94);              // 5C7585
        x.faddp(1);                       // 5C758B
        posY = x.fstp32();                // 5C758D
        x.fld(mat->m02);                  // 5C7590 [ecx+8]
        x.fmulMem(rec->f88);              // 5C7593
        x.fld(mat->m12);                  // 5C7599 [ecx+0x18]
        x.fmulMem(rec->f8C);              // 5C759C
        x.faddp(1);                       // 5C75A2
        x.fld(mat->m22);                  // 5C75A4
        x.fmulMem(rec->f90);              // 5C75A7
        x.faddp(1);                       // 5C75AD
        x.fld(mat->m32);                  // 5C75AF
        x.fmulMem(rec->f94);              // 5C75B2
        x.faddp(1);                       // 5C75B8
        posZ = x.fstp32();                // 5C75BA
        x.fld(mat->m03);                  // 5C75BD [ecx+0xC]
        x.fmulMem(rec->f88);              // 5C75C0
        x.fld(mat->m13);                  // 5C75C6 [ecx+0x1C]
        x.fmulMem(rec->f8C);              // 5C75C9
        x.faddp(1);                       // 5C75CF
        x.fld(mat->m23);                  // 5C75D1
        x.fmulMem(rec->f90);              // 5C75D4
        x.faddp(1);                       // 5C75DA
        x.fld(mat->m33);                  // 5C75DC
        x.fmulMem(rec->f94);              // 5C75E2
        x.faddp(1);                       // 5C75E8
        posW = x.fstp32();                // 5C75EA

        // ---- translation ---------------------------------------------------
        x.fld(posX);                      // 5C75ED [ebp-0x28]
        x.faddMem(rec->f11C);             // 5C75F0
        posX = x.fstp32();                // 5C75F6
        x.fld(rec->f120);                 // 5C75F9
        x.faddMem(posY);                  // 5C75FF
        posY = x.fstp32();                // 5C7602
        x.fld(rec->f124);                 // 5C7605
        x.faddMem(posZ);                  // 5C760B
        posZ = x.fstp32();                // 5C760E

        // ---- matrix from the +0x04 scale and the x87 top -------------------
        scratch.m30 = x.fst32();           // 5C7611 [ebp-0x38]
        scratch.m31 = x.fst32();           // 5C7614
        scratch.m32 = x.fst32();           // 5C7617
        x.fld1();                         // 5C761A
        scratch.m33 = x.fstp32();          // 5C761C
        x.fld(scaleSrc[0]);               // 5C761F [eax]
        scratch.m00 = x.fstp32();          // 5C7621
        scratch.m01 = x.fst32();           // 5C7624
        scratch.m02 = x.fst32();           // 5C7627
        scratch.m03 = x.fst32();           // 5C762A
        scratch.m10 = x.fst32();           // 5C762D
        x.fld(scaleSrc[1]);               // 5C7630 [eax+4]
        scratch.m11 = x.fstp32();          // 5C7633
        scratch.m12 = x.fst32();           // 5C7636
        scratch.m13 = x.fst32();           // 5C7639
        scratch.m20 = x.fst32();           // 5C763C
        scratch.m21 = x.fst32();           // 5C763F
        x.fld(scaleSrc[2]);               // 5C7642 [eax+8]
        scratch.m22 = x.fstp32();          // 5C7647
        scratch.m23 = x.fstp32();          // 5C764A
        MultiplyMatrix3x3(reinterpret_cast<Matrix3x3Padded*>(&scratch),
                          reinterpret_cast<Matrix3x3Padded*>(cursor)); // 5C764D
        geometry_query_leaf(cursor, cursor); // 5C7657, EDX = queryArg

        // ---- position into the vertex --------------------------------------
        cursor->f30 = posX;               // 5C765C/5C7665 [ebx-0x18]
        cursor->f34 = posY;               // 5C765F/5C766B [ebx-0x14]
        cursor->f38 = posZ;               // 5C7662/5C766E [ebx-0x10]
        cursor->f3C = posW;               // 5C7668/5C7671 [ebx-0xc]

        // ---- colour lanes ---------------------------------------------------
        const VfxKernelVec3* vec = ctx->vec; // 5C7679/5C767C
        x.fld(params->f78);               // 5C7674
        x.fld1();                         // 5C7677
        x.fldst(0);                       // 5C767F
        x.fsubrp(2);                      // 5C7681 DE E2
        x.fld(rec->fBC);                  // 5C7683
        x.fmulp(2);                       // 5C7689
        x.fld(vec->x);                    // 5C768B [eax]
        x.fmulMem(params->f78);           // 5C768D
        x.faddp(2);                       // 5C7690
        x.fxch(1);                        // 5C7692 (missing from the lift)
        cursor->f40 = x.fstp32();          // 5C7694 [ebx-8]
        x.fld(params->f78);               // 5C7697
        x.fsubrSt0(1);                    // 5C769A D8 E9
        x.fmulMem(rec->fC0);              // 5C769C
        x.fld(vec->y);                    // 5C76A2 [eax+4]
        x.fmulMem(params->f78);           // 5C76A5
        x.faddp(1);                       // 5C76A8
        cursor->f44 = x.fstp32();          // 5C76AA [ebx-4]
        x.fld(params->f78);               // 5C76AD
        x.fsubrSt0(1);                    // 5C76B0 D8 E9
        x.fmulMem(rec->fC4);              // 5C76B2
        x.fld(vec->z);                    // 5C76B8 [eax+8]
        x.fmulMem(params->f78);           // 5C76BB
        x.faddp(1);                       // 5C76BE
        cursor->f48 = x.fstp32();          // 5C76C0 [ebx]

        // ---- fourth lane ----------------------------------------------------
        if (params->mode70 == 1) {        // 5C76C2/5C76C6
            x.fstp(0);                    // 5C76CC
            x.fld(params->f74);           // 5C76CE
            x.fldz();                     // 5C76D1
            x.fldst(0);                   // 5C76D3
            x.fucomp(2);                  // 5C76D5
            status = x.fnstsw();          // 5C76D7
            x.fstp(1);                    // 5C76D9
            if (test_parity(status, 0x44)) { // 5C76DE jp 5C7742
                x.fld(vec->w);            // 5C7745 [edx+0xc]
                x.fmulMem(rec->fC8);      // 5C7748
                x.fmulMem(params->f74);   // 5C774E
            } else {
                x.fld(rec->fC8);          // 5C76E0
            }
            x.fxch(1);                    // 5C76E6
        } else {
            x.fsubMem(params->f74);       // 5C7753
            x.fmulMem(rec->fC8);          // 5C7756
            x.fld(vec->w);                // 5C775C [eax+0xc]
            x.fmulMem(params->f74);       // 5C775F
            x.faddp(1);                   // 5C7762
            s10 = x.fstp32();             // 5C7764
            x.fld(s10);                   // 5C7767
            x.fldz();                     // 5C776A
        }
        x.fxch(1);                        // 5C76EB
        cursor->f4C = x.fstp32();          // 5C76ED [ebx+4]

        // ---- tail -----------------------------------------------------------
        x.fld(rec->fCC);                  // 5C76F4
        cursor->f50 = x.fstp32();          // 5C76FB [ebx+8]
        x.fld(rec->fD0);                  // 5C7701
        cursor->f54 = x.fstp32();          // 5C770A [ebx-0x58] after ebx += 0x64
        x.fld(rec->fD4);                  // 5C770D
        cursor->f58 = x.fstp32();          // 5C7713 [ebx-0x54]
        x.fld(rec->fD8);                  // 5C7716
        cursor->f5C = x.fstp32();          // 5C771C [ebx-0x50]
        x.fild(rec->i14);                 // 5C771F
        x.fmulMem(g_vfxIntToFloat);       // 5C7722
        cursor->f60 = x.fstp32();          // 5C7728 [ebx-0x4c]
        ++cursor;                         // 5C76F0/5C76FE cursor bookkeeping
    }
    x.fstp(0);                            // 5C7734
    return cursor;                        // 5C7736
}
}
