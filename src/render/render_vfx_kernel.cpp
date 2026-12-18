// B12-render continuation 8: the per-type VFX update kernel 0x005CAAB0.
//
// One pass over `count` indexed 0x134-byte records, emitting one 0x64-byte
// vertex per record: constant lanes filled from the persistent x87 zero,
// three orientation rotations (matrix helpers 0x00898F90/0x00899040/
// 0x008990F0 applied only when the record angle is nonzero), a geometry
// commit through 0x00899460, translation accumulation, a two-endpoint blend
// and a tail of record floats.
//
// The x87 chain is transcribed one instruction at a time through X87Stack
// (X87Stack.h) with the operand forms read from the PE disassembly of
// 0x005CAAB0.  The stack is carried ACROSS loop iterations and across the
// calls (the guest keeps a zero and leftovers in the register file), which
// is exactly what the facsimile models; comments mark where a value identity
// is not established.
#include <cstdint>
#include "mkdx/render/VfxKernel.h"
#include "mkdx/render/X87Stack.h"
namespace render {
double g_vfxIntToFloat; // 0x00A178F8
// In-batch rotation helpers (MAPPING.tsv; 0x00898F90/0x00899040/0x008990F0).
void RotateMatrixColumns12(float angle);
void RotateMatrixColumns02(float angle);
void RotateMatrixColumns01(float angle);
// Out-of-batch geometry helper, 0x00899460 (tools/externals.tsv).  Its
// argument convention is not established: the guest pushes the output cursor
// twice and loads EDX with the record's +0x00 word just before the call.
void geometry_query_leaf(void* a, void* b);
// @lift 005CAAB0
// @this eax
// @class render::VfxKernelContext
// @delegated 0x0 0x4 0x8 0xC (EAX is reloaded from [this+0x38] before these; they
//        are the pointed VfxKernelVec3's x/y/z and the +0xC read of the same
//        object in the mode-1 path)
// @branches 7
// @indirect 0
// @cc custom (output cursor in EAX, five stack arguments, ret 0x14)
//
// Returns the past-the-end output cursor, or the input cursor when count <= 0.
void* BuildVfxTypeGeometry(VfxKernelVertex* out, VfxTypeUpdateRecord* records,
                           int count, int* indices, VfxKernelContext* ctx,
                           VfxKernelParams* params)
{
    X87Stack x;
    float scratch8 = 0.0f;                          // [ebp-8]
    float scratchC = 0.0f;                          // [ebp-0xC]
    float scratch10 = 0.0f;                         // [ebp-0x10]

    if (count <= 0)                                // 5CAAB6 cmp [ebp+0xc],0; jle
        return out;

    x.fldz();                                      // 5CAAD1 (persists in the loop)
    int i = 0;                                     // [ebp-4]
    VfxKernelVertex* cursor = out;                 // esi = eax
    for (;;) {
        VfxTypeUpdateRecord* rec =
            (VfxTypeUpdateRecord*)((uint8_t*)records + indices[i] * 0x134); // 5CAAE2-EB

        // ---- 5CAAEE-5CAB28: constant lanes from the persistent zero -------
        x.fld(rec->f2C);                           // 5CAAEE
        scratch8 = x.fstp32();                     // 5CAAF3
        std::uint32_t recordWord = rec->p00;       // 5CAAF1 -> [ebp-0x10]
        x.fld(rec->f30);                           // 5CAAF9
        scratchC = x.fstp32();                     // 5CAAFC
        x.fld(rec->f28);                           // 5CAAFF
        cursor->f00 = x.fstp32();                  // 5CAB02
        cursor->f04 = x.fst32();                   // 5CAB04
        cursor->f08 = x.fst32();                   // 5CAB07
        cursor->f0C = x.fst32();                   // 5CAB0A
        cursor->f10 = x.fst32();                   // 5CAB0D
        x.fld(scratch8);                           // 5CAB10
        cursor->f14 = x.fstp32();                  // 5CAB13
        cursor->f18 = x.fst32();                   // 5CAB16
        cursor->f1C = x.fst32();                   // 5CAB19
        cursor->f20 = x.fst32();                   // 5CAB1C
        cursor->f24 = x.fst32();                   // 5CAB1F
        x.fld(scratchC);                           // 5CAB22
        cursor->f28 = x.fstp32();                  // 5CAB25
        cursor->f2C = x.fst32();                   // 5CAB28

        // ---- 5CAB2B: rotation 1 (record +0x58) -----------------------------
        scratchC = rec->f58;                      // 5CAB2B
        x.fld(scratchC);                          // 5CAB31
        x.fldst(0);                               // 5CAB34
        x.fldst(2);                               // 5CAB36
        x.fucompp();                              // 5CAB38
        std::uint32_t ax = x.fnstsw();             // 5CAB3A
        if (!even_parity((ax >> 8) & 0x44u)) {     // 5CAB3C test ah,0x44; jnp
            x.fstp(0);                            // 5CAB50
        } else {
            x.fstp(1);                            // 5CAB42
            float arg = x.fstp32();                // 5CAB44
            RotateMatrixColumns12(arg);           // 5CAB47
            x.fldz();                             // 5CAB4C
        }

        // ---- 5CAB52: rotation 2 (record +0x5C) -----------------------------
        scratchC = rec->f5C;                      // 5CAB52
        x.fld(scratchC);                          // 5CAB58
        x.fldst(0);                               // 5CAB5B
        x.fldst(2);                               // 5CAB5D
        x.fucompp();                              // 5CAB5F
        ax = x.fnstsw();                          // 5CAB61
        if (!even_parity((ax >> 8) & 0x44u)) {     // 5CAB63 test ah,0x44; jnp
            x.fstp(0);                            // 5CAB77
        } else {
            x.fstp(1);                            // 5CAB69
            float arg = x.fstp32();                // 5CAB6B
            RotateMatrixColumns02(arg);           // 5CAB6E
            x.fldz();                             // 5CAB73
        }

        // ---- 5CAB79: rotation 3 (record +0x60) -----------------------------
        scratchC = rec->f60;                      // 5CAB79
        x.fld(scratchC);                          // 5CAB7F
        x.fldst(0);                               // 5CAB82
        x.fucomp(2);                              // 5CAB84
        ax = x.fnstsw();                          // 5CAB86
        x.fstp(1);                                // 5CAB88
        if (!even_parity((ax >> 8) & 0x44u)) {     // 5CAB8A test ah,0x44; jnp
            x.fstp(0);                            // 5CAB9A
        } else {
            float arg = x.fstp32();                // 5CAB90
            RotateMatrixColumns01(arg);           // 5CAB93
        }

        // ---- 5CAB9C: geometry commit --------------------------------------
        x.fld(rec->f8C);                          // 5CAB9C
        scratchC = x.fstp32();                    // 5CABA5
        x.fld(rec->f90);                          // 5CABA9
        scratch8 = x.fstp32();                    // 5CABB0
        x.fld(rec->f88);                          // 5CABB3
        cursor->f30 = x.fstp32();                  // 5CABB9
        x.fld(scratchC);                          // 5CABBC
        cursor->f34 = x.fstp32();                  // 5CABBF
        x.fld(scratch8);                          // 5CABC2
        cursor->f38 = x.fstp32();                  // 5CABC5
        x.fld1();                                 // 5CABC8
        cursor->f3C = x.fstp32();                  // 5CABCA
        (void)recordWord;                         // EDX argument of the call below
        geometry_query_leaf(cursor, cursor);      // 5CABCD

        // ---- 5CABD2: translation accumulation ------------------------------
        x.fld(rec->f120);                         // 5CABD2
        scratch10 = x.fstp32();                   // 5CABD8
        x.fld(rec->f124);                         // 5CABDE
        scratchC = x.fstp32();                    // 5CABE7
        x.fld(cursor->f30);                       // 5CABEA
        x.faddMem(rec->f11C);                     // 5CABED
        cursor->f30 = x.fstp32();                  // 5CABF3
        x.fld(cursor->f34);                       // 5CABF6
        x.faddMem(scratch10);                     // 5CABF9
        cursor->f34 = x.fstp32();                  // 5CABFC
        x.fld(cursor->f38);                       // 5CABFF
        x.faddMem(scratchC);                      // 5CAC02
        cursor->f38 = x.fstp32();                  // 5CAC05
        x.fld1();                                 // 5CAC08
        cursor->f3C = x.fstp32();                  // 5CAC0A

        // ---- 5CAC0D: two-endpoint blend ------------------------------------
        x.fld(params->f78);                       // 5CAC0D
        x.fld1();                                 // 5CAC10
        x.fldst(0);                               // 5CAC12
        x.fsubp(2);                               // 5CAC14 fsubp st(2),st
        x.fld(rec->fBC);                          // 5CAC16
        x.fmulp(2);                               // 5CAC1C
        x.fld(ctx->vec->x);                       // 5CAC1E
        x.fmulMem(params->f78);                   // 5CAC20
        x.faddp(2);                               // 5CAC23
        x.fxch(1);                                // 5CAC25
        cursor->f40 = x.fstp32();                  // 5CAC27
        x.fld(params->f78);                       // 5CAC2A
        x.fsubr(1);                               // 5CAC2D fsubr st(1),st
        x.fmulMem(rec->fC0);                      // 5CAC2F
        x.fld(ctx->vec->y);                       // 5CAC35
        x.fmulMem(params->f78);                   // 5CAC38
        x.faddp(1);                               // 5CAC3B
        cursor->f44 = x.fstp32();                  // 5CAC3D
        x.fld(params->f78);                       // 5CAC40
        x.fsubr(1);                               // 5CAC43
        x.fmulMem(rec->fC4);                      // 5CAC45
        x.fld(ctx->vec->z);                       // 5CAC4B
        x.fmulMem(params->f78);                   // 5CAC4E
        x.faddp(1);                               // 5CAC51
        cursor->f48 = x.fstp32();                  // 5CAC53

        // ---- 5CAC55: mode-dependent scale ----------------------------------
        if (params->mode70 == 1) {                // 5CAC55 cmp [ecx+0x70],1; jne
            x.fstp(0);                            // 5CAC5F
            x.fld(params->f74);                   // 5CAC61
            x.fldz();                             // 5CAC64
            x.fldst(0);                           // 5CAC66
            x.fucomp(2);                          // 5CAC68
            ax = x.fnstsw();                      // 5CAC6A
            x.fstp(1);                            // 5CAC6C
            x.fld(rec->fC8);                      // 5CAC6E
            if (even_parity((ax >> 8) & 0x44u)) {  // 5CAC74 test ah,0x44; jnp
                x.fmulMem(ctx->vec->x);           // 5CAC7F
                x.fmulMem(params->f74);           // 5CAC82
            }
            x.fxch(1);                            // 5CAC85
        } else {
            x.fsubMem(params->f74);               // 5CACDF
            x.fmulMem(rec->fC8);                  // 5CACE8
            x.fld(ctx->vec->x);                   // 5CACEE
            x.fmulMem(params->f74);               // 5CACF1
            x.faddp(1);                           // 5CACF4
            scratch10 = x.fstp32();               // 5CACF6
            x.fld(scratch10);                     // 5CACF9
            x.fldz();                             // 5CACFC
        }

        // ---- 5CAC87: tail ---------------------------------------------------
        x.fxch(1);                                // 5CAC8A
        cursor->f4C = x.fstp32();                  // 5CAC8C
        x.fld(rec->fCC);                          // 5CAC90
        cursor->f50 = x.fstp32();                  // 5CAC99
        x.fld(rec->fD0);                          // 5CAC9F
        cursor->f54 = x.fstp32();                  // 5CACA8
        x.fld(rec->fD4);                          // 5CACAB
        cursor->f58 = x.fstp32();                  // 5CACB1
        x.fld(rec->fD8);                          // 5CACB4
        cursor->f5C = x.fstp32();                  // 5CACBA
        x.fild(rec->i14);                         // 5CACBD
        x.fmulMem(g_vfxIntToFloat);               // 5CACC0 fmull [0xA178F8]
        cursor->f60 = x.fstp32();                  // 5CACC6

        ++i;                                      // 5CAC8F/5CACA5
        ++cursor;                                 // 5CAC96 esi += 0x64
        if (i < count)                            // 5CACC9 cmp eax,[ebp+0xc]; jl
            continue;
        x.fstp(0);                                // 5CACD2
        return cursor;                            // 5CACD4 eax = esi
    }
}
}
