// B12-render continuation 11: the per-type VFX vertex builder 0x005CAD00.
//
// One pass over `count` indexed 0x134-byte records: per record it fills a
// 0x64-byte output vertex from the record's +0x28/+0x2C/+0x30 lanes, applies
// the optional rotation (+0x60 through 0x008990F0), transforms the record's
// +0x88..+0x94 vector by the +0x00 matrix plus the +0x11C..+0x124 translation,
// scales the vertex by the +0x04 3-vector, builds a frame from the position and
// the context's +0x28 point (0x00899D20), inverts it (0x008998C0), multiplies
// it into the vertex, writes the position, and blends three colour lanes
// against the context vector. Returns the past-the-end cursor.
//
// The x87 chain is transcribed one instruction at a time through X87Stack
// (X87Stack.h) with every operand form read from the PE disassembly of
// 0x005CAD00. The lift's flat _fpN model hides the `fxch st(1)` at 0x5CAF67
// and the `fxch st(1)` pair at 0x5CAFCA/0x5CAFCF, and it models the D8 E9
// `fsubr` as if it were the DC form (it is `fsubrSt0`).
#include <cstdint>
#include "mkdx/render/SceneState.h"
#include "mkdx/render/VfxKernel.h"
#include "mkdx/render/X87Stack.h"
namespace render {
// In-batch helpers (MAPPING.tsv).
void RotateMatrixColumns01(float angle);                                  // 0x008990F0
void MultiplyMatrix3x3(const Matrix3x3Padded* self, Matrix3x3Padded* inout); // 0x008992E0
// In-batch helper reconstructed in this pass (render_vfx_frame_invert.cpp).
// Inverts the 4x4 matrix in EDX in place and returns it in EAX.
Matrix4f* InvertMatrix4x4(Matrix4f* matrix); // 0x008998C0
// Out-of-batch frame builder (tools/externals.tsv). Custom convention: the
// target position is in EAX, the output matrix in EDI, and two vector
// pointers are on the stack (eye first, then up).
void vfx_frame_from_two_vectors(const float* target, const float* eye,
                                const float* up, Matrix4f* out); // 0x00899D20
// Runtime bit 0x44 test after fnstsw, as jp/jnp read it.
static bool test_parity(std::uint32_t status, std::uint32_t mask)
{
    return even_parity((status >> 8) & mask);
}
// @lift 005CAD00
// @this ebx
// @class render::VfxTypeUpdateRecord
// @extra 0x0 0x14 0x58 0x5C   (0x0/no-displacement and 0x14/`fild` are not counted by the checker; 0x58/0x5C are the vertex fields cursor->f58/f5C, not record reads)
// @branches 5
// @indirect 0
// @cc custom (output cursor in EAX (`this`), returned in EAX; ret 0x14 -
//      records [ebp+8], count [ebp+0xC], indices [ebp+0x10], context
//      [ebp+0x14], params [ebp+0x18])
//
// The name is a variant label for the same observed role as 005CA7D0
// (BuildVfxTypeVertices): no RTTI name exists for the record or vertex types.
// EBX holds the source record for the whole body; EAX is the output cursor.
void* BuildVfxTypeVerticesB(VfxKernelVertex* out, VfxTypeUpdateRecord* records,
                            int count, const int* indices, VfxKernelContext* ctx,
                            VfxKernelParams* params)
{
    X87Stack x;
    // [ebp-0x38..-0x2C]: four floats handed to 0x00899D20; starts as (0,1,0,0).
    float up[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float scratch10 = 0.0f;  // [ebp-0x10] record +0x2C
    float scratch14 = 0.0f;  // [ebp-0x14] record +0x30 / +0x60
    float blend = 0.0f;      // [ebp-0x18] mode != 1 colour lane

    if (count <= 0)                          // 5CAD19 jle
        return out;

    x.fldz();                               // 5CAD1F (kept across the loop)
    up[0] = x.fst32();                       // 5CAD24
    x.fld1();                               // 5CAD2A
    up[1] = x.fstp32();                      // 5CAD2C
    up[2] = x.fst32();                       // 5CAD2F
    up[3] = x.fst32();                       // 5CAD32

    VfxKernelVertex* cursor = out;
    for (int i = 0; i < count; ++i) {        // 5CB011/5CB014 jl
        VfxTypeUpdateRecord* rec = (VfxTypeUpdateRecord*)(
            (std::uint8_t*)records + indices[i] * 0x134); // 5CAD40-5CAD49
        const Matrix4f* mat = (const Matrix4f*)(std::uintptr_t)rec->p00;   // edi
        const float* scaleSrc = (const float*)(std::uintptr_t)rec->p04;    // ecx

        // ---- record lanes into the vertex (persistent zero in st(0)) ------
        x.fld(rec->f2C);                    // 5CAD4C
        scratch10 = x.fstp32();             // 5CAD54
        x.fld(rec->f30);                    // 5CAD57
        scratch14 = x.fstp32();             // 5CAD5D
        x.fld(rec->f28);                    // 5CAD60
        cursor->f00 = x.fstp32();           // 5CAD63
        cursor->f04 = x.fst32();            // 5CAD65 (eax = cursor + 0x48)
        cursor->f08 = x.fst32();            // 5CAD68
        cursor->f0C = x.fst32();            // 5CAD6B
        cursor->f10 = x.fst32();            // 5CAD6E
        x.fld(scratch10);                  // 5CAD71
        cursor->f14 = x.fstp32();           // 5CAD74
        cursor->f18 = x.fst32();            // 5CAD77
        cursor->f1C = x.fst32();            // 5CAD7A
        cursor->f20 = x.fst32();            // 5CAD7D
        cursor->f24 = x.fst32();            // 5CAD80
        x.fld(scratch14);                  // 5CAD83
        cursor->f28 = x.fstp32();           // 5CAD86
        cursor->f2C = x.fst32();            // 5CAD89

        // ---- rotation applied only for a nonzero angle ---------------------
        x.fld(rec->f60);                   // 5CAD8C
        scratch14 = x.fstp32();             // 5CAD8F
        x.fld(scratch14);                  // 5CAD92
        x.fldst(0);                        // 5CAD95
        x.fldst(2);                        // 5CAD97 (the persistent zero)
        x.fucompp();                       // 5CAD99
        std::uint32_t status = x.fnstsw();  // 5CAD9B
        if (!test_parity(status, 0x44)) {   // 5CADA0 jnp 5CADB4
            x.fstp(0);                     // 5CADB4
        } else {
            x.fstp(1);                     // 5CADA3
            float angle = x.fstp32();       // 5CADA5 (replaces the pushed ecx)
            RotateMatrixColumns01(angle);  // 5CADA8
            x.fldz();                      // 5CADAD
        }

        // ---- matrix * record +0x88 block -----------------------------------
        x.fld(mat->m10);                // 5CADB6 fld [edi+0x10]
        x.fmulMem(rec->f8C);               // 5CADBB
        x.fld(rec->f88);                   // 5CADC1
        x.fmulMem(mat->m00);            // 5CADC7
        x.faddp(1);                        // 5CADC9
        x.fld(mat->m20);                // 5CADCB
        x.fmulMem(rec->f90);               // 5CADCE
        x.faddp(1);                        // 5CADD4
        x.fld(mat->m30);                // 5CADD6
        x.fmulMem(rec->f94);               // 5CADD9
        x.faddp(1);                        // 5CADDF
        float posX = x.fstp32();            // 5CADE1 [ebp-0x28]
        x.fld(mat->m11);                // 5CADE4
        x.fmulMem(rec->f8C);               // 5CADE7
        x.fld(rec->f88);                   // 5CADED
        x.fmulMem(mat->m01);            // 5CADF0
        x.faddp(1);                        // 5CADF6
        x.fld(mat->m21);                // 5CADF8
        x.fmulMem(rec->f90);               // 5CADFB
        x.faddp(1);                        // 5CAE01
        x.fld(mat->m31);                // 5CAE03
        x.fmulMem(rec->f94);               // 5CAE06
        x.faddp(1);                        // 5CAE0C
        float posY = x.fstp32();            // 5CAE0E [ebp-0x24]
        x.fld(mat->m12);                // 5CAE11
        x.fmulMem(rec->f8C);               // 5CAE14
        x.fld(rec->f88);                   // 5CAE1A
        x.fmulMem(mat->m02);            // 5CAE1D
        x.faddp(1);                        // 5CAE23
        x.fld(mat->m22);                // 5CAE25
        x.fmulMem(rec->f90);               // 5CAE28
        x.faddp(1);                        // 5CAE2E
        x.fld(mat->m32);                // 5CAE30
        x.fmulMem(rec->f94);               // 5CAE33
        x.faddp(1);                        // 5CAE39
        float posZ = x.fstp32();            // 5CAE3B [ebp-0x20]
        x.fld(mat->m13);                // 5CAE3E
        x.fmulMem(rec->f8C);               // 5CAE41
        x.fld(rec->f88);                   // 5CAE47
        x.fmulMem(mat->m03);            // 5CAE4A
        x.faddp(1);                        // 5CAE50
        x.fld(mat->m23);                // 5CAE52
        x.fmulMem(rec->f90);               // 5CAE55
        x.faddp(1);                        // 5CAE5B
        x.fld(mat->m33);                // 5CAE5D
        x.fmulMem(rec->f94);               // 5CAE60
        x.faddp(1);                        // 5CAE66
        float posW = x.fstp32();            // 5CAE68 [ebp-0x1C]

        // ---- translation ---------------------------------------------------
        x.fld(rec->f11C);                  // 5CAE6B
        x.faddMem(posX);                   // 5CAE71
        posX = x.fstp32();                 // 5CAE74
        x.fld(rec->f120);                  // 5CAE77
        x.faddMem(posY);                   // 5CAE7D
        posY = x.fstp32();                 // 5CAE80
        x.fld(rec->f124);                  // 5CAE83
        x.faddMem(posZ);                   // 5CAE89
        posZ = x.fstp32();                 // 5CAE8C

        // ---- scale 4x4 from the +0x04 3-vector, multiply into vertex ------
        Matrix4f scale;
        scale.m30 = x.fst32();          // 5CAE8F
        scale.m31 = x.fst32();          // 5CAE92
        scale.m32 = x.fst32();          // 5CAE95
        x.fld1();                          // 5CAE98
        scale.m33 = x.fstp32();         // 5CAE9A
        x.fld(scaleSrc[0]);                // 5CAE9D
        scale.m00 = x.fstp32();         // 5CAE9F
        scale.m01 = x.fst32();          // 5CAEA2
        scale.m02 = x.fst32();          // 5CAEA5
        scale.m03 = x.fst32();          // 5CAEA8
        scale.m10 = x.fst32();          // 5CAEAB
        x.fld(scaleSrc[1]);                // 5CAEAE
        scale.m11 = x.fstp32();         // 5CAEB1
        scale.m12 = x.fst32();          // 5CAEB4
        scale.m13 = x.fst32();          // 5CAEB7
        scale.m20 = x.fst32();          // 5CAEBA
        scale.m21 = x.fst32();          // 5CAEBD
        x.fld(scaleSrc[2]);                // 5CAEC0
        scale.m22 = x.fstp32();         // 5CAEC6
        scale.m23 = x.fstp32();         // 5CAEC9 (persistent zero drained)
        MultiplyMatrix3x3(reinterpret_cast<Matrix3x3Padded*>(&scale),
                          reinterpret_cast<Matrix3x3Padded*>(cursor)); // 5CAECC

        // ---- identity 4x4, then the frame built from position ------------
        Matrix4f frame;
        x.fld1();                          // 5CAED1
        frame.m00 = x.fst32();          // 5CAED3
        x.fldz();                          // 5CAED9
        frame.m01 = x.fst32();          // 5CAEDF
        frame.m02 = x.fst32();          // 5CAEE2
        frame.m03 = x.fst32();          // 5CAEE8
        frame.m10 = x.fst32();          // 5CAEEC
        frame.m12 = x.fst32();          // 5CAEF2
        frame.m13 = x.fst32();          // 5CAEF8
        frame.m20 = x.fst32();          // 5CAEFB
        frame.m21 = x.fst32();          // 5CAEFE
        frame.m23 = x.fst32();          // 5CAF01
        frame.m30 = x.fst32();          // 5CAF04
        frame.m31 = x.fst32();          // 5CAF07
        frame.m32 = x.fstp32();         // 5CAF0A
        frame.m11 = x.fst32();          // 5CAF0D
        frame.m22 = x.fst32();          // 5CAF10
        frame.m33 = x.fstp32();         // 5CAF13
        const float position[4] = {posX, posY, posZ, posW};
        vfx_frame_from_two_vectors(position,
                                   (const float*)((const std::uint8_t*)ctx + 0x28),
                                   up, &frame); // 5CAF16 (EAX = &position, EDI = &frame)
        InvertMatrix4x4(&frame);            // 5CAF1D (EDX = &frame; result in EAX)
        MultiplyMatrix3x3(reinterpret_cast<Matrix3x3Padded*>(&frame),
                          reinterpret_cast<Matrix3x3Padded*>(cursor)); // 5CAF26

        // ---- position and w into the vertex -------------------------------
        cursor->f30 = posX;                // 5CAF34
        cursor->f34 = posY;                // 5CAF3D
        cursor->f38 = posZ;                // 5CAF43
        cursor->f3C = posW;                // 5CAF49

        // ---- three colour lanes blended against the context vector --------
        VfxKernelVec3* vec = ctx->vec;      // 5CAF51 eax = [edi+0x38]
        x.fld(params->f78);                // 5CAF4C
        x.fld1();                          // 5CAF4F
        x.fldst(0);                        // 5CAF54
        x.fsubrp(2);                       // 5CAF56 st(2) = st(0) - st(2)
        x.fld(rec->fBC);                   // 5CAF58
        x.fmulp(2);                        // 5CAF5E
        x.fld(vec->x);                     // 5CAF60
        x.fmulMem(params->f78);            // 5CAF62
        x.faddp(2);                        // 5CAF65
        x.fxch(1);                         // 5CAF67 (missing from the lift)
        cursor->f40 = x.fstp32();           // 5CAF69
        x.fld(params->f78);                // 5CAF6F
        x.fsubrSt0(1);                     // 5CAF72 fsubr st(1)  (D8 E9)
        x.fmulMem(rec->fC0);              // 5CAF74
        x.fld(vec->y);                     // 5CAF7A
        x.fmulMem(params->f78);            // 5CAF7D
        x.faddp(1);                        // 5CAF80
        cursor->f44 = x.fstp32();           // 5CAF82
        x.fld(params->f78);                // 5CAF85
        x.fsubrSt0(1);                     // 5CAF8B
        x.fmulMem(rec->fC4);              // 5CAF8D
        x.fld(vec->z);                     // 5CAF93
        x.fmulMem(params->f78);            // 5CAF96
        x.faddp(1);                        // 5CAF99
        cursor->f48 = x.fstp32();           // 5CAF9B

        if (params->mode70 == 1) {          // 5CAF9D cmp / 5CAFA1 jne
            x.fstp(0);                     // 5CAFA7
            x.fld(params->f74);           // 5CAFA9
            x.fldz();                      // 5CAFAC
            x.fldst(0);                    // 5CAFAE
            x.fucomp(2);                   // 5CAFB0
            status = x.fnstsw();           // 5CAFB2
            x.fstp(1);                     // 5CAFB4
            x.fld(rec->fC8);              // 5CAFB6
            if (!test_parity(status, 0x44)) { // 5CAFBF jnp
                x.fmulMem(vec->w);        // 5CAFC4
                x.fmulMem(params->f74);   // 5CAFC7
            }
            x.fxch(1);                     // 5CAFCA
        } else {
            x.fsubMem(params->f74);        // 5CB027
            x.fmulMem(rec->fC8);          // 5CB02D
            x.fld(vec->w);                 // 5CB033
            x.fmulMem(params->f74);        // 5CB036
            x.faddp(1);                    // 5CB039
            blend = x.fstp32();            // 5CB03B
            x.fld(blend);                  // 5CB03E
            x.fldz();                      // 5CB041
        }
        x.fxch(1);                         // 5CAFCF
        cursor->f4C = x.fstp32();           // 5CAFD1

        // ---- tail lanes ----------------------------------------------------
        x.fld(rec->fCC);                   // 5CAFD5
        cursor->f50 = x.fstp32();           // 5CAFDE
        x.fld(rec->fD0);                   // 5CAFE4
        cursor->f54 = x.fstp32();           // 5CAFED
        x.fld(rec->fD4);                   // 5CAFF3
        cursor->f58 = x.fstp32();           // 5CAFF9
        x.fld(rec->fD8);                   // 5CAFFC
        cursor->f5C = x.fstp32();           // 5CB002
        x.fild(rec->i14);                  // 5CB005
        x.fmulMem(g_vfxIntToFloat);        // 5CB008
        cursor->f60 = x.fstp32();           // 5CB00E
        ++cursor;                          // 5CAFE1
    }
    x.fstp(0);                             // 5CB01A
    return cursor;                         // 5CB01C mov eax, esi
}
}
