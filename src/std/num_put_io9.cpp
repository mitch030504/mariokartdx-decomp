// ---------------------------------------------------------------------------
// num_put_io9.cpp - three rows of num_put<char, ostreambuf_iterator<char>>
// (B04-std cont-io9).  Vtable 0x00944930; the RTTI type descriptor names it
// `num_put<char, ostreambuf_iterator<char, char_traits<char>>>`.
//
// Every `// 0xVA` comment is an instruction start in the PE disassembly
// (disasm/<VA>.txt, objdump -d -M intel, read-only).  The x87 work is written
// through X87Stack (x87_facsimile.h) so the guest's extended-precision
// intermediates are kept; each facsimile call stands for the PE instruction
// named in its comment, in the PE's own order.
// ---------------------------------------------------------------------------
#include "mkdx/std/num_put_io9.h"
#include "mkdx/std/x87_facsimile.h"
namespace mkdx {
    namespace stdx {
// ===========================================================================
// 0x004BBC20 - slot 8: the boolalpha do_put row
// ===========================================================================
// Stack picture (esp-relative slots as lifted; F = esp after `sub esp,0x60`):
//   [ebp+0x08] out (iterator word, returned unchanged)
//   [ebp+0x0C] a0C, [ebp+0x10] a10  two more iterator words
//   [ebp+0x14] ios, [ebp+0x18] fill byte, [ebp+0x1C] value byte
//   this in ecx = the num_put facet
// Frame slots (resolved from the esp accesses): F+0x00 self (reused for the
// facet pointer), F+0x08 the refcounted locale copy, F+0x0C out, F+0x10 fill,
// F+0x14 a facet-id object, F+0x18 scratch pair, F+0x20 working text string,
// F+0x3C the facet getter's temporary string (0x1C apart), F+0x58 cookie.
// @lift 004BBC20
// @this ecx
// @class num_put_facet_io9
// @branches 15
// @indirect 4
uint32_t num_put__vslot8_00944930(OutIterPairIo9 *out, uint32_t a0C,
                                  uint32_t a10, basic_ios_io9 *ios,
                                  uint8_t fill, uint8_t value, void *self)
{
    // 0x004BBC20-0x004BBC51: SEH prologue (fs:[0] chain, handler 0x008FB4D0,
    // cookie 0x00A57ABC).  Compiler scaffolding, not modelled.

    if ((ios->flags & 0x4000u) == 0) {          // 0x004BBC5A-73  boolalpha clear
        // 0x004BBC75-8E: forward the six argument words to vtable slot 7.
        typedef uint32_t (*DoPutLong)(void *, OutIterPairIo9 *, uint32_t,
                                      uint32_t, basic_ios_io9 *, uint32_t,
                                      uint32_t);
        DoPutLong putLong = reinterpret_cast<DoPutLong>(
            (*reinterpret_cast<void ***>(self))[7]); // [edx+0x1C]
        putLong(self, out, a0C, a10, ios, fill, value);
        return reinterpret_cast<uint32_t>(out);      // 0x004BBC90
    }

    // 0x004BBC97-AB: copy the locale out of the ios object and fetch the
    // facet from it.
    LocaleIo9 locale;                          // [F+0x08]
    helper_num_get_00429700(ios, &locale);      // 0x004BBC9E
    void *facet = msg_bad_cast_004BDA20(&locale); // 0x004BBCAC

    // 0x004BBCB9-F0: release the locale copy (refcount at +0x04; at zero the
    // _Locimp is destroyed through vtable slot 0 with argument 1).
    {
        uint32_t facetId = 0;                  // [F+0x14]
        table_AAA538_set(&facetId, 0);         // 0x004BBCCE
        if (locale.imp != nullptr) {            // 0x004BBCC4 test ebx,ebx
            if (locale.refs != 0 && locale.refs < 0xFFFFFFFFu)
                --locale.refs;                 // 0x004BBCDA-E0
            void *victim = locale.refs == 0 ? locale.imp : nullptr; // 0x004BBCE3-EE
            table_AAA538_lookup(&facetId);      // 0x004BBCF0
            if (victim != nullptr) {            // 0x004BBCF7 je
                void **vt = *static_cast<void ***>(victim);
                typedef void (*ReleaseFn)(void *, uint32_t);
                ReleaseFn release = reinterpret_cast<ReleaseFn>(vt[0]);
                release(victim, 1);            // 0x004BBD05 call eax
            }
        }
    }

    // 0x004BBD0E-1E: default-construct the working text (SSO, capacity 0xF).
    StringIo9 text;                            // [F+0x20]
    text.capacity = 0xF;
    text.size = 0;
    text.bx.sso[0] = 0;
    StringIo9 tmp;                             // [F+0x3C]

    // 0x004BBD23-4A: the facet's true/false name into the temporary, then the
    // temporary is moved into the working text.
    if (value != 0)                            // 0x004BBD23 cmp byte [ebp+0x1c],0
        get_field_0x14_004BD090(facet, &tmp);   // 0x004BBD36 (vtable +0x14)
    else
        get_field_0x10_004BD070(facet, &tmp);   // 0x004BBD66 (vtable +0x10)
    uses_crt_00404690(&text, &tmp);             // 0x004BBD45 / 0x004BBD75

    // 0x004BBD4F-D7: destroy the moved-from temporary (its destructor is
    // inlined: heap buffer released when capacity >= 0x10).  The exact slot
    // arithmetic of the inlined dtor is not pinned; the twin row 0x008BF89B
    // calls the same destructor explicitly.
    if (tmp.capacity >= 0x10) {                 // 0x004BBD4F / 0x004BBD7F
        --g_crtBlockCount;                     // 0x004BBD8B
        g_free(tmp.bx.ptr);                    // 0x004BBD91
    }

    // 0x004BBD9A-B7: padding count from precision, width and text length.
    uint32_t pad = 0;                          // edi
    const uint32_t len = text.size;             // 0x004BBDA1
    const uint32_t width = ios->width;          // 0x004BBD9E
    if (static_cast<int32_t>(ios->precision) >= 0) {        // 0x004BBDA5 jl
        if (static_cast<int32_t>(ios->precision) > 0 || width != 0) { // 0x004BBDA7/AB
            if (width > len)                   // 0x004BBDAF jbe
                pad = width - len;             // 0x004BBDB1
        }
    }

    // 0x004BBDBA-EE: unless the adjust field is left, pad before the text.
    if ((ios->flags & 0x1C0u) != 0x40u) {       // 0x004BBDC4-C7 je
        OutIterPairIo9 padded;                 // [F+0x18]
        OutIterPairIo9 *r = helper_num_put_004BD000(
            reinterpret_cast<uint32_t>(out), reinterpret_cast<uint32_t>(&padded),
            a0C, a10, fill, pad);               // 0x004BBDDD
        a0C = r->first;                        // 0x004BBDE2
        a10 = r->second;                       // 0x004BBDE7
        pad = 0;                               // 0x004BBDF4 xor edi,edi
    }

    // 0x004BBDF6-0x004BBE05: the text data, honouring the SSO threshold.
    const char *data = text.capacity >= 0x10      // 0x004BBDFF jae
        ? text.bx.ptr
        : text.bx.sso;

    // 0x004BBE05-44: write the text, reset width/precision, pad the rest.
    OutIterPairIo9 written;                    // [F+0x10], fill already consumed
    OutIterPairIo9 *w = streambuf_sputn_004BCF90(
        self, &written, a0C, a10, data, len);   // 0x004BBE19
    a0C = w->first;                            // 0x004BBE1E
    a10 = w->second;                           // 0x004BBE24
    ios->width = 0;                            // 0x004BBE30
    ios->precision = 0;                        // 0x004BBE33
    // 0x004BBE3F: first argument is a word the call setup loads at
    // 0x004BBE2C from a slot the extent never writes (uninitialised, kept so).
    uint32_t scratch;                          // [F-0x18], no writer in extent
    helper_num_put_004BD000(scratch, reinterpret_cast<uint32_t>(out), a0C, a10,
                            fill, pad);

    // 0x004BBE47-62: release the working text.
    if (text.capacity >= 0x10) {                // 0x004BBE4C jb
        --g_crtBlockCount;                     // 0x004BBE52
        g_free(text.bx.ptr);                   // 0x004BBE59
    }
    // 0x004BBE62-81: epilogue (mov eax,esi with esi = out, cookie check,
    // ret 0x18).
    __security_check_cookie(g_securityCookie);
    return reinterpret_cast<uint32_t>(out);
}
// ===========================================================================
// 0x004BC0B0 - slot 3: floating do_put row (one qword argument)
// ===========================================================================
// Frame: ebp arguments, esp aligned to 64 with 0xB4 bytes of locals.
//   [ebp+0x08] out, [ebp+0x0C] a0C, [ebp+0x10] a10, [ebp+0x14] ios,
//   [ebp+0x18] fill, [ebp+0x1C] the double value.
// The significant-digit count is the 64-bit pair ecx:esi kept here as
// `int64_t sig` (high-word tests become sig < 0 / sig > 0, low-word compares
// stay (uint32_t)sig), the decimal exponent is `exp10` ([esp+0x30]).
// @lift 004BC0B0
// @this ecx
// @class num_put_facet_io9
// @branches 27
// @indirect 1
uint32_t num_put__vslot3_00944930(OutIterPairIo9 *out, uint32_t a0C,
                                  uint32_t a10, basic_ios_io9 *ios,
                                  uint32_t fill, double value, void *self)
{
    X87Stack x;
    // 0x004BC0DF saves ecx (this) at [E+0x3C]; nothing in the extent reads it.
    (void)self;

    // 0x004BC0B0-C3: prologue (esp & ~0x3F, 0xB4 locals, cookie 0x00A57ABC).

    // 0x004BC0CE-118: digit count from the ios fields.
    int64_t sig = (static_cast<int64_t>(static_cast<int32_t>(ios->field1C)) << 32)
        | static_cast<uint32_t>(ios->field18);        // ecx:esi
    int32_t prec = static_cast<int32_t>(ios->field1C); // eax
    if (!(prec > 0 || (prec == 0 && (uint32_t)sig > 0))) { // 0x004BC0E5 jg / 0x004BC0EB ja
        if ((ios->flags & 0x2000u) == 0) {          // 0x004BC0ED test [ebx+0x14],0x2000
            sig = 6;                                // 0x004BC0F6
            prec = 0;                               // 0x004BC0FB
        }
    }
    int32_t digits;
    if (prec < 0)                                  // 0x004BC101 jl
        digits = static_cast<int32_t>(sig);
    else if (prec > 0)                             // 0x004BC103 jg
        digits = 0x24;
    else
        digits = (static_cast<uint32_t>(sig) <= 0x24u)
            ? static_cast<int32_t>(sig) : 0x24;     // 0x004BC108 jbe
    sig -= digits;                                 // 0x004BC120-22 sub/sbb
    uint32_t exp10 = 0;                            // [esp+0x30]
    const uint32_t flags = ios->flags;              // edx
    bool negative = false;                          // [esp+0x2F]

    // 0x004BC11C-1FE: fixed field - scale into [1,10) and round.
    x.fld(value);                                  // 0x004BC11C fld qword [ebp+0x1c]
    if ((flags & 0x3000u) == 0x2000u) {             // 0x004BC132-37
        x.fld(g_constHalf);                        // 0x004BC13D
        x.fmul(1);                                 // 0x004BC143 fmul st,st(1)
        x.fldst(1);                                // 0x004BC145 fld st(1)
        x.fucompp();                               // 0x004BC147 fucompp
        uint32_t sw = x.fnstsw();                   // 0x004BC149
        if (!even_parity(static_cast<uint8_t>(sw >> 8) & 0x44)) // 0x004BC14B/4E jnp
            goto after_scale;
        x.fldz();                                  // 0x004BC154
        x.fcom(1);                                 // 0x004BC156
        sw = x.fnstsw();                           // 0x004BC158
        if ((sw >> 8) & 0x41) {                     // 0x004BC15A test ah,0x41
            negative = false;                      // 0x004BC16A
            x.fxch(1);                             // 0x004BC16F
        } else {
            x.fxch(1);                             // 0x004BC15F
            negative = true;                       // 0x004BC161
            x.fchs();                              // 0x004BC166
        }
    // scale loop
        x.fld(g_const1e35);                        // 0x004BC171
        x.fcom(1);                                 // 0x004BC177
        sw = x.fnstsw();                           // 0x004BC179
        x.fld(g_const1e10);                        // 0x004BC17B
        if (!even_parity(static_cast<uint8_t>(sw >> 8) & 0x41)) // 0x004BC181/184 jnp
            goto scale_check;
        x.fstp(1);                                 // 0x004BC186
        goto scale_done;
    scale_check:
        if (exp10 >= 0x1388u) {                     // 0x004BC194 jae
            x.fstp(1);                             // 0x004BC186
            goto scale_done;
        }
        x.fdiv(2);                                 // 0x004BC196 fdiv st(2),st
        exp10 += 10;                               // 0x004BC198
        x.fxch(1);                                 // 0x004BC19D
        x.fcom(2);                                 // 0x004BC19F
        sw = x.fnstsw();                           // 0x004BC1A1
        if (!even_parity(static_cast<uint8_t>(sw >> 8) & 0x41)) // 0x004BC1A3/1A6 jnp
            goto scale_again;
        x.fstp(0);                                 // 0x004BC1A8
        goto scale_done;
    scale_again:
        x.fxch(1);                                 // 0x004BC18A
        goto scale_check;
    scale_done:
        x.fxch(2);                                 // 0x004BC1AA
        x.fcomp(1);                                // 0x004BC1AC fcomp st(1)
        sw = x.fnstsw();                           // 0x004BC1AE
        if (even_parity(static_cast<uint8_t>(sw >> 8) & 0x5)) // 0x004BC1B0/1B3 jp
            goto round_done;
        if (sig < 0)                               // 0x004BC1B7 jl
            goto round_done;
        if (sig > 0)                               // 0x004BC1B9 jg
            goto round_loop_entry;
        if (static_cast<uint32_t>(sig) < 10u)       // 0x004BC1BB/1BE jb
            goto round_done;
    round_loop_entry:
        x.fld(g_const1eMinus35);                   // 0x004BC1C0
    round_loop:
        x.fcom(1);                                 // 0x004BC1CA
        sw = x.fnstsw();                           // 0x004BC1CC
        if ((sw >> 8) & 0x1)                        // 0x004BC1CE test ah,1
            goto round_pop;
        if (exp10 >= 0x1388u)                       // 0x004BC1D9 jae
            goto round_pop;
        sig -= 10;                                 // 0x004BC1DB add esi,-10 / 0x004BC1E0 adc ecx,-1
        x.fxch(1);                                 // 0x004BC1DE
        x.fmul(2);                                 // 0x004BC1E3 fmul st,st(2)
        exp10 += 10;                               // 0x004BC1E5
        if (sig > 0)                               // 0x004BC1EA jg
            goto round_again;
        if (sig < 0)                               // 0x004BC1EC jl
            goto round_final;
        if (static_cast<uint32_t>(sig) >= 10u)      // 0x004BC1F1 jae
            goto round_again;
    round_final:
        x.fstp(1);                                 // 0x004BC1F3
        goto round_done;
    round_pop:
        x.fstp(0);                                 // 0x004BC237
        goto round_done;
    round_again:
        x.fxch(1);                                 // 0x004BC1C8
        goto round_loop;
    round_done:
        x.fstp(1);                                 // 0x004BC1FA
        if (negative)                              // 0x004BC1FC je
            x.fchs();                              // 0x004BC1FE
    }
after_scale:
    // 0x004BC200-54: "%", '+', '#', ".*" and the conversion letter.
    SprintfTailIo9 tail;                           // E = esp at 0x004BC200
    tail.fmt[0] = '%';                              // 0x004BC200
    char *p = &tail.fmt[1];                         // eax
    if (flags & 0x20u) {                            // 0x004BC209 test dl,0x20
        *p++ = '+';                                // 0x004BC20E
    }
    if (flags & 0x10u) {                            // 0x004BC217 test dl,0x10
        *p++ = '#';                                // 0x004BC21C
    }
    *reinterpret_cast<uint16_t *>(p) = 0x2A2Eu;     // 0x004BC226 ".*"
    p += 2;
    char conv;
    switch (flags & 0x3000u) {                      // 0x004BC220 and edx,0x3000
    case 0x2000u: conv = 'f'; break;                // 0x004BC233
    case 0x3000u: conv = 'a'; break;                // 0x004BC243
    case 0x1000u: conv = 'e'; break;                // 0x004BC24D setne 0 / 0x004BC250
    default:      conv = 'g'; break;                // setne 1 / 0x004BC250
    }
    *p = conv;                                     // 0x004BC257
    p[1] = 0;                                      // 0x004BC267

    // 0x004BC254-72: sprintf_s(buf, 0x6C, fmt, digits, value).  The buffer is
    // the word at [E+0x38], so it OVERLAPS the format string at [E+0x40]: kept
    // as the binary does it.
    double rounded;
    x.fstpMem(&rounded);                           // 0x004BC25A fstp qword [esp]
    char *const buf = reinterpret_cast<char *>(&tail.slot14); // [E+0x38]
    int n = g_sprintf_s(buf, 0x6C, tail.fmt, tail.digits, rounded); // 0x004BC272

    // 0x004BC278-A1: hand the formatted range to the 11-argument writer.
    // Arguments left to right as pushed; roles beyond the iterator words and
    // the fill are not established.
    helper_num_put_004BC640(tail.slot00,                            // a1  [E+0x24]
                            reinterpret_cast<uint32_t>(buf),        // a2  buffer
                            a0C, a10,                               // a3, a4
                            reinterpret_cast<uint32_t>(ios),        // a5
                            fill,                                   // a6
                            tail.slot0C,                            // a7  [E+0x30]
                            tail.slot00,                            // a8  [E+0x24]
                            exp10,                                  // a9
                            static_cast<uint32_t>(sig),             // a10
                            static_cast<uint32_t>(n));              // a11
    // 0x004BC2AC-BA: return, cookie check, ret 0x1C.
    __security_check_cookie(g_securityCookie);
    return out->first;
}
// ===========================================================================
// 0x004BC2C0 - slot 2: floating do_put row (one qword argument)
// ===========================================================================
// Same frame and tail shape as 0x004BC0B0; the fixed arm compares the value
// with 0.0 first, and the format string carries an 'L' length modifier.
// @lift 004BC2C0
// @this ecx
// @class num_put_facet_io9
// @branches 26
// @indirect 1
uint32_t num_put__vslot2_00944930(OutIterPairIo9 *out, uint32_t a0C,
                                  uint32_t a10, basic_ios_io9 *ios,
                                  uint32_t fill, double value, void *self)
{
    X87Stack x;
    (void)self; // saved at [E2+0x3C] and never read, as in 0x004BC0B0

    // 0x004BC2C0-D3: prologue (same shape as 0x004BC0B0).

    // 0x004BC2DE-328: digit count, same algorithm as 0x004BC0B0.
    int64_t sig = (static_cast<int64_t>(static_cast<int32_t>(ios->field1C)) << 32)
        | static_cast<uint32_t>(ios->field18);
    int32_t prec = static_cast<int32_t>(ios->field1C);
    if (!(prec > 0 || (prec == 0 && static_cast<uint32_t>(sig) > 0))) {
        if ((ios->flags & 0x2000u) == 0) {
            sig = 6;
            prec = 0;
        }
    }
    int32_t digits;
    if (prec < 0)
        digits = static_cast<int32_t>(sig);
    else if (prec > 0)
        digits = 0x24;
    else
        digits = (static_cast<uint32_t>(sig) <= 0x24u)
            ? static_cast<int32_t>(sig) : 0x24;
    sig -= digits;                                 // 0x004BC32D-2F
    uint32_t exp10 = 0;
    const uint32_t flags = ios->flags;
    bool negative = false;                          // [esp+0x2F]

    // 0x004BC34A-F9: fixed arm - take the sign, then scale.
    if ((flags & 0x3000u) == 0x2000u) {             // 0x004BC33F-44
        x.fldz();                                  // 0x004BC34A
        x.fld(value);                              // 0x004BC34C
        x.fcom(1);                                 // 0x004BC34F
        uint32_t sw = x.fnstsw();                   // 0x004BC351
        if (!even_parity(static_cast<uint8_t>(sw >> 8) & 0x5)) { // 0x004BC353/56 jp
            negative = true;                       // 0x004BC358
            x.fchs();                              // 0x004BC35D
        } else {
            negative = false;                      // 0x004BC378
        }
    // scale loop
        x.fld(g_const1e35);                        // 0x004BC35F
        x.fcom(1);                                 // 0x004BC365
        sw = x.fnstsw();                           // 0x004BC367
        x.fld(g_const1e10);                        // 0x004BC369
        if (!even_parity(static_cast<uint8_t>(sw >> 8) & 0x41)) // 0x004BC36F/372 jnp
            goto scale_check;
        goto scale_pop;
    scale_check:
        if (exp10 >= 0x1388u) {                     // 0x004BC389 jae
            goto scale_pop;
        }
        x.fdiv(2);                                 // 0x004BC38B fdiv st(2),st
        exp10 += 10;                               // 0x004BC38D
        x.fxch(1);                                 // 0x004BC392
        x.fcom(2);                                 // 0x004BC394
        sw = x.fnstsw();                           // 0x004BC396
        if (!even_parity(static_cast<uint8_t>(sw >> 8) & 0x41)) // 0x004BC398/39B jnp
            goto scale_again;
        x.fstp(0);                                 // 0x004BC39D
        goto scale_done;
    scale_again:
        x.fxch(1);                                 // 0x004BC37F
        goto scale_check;
    scale_pop:
        x.fstp(1);                                 // 0x004BC374 (one instruction, two paths)
        goto scale_done;
    scale_done:
        x.fxch(2);                                 // 0x004BC39F
        x.fcomp(1);                                // 0x004BC3A1 fcomp st(1)
        sw = x.fnstsw();                           // 0x004BC3A3
        if (even_parity(static_cast<uint8_t>(sw >> 8) & 0x5)) // 0x004BC3A5/3A8 jp
            goto round_done;
        if (sig < 0)                               // 0x004BC3AC jl
            goto round_done;
        if (sig > 0)                               // 0x004BC3AE jg
            goto round_loop_entry;
        if (static_cast<uint32_t>(sig) < 10u)       // 0x004BC3B3 jb
            goto round_done;
    round_loop_entry:
        x.fld(g_const1eMinus35);                   // 0x004BC3B5
    round_loop:
        x.fcom(1);                                 // 0x004BC3BF
        sw = x.fnstsw();                           // 0x004BC3C1
        if ((sw >> 8) & 0x1)                        // 0x004BC3C3 test ah,1
            goto round_pop;
        if (exp10 >= 0x1388u)                       // 0x004BC3CE jae
            goto round_pop;
        sig -= 10;                                 // 0x004BC3D0 add esi,-10 / 0x004BC3D5 adc ecx,-1
        x.fxch(1);                                 // 0x004BC3D3
        x.fmul(2);                                 // 0x004BC3D8 fmul st,st(2)
        exp10 += 10;                               // 0x004BC3DA
        if (sig > 0)                               // 0x004BC3DF jg
            goto round_again;
        if (sig < 0)                               // 0x004BC3E1 jl
            goto round_final;
        if (static_cast<uint32_t>(sig) >= 10u)      // 0x004BC3E6 jae
            goto round_again;
    round_final:
        x.fstp(1);                                 // 0x004BC3E8
        goto round_done;
    round_pop:
        x.fstp(0);                                 // 0x004BC3F7
        goto round_done;
    round_again:
        x.fxch(1);                                 // 0x004BC3BD
        goto round_loop;
    round_done:
        x.fstp(1);                                 // 0x004BC3EF
        if (negative)                              // 0x004BC3F1 je
            x.fchs();                              // 0x004BC3F3
    } else {
        x.fld(value);                              // 0x004BC3FB
    }

    // 0x004BC3FE-52: format string with an 'L' before the conversion letter.
    SprintfTailIo9 tail;                           // E2 = esp at 0x004BC3FE
    tail.fmt[0] = '%';                              // 0x004BC3FE
    char *p = &tail.fmt[1];                         // eax
    if (flags & 0x20u)                              // 0x004BC407
        *p++ = '+';                                // 0x004BC40C
    if (flags & 0x10u)                              // 0x004BC415
        *p++ = '#';                                // 0x004BC41A
    *reinterpret_cast<uint16_t *>(p) = 0x2A2Eu;     // 0x004BC424 ".*"
    p += 2;
    *p++ = 'L';                                    // 0x004BC429
    char conv;
    switch (flags & 0x3000u) {                      // 0x004BC41E
    case 0x2000u: conv = 'f'; break;                // 0x004BC435
    case 0x3000u: conv = 'a'; break;                // 0x004BC441
    case 0x1000u: conv = 'e'; break;                // 0x004BC44B
    default:      conv = 'g'; break;
    }
    *p = conv;                                     // 0x004BC455
    p[1] = 0;                                      // 0x004BC465

    // 0x004BC452-70: sprintf_s(buf, 0x6C, fmt, digits, value); here the
    // buffer [E2+0x48] is 8 bytes after the format string [E2+0x40].
    double rounded;
    x.fstpMem(&rounded);                           // 0x004BC458 fstp qword [esp]
    int n = g_sprintf_s(tail.buf, 0x6C, tail.fmt, tail.digits, rounded); // 0x004BC470

    // 0x004BC476-9C: the same 11-argument writer.
    helper_num_put_004BC640(tail.slot00,                            // a1  [E2+0x24]
                            tail.slot14,                            // a2  [E2+0x38]
                            a0C, a10,                               // a3, a4
                            reinterpret_cast<uint32_t>(ios),        // a5
                            fill,                                   // a6
                            tail.slot0C,                            // a7  [E2+0x30]
                            tail.slot00,                            // a8  [E2+0x24]
                            exp10,                                  // a9
                            static_cast<uint32_t>(sig),             // a10
                            static_cast<uint32_t>(n));              // a11
    __security_check_cookie(g_securityCookie);
    return out->first;                             // 0x004BC4AA
}
    }
}
