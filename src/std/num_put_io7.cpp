// ---------------------------------------------------------------------------
// num_put_io7.cpp - the slot-3 / slot-2 do_put pair of the second num_put
// facet (vftable 0x00944C40) and the mid-function entries that slice their
// tails (B04-std cont-io7).
//
// The four rows are the same machine code as the two num_put rows of
// cont-io6 (0x008BE7B6 / 0x008BE976), verified by a normalized diff of the
// PE disassemblies: only call targets and intra-function addresses differ.
// Their x87 choreography is transcribed here one x87 instruction at a time
// through X87Stack (x87_facsimile.h) and cross-checked against the PE
// disassembly, not only against the lift.
//
// 0x008BF49B / 0x008BF65B are slots 3 / 2 of 0x00944C40, thiscall with
// ret 0x1C.  0x008BEA1C / 0x008BF701 are entries into the middle of
// 0x008BE976 / 0x008BF65B: they consume the caller's frame slots, registers
// and x87 stack, so they are modelled as fragments with a frame-slot ABI
// (NumPutFrameIo7) instead of standalone functions.
// ---------------------------------------------------------------------------
#include "mkdx/std/num_put_io7.h"
namespace mkdx {
    namespace stdx {
// The .rdata constants: 0.5, 1e35, 1e10, 1e-35.
double g_fpHalf;
double g_fp1e35;
double g_fp1e10;
double g_fp1eMinus35;
// ===========================================================================
// 0x008BF49B - num_put<double>::do_put (slot 3 of vtable 0x00944C40)
// ===========================================================================
// @lift 008BF49B
// @this ecx
// @class num_put_facet_io7
// @branches 22
// @indirect 0
uint32_t num_put__vslot3_00944C40(uint32_t a08, uint32_t a0C, uint32_t a10,
                                  basic_ios_io7 *ios, uint32_t a18,
                                  double value, uint32_t self)
{
    uint32_t v90 = a08;                       // [ebp-0x90] also the return value
    uint32_t v8C = self;                      // [ebp-0x8C] `this`
    int32_t v1C = (int32_t)ios->field1C;       // 008BF4BE
    int32_t v18 = (int32_t)ios->field18;       // 008BF4C8

    // 008BF4D0-F0: default the two counts to 0 and 6 unless a count or the
    // fixed floatfield already decides them.
    if (v1C <= 0 && (v1C < 0 || v18 == 0) && (ios->flags & 0x2000u) == 0) {
        v18 = 6;
        v1C = 0;
    }

    uint32_t countLow = (uint32_t)v18;         // ebx
    int32_t countHigh = v1C;                   // [ebp-8]

    // 008BF4E9-FE: the "%.*f" precision is a count clamped to 0x24.
    uint32_t precision;
    if (countHigh < 0)
        precision = countLow;                 // 008BF4FE
    else if (countHigh > 0)
        precision = 0x24u;                    // 008BF4F6
    else
        precision = (countLow <= 0x24u) ? countLow : 0x24u;

    // 008BF504-513: 64-bit (countHigh:countLow) -= precision (sub/sbb).
    {
        int64_t count64 = (int64_t)(((uint64_t)(uint32_t)countHigh << 32) | countLow);
        count64 -= (int64_t)(int32_t)precision;
        countLow = (uint32_t)count64;
        countHigh = (int32_t)((uint64_t)count64 >> 32);
    }

    int32_t counter80 = 0;                     // [ebp-0x80] shifts for large values
    int32_t counter84 = 0;                     // [ebp-0x84] shifts for small values
    uint32_t flags = ios->flags;               // 008BF50D ecx

    X87Stack x;
    x.fld(value);                             // 008BF50A fld qword [ebp+0x1C]

    if ((flags & 0x3000u) == 0x2000u) {        // 008BF521-52A: fixed only
        // ---- fixed-point normalization (x87) ------------------------------
        // V == 0.5*V only for zero, so the half check's parity pins the sign:
        // even = V > 0 (or NaN), odd = V <= 0, and odd skips the block
        // (008BF541 jnp 008BF5EB).
        x.fld(g_fpHalf);                      // 008BF530
        x.fmul(1);                            // 008BF536 fmul st, st(1)
        x.fldst(1);                           // 008BF538
        x.fucompp();                          // 008BF53A
        uint32_t ax = x.fnstsw();              // 008BF53C
        if (even_parity((ax >> 8) & 0x44u)) {  // 008BF53E test ah,0x44
            x.fldz();                         // 008BF547
            x.fcom(1);                        // 008BF549 (V against 0)
            ax = x.fnstsw();                  // 008BF54B
            bool negate;                      // [ebp-0x79]
            if ((ax >> 8) & 0x41u) {           // 008BF54D test ah,0x41; jne 008BF55C
                negate = false;               // 008BF55C
                x.fxch(1);                    // 008BF560
            } else {
                x.fxch(1);                    // 008BF552
                negate = true;                // 008BF554
                x.fchs();                     // 008BF558
            }

            x.fld(g_fp1e35);                  // 008BF562
            x.fcom(1);                        // 008BF56A
            ax = x.fnstsw();                  // 008BF572
            x.fld(g_fp1e10);                  // 008BF574
            if (!even_parity((ax >> 8) & 0x41u)) { // 008BF57A test ah,0x41; jnp 008BF585
                for (;;) {                    // 008BF585
                    if ((uint32_t)counter80 >= 0x1388u) { // 008BF588 jae 008BF57F
                        x.fstp(1);            // 008BF57F
                        break;
                    }
                    x.fdiv(2);                // 008BF58A fdiv st(2), st
                    counter80 += 10;          // 008BF58C
                    x.fxch(1);                // 008BF58E
                    x.fcom(2);                // 008BF591
                    ax = x.fnstsw();          // 008BF593
                    if (!even_parity((ax >> 8) & 0x41u)) { // 008BF595 test ah,0x41; jnp 008BF583
                        x.fxch(1);            // 008BF583
                        continue;
                    }
                    x.fstp(0);                // 008BF59A
                    break;
                }
            } else {
                x.fstp(1);                    // 008BF57F
            }

            // 008BF59C-A5: only a positive value continues to the small-value
            // scaling (jp covers equal, unordered and greater).
            x.fxch(2);                        // 008BF59C
            x.fcomp(1);                       // 008BF59E
            ax = x.fnstsw();                  // 008BF5A0
            if (!even_parity((ax >> 8) & 0x05u)) { // 008BF5A2 test ah,0x5; jp 008BF5E1
                // 008BF5A7-5B1: the 64-bit count must not be negative and
                // must be >= 10 when its high word is zero.
                bool scale = false;
                if (countHigh > 0 || (countHigh == 0 && countLow >= 10u))
                    scale = true;
                while (scale) {               // 008BF5B3
                    x.fld(g_fp1eMinus35);     // 008BF5B3
                    x.fcomp(1);               // 008BF5B9
                    ax = x.fnstsw();          // 008BF5BB
                    if ((ax >> 8) & 0x1u)      // 008BF5BD test ah,1; jne 008BF5E1
                        break;
                    if ((uint32_t)counter84 >= 0x1388u) // 008BF5C8 jae 008BF5E1
                        break;
                    int32_t borrow = (countLow < 10u) ? 1 : 0;
                    countLow -= 10u;          // 008BF5CA add ebx,-0xa
                    x.fmul(1);                // 008BF5CD fmul st, st(1)
                    countHigh -= borrow;      // 008BF5CF adc high,-1
                    counter84 += 10;          // 008BF5D3
                    if (countHigh > 0)        // 008BF5DD jg 008BF5B3
                        continue;
                    if (countHigh < 0)        // 008BF5DF jge 008BF5AF
                        break;
                    scale = countLow >= 10u;  // 008BF5AF
                }
            }

            // 008BF5E1-E9: drop the scale constant, restore the sign.
            x.fstp(1);                        // 008BF5E5
            if (negate)                       // 008BF5E7 je 008BF5EB
                x.fchs();                     // 008BF5E9
        }
    }

    // ---- format and emit ---------------------------------------------------
    // 008BF5ED: store the scaled value as a double; the guest reserves two
    // stack words for it, which sprintf_s later reads as its variadic double.
    double scaled = (double)x.st(0);
    x.fstp(0);

    char formatBuf[4] = {0, 0, 0, 0};          // [ebp-0xC]
    char *format = helper_num_put_008B6649(v8C, formatBuf, 0, flags); // 008BF603
    char buffer[0x6C];                        // [ebp-0x78]
    int length = thunk_sprintf_s_008C6A46(buffer, 0x6C, format,
                                         (int)precision, scaled); // 008BF612
    helper_num_put_008BD986(v8C, v90, a0C, a10, (uint32_t)(uintptr_t)ios, a18,
                            (uint32_t)(uintptr_t)buffer, (uint32_t)counter80,
                            (uint32_t)counter84, countLow,
                            (uint32_t)length); // 008BF63C
    __security_check_cookie();                // 008BF652
    return v90;                               // 008BF644
}
// ===========================================================================
// 0x008BF65B - num_put<double>::do_put (slot 2 of vtable 0x00944C40)
// ===========================================================================
// @lift 008BF65B
// @this ecx
// @class num_put_facet_io7
// @branches 21
// @indirect 0
uint32_t num_put__vslot2_00944C40(uint32_t a08, uint32_t a0C, uint32_t a10,
                                  basic_ios_io7 *ios, uint32_t a18,
                                  double value, uint32_t self)
{
    uint32_t v90 = a08;                       // [ebp-0x90] also the return value
    uint32_t v8C = self;                      // [ebp-0x8C] `this`
    int32_t v1C = (int32_t)ios->field1C;       // 008BF67E
    int32_t v18 = (int32_t)ios->field18;       // 008BF688

    // 008BF690-6A2: same defaulting as the slot-3 body.
    if (v1C <= 0 && (v1C < 0 || v18 == 0) && (ios->flags & 0x2000u) == 0) {
        v18 = 6;
        v1C = 0;
    }

    uint32_t countLow = (uint32_t)v18;         // ebx
    int32_t countHigh = v1C;                   // [ebp-8]

    // 008BF6A9-BE: same "%.*f" precision clamp to 0x24.
    uint32_t precision;
    if (countHigh < 0)
        precision = countLow;                 // 008BF6BE
    else if (countHigh > 0)
        precision = 0x24u;                    // 008BF6B6
    else
        precision = (countLow <= 0x24u) ? countLow : 0x24u;

    // 008BF6C4-D0: 64-bit (countHigh:countLow) -= precision (sub/sbb).
    {
        int64_t count64 = (int64_t)(((uint64_t)(uint32_t)countHigh << 32) | countLow);
        count64 -= (int64_t)(int32_t)precision;
        countLow = (uint32_t)count64;
        countHigh = (int32_t)((uint64_t)count64 >> 32);
    }

    int32_t counter80 = 0;                     // [ebp-0x80] shifts for large values
    int32_t counter84 = 0;                     // [ebp-0x84] shifts for small values
    uint32_t flags = ios->flags;               // 008BF6CA ecx

    X87Stack x;
    if ((flags & 0x3000u) == 0x2000u) {        // 008BF6E5-6E7: fixed only
        // ---- fixed-point normalization (x87) ------------------------------
        // A negative value is made positive and its sign remembered; the
        // zero left by fldz stays under it as the loop's scale constant.
        x.fldz();                             // 008BF6ED
        x.fld(value);                         // 008BF6EF
        x.fcom(1);                            // 008BF6F2 (V against 0)
        uint32_t ax = x.fnstsw();              // 008BF6F4
        bool signFlag;                        // [ebp-0x79]
        if (even_parity((ax >> 8) & 0x05u)) {  // 008BF6F6 test ah,5; jp 008BF722
            signFlag = false;                 // 008BF722
        } else {
            signFlag = true;                  // 008BF6FB
            x.fchs();                         // 008BF6FF
        }

        // 008BF701-73D: bring the value below 1e35 by dividing by 1e10.
        x.fld(g_fp1e35);                      // 008BF701
        x.fcom(1);                            // 008BF709
        ax = x.fnstsw();                      // 008BF711
        x.fld(g_fp1e10);                      // 008BF713
        if (!even_parity((ax >> 8) & 0x41u)) { // 008BF719 test ah,0x41; jnp 008BF72A
            for (;;) {                        // 008BF72A
                if ((uint32_t)counter80 >= 0x1388u) { // 008BF72D jae 008BF71E
                    x.fstp(1);                // 008BF71E
                    break;
                }
                x.fdiv(2);                    // 008BF72F fdiv st(2), st
                counter80 += 10;              // 008BF731
                x.fxch(1);                    // 008BF734
                x.fcom(2);                    // 008BF736
                ax = x.fnstsw();              // 008BF738
                if (!even_parity((ax >> 8) & 0x41u)) { // 008BF73A test ah,0x41; jnp 008BF728
                    x.fxch(1);                // 008BF728
                    continue;
                }
                x.fstp(0);                    // 008BF73F
                break;
            }
        } else {
            x.fstp(1);                        // 008BF71E
        }

        // 008BF741-4A: only a positive value continues to the small-value
        // scaling (jp covers equal, unordered and greater).
        x.fxch(2);                            // 008BF741
        x.fcomp(1);                           // 008BF743
        ax = x.fnstsw();                      // 008BF745
        if (!even_parity((ax >> 8) & 0x05u)) { // 008BF747 test ah,5; jp 008BF786
            bool scale = false;
            if (countHigh > 0 || (countHigh == 0 && countLow >= 10u)) // 008BF74C-756
                scale = true;
            while (scale) {                   // 008BF758
                x.fld(g_fp1eMinus35);         // 008BF758
                x.fcomp(1);                   // 008BF75E
                ax = x.fnstsw();              // 008BF760
                if ((ax >> 8) & 0x1u)          // 008BF762 test ah,1; jne 008BF786
                    break;
                if ((uint32_t)counter84 >= 0x1388u) // 008BF76D jae 008BF786
                    break;
                int32_t borrow = (countLow < 10u) ? 1 : 0;
                countLow -= 10u;              // 008BF76F add ebx,-0xa
                x.fmul(1);                    // 008BF772 fmul st, st(1)
                countHigh -= borrow;          // 008BF774 adc high,-1
                counter84 += 10;              // 008BF778
                if (countHigh > 0)            // 008BF782 jg 008BF758
                    continue;
                if (countHigh < 0)            // 008BF784 jge 008BF754
                    break;
                scale = countLow >= 10u;      // 008BF754
            }
        }

        // 008BF786-90: drop the scale constant, restore the sign.
        x.fstp(1);                            // 008BF78A
        if (signFlag)                         // 008BF78C je 008BF795
            x.fchs();                         // 008BF78E
    } else {
        x.fld(value);                         // 008BF792
    }

    // ---- format and emit (same tail as the slot-3 body) --------------------
    double scaled = (double)x.st(0);           // 008BF797 fstp qword [esp]
    x.fstp(0);

    char formatBuf[4] = {0, 0, 0, 0};          // [ebp-0xC]
    char *format = helper_num_put_008B6649(v8C, formatBuf, 0x4Cu, flags); // 008BF7AD
    char buffer[0x6C];                        // [ebp-0x78]
    int length = thunk_sprintf_s_008C6A46(buffer, 0x6C, format,
                                         (int)precision, scaled); // 008BF7BC
    helper_num_put_008BD986(v8C, v90, a0C, a10, (uint32_t)(uintptr_t)ios, a18,
                            (uint32_t)(uintptr_t)buffer, (uint32_t)counter80,
                            (uint32_t)counter84, countLow,
                            (uint32_t)length); // 008BF7E6
    __security_check_cookie();                // 008BF7FC
    return v90;                               // 008BF7EE
}
// ===========================================================================
// 0x008BEA1C - mid-function entry (tail of 0x008BE976)
// ===========================================================================
// @lift 008BEA1C
// @branches 12
// @indirect 0
void num_put__member_008BEA1C(X87Stack &x, NumPutFrameIo7 &frame,
                              basic_ios_io7 *ios, uint32_t self, uint32_t a08,
                              uint32_t a0C, uint32_t a10, uint32_t a18)
{
    uint32_t flags = ios->flags;               // ecx on entry ([esi+0x14])
    uint32_t ax;

    // 008BEA1C-37: bring the value below 1e35 by dividing by 1e10.
    x.fld(g_fp1e35);                          // 008BEA1C
    x.fcom(1);                                // 008BEA24
    ax = x.fnstsw();                          // 008BEA2C
    x.fld(g_fp1e10);                          // 008BEA2E
    if (!even_parity((ax >> 8) & 0x41u)) {     // 008BEA34 test ah,0x41; jnp 008BEA45
        for (;;) {                            // 008BEA45
            if ((uint32_t)frame.counter80 >= 0x1388u) { // 008BEA48 jae 008BEA39
                x.fstp(1);                    // 008BEA39
                break;
            }
            x.fdiv(2);                        // 008BEA4A fdiv st(2), st
            frame.counter80 += 10;            // 008BEA4C
            x.fxch(1);                        // 008BEA4F
            x.fcom(2);                        // 008BEA51
            ax = x.fnstsw();                  // 008BEA53
            if (!even_parity((ax >> 8) & 0x41u)) { // 008BEA55 test ah,0x41; jnp 008BEA43
                x.fxch(1);                    // 008BEA43
                continue;
            }
            x.fstp(0);                        // 008BEA5A
            break;
        }
    } else {
        x.fstp(1);                            // 008BEA39
    }

    // 008BEA5C-65: only a positive value continues to the small-value scaling.
    x.fxch(2);                                // 008BEA5C
    x.fcomp(1);                               // 008BEA5E
    ax = x.fnstsw();                          // 008BEA60
    if (!even_parity((ax >> 8) & 0x05u)) {     // 008BEA62 test ah,5; jp 008BEAA1
        bool scale = false;
        if (frame.countHigh > 0 ||
            (frame.countHigh == 0 && frame.countLow >= 10u)) // 008BEA67-71
            scale = true;
        while (scale) {                       // 008BEA73
            x.fld(g_fp1eMinus35);             // 008BEA73
            x.fcomp(1);                       // 008BEA79
            ax = x.fnstsw();                  // 008BEA7B
            if ((ax >> 8) & 0x1u)              // 008BEA7D test ah,1; jne 008BEAA1
                break;
            if ((uint32_t)frame.counter84 >= 0x1388u) // 008BEA88 jae 008BEAA1
                break;
            int32_t borrow = (frame.countLow < 10u) ? 1 : 0;
            frame.countLow -= 10u;            // 008BEA8A add ebx,-0xa
            x.fmul(1);                        // 008BEA8D fmul st, st(1)
            frame.countHigh -= borrow;        // 008BEA8F adc high,-1
            frame.counter84 += 10;            // 008BEA93
            if (frame.countHigh > 0)          // 008BEA9D jg 008BEA73
                continue;
            if (frame.countHigh < 0)          // 008BEA9F jge 008BEA6F
                break;
            scale = frame.countLow >= 10u;    // 008BEA6F
        }
    }

    // 008BEAA1-AB: drop the scale constant, restore the sign.
    x.fstp(1);                                // 008BEAA5
    if (frame.signFlag)                        // 008BEAA7 je 008BEAB0
        x.fchs();                             // 008BEAA9

    // ---- format and emit ---------------------------------------------------
    double scaled = (double)x.st(0);           // 008BEAB2 fstp qword [esp]
    x.fstp(0);

    char formatBuf[4] = {0, 0, 0, 0};          // [ebp-0xC]
    char *format = helper_num_put_008B6649(self, formatBuf, 0x4Cu, flags); // 008BEAC8
    char buffer[0x6C];                        // [ebp-0x78]
    int length = thunk_sprintf_s_008C6A46(buffer, 0x6C, format,
                                         (int)frame.precision, scaled); // 008BEAD7
    helper_num_put_008BCAAB(self, a08, a0C, a10, (uint32_t)(uintptr_t)ios, a18,
                            (uint32_t)(uintptr_t)buffer, (uint32_t)frame.counter80,
                            (uint32_t)frame.counter84, frame.countLow,
                            (uint32_t)length); // 008BEB01
    __security_check_cookie();                // 008BEB17
}
// ===========================================================================
// 0x008BF701 - mid-function entry (tail of 0x008BF65B)
// ===========================================================================
// @lift 008BF701
// @branches 12
// @indirect 0
void num_put__member_008BF701(X87Stack &x, NumPutFrameIo7 &frame,
                              basic_ios_io7 *ios, uint32_t self, uint32_t a08,
                              uint32_t a0C, uint32_t a10, uint32_t a18)
{
    uint32_t flags = ios->flags;               // ecx on entry ([esi+0x14])
    uint32_t ax;

    // 008BF701-1C: bring the value below 1e35 by dividing by 1e10.
    x.fld(g_fp1e35);                          // 008BF701
    x.fcom(1);                                // 008BF709
    ax = x.fnstsw();                          // 008BF711
    x.fld(g_fp1e10);                          // 008BF713
    if (!even_parity((ax >> 8) & 0x41u)) {     // 008BF719 test ah,0x41; jnp 008BF72A
        for (;;) {                            // 008BF72A
            if ((uint32_t)frame.counter80 >= 0x1388u) { // 008BF72D jae 008BF71E
                x.fstp(1);                    // 008BF71E
                break;
            }
            x.fdiv(2);                        // 008BF72F fdiv st(2), st
            frame.counter80 += 10;            // 008BF731
            x.fxch(1);                        // 008BF734
            x.fcom(2);                        // 008BF736
            ax = x.fnstsw();                  // 008BF738
            if (!even_parity((ax >> 8) & 0x41u)) { // 008BF73A test ah,0x41; jnp 008BF728
                x.fxch(1);                    // 008BF728
                continue;
            }
            x.fstp(0);                        // 008BF73F
            break;
        }
    } else {
        x.fstp(1);                            // 008BF71E
    }

    // 008BF741-4A: only a positive value continues to the small-value scaling.
    x.fxch(2);                                // 008BF741
    x.fcomp(1);                               // 008BF743
    ax = x.fnstsw();                          // 008BF745
    if (!even_parity((ax >> 8) & 0x05u)) {     // 008BF747 test ah,5; jp 008BF786
        bool scale = false;
        if (frame.countHigh > 0 ||
            (frame.countHigh == 0 && frame.countLow >= 10u)) // 008BF74C-756
            scale = true;
        while (scale) {                       // 008BF758
            x.fld(g_fp1eMinus35);             // 008BF758
            x.fcomp(1);                       // 008BF75E
            ax = x.fnstsw();                  // 008BF760
            if ((ax >> 8) & 0x1u)              // 008BF762 test ah,1; jne 008BF786
                break;
            if ((uint32_t)frame.counter84 >= 0x1388u) // 008BF76D jae 008BF786
                break;
            int32_t borrow = (frame.countLow < 10u) ? 1 : 0;
            frame.countLow -= 10u;            // 008BF76F add ebx,-0xa
            x.fmul(1);                        // 008BF772 fmul st, st(1)
            frame.countHigh -= borrow;        // 008BF774 adc high,-1
            frame.counter84 += 10;            // 008BF778
            if (frame.countHigh > 0)          // 008BF782 jg 008BF758
                continue;
            if (frame.countHigh < 0)          // 008BF784 jge 008BF754
                break;
            scale = frame.countLow >= 10u;    // 008BF754
        }
    }

    // 008BF786-90: drop the scale constant, restore the sign.
    x.fstp(1);                                // 008BF78A
    if (frame.signFlag)                        // 008BF78C je 008BF795
        x.fchs();                             // 008BF78E

    // ---- format and emit ---------------------------------------------------
    double scaled = (double)x.st(0);           // 008BF797 fstp qword [esp]
    x.fstp(0);

    char formatBuf[4] = {0, 0, 0, 0};          // [ebp-0xC]
    char *format = helper_num_put_008B6649(self, formatBuf, 0x4Cu, flags); // 008BF7AD
    char buffer[0x6C];                        // [ebp-0x78]
    int length = thunk_sprintf_s_008C6A46(buffer, 0x6C, format,
                                         (int)frame.precision, scaled); // 008BF7BC
    helper_num_put_008BD986(self, a08, a0C, a10, (uint32_t)(uintptr_t)ios, a18,
                            (uint32_t)(uintptr_t)buffer, (uint32_t)frame.counter80,
                            (uint32_t)frame.counter84, frame.countLow,
                            (uint32_t)length); // 008BF7E6
    __security_check_cookie();                // 008BF7FC
}
    }
}
