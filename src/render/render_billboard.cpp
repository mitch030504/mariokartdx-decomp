// B12-render continuation 8: the particle billboard vertex builder
// 0x004C83A0 (0x2D-family billboard update, thiscall).
//
// The x87 chain is transcribed one instruction at a time through X87Stack
// (X87Stack.h) with the operand forms read from the PE disassembly of
// 0x004C83A0 - the lift's flat _fpN model gets the pop-form names and the
// merged stack slots wrong (e.g. it prints `fsubp st(2)` where the PE has
// `fsubrp %st,%st(2)`, and it drops the two `fxch %st(1)` at 4C8444/4C84C3).
// The stack is carried across the whole body; after the +0x08 block it is
// path-dependent, which the facsimile reproduces exactly.
#include <cstdint>
#include "mkdx/render/Billboard.h"
#include "mkdx/render/X87Stack.h"
namespace render {
double g_inv2pow32; // 0x00A17A78 = 2.3283064365386963e-10
float g_2pow32;     // 0x00A17688 = 4294967296.0
// In-batch/out-of-batch callees (tools/externals.tsv, notes/call_named.tsv).
QuadFloats* render_object_helper_004D4490(void* record, float value); // 0x004D4490
float vfx_curve_eval(void* curve, float time);                        // 0x004C3FD0
void vec3_normalize(float* v);                                        // 0x004BE280
// One xorshift step of the 4-word state (inlined twice in the guest).
static void AdvanceRandomWord(BillboardRandomState* rng)
{
    std::uint32_t s0 = rng->s0;
    std::uint32_t h = (s0 << 11) ^ s0;
    rng->s0 = rng->s1;
    rng->s1 = rng->s2;
    std::uint32_t s3 = rng->s3;
    std::uint32_t e = (s3 >> 11) ^ h;
    e = (e >> 8) ^ s3 ^ h;
    rng->s2 = s3;
    rng->s3 = e;
}
// @lift 004C83A0
// @this esi
// @class render::BillboardVertex
// @extra 0x0 (f00 is written through [esi] with no +0xNN in the lift)
// @branches 12
// @indirect 0
// @cc custom (this in ECX moved to ESI at 004C83AD; source record at [ebp+8];
//      random state in EAX)
//
// Writes one billboard vertex: a scale/rotation pair derived from the source
// record's +0xA0 size and an inlined xorshift random, then the +0x1C and +0x0C
// blocks either copied from the record or fetched through the transform
// helper 0x004D4490, and finally two fixed w-rows (the +0x2C..+0x38 and
// +0x3C..+0x48 groups) that are zero except for the last lane's 1.0.
void BillboardVertex::Build(BillboardSource* src, BillboardRandomState* rng)
{
    X87Stack x;
    float scratchA = 0.0f;                        // [ebp+8]
    float scratchB = 0.0f;                        // [ebp-8]

    // ---- 4C83A3-4C83C9: w-rows from a zero and a one ----------------------
    x.fldz();                                    // 4C83A3
    f2C = x.fst32();                             // 4C83AF
    f30 = x.fst32();                             // 4C83B3
    f34 = x.fst32();                             // 4C83B6
    x.fld1();                                    // 4C83B9
    f38 = x.fst32();                             // 4C83BB
    f48 = x.fst32();                             // 4C83BE
    x.fxch(1);                                   // 4C83C1
    f3C = x.fst32();                             // 4C83C3
    f40 = x.fst32();                             // 4C83C6
    f44 = x.fst32();                             // 4C83C9

    x.fld(g_inv2pow32);                          // 4C83D0

    // ---- 4C83CC: mode 0 ---------------------------------------------------
    if (src->mode78 == 0) {                      // 4C83CC cmp [ebx+0x78],0; jne
        x.fxch(1);                               // 4C83D8
        f00 = x.fst32();                         // 4C83DA
        scratchA = src->fA0;                     // 4C83E0/E6
        scratchB = -src->fA0;                    // 4C83E9/EF/F1
        if (rng->enabled != 0) {                  // 4C83DC cmp [eax+0x10],0; je
            AdvanceRandomWord(rng);              // 4C83F6-41E
        }
        x.fld(scratchA);                         // 4C8421
        std::int32_t word = (std::int32_t)rng->s3; // 4C8424
        x.fld(scratchB);                         // 4C8427
        x.fldst(0);                              // 4C842A
        x.fsubrp(2);                             // 4C842C fsubrp st(2),st
        x.fild(word);                            // 4C842E
        if (word < 0)                            // 4C8431 test ecx,ecx; jns
            x.faddMem(g_2pow32);                 // 4C8435
        x.fmul(4);                               // 4C843B fmul st(4),st
        x.fmulp(2);                              // 4C843D
        x.faddp(1);                              // 4C843F
        f04 = x.fstp32();                        // 4C8441
        x.fxch(1);                               // 4C8444
    }

    // ---- 4C8446: mode 1 ---------------------------------------------------
    if (src->mode78 == 1) {                      // 4C844B cmp [ebx+0x78],1; jne
        x.fxch(1);                               // 4C8450
        f00 = x.fst32();                         // 4C8452
        scratchA = src->fA0;                     // 4C8458/45E
        scratchB = -src->fA0;                    // 4C8461/67/69
        if (rng->enabled != 0) {                  // 4C8454 cmp [eax+0x10],0; je
            AdvanceRandomWord(rng);              // 4C846E-496
        }
        x.fld(scratchA);                         // 4C849E
        std::int32_t word = (std::int32_t)rng->s3; // 4C84A1
        scratchA = (float)rng->s3;                // 4C84A7 mov [ebp+8],eax (bits)
        x.fld(scratchB);                         // 4C84A4
        x.fldst(0);                              // 4C84AA
        x.fsubrp(2);                             // 4C84AC
        x.fild(word);                            // 4C84AE fildl [ebp+8]
        if (word < 0)                            // 4C84B1 test eax,eax; jns
            x.faddMem(g_2pow32);                 // 4C84B5
        x.fmulp(4);                              // 4C84BB
        x.fxch(1);                               // 4C84BD
        x.fmulp(3);                              // 4C84BF
        x.faddp(2);                              // 4C84C1
        x.fxch(1);                               // 4C84C3
        f04 = x.fstp32();                        // 4C84C5
    } else {
        x.fstp(0);                               // 4C84CA fstp st(0)
    }

    // ---- 4C84CC: +0x08 ----------------------------------------------------
    if (src->type90 == 1) {                      // 4C84CC cmp [ebx+0x90],edi(1)
        x.fld(src->f94);                         // 4C84D4
        f08 = x.fstp32();                        // 4C84DA
    }
    if (src->type90 == 2) {                      // 4C84DD cmp [ebx+0x90],2
        x.fstp(1);                               // 4C84E6
        float arg = x.fstp32();                  // 4C84EF
        float curve = vfx_curve_eval(&src->curve98, arg); // 4C84F2
        x.fld(curve);                            // returned in st(0)
        f08 = x.fstp32();                        // 4C84F7
        x.fld1();                                // 4C84FA
        x.fldz();                                // 4C84FC
    }

    // ---- 4C84FE: +0x1C block ----------------------------------------------
    f1C = x.fst32();                             // 4C84FE
    f20 = x.fst32();                             // 4C8501
    f24 = x.fst32();                             // 4C8504
    x.fxch(1);                                   // 4C8507
    f28 = x.fstp32();                            // 4C8509
    if (src->sel40 == 0) {                       // 4C850C cmp [ebx+0x40],0
        f1C = src->f44;                          // 4C8512/515
        f20 = src->f48;                          // 4C8518/51B
        f24 = src->f4C;                          // 4C851E/521
        f28 = src->f50;                          // 4C8524/527
    }
    if (src->sel40 == 1) {                       // 4C852A cmp [ebx+0x40],edi(1)
        float arg = x.fstp32();                  // 4C852F push ecx; 4C8533 fstps
        QuadFloats* q = render_object_helper_004D4490(&src->v54, arg); // 4C8539
        f1C = q->v0;                             // 4C8540/542
        f20 = q->v1;                             // 4C8545/548
        f24 = q->v2;                             // 4C854B/54E
        f28 = q->v3;                             // 4C8551/554
        x.fldz();                                // 4C853E
    }

    // ---- 4C855C: +0x0C block ----------------------------------------------
    if (src->sel5C == 0) {                       // 4C855C cmp [ebx+0x5c],0
        f0C = src->f60;                          // 4C8562/565
        f10 = src->f64;                          // 4C8568/56B
        f14 = src->f68;                          // 4C856E/571
        f18 = src->f6C;                          // 4C8574/577
    }
    if (src->sel5C == 1) {                       // 4C857A cmp [ebx+0x5c],edi(1)
        float arg = x.fstp32();                  // 4C857F push ecx; 4C8583 fstps
        QuadFloats* q = render_object_helper_004D4490(&src->v70, arg); // 4C8589
        f0C = q->v0;                             // 4C858E/590
        f10 = q->v1;                             // 4C8593/596
        f14 = q->v2;                             // 4C8599/59C
        f18 = q->v3;                             // 4C859F/5A2
        vec3_normalize(&f0C);                    // 4C85A5 esi+=0xC; 4C85A8 call
        return;                                  // 4C85AD epilogue
    }
    x.fstp(0);                                   // 4C85B7
    vec3_normalize(&f0C);                        // 4C85B4 esi+=0xC; 4C85B9 call
}
}
