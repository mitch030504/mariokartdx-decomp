// B12-render continuation 9: particle billboard update 0x005DAEE0.
//
// The x87 chain is transcribed through X87Stack (X87Stack.h) with every
// operand form read from the PE disassembly of 0x005DAEE0, never from the
// lift's flat _fpN comments (the lift gets pop forms and the merged stack
// slots wrong: e.g. at 0x5DAFF9 the PE has `fmulp st(3),st` followed by the
// `fxch st(1)` the lift does not print, and at 0x5DAF7B it is the non-popping
// `fmul st,st(3)` whose destination is st(0), not st(3)).
#include <cstdint>
#include "mkdx/render/Billboard.h"
#include "mkdx/render/X87Stack.h"
namespace render {
// In-batch/out-of-batch callees (tools/externals.tsv).
QuadFloats* render_object_helper_004D4490(void* record, float value); // 0x004D4490
float vfx_curve_eval(void* curve, float time);                        // 0x004C3FD0
void vec3_normalize(float* v);                                        // 0x004BE280
// One xorshift step of the 4-word state (inlined at 0x5DAF36 and 0x5DAFB1).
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
// @lift 005DAEE0
// @this ebx
// @class render::BillboardVertexOut
// @extra 0x0..0x2C (f00 is [ebx] with no +0xNN suffix; the +0x20..+0x2C row is
//        written through ESI = EBX+0x20)
// @branches 12
// @indirect 0
// @cc custom (output vertex at [ebp+8], type state at [ebp+0xc], random state
//      in EAX on entry; no this register, cdecl frame `ret`)
//
// Fills one 0x58-byte billboard vertex: two fixed rows, then the +0x50 angle
// (from the type state's +0xB8 amplitude and one inlined xorshift word,
// optionally through the +0x68 curve), then three rows selected by the type
// state's +0x8C / +0x70 / +0x40 fields (copy the record or transform it with
// 0x004D4490).  The penultimate x87 value is handed to 0x004D4490 as its
// float argument; the stack is left empty, or with the 1/2^32 constant on the
// +0x5C == 0 path (preserved as the guest leaves it).
void BillboardVertexOut::UpdateL(BillboardTypeState* src, BillboardRandomState* rng)
{
    X87Stack x;
    float scratchA = 0.0f;                       // [ebp+8]
    float scratchB = 0.0f;                       // [ebp-8]
    float scratchC = 0.0f;                       // [ebp-4]

    // ---- 5DAEE3-5DAF07: two rows (0,0,0,1) --------------------------------
    x.fldz();                                   // 5DAEE3
    f00 = x.fst32();                            // 5DAEEC
    f04 = x.fst32();                            // 5DAEEF
    f08 = x.fst32();                            // 5DAEF6
    x.fld1();                                   // 5DAEF9
    f0C = x.fst32();                            // 5DAEFB
    f1C = x.fstp32();                           // 5DAEFE
    f10 = x.fst32();                            // 5DAF01
    f14 = x.fst32();                            // 5DAF04
    f18 = x.fst32();                            // 5DAF07
    x.fld(g_inv2pow32);                         // 5DAF0E

    // ---- 5DAF0A: angle block, selector +0x5C ------------------------------
    if (src->sel5C == 0) {                       // 5DAF0A cmp [edi+0x5c],0
        scratchB = src->f64;                    // 5DAF1A/1D
        scratchA = src->fB8;                    // 5DAF20/26
        scratchC = -src->fB8;                   // 5DAF29/2F/31
        if (rng->enabled != 0) {                 // 5DAF16 cmp [eax+0x10],0
            AdvanceRandomWord(rng);             // 5DAF36-5DAF5E
        }
        x.fld(scratchA);                        // 5DAF61
        std::int32_t word = (std::int32_t)rng->s3; // 5DAF64 mov ecx,[eax+0xc]
        x.fld(scratchC);                        // 5DAF67
        x.fldst(0);                             // 5DAF6A
        x.fsubp(2);                             // 5DAF6C fsubp st(2),st
        x.fild(word);                           // 5DAF6E fild [eax+0xc]
        if (word < 0) {                         // 5DAF71 test ecx,ecx; jns
            x.faddMem(g_2pow32);                // 5DAF75
        }
        x.fmulSt0(3);                           // 5DAF7B fmul st,st(3)
        x.fmulp(2);                             // 5DAF7D
        x.faddp(1);                             // 5DAF7F
        scratchA = x.fstp32();                  // 5DAF81
        x.fld(scratchA);                        // 5DAF84
        x.faddMem(scratchB);                    // 5DAF87
        f50 = x.fstp32();                       // 5DAF8A
    } else if (src->sel5C == 1) {                // 5DAF8D cmp [edi+0x5c],1
        scratchA = src->fB8;                    // 5DAF9B/5DAFA1
        scratchB = -src->fB8;                   // 5DAFA4/5DAFAA/5DAFAC
        x.fld(scratchA);                        // 5DAFDC
        std::int32_t word = (std::int32_t)rng->s3; // 5DAFDF mov eax,[eax+0xc]
        x.fld(scratchB);                        // 5DAFE2
        x.fldst(0);                             // 5DAFE8
        x.fsubp(2);                             // 5DAFEA fsubp st(2),st
        x.fild(word);                           // 5DAFEC fild [ebp+8]
        if (word < 0) {                         // 5DAFEF test eax,eax; jns
            x.faddMem(g_2pow32);                // 5DAFF3
        }
        x.fmulp(3);                             // 5DAFF9
        x.fxch(1);                              // 5DAFFC (missing from the lift)
        x.fmulp(2);                             // 5DB001
        x.faddp(1);                             // 5DB003
        f54 = x.fstp32();                       // 5DB005
        float time = x.fstp32();                // 5DB008 fstp [esp]
        f50 = vfx_curve_eval(src->curve68, time) + f54; // 5DB00B call 0x4C3FD0; 5DB010 fadd [ebx+0x54]
        x.fldz();                              // 5DB016
    } else {
        x.fstp(0);                              // 5DB01A fstp st(0)
    }

    // ---- 5DB01C: +0x20 row, selector +0x8C ---------------------------------
    if (src->sel8C == 0) {                       // 5DB01C cmp [edi+0x8c],0
        x.fstp(0);                              // 5DB02E fstp st(0)
        f20 = src->f90;                         // 5DB028-5DB030
        f24 = src->f94;                         // 5DB032/38
        f28 = src->f98;                         // 5DB03B/41
        f2C = src->f9C;                         // 5DB044/4A
        vec3_normalize(&f20);                   // 5DB04D call 0x4BE280 (esi = ebx+0x20)
        x.fldz();                              // 5DB052
    }
    if (src->sel8C == 1) {                       // 5DB054 cmp [edi+0x8c],1
        float arg = x.fstp32();                 // 5DB064 fstp [esp]
        QuadFloats* q = render_object_helper_004D4490(src->recB0, arg); // 5DB06A
        f20 = q->v0;                            // 5DB071/76
        f24 = q->v1;                            // 5DB078/7B
        f28 = q->v2;                            // 5DB07E/81
        f2C = q->v3;                            // 5DB084/87
        x.fldz();                              // 5DB06F
    }

    // ---- 5DB08A: +0x30 row, selector +0x70 ---------------------------------
    if (src->sel70 == 1) {                       // 5DB08A cmp [edi+0x70],1
        f30 = src->f74;                         // 5DB090/93
        f34 = src->f78;                         // 5DB096/99
        f38 = src->f7C;                         // 5DB09C/9F
        f3C = src->f80;                         // 5DB0A2/A8
    }
    if (src->sel70 == 2) {                       // 5DB0AB cmp [edi+0x70],2
        float arg = x.fstp32();                 // 5DB0B8 fstp [esp]
        QuadFloats* q = render_object_helper_004D4490(src->rec84, arg); // 5DB0BE
        f30 = q->v0;                            // 5DB0C5/CA
        f34 = q->v1;                            // 5DB0CD/D0
        f38 = q->v2;                            // 5DB0D3/D6
        f3C = q->v3;                            // 5DB0D9/DC
        x.fldz();                              // 5DB0C3
    }

    // ---- 5DB0DF: +0x40 row, selector +0x40 ---------------------------------
    if (src->sel40 == 0) {                       // 5DB0DF cmp [edi+0x40],0
        f40 = src->f44;                         // 5DB0E5/E8
        f44 = src->f48;                         // 5DB0EB/EE
        f48 = src->f4C;                         // 5DB0F1/F4
        f4C = src->f50;                         // 5DB0F7/FA
    }
    if (src->sel40 == 1) {                       // 5DB0FD cmp [edi+0x40],1
        float arg = x.fstp32();                 // 5DB107 fstp [esp]
        QuadFloats* q = render_object_helper_004D4490(src->rec54, arg); // 5DB10D
        f40 = q->v0;                            // 5DB112/114
        f44 = q->v1;                            // 5DB117/11A
        f48 = q->v2;                            // 5DB11D/120
        f4C = q->v3;                            // 5DB123/126
    } else {
        x.fstp(0);                              // 5DB131 fstp st(0)
    }
}
}
