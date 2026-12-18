// ---------------------------------------------------------------------------
// num_put_io6.cpp - num_put<double>::do_put with the fixed-point x87 scaling
// (B04-std cont-io6).
//
// 0x008BE7B6 is vtable slot 3 of num_put (RTTI vftable 0x00944B70):
// do_put(out, ios_base&, fill, double).  The body
//   - defaults and clamps the two ios counts, deriving the "%.*f" precision
//     (at most 0x24 = 36, the exact decimal digits of a double),
//   - when floatfield == fixed, normalizes the value by powers of 1e10 with
//     the x87 unit, counting the decimal shifts in two counters,
//   - formats the scaled value with sprintf_s into a 0x6C-byte buffer,
//   - and hands buffer + counters + counts to the emit engine 0x008BCAAB.
//
// The x87 instructions are transcribed one by one through X87Stack
// (x87_facsimile.h).  `long double` is the 80-bit x87 format on i386, so the
// guest's extended-precision intermediates are reproduced; the rounding of
// each operation follows the assumed CRT-default x87 control word (LIKELY,
// see the facsimile header).
// ---------------------------------------------------------------------------
#include "mkdx/std/num_put_io6.h"
namespace mkdx {
    namespace stdx {
// The .rdata constants of this body: 0.5, 1e35, 1e10, 1e-35.
double g_fpHalf;
double g_fp1e35;
double g_fp1e10;
double g_fp1eMinus35;
// ===========================================================================
// 0x008BE7B6 - num_put<double>::do_put (slot 3 of vtable 0x00944B70)
// ===========================================================================
// @lift 008BE7B6
// @this ecx
// @class num_put_facet_io6
// @branches 22
// @indirect 0
// @extra 0x14 0x18 0x1C (the ios_base argument is in esi, not this; see basic_ios_io6)
uint32_t num_put__vslot3_00944B70(uint32_t a08, uint32_t a0C, uint32_t a10,
                                  basic_ios_io6 *ios, uint32_t a18,
                                  double value, uint32_t self)
{
    uint32_t v90 = a08;                       // [ebp-0x90] also the return value
    uint32_t v8C = self;                      // [ebp-0x8C] `this`
    int32_t v1C = (int32_t)ios->field1C;       // 008BE7D9
    int32_t v18 = (int32_t)ios->field18;       // 008BE7E3

    // 008BE7E6-7FD: default the two counts to 0 and 6 unless a count or the
    // fixed floatfield already decides them.
    if (v1C <= 0 && (v1C < 0 || v18 == 0) && (ios->flags & 0x2000u) == 0) {
        v18 = 6;
        v1C = 0;
    }

    uint32_t countLow = (uint32_t)v18;         // ebx
    int32_t countHigh = v1C;                   // [ebp-8]

    // 008BE804-81F: the "%.*f" precision is a count clamped to 0x24.
    uint32_t precision;
    if (countHigh < 0)
        precision = countLow;                 // 008BE819
    else if (countHigh > 0)
        precision = 0x24u;                    // 008BE811
    else
        precision = (countLow <= 0x24u) ? countLow : 0x24u;

    // 008BE82B-82E: 64-bit (countHigh:countLow) -= precision (sub/sbb).
    {
        int64_t count64 = (int64_t)(((uint64_t)(uint32_t)countHigh << 32) | countLow);
        count64 -= (int64_t)(int32_t)precision;
        countLow = (uint32_t)count64;
        countHigh = (int32_t)((uint64_t)count64 >> 32);
    }

    int32_t counter80 = 0;                     // [ebp-0x80] shifts for large values
    int32_t counter84 = 0;                     // [ebp-0x84] shifts for small values
    uint32_t flags = ios->flags;               // 008BE828 ecx

    X87Stack x;
    x.fld(value);                             // 008BE825 fld qword [ebp+0x1C]

    if ((flags & 0x3000u) == 0x2000u) {        // 008BE83C-845: fixed only
        // ---- fixed-point normalization (x87) ------------------------------
        // V == 0.5*V only for zero, so zero skips the scaling entirely.
        x.fld(g_fpHalf);                      // 008BE84B
        x.fmul(1);                            // 008BE851 fmul st, st(1)
        x.fldst(1);                           // 008BE853 fld st(1)
        x.fucompp();                          // 008BE855
        uint32_t ax = x.fnstsw();              // 008BE857
        if (!even_parity((ax >> 8) & 0x44u)) { // 008BE859 test ah,0x44; jnp
            // 008BE862-875: record whether V is zero; the sign of the zero
            // is flipped for the later store.
            x.fldz();                         // 008BE862
            x.fcom(1);                        // 008BE864
            ax = x.fnstsw();                  // 008BE866
            bool zeroFlag;                    // [ebp-0x79]
            if ((ax >> 8) & 0x41u) {           // 008BE868 test ah,0x41; jne
                zeroFlag = false;             // 008BE877
                x.fxch(1);                    // 008BE87B
            } else {
                x.fxch(1);                    // 008BE86D
                zeroFlag = true;              // 008BE86F
                x.fchs();                     // 008BE873
            }

            // 008BE87D-898: bring the value below 1e35 by dividing by 1e10.
            x.fld(g_fp1e35);                  // 008BE87D
            x.fcom(1);                        // 008BE885
            ax = x.fnstsw();                  // 008BE88D
            x.fld(g_fp1e10);                  // 008BE88F
            if (even_parity((ax >> 8) & 0x41u)) {   // 008BE895 test ah,0x41; jnp
                x.fstp(1);                    // 008BE89A
            } else {
                for (;;) {                    // 008BE8A0
                    if ((uint32_t)counter80 >= 0x1388u) { // 008BE8A3 jae
                        x.fstp(1);            // 008BE89A
                        break;
                    }
                    x.fdiv(2);                // 008BE8A5 fdiv st(2), st
                    counter80 += 10;          // 008BE8A7
                    x.fxch(1);                // 008BE8AA
                    x.fcom(2);                // 008BE8AC
                    ax = x.fnstsw();
                    if (!even_parity((ax >> 8) & 0x41u)) { // 008BE8B3 jnp
                        x.fxch(1);            // 008BE89E
                        continue;
                    }
                    x.fstp(0);                // 008BE8B5
                    break;
                }
            }

            // 008BE8B7-C0: only a positive value continues to the
            // small-value scaling (jp covers equal, unordered and greater).
            x.fxch(2);                        // 008BE8B7
            x.fcomp(1);                       // 008BE8B9
            ax = x.fnstsw();                  // 008BE8BB
            if (!even_parity((ax >> 8) & 0x05u)) {  // 008BE8BD test ah,0x5; jp
                // 008BE8C2-CC: the 64-bit count must not be negative and
                // must be >= 10 when its high word is zero.
                bool scale = false;
                if (countHigh > 0 || (countHigh == 0 && countLow >= 10u))
                    scale = true;
                while (scale) {               // 008BE8CE
                    x.fld(g_fp1eMinus35);     // 008BE8CE
                    x.fcomp(1);               // 008BE8D4
                    ax = x.fnstsw();          // 008BE8D6
                    if ((ax >> 8) & 0x1u)      // 008BE8D8 test ah,1; jne
                        break;
                    if ((uint32_t)counter84 >= 0x1388u) // 008BE8E3 jae
                        break;
                    countHigh -= (countLow < 10u) ? 1 : 0; // 008BE8EA adc high,-1
                    countLow -= 10u;          // 008BE8E5 add ebx,-10
                    x.fmul(1);                // 008BE8E8 fmul st, st(1)
                    counter84 += 10;          // 008BE8EE
                    if (countHigh > 0)        // 008BE8F8 jg
                        continue;
                    if (countHigh < 0)        // 008BE8FA jge
                        break;
                    scale = countLow >= 10u;  // 008BE8CA
                }
            }

            // 008BE8FC-904: drop the scale constant, restore the sign of a
            // zero value.
            x.fstp(1);                        // 008BE900
            if (zeroFlag)                     // 008BE902 je
                x.fchs();                     // 008BE904
        }
    }

    // ---- format and emit ---------------------------------------------------
    // 008BE906-908: store the scaled value as a double; the guest reserves two
    // stack words for it, which sprintf_s later reads as its variadic double.
    double scaled = (double)x.st(0);
    x.fstp(0);

    char formatBuf[4] = {0, 0, 0, 0};          // [ebp-0xC]
    char *format = helper_num_put_008B6649(formatBuf, 0, flags); // 008BE91E
    char buffer[0x6C];                        // [ebp-0x78]
    int length = thunk_sprintf_s_008C6A46(buffer, 0x6C, format,
                                         (int)precision, scaled); // 008BE92D
    helper_num_put_008BCAAB(v8C, v90, a0C, a10, (uint32_t)(uintptr_t)ios, a18,
                            (uint32_t)(uintptr_t)buffer, (uint32_t)counter80,
                            (uint32_t)counter84, countLow,
                            (uint32_t)length); // 008BE957
    __security_check_cookie();                // 008BE96D (SEH scaffolding)
    return v90;                               // 008BE95F
}
// ===========================================================================
// num_put__vslot2_00944B70 - 0x008BE976
// ===========================================================================
// @lift 008BE976
// @this ecx
// @class num_put_facet_io6
// @branches 21
// @indirect 0
// @extra 0x14 0x18 0x1C (the ios_base argument is in esi, not this; see basic_ios_io6)
uint32_t num_put__vslot2_00944B70(uint32_t a08, uint32_t a0C, uint32_t a10,
                                  basic_ios_io6 *ios, uint32_t a18,
                                  double value, uint32_t self)
{
    uint32_t v90 = a08;                       // [ebp-0x90] also the return value
    uint32_t v8C = self;                      // [ebp-0x8C] `this`
    int32_t v1C = (int32_t)ios->field1C;       // 008BE999
    int32_t v18 = (int32_t)ios->field18;       // 008BE9A3

    // 008BE9A6-9BD: same defaulting as the slot-3 body.
    if (v1C <= 0 && (v1C < 0 || v18 == 0) && (ios->flags & 0x2000u) == 0) {
        v18 = 6;
        v1C = 0;
    }

    uint32_t countLow = (uint32_t)v18;         // ebx
    int32_t countHigh = v1C;                   // [ebp-8]

    // 008BE9C4-DF: same "%.*f" precision clamp to 0x24.
    uint32_t precision;
    if (countHigh < 0)
        precision = countLow;                 // 008BE9D9
    else if (countHigh > 0)
        precision = 0x24u;                    // 008BE9D1
    else
        precision = (countLow <= 0x24u) ? countLow : 0x24u;

    // 008BE9E8-EB: 64-bit (countHigh:countLow) -= precision (sub/sbb).
    {
        int64_t count64 = (int64_t)(((uint64_t)(uint32_t)countHigh << 32) | countLow);
        count64 -= (int64_t)(int32_t)precision;
        countLow = (uint32_t)count64;
        countHigh = (int32_t)((uint64_t)count64 >> 32);
    }

    int32_t counter80 = 0;                     // [ebp-0x80] shifts for large values
    int32_t counter84 = 0;                     // [ebp-0x84] shifts for small values
    uint32_t flags = ios->flags;               // 008BE9E5 ecx

    X87Stack x;
    if ((flags & 0x3000u) == 0x2000u) {        // 008BE9F9-008BEA02: fixed only
        // ---- fixed-point normalization (x87) ------------------------------
        // A negative value is made positive and its sign remembered; the
        // zero left by fldz stays under it as the loop's scale constant.
        x.fldz();                             // 008BEA08
        x.fld(value);                         // 008BEA0A
        x.fcom(1);                            // 008BEA0D  (V against 0)
        uint32_t ax = x.fnstsw();              // 008BEA0F
        bool signFlag;                        // [ebp-0x79]
        if (even_parity((ax >> 8) & 0x05u)) {  // 008BEA11 test ah,0x5; jp
            signFlag = false;                 // 008BEA3D
        } else {
            signFlag = true;                  // 008BEA16
            x.fchs();                         // 008BEA1A
        }

        // 008BEA1C-37: bring the value below 1e35 by dividing by 1e10.
        x.fld(g_fp1e35);                      // 008BEA1C
        x.fcom(1);                            // 008BEA24
        ax = x.fnstsw();                      // 008BEA2C
        x.fld(g_fp1e10);                      // 008BEA2E
        if (even_parity((ax >> 8) & 0x41u)) {  // 008BEA34 test ah,0x41; jnp
            for (;;) {                        // 008BEA45
                if ((uint32_t)counter80 >= 0x1388u) { // 008BEA48 jae
                    x.fstp(1);                // 008BEA39
                    break;
                }
                x.fdiv(2);                    // 008BEA4A fdiv st(2), st
                counter80 += 10;              // 008BEA4C
                x.fxch(1);                    // 008BEA4F
                x.fcom(2);                    // 008BEA51
                ax = x.fnstsw();
                if (!even_parity((ax >> 8) & 0x41u)) { // 008BEA58 jnp
                    x.fxch(1);                // 008BEA43
                    continue;
                }
                x.fstp(0);                    // 008BEA5A
                break;
            }
        } else {
            x.fstp(1);                        // 008BEA39
        }

        // 008BEA5C-65: only a positive value continues to the small-value
        // scaling (jp covers equal, unordered and greater).
        x.fxch(2);                            // 008BEA5C
        x.fcomp(1);                           // 008BEA5E
        ax = x.fnstsw();                      // 008BEA60
        if (!even_parity((ax >> 8) & 0x05u)) { // 008BEA62 test ah,0x5; jp
            bool scale = false;
            if (countHigh > 0 || (countHigh == 0 && countLow >= 10u))
                scale = true;
            while (scale) {                   // 008BEA73
                x.fld(g_fp1eMinus35);         // 008BEA73
                x.fcomp(1);                   // 008BEA79
                ax = x.fnstsw();              // 008BEA7B
                if ((ax >> 8) & 0x1u)          // 008BEA7D test ah,1; jne
                    break;
                if ((uint32_t)counter84 >= 0x1388u) // 008BEA88 jae
                    break;
                countHigh -= (countLow < 10u) ? 1 : 0; // 008BEA8F adc high,-1
                countLow -= 10u;              // 008BEA8A add ebx,-10
                x.fmul(1);                    // 008BEA8D fmul st, st(1)
                counter84 += 10;              // 008BEA93
                if (countHigh > 0)            // 008BEA9D jg
                    continue;
                if (countHigh < 0)            // 008BEA9F jge
                    break;
                scale = countLow >= 10u;      // 008BEA6F
            }
        }

        // 008BEAA1-AB: drop the scale constant, restore the sign.
        x.fstp(1);                            // 008BEAA5
        if (signFlag)                         // 008BEAA7 je
            x.fchs();                         // 008BEAA9
    } else {
        x.fld(value);                         // 008BEAAD
    }

    // ---- format and emit (identical tail to the slot-3 body) ---------------
    double scaled = (double)x.st(0);           // 008BEAB2 fstp qword [esp]
    x.fstp(0);

    char formatBuf[4] = {0, 0, 0, 0};          // [ebp-0xC]
    char *format = helper_num_put_008B6649(formatBuf, 0, flags); // 008BEAC8
    char buffer[0x6C];                        // [ebp-0x78]
    int length = thunk_sprintf_s_008C6A46(buffer, 0x6C, format,
                                         (int)precision, scaled); // 008BEAD7
    helper_num_put_008BCAAB(v8C, v90, a0C, a10, (uint32_t)(uintptr_t)ios, a18,
                            (uint32_t)(uintptr_t)buffer, (uint32_t)counter80,
                            (uint32_t)counter84, countLow,
                            (uint32_t)length); // 008BEB01
    __security_check_cookie();                // 008BEB17 (SEH scaffolding)
    return v90;                               // 008BEB09
}
    }
}
