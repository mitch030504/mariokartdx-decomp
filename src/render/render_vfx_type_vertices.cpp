// B12-render continuation 10: the per-type VFX vertex builder 0x005CA7D0.
//
// One pass over `count` indexed 0x134-byte records: a 0x64-byte output record
// per record is filled with the record's scale/translation lanes, one matrix
// transform (record +0x00 is a 4x4 matrix, +0x04 a 3-float source), a
// 3-rotation helper applied only when a record angle is nonzero, a geometry
// commit (0x00899460), a four-lane blend against the context vector and the
// record's +0xBC..+0xC8 tail.
//
// The x87 chain is transcribed one instruction at a time through X87Stack
// (X87Stack.h) with the operand forms read from the PE disassembly of
// 0x005CA7D0. One zero is kept on the x87 stack across the whole loop (the
// constant lanes are copies of it); the lift's flat _fpN model hides the
// `fxch st(1)` at 0x5CA9DA and the two at 0x5CAA33/0x5CAA38.
#include <cstdint>
#include "mkdx/render/SceneState.h"
#include "mkdx/render/VfxKernel.h"
#include "mkdx/render/X87Stack.h"
namespace render {
// In-batch helpers (MAPPING.tsv).
void RotateMatrixColumns01(float angle);                    // 0x008990F0
void MultiplyMatrix3x3(const Matrix3x3Padded* self, Matrix3x3Padded* inout); // 0x008992E0
// Out-of-batch geometry helper (tools/externals.tsv). The guest passes the
// output cursor twice on the stack and a third pointer in EDX.
void geometry_query_leaf(void* eaxArg, void* stackArg, void* edxArg); // 0x00899460
// Column-major 4x4 float matrix read through ECX (record +0x00).
// Local column-major view; render::Matrix4f in SceneState.h has named fields.
struct Matrix4fCols {
    float m[4][4];
};
// 3x4 float matrix written at [ebp-0x68]: rows (p0,0,0,0) (0,p1,0,0)
// (0,0,p2,0). MultiplyMatrix3x3 reads its 3x3 part.
struct Matrix3x4 {
    float m[3][4];
};
// The PF of `test ah, mask` after fnstsw, as jp/jnp read it.
static bool test_parity(std::uint32_t status, std::uint32_t mask)
{
    return even_parity((status >> 8) & mask);
}
// @lift 005CA7D0
// @this edi
// @class render::VfxTypeUpdateRecord
// @extra 0x0 0x14 0x58 0x5C   (0x0/no-displacement and 0x14/`fild` are not counted by the checker; 0x58/0x5C are the vertex fields cursor->f58/f5C, not record reads)
// @branches 5
// @indirect 0
// @cc custom (output cursor [ebp+0x1C] returned in EAX; EAX on entry is a
//      geometry argument advanced by 8 and passed in EDX to 0x00899460;
//      ret 0x18 - records [ebp+8], count [ebp+0xC], indices [ebp+0x10],
//      context [ebp+0x14], params [ebp+0x18], cursor [ebp+0x1C])
//
// Returns the past-the-end cursor, or the input cursor when count <= 0.
void* BuildVfxTypeVertices(VfxTypeUpdateRecord* records, int count,
                           const int* indices, VfxKernelContext* ctx,
                           VfxKernelParams* params, VfxKernelVertex* verts,
                           void* geometryArg)
{
    X87Stack x;
    float scratch4 = 0.0f;   // [ebp-4]  record +0x2C
    float scratch8 = 0.0f;   // [ebp-8]  record +0x30 / +0x60
    float scratchC = 0.0f;   // [ebp-0xC] record +0x00 (matrix pointer)
    float scratch10 = 0.0f;  // [ebp-0x10] record +0x04 (float pointer) / blend

    if (count <= 0)                              // 5CA7D6/5CA7E9 jle
        return verts;

    x.fldz();                                    // 5CA7EF (kept across the loop)
    void* geometryArg8 = (void*)((std::uint8_t*)geometryArg + 8); // 5CA7F1/5CA7F4
    VfxKernelVertex* cursor = verts;              // esi = [ebp+0x1c]
    for (int i = 0; i < count; ++i) {             // 5CAA77/5CAA7A jl
        VfxTypeUpdateRecord* rec = (VfxTypeUpdateRecord*)(
            (std::uint8_t*)records + indices[i] * 0x134); // 5CA800-5CA809

        // ---- 5CA80C-5CA84C: constant lanes from the persistent zero --------
        x.fld(rec->f2C);                         // 5CA80C
        scratch4 = x.fstp32();                   // 5CA814
        x.fld(rec->f30);                         // 5CA817
        scratch8 = x.fstp32();                   // 5CA81D
        scratchC = (float)rec->p00;              // 5CA820
        scratch10 = (float)rec->p04;             // 5CA81A
        x.fld(rec->f28);                         // 5CA823
        cursor->f00 = x.fstp32();                // 5CA826
        cursor->f04 = x.fst32();                 // 5CA828
        cursor->f08 = x.fst32();                 // 5CA82B
        cursor->f0C = x.fst32();                 // 5CA82E
        cursor->f10 = x.fst32();                 // 5CA831
        x.fld(scratch4);                         // 5CA834
        cursor->f14 = x.fstp32();                // 5CA837
        cursor->f18 = x.fst32();                 // 5CA83A
        cursor->f1C = x.fst32();                 // 5CA83D
        cursor->f20 = x.fst32();                 // 5CA840
        cursor->f24 = x.fst32();                 // 5CA843
        x.fld(scratch8);                         // 5CA846
        cursor->f28 = x.fstp32();                // 5CA849
        cursor->f2C = x.fst32();                 // 5CA84C

        // ---- 5CA84F-5CA878: rotation applied only for a nonzero angle -----
        x.fld(rec->f60);                         // 5CA84F
        scratch8 = x.fstp32();                   // 5CA852
        x.fld(scratch8);                         // 5CA855
        x.fldst(0);                              // 5CA858
        x.fldst(2);                              // 5CA85A (the persistent zero)
        x.fucompp();                             // 5CA85C
        std::uint32_t status = x.fnstsw();        // 5CA85E
        if (!test_parity(status, 0x44)) {         // 5CA860/5CA863 jnp 5CA87A
            x.fstp(0);                           // 5CA87A
        } else {
            x.fstp(1);                           // 5CA866
            float angle = x.fstp32();             // 5CA868
            RotateMatrixColumns01(angle);         // 5CA86B
            x.fldz();                            // 5CA870
        }

        // ---- 5CA87C-5CA901: matrix * record +0x88 block --------------------
        const Matrix4fCols* m = (const Matrix4fCols*)(std::uintptr_t)scratchC; // 5CA872
        x.fld(m->m[1][0]);                       // 5CA87C fld [ecx+0x10]
        x.fmulMem(rec->f8C);                     // 5CA881
        x.fld(rec->f88);                         // 5CA887
        x.fmulMem(m->m[0][0]);                   // 5CA88D fmul [ecx]
        x.faddp(1);                              // 5CA88F
        x.fld(m->m[2][0]);                       // 5CA891
        x.fmulMem(rec->f90);                     // 5CA894
        x.faddp(1);                              // 5CA89A
        x.fld(m->m[3][0]);                       // 5CA89C
        x.fmulMem(rec->f94);                     // 5CA89F
        x.faddp(1);                              // 5CA8A5
        float posX = x.fstp32();                 // 5CA8A7 [ebp-0x24]
        x.fld(m->m[1][1]);                       // 5CA8AA
        x.fmulMem(rec->f8C);                     // 5CA8AD
        x.fld(rec->f88);                         // 5CA8B3
        x.fmulMem(m->m[0][1]);                   // 5CA8B6
        x.faddp(1);                              // 5CA8BC
        x.fld(m->m[2][1]);                       // 5CA8BE
        x.fmulMem(rec->f90);                     // 5CA8C1
        x.faddp(1);                              // 5CA8C7
        x.fld(m->m[3][1]);                       // 5CA8C9
        x.fmulMem(rec->f94);                     // 5CA8CC
        x.faddp(1);                              // 5CA8D2
        float posY = x.fstp32();                 // 5CA8D4 [ebp-0x20]
        x.fld(m->m[1][2]);                       // 5CA8D7
        x.fmulMem(rec->f8C);                     // 5CA8DA
        x.fld(rec->f88);                         // 5CA8E0
        x.fmulMem(m->m[0][2]);                   // 5CA8E3
        x.faddp(1);                              // 5CA8E9
        x.fld(m->m[2][2]);                       // 5CA8EB
        x.fmulMem(rec->f90);                     // 5CA8EE
        x.faddp(1);                              // 5CA8F4
        x.fld(m->m[3][2]);                       // 5CA8F6
        x.fmulMem(rec->f94);                     // 5CA8F9
        x.faddp(1);                              // 5CA8FF
        float posZ = x.fstp32();                 // 5CA901 [ebp-0x1c]
        x.fld(m->m[1][3]);                       // 5CA904
        x.fmulMem(rec->f8C);                     // 5CA907
        x.fld(rec->f88);                         // 5CA90D
        x.fmulMem(m->m[0][3]);                   // 5CA910
        x.faddp(1);                              // 5CA916
        x.fld(m->m[2][3]);                       // 5CA918
        x.fmulMem(rec->f90);                     // 5CA91B
        x.faddp(1);                              // 5CA921
        x.fld(m->m[3][3]);                       // 5CA923
        x.fmulMem(rec->f94);                     // 5CA929
        x.faddp(1);                              // 5CA92F
        float posW = x.fstp32();                 // 5CA931 [ebp-0x18]

        // ---- 5CA934-5CA955: translation -----------------------------------
        x.fld(rec->f11C);                        // 5CA934
        x.faddMem(posX);                         // 5CA93A
        posX = x.fstp32();                       // 5CA93D
        x.fld(rec->f120);                        // 5CA940
        x.faddMem(posY);                         // 5CA946
        posY = x.fstp32();                       // 5CA949
        x.fld(rec->f124);                        // 5CA94C
        x.faddMem(posZ);                         // 5CA952
        posZ = x.fstp32();                       // 5CA955

        // ---- 5CA958-5CA98F: (0,0,0,1) quad and the 3x4 scale matrix --------
        x.fst(0);                                // 5CA958 (persistent zero)
        x.fst(0);                                // 5CA95B
        x.fst(0);                                // 5CA95E
        x.fld1();                                // 5CA961
        x.fstp32();                              // 5CA963 (quad w, never read)
        const float* scaleSrc = (const float*)(std::uintptr_t)scratch10; // 5CA966 edx
        Matrix3x4 scale;
        x.fld(scaleSrc[0]);                      // 5CA966
        scale.m[0][0] = x.fstp32();               // 5CA968
        scale.m[0][1] = x.fst32();                // 5CA96B
        scale.m[0][2] = x.fst32();                // 5CA96E
        scale.m[0][3] = x.fst32();                // 5CA971
        scale.m[1][0] = x.fst32();                // 5CA974
        x.fld(scaleSrc[1]);                      // 5CA977
        scale.m[1][1] = x.fstp32();               // 5CA97A
        scale.m[1][2] = x.fst32();                // 5CA97D
        scale.m[1][3] = x.fst32();                // 5CA980
        scale.m[2][0] = x.fst32();                // 5CA983
        scale.m[2][1] = x.fst32();                // 5CA986
        x.fld(scaleSrc[2]);                      // 5CA989
        scale.m[2][2] = x.fstp32();               // 5CA98C
        scale.m[2][3] = x.fstp32();               // 5CA98F (persistent zero drained)

        // ---- 5CA992-5CA99C: scale the cursor matrix and commit geometry ---
        MultiplyMatrix3x3(reinterpret_cast<Matrix3x3Padded*>(&scale),
                          reinterpret_cast<Matrix3x3Padded*>(cursor)); // 5CA992
        geometry_query_leaf(cursor, cursor, geometryArg8); // 5CA99C (EDX = arg+8)

        // ---- 5CA9A1-5CA9BC: position and w into the cursor ----------------
        cursor->f30 = posX;                      // 5CA9AA
        cursor->f34 = posY;                      // 5CA9B0
        cursor->f38 = posZ;                      // 5CA9B6
        cursor->f3C = posW;                      // 5CA9BC

        // ---- 5CA9BF-5CAA08: four blend lanes ------------------------------
        VfxKernelVec3* vec = ctx->vec;            // 5CA9C4 eax = [edx+0x38]
        x.fld(params->f78);                      // 5CA9BF
        x.fld1();                                // 5CA9C2
        x.fldst(0);                              // 5CA9C7
        x.fsubrp(2);                             // 5CA9C9 st(2) = st(0) - st(2)
        x.fld(rec->fBC);                         // 5CA9CB
        x.fmulp(2);                              // 5CA9D1
        x.fld(vec->x);                          // 5CA9D3
        x.fmulMem(params->f78);                  // 5CA9D5
        x.faddp(2);                              // 5CA9D8
        x.fxch(1);                               // 5CA9DA (missing from the lift)
        cursor->f40 = x.fstp32();                // 5CA9DC
        x.fld(params->f78);                      // 5CA9DF
        x.fsubrSt0(1);                           // 5CA9E2 fsubr st(1)  (D8 E9)
        x.fmulMem(rec->fC0);                     // 5CA9E4
        x.fld(vec->y);                          // 5CA9EA
        x.fmulMem(params->f78);                  // 5CA9ED
        x.faddp(1);                              // 5CA9F0
        cursor->f44 = x.fstp32();                // 5CA9F2
        x.fld(params->f78);                      // 5CA9F5
        x.fsubrSt0(1);                           // 5CA9F8
        x.fmulMem(rec->fC4);                     // 5CA9FA
        x.fld(vec->z);                          // 5CAA00
        x.fmulMem(params->f78);                  // 5CAA03
        x.faddp(1);                              // 5CAA06
        cursor->f48 = x.fstp32();                // 5CAA08
        if (params->mode70 == 1) {               // 5CAA0A
            x.fstp(0);                           // 5CAA10
            x.fld(params->f74);                  // 5CAA12
            x.fldz();                            // 5CAA15
            x.fldst(0);                          // 5CAA17
            x.fucomp(2);                         // 5CAA19
            status = x.fnstsw();                 // 5CAA1B
            x.fstp(1);                           // 5CAA1D
            x.fld(rec->fC8);                     // 5CAA1F
            if (!test_parity(status, 0x44)) {      // 5CAA25/28 jnp 5CAA33
                x.fmulMem(vec->w);               // 5CAA2D (edx = ctx->vec)
                x.fmulMem(params->f74);          // 5CAA30
            }
            x.fxch(1);                           // 5CAA33
            x.fxch(1);                           // 5CAA38
            cursor->f4C = x.fstp32();             // 5CAA3A
        } else {
            x.fsubMem(params->f74);              // 5CAA8D st(0) = 1 - f74
            x.fmulMem(rec->fC8);                 // 5CAA90
            x.fld(vec->w);                      // 5CAA96 fld [eax+0xc]
            x.fmulMem(params->f74);              // 5CAA99
            x.faddp(1);                          // 5CAA9C
            scratch10 = x.fstp32();              // 5CAA9E
            x.fld(scratch10);                    // 5CAAA1
            x.fldz();                            // 5CAAA4
            x.fxch(1);                           // 5CAA35
            cursor->f4C = x.fstp32();             // 5CAA3A
        }

        // ---- tail lanes (record fields) ------------------------------------
        x.fld(rec->fCC);                        // 5CAA3E
        cursor->f50 = x.fstp32();                // 5CAA47
        x.fld(rec->fD0);                        // 5CAA4D
        cursor->f54 = x.fstp32();                // 5CAA56
        x.fld(rec->fD4);                        // 5CAA59
        cursor->f58 = x.fstp32();                // 5CAA5F
        x.fld(rec->fD8);                        // 5CAA62
        cursor->f5C = x.fstp32();                // 5CAA68
        x.fild(rec->i14);                       // 5CAA6B
        x.fmulMem(g_vfxIntToFloat);             // 5CAA6E fmul qword [0xA178F8]
        cursor->f60 = x.fstp32();                // 5CAA74
        ++cursor;                                // 5CAA44/5CAA4A
    }
    x.fstp(0);                                   // 5CAA80
    return cursor;                               // 5CAA83 mov eax, esi
}
}
