// B12-render continuation 9: particle billboard matrix update 0x005D7990.
//
// The x87 chain is transcribed through X87Stack (X87Stack.h) with the operand
// forms read from the PE disassembly of 0x005D7990.  The lift's flat _fpN
// model is not trusted for the stack; in particular the 0x5D7B62/0x5D7B77
// compare block and the 0x5D7C18/0x5D7C24 sign selection depend on exactly
// which slots fucomp/fcompp pop.
#include <cstdint>
#include "mkdx/render/Billboard.h"
#include "mkdx/render/X87Stack.h"
namespace render {
// In-batch/out-of-batch callees (MAPPING.tsv, tools/externals.tsv).
float VectorLength(float lengthSq);        // 0x00410120 sqrt of the argument
float* vec3_normalize(float* v);           // 0x004BE280 returns the vector in EAX
float MinFloat(float a, float b);          // 0x004C2030 (MAPPING: render::FloatOps::MinFloat)
float fpu_sub_f32_004C2070(float a, float b); // 0x004C2070
// The PF of `test ah, mask` after fnstsw, as jp/jnp read it.
static bool test_parity(std::uint32_t status, std::uint32_t mask)
{
    return even_parity((status >> 8) & mask);
}
// @lift 005D7990
// @this edi
// @class render::BillboardPos
// @extra 0x0 (p00 is [edi] with no +0xNN suffix)
// @branches 11
// @indirect 0
// @cc custom (accumulator at [ebp+8], particle state at [ebp+0xc], matrix at
//      [ebp+0x10]; basis in EAX, second matrix in EDX, this position object in
//      EDI - no this register in the MSVC sense, frame ends with `ret`)
//
// Transforms the basis columns by the matrix, adds this object's and the
// accumulator's position, subtracts a second matrix transform, then normalises
// the delta and scales it by a fade factor (distance cull at +0x34, fade
// through the +0x50 rate and 0x004C2030/0x004C2070).  Finally it updates this
// object's position through the +0x80 selector and folds it into the
// accumulator's +0x00..+0x08.
void BillboardPos::Update(BillboardAccum* accum, BillboardParticle* state,
                          BillboardMatrix* mat, BillboardBasis* basis,
                          BillboardRows* rows)
{
    X87Stack x;
    // The three contiguous stack slots [ebp-0x1C], [ebp-0x18], [ebp-0x14];
    // 0x004BE280 is handed the address of the first one at 5D7C3A.
    float delta[3] = {0.0f, 0.0f, 0.0f};
    float scratchA = 0.0f;   // [ebp-0x2c]
    float scratchB = 0.0f;   // [ebp-0x28]
    float scratchC = 0.0f;   // [ebp-0x24]
    float scale = 0.0f;      // [ebp-8]
    float tmp = 0.0f;        // [ebp-0xc]

    if (state->flag2D == 0) {                    // 5D79A1 cmp byte [esi+0x2d],0
        return;                                 // 5D79A5 je epilogue
    }

    // ---- 5D79AB: basis columns through the matrix (4 dot products) ---------
    x.fld(mat->m10); x.fmulMem(basis->b8C);
    x.fld(basis->b88); x.fmulMem(mat->m00);
    x.faddp(1);
    x.fld(mat->m20); x.fmulMem(basis->b90);
    x.faddp(1);
    x.fld(mat->m30); x.fmulMem(basis->b94);
    x.faddp(1);
    delta[0] = x.fstp32();                       // 5D79D4

    x.fld(mat->m04); x.fmulMem(basis->b88);
    x.fld(mat->m14); x.fmulMem(basis->b8C);
    x.faddp(1);
    x.fld(mat->m24); x.fmulMem(basis->b90);
    x.faddp(1);
    x.fld(mat->m34); x.fmulMem(basis->b94);
    x.faddp(1);
    delta[1] = x.fstp32();                       // 5D7A01

    x.fld(mat->m08); x.fmulMem(basis->b88);
    x.fld(mat->m18); x.fmulMem(basis->b8C);
    x.faddp(1);
    x.fld(mat->m28); x.fmulMem(basis->b90);
    x.faddp(1);
    x.fld(mat->m38); x.fmulMem(basis->b94);
    x.faddp(1);
    delta[2] = x.fstp32();                       // 5D7A2E

    x.fld(mat->m0C); x.fmulMem(basis->b88);
    x.fld(mat->m1C); x.fmulMem(basis->b8C);
    x.faddp(1);
    x.fld(mat->m2C); x.fmulMem(basis->b90);
    x.faddp(1);
    x.fld(mat->m3C); x.fmulMem(basis->b94);
    x.faddp(1);
    float scratchW = x.fstp32();                 // 5D7A5B stored, never read
    (void)scratchW;

    // ---- 5D7A5E: add this object's and the accumulator's position ----------
    x.fld(p00); x.faddMem(delta[0]); delta[0] = x.fstp32(); // 5D7A5E/60/63
    x.fld(p04); x.faddMem(delta[1]); delta[1] = x.fstp32(); // 5D7A66/69/6C
    x.fld(delta[2]); x.faddMem(p08); delta[2] = x.fstp32(); // 5D7A6F/72/75
    x.fld(accum->a00); x.faddMem(delta[0]); delta[0] = x.fstp32(); // 5D7A78/7A/7D
    x.fld(delta[1]); x.faddMem(accum->a04); delta[1] = x.fstp32(); // 5D7A80/83/86
    x.fld(accum->a08); x.faddMem(delta[2]); delta[2] = x.fstp32(); // 5D7A89/8C/8F

    // ---- 5D7A92: second matrix transform of +0x24..+0x30 -------------------
    x.fld(rows->r50); x.fmulMem(p28);
    x.fld(rows->r40); x.fmulMem(p24);
    x.faddp(1);
    x.fld(rows->r60); x.fmulMem(p2C);
    x.faddp(1);
    x.fld(rows->r70); x.fmulMem(p30);
    x.faddp(1);
    scratchA = x.fstp32();                       // 5D7AB0

    x.fld(rows->r44); x.fmulMem(p24);
    x.fld(rows->r54); x.fmulMem(p28);
    x.faddp(1);
    x.fld(rows->r64); x.fmulMem(p2C);
    x.faddp(1);
    x.fld(rows->r74); x.fmulMem(p30);
    x.faddp(1);
    scratchB = x.fstp32();                       // 5D7AD2

    x.fld(rows->r48); x.fmulMem(p24);
    x.fld(rows->r58); x.fmulMem(p28);
    x.faddp(1);
    x.fld(rows->r68); x.fmulMem(p2C);
    x.faddp(1);
    x.fld(rows->r78); x.fmulMem(p30);
    x.faddp(1);
    scratchC = x.fstp32();                       // 5D7AF3

    x.fld(delta[0]); x.fsubMem(scratchA); delta[0] = x.fstp32(); // 5D7AF6/F9/FC
    x.fld(delta[1]); x.fsubMem(scratchB); delta[1] = x.fstp32(); // 5D7AFF/02/05
    x.fld(delta[2]); x.fsubMem(scratchC); delta[2] = x.fstp32(); // 5D7B08/0B/0E

    // ---- 5D7B11: squared length of the delta ------------------------------
    x.fld(delta[1]);                            // 5D7B11
    x.fld(delta[0]);                            // 5D7B14
    x.fld(delta[2]);                            // 5D7B17
    x.fldst(2);                                 // 5D7B1A
    x.fmulp(3);                                 // 5D7B1C
    x.fldst(1);                                 // 5D7B1E
    x.fmulp(2);                                 // 5D7B20
    x.fxch(2);                                  // 5D7B22 (missing from the lift)
    x.faddp(1);                                 // 5D7B24
    x.fldst(1);                                 // 5D7B26
    x.fmulp(2);                                 // 5D7B28
    x.faddp(1);                                 // 5D7B2A
    float lengthSq = x.fstp32();                 // 5D7B2C
    float len = VectorLength(lengthSq);          // 5D7B35 call 0x410120
    x.fld(len);                                 // 5D7B44

    // ---- 5D7B40: distance cull against +0x34 ------------------------------
    bool skip = false;
    if (state->f54 != 0.0f) {                    // 5D7B40 cmp [esi+0x54],0
        x.fld(p34);                             // 5D7B49
        x.fcomp(1);                             // 5D7B4C
        std::uint32_t sw = x.fnstsw();           // 5D7B4E
        skip = (sw & 0x4100) != 0;               // 5D7B50 test ah,0x41
    }
    if (skip) {
        x.fstp(0);                              // 5D7B55
        x.fld(accum->a00);                      // 5D7CC6
        x.faddMem(p00);                         // 5D7CC8
    } else {
        // ---- 5D7B5C: length compare --------------------------------------
        scale = p20;                            // 5D7B5C/5F
        x.fldst(0);                             // 5D7B62
        x.fldz();                               // 5D7B64
        x.fldst(0);                             // 5D7B66
        x.fucomp(2);                            // 5D7B68
        std::uint32_t sw = x.fnstsw();           // 5D7B6A
        x.fstp(1);                              // 5D7B6C
        bool fade = true;
        if (!test_parity(sw, 0x44)) {            // 5D7B71 jnp 5D7C00
            fade = false;
        } else {
            x.fld(state->f50);                  // 5D7B77
            x.fldst(1);                         // 5D7B7A
            x.fucompp();                        // 5D7B7C
            sw = x.fnstsw();                    // 5D7B7E
            if (!test_parity(sw, 0x44)) {        // 5D7B83 jnp 5D7C00
                fade = false;
            }
        }
        if (fade) {
            x.fstp(0);                          // 5D7B85
            x.fld(scale);                       // 5D7B8A
            x.fcomMem(g_fadeThreshold);         // 5D7B8D
            sw = x.fnstsw();                    // 5D7B93
            x.fld(state->f50);                  // 5D7B95
            x.fmulp(2);                         // 5D7B98
            x.fxch(1);                          // 5D7B9A
            if ((sw & 0x4100) == 0) {            // 5D7B9F jne 5D7BCB
                x.fstp32();                     // 5D7BA1 store scale, pop
                x.fld(scale);                   // 5D7BA4
                x.fld1();                       // 5D7BA7
                x.fdivrp(1);                    // 5D7BA9
                scale = x.fstp32();             // 5D7BAB
                x.fmulMem(scale);               // 5D7BAE
                scale = x.fstp32();             // 5D7BB1
                x.fld(scale);                   // 5D7BB4
                float arg = x.fstp32();         // 5D7BB7 [esp+4]
                x.fld(g_fadeClampMax);          // 5D7BBB
                float limit = x.fstp32();       // 5D7BC1 [esp]
                scale = MinFloat(limit, arg); // 5D7BC4
            } else {
                x.fstp32();                     // 5D7BCB store scale, pop
                x.fld(scale);                   // 5D7BCE
                x.fld1();                       // 5D7BD1
                x.fdivrp(1);                    // 5D7BD3
                scale = x.fstp32();             // 5D7BD5
                x.fmulMem(scale);               // 5D7BD8
                scale = x.fstp32();             // 5D7BDB
                x.fld(scale);                   // 5D7BDE
                float arg = x.fstp32();         // 5D7BE1 [esp+4]
                x.fld(g_fadeClampMin);          // 5D7BE5
                float limit = x.fstp32();       // 5D7BEB [esp]
                scale = fpu_sub_f32_004C2070(limit, arg); // 5D7BEE
            }
            x.fldz();                           // 5D7BF9
            x.fld(len);                         // 5D7BFB
            x.fxch(1);                          // 5D7BFE
        }

        // ---- 5D7C00: sign selection --------------------------------------
        x.fld(scale);                           // 5D7C00
        x.fcom(1);                              // 5D7C03
        sw = x.fnstsw();                        // 5D7C05
        x.fldst(0);                             // 5D7C0C
        if (test_parity(sw, 0x05)) {             // 5D7C0A jp 5D7C15
            tmp = x.fst32();                    // 5D7C15
        } else {
            x.fchs();                           // 5D7C0E
            tmp = x.fstp32();                   // 5D7C10
        }
        x.fld(tmp);                             // 5D7C18
        x.fcomp(3);                             // 5D7C1B
        sw = x.fnstsw();                        // 5D7C1D
        if ((sw & 0x4100) == 0) {                // 5D7C22 jne 5D7C34
            x.fcompp();                         // 5D7C24
            sw = x.fnstsw();                    // 5D7C26
            if (!test_parity(sw, 0x05)) {        // 5D7C2B jp 5D7C2F
                x.fchs();                       // 5D7C2D
            }
            scale = x.fstp32();                 // 5D7C2F
        } else {
            x.fstp(2);                          // 5D7C34
            x.fstp(1);                          // 5D7C36
            x.fstp(0);                          // 5D7C38
        }

        // ---- 5D7C3A: normalize the delta and scale it ---------------------
        float* n = vec3_normalize(delta);    // 5D7C3D (esi = ebp-0x1c)
        x.fld(n[0]);                            // 5D7C42
        x.fld(scale);                           // 5D7C44
        x.fldst(0);                             // 5D7C47
        x.fmulp(2);                             // 5D7C49
        x.fxch(1);                              // 5D7C4B
        n[0] = x.fstp32();                      // 5D7C4D
        x.fldst(0);                             // 5D7C4F
        x.fmulMem(n[1]);                        // 5D7C51
        n[1] = x.fstp32();                      // 5D7C54
        x.fmulMem(n[2]);                        // 5D7C57
        n[2] = x.fstp32();                      // 5D7C5A

        // ---- 5D7C5D: position update by the +0x80 selector ----------------
        if (state->sel80 == 0) {                 // 5D7C66 test eax,eax
            x.fld(p00); x.faddMem(delta[0]); tmp = x.fstp32(); // 5D7C6A/6C/6F
            x.fld(tmp);                     // 5D7C72
            p00 = x.fst32();                // 5D7C75
            x.fld(p04); x.faddMem(delta[1]); p04 = x.fstp32(); // 5D7C77/7A/7D
            x.fld(delta[2]); x.faddMem(p08); p08 = x.fstp32(); // 5D7C80/83/86
            x.faddMem(accum->a00);          // 5D7C89
            goto storeA00;                  // 5D7C8B jmp 5D7CCA
        }
        if (state->sel80 == 1) {                 // 5D7C8D cmp eax,1
            x.fld(p10); x.faddMem(delta[0]); p10 = x.fstp32(); // 5D7C92/95/98
            x.fld(p14); x.faddMem(delta[1]); p14 = x.fstp32(); // 5D7C9B/9E/A1
            x.fld(p18); x.faddMem(delta[2]); p18 = x.fstp32(); // 5D7CA4/A7/AA
            x.fld(p00); x.faddMem(p10); p00 = x.fstp32(); // 5D7CAD/AF/B2
            x.fld(p14); x.faddMem(p04); p04 = x.fstp32(); // 5D7CB4/B7/BA
            x.fld(p18); x.faddMem(p08); p08 = x.fstp32(); // 5D7CBD/C0/C3
        } else {
            return;                             // 5D7C90 jne 5D7CDE
        }
        x.fld(accum->a00);                      // 5D7CC6
        x.faddMem(p00);                         // 5D7CC8
    }

storeA00:
    accum->a00 = x.fstp32();                     // 5D7CCA
    x.fld(p04); x.faddMem(accum->a04); accum->a04 = x.fstp32(); // 5D7CCC/CF/D2
    x.fld(accum->a08); x.faddMem(p08); accum->a08 = x.fstp32(); // 5D7CD5/D8/DB
}
}
