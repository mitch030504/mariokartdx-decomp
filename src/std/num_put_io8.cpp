// ---------------------------------------------------------------------------
// num_put_io8.cpp - slot 8 of the two num_put facets (B04-std cont-io8).
//
//   0x008BF89B  num_put<wchar_t>          (vtable 0x00944B70)
//   0x008C1C3E  num_put<unsigned short>   (vtable 0x00944C40)
//
// Both are the same body with different helper targets, verified by a
// normalized diff of the PE disassemblies (only call targets and
// intra-function addresses differ).  The body is a do_put-style row: when the
// boolalpha flag is clear it forwards its six argument words to the do_put
// slot at vtable +0x1C; when it is set it builds the facet's true/false text,
// pads it to the width and writes it out.
//
// The SEH prologue/epilogue (__EH_prolog3_GS / __security_check_cookie_report)
// are compiler scaffolding: they are called so the call graph stays complete,
// but the fs:[0] chain and the [ebp-4] state word are not modelled.
// ---------------------------------------------------------------------------
#include "mkdx/std/num_put_io8.h"
namespace mkdx {
    namespace stdx {
// ===========================================================================
// 0x008BF89B - num_put<wchar_t> do_put row, slot 8 of vtable 0x00944B70
// ===========================================================================
// @lift 008BF89B
// @this ecx
// @class num_put_facet_io8
// @branches 8
// @indirect 1
uint32_t num_put__vslot8_00944B70(OutIterPairIo8 *out, uint32_t a0C,
                                  uint32_t a10, basic_ios_io8 *ios,
                                  uint16_t fill, uint8_t value, void *self)
{
    __EH_prolog3_GS(0x58, reinterpret_cast<void *>(0x008F2313)); // 0x008BF89B

    OutIterPairIo8 *outSaved = out;             // [ebp-0x50]
    const uint16_t fillSaved = fill;            // [ebp-0x54]
    void *const selfSaved = self;               // [ebp-0x4C]

    if ((ios->flags & 0x4000u) == 0) {          // 0x008BF8C1  boolalpha clear
        // 0x008BF8C3-D3: forward the six argument words to vtable slot at
        // +0x1C and return the first word unchanged.
        typedef uint32_t (*DoPutLong)(void *, OutIterPairIo8 *, uint32_t,
                                      uint32_t, basic_ios_io8 *, uint32_t,
                                      uint32_t);
        DoPutLong putLong = reinterpret_cast<DoPutLong>(
            (*reinterpret_cast<void ***>(self))[7]); // [edx+0x1C]
        putLong(self, out, a0C, a10, ios, fill, value);
        return reinterpret_cast<uint32_t>(outSaved); // 0x008BF8D6
    }

    // 0x008BF8DD-FA: copy the locale out of the ios object, fetch the facet
    // from it and destroy the copy.
    void *localeTmp = nullptr;                 // [ebp-0x60]
    helper_num_get_00429700(ios, &localeTmp);  // 0x008BF8E3
    void *facet = msg_bad_cast_008B7E00(&localeTmp); // 0x008BF8EE
    void *const facetSaved = facet;             // [ebp-0x58]
    helper_num_get_0042A0D0(&localeTmp);        // 0x008BF8FA

    // 0x008BF901-0B: default-construct the 2-byte-char string (SSO, cap 7).
    StringTempIo8 text;                        // [ebp-0x2C]
    text.cap = 7;                              // 0x008BF901
    text.size = 0;                             // 0x008BF908
    text.storage[0] = 0;                       // 0x008BF90B

    // 0x008BF90F-35: fetch the facet's true/false text into a temporary.
    StringTempIo8 tmp;                         // [ebp-0x48]
    if (value != 0)
        std_positive_sign_008B8B10(facetSaved, &tmp); // 0x008BF921 (vtable +0x14)
    else
        std_curr_symbol_008B8F82(facetSaved, &tmp);   // 0x008BF92C (vtable +0x10)
    // 0x008BF935-39: assign the temporary into the working string, then
    // 0x008BF93E-47: destroy the temporary.
    uses_crt_00469800(&text, &tmp);             // 0x008BF939
    money_get__helper_0040FEA0(&tmp, 1, 0);     // 0x008BF947

    // 0x008BF94C-66: padding count from width, precision and text length.
    const uint32_t width = ios->width;          // 0x008BF94C
    uint32_t pad = 0;                          // edi
    if ((int32_t)ios->precision >= 0) {         // 0x008BF952  jl
        if ((int32_t)ios->precision > 0 || width != 0) { // 0x008BF954 jg / 958 jbe
            if (width > text.size)             // 0x008BF95D  jbe
                pad = width - text.size;       // 0x008BF95F-62
        }
    }

    // 0x008BF968-99: unless the adjust field is left, pad before the text.
    if ((ios->flags & 0x1C0u) != 0x40u) {       // 0x008BF973  je
        OutIterPairIo8 padded;                 // [ebp-0x64]
        OutIterPairIo8 *r = helper_num_put_008B7888(
            selfSaved, &padded, a0C, a10, fillSaved, pad); // 0x008BF986
        a0C = r->first;                        // 0x008BF98B
        a10 = r->second;                       // 0x008BF990
        pad = 0;                               // 0x008BF999
    }

    // 0x008BF99B-A7: the string's data, honouring the SSO threshold (cap 8).
    const uint16_t *data = text.cap >= 8
        ? *reinterpret_cast<const uint16_t *const *>(text.storage)
        : text.storage;                        // 0x008BF9A2  jae

    // 0x008BF9A7-DF: write the text, reset width/precision, pad the rest.
    OutIterPairIo8 written;                    // [ebp-0x5C]
    OutIterPairIo8 *w = std_put_008B7850(
        selfSaved, &written, a0C, a10, data, text.size); // 0x008BF9B8
    a0C = w->first;                            // 0x008BF9BD
    a10 = w->second;                           // 0x008BF9C6
    ios->width = 0;                            // 0x008BF9D4
    ios->precision = 0;                        // 0x008BF9D7
    helper_num_put_008B7888(selfSaved, out, a0C, a10, fillSaved, pad); // 0x008BF9DA

    money_get__helper_0040FEA0(&text, 1, 0);    // 0x008BF9E8
    uint32_t result = reinterpret_cast<uint32_t>(outSaved); // 0x008BF9ED
    __security_check_cookie_report();          // 0x008BF9F0
    return result;
}
// ===========================================================================
// 0x008C1C3E - num_put<unsigned short> do_put row, slot 8 of vtable 0x00944C40
// ===========================================================================
// @lift 008C1C3E
// @this ecx
// @class num_put_facet_io8
// @branches 8
// @indirect 1
uint32_t num_put__vslot8_00944C40(OutIterPairIo8 *out, uint32_t a0C,
                                  uint32_t a10, basic_ios_io8 *ios,
                                  uint16_t fill, uint8_t value, void *self)
{
    __EH_prolog3_GS(0x58, reinterpret_cast<void *>(0x008F2628)); // 0x008C1C3E

    OutIterPairIo8 *outSaved = out;             // [ebp-0x50]
    const uint16_t fillSaved = fill;            // [ebp-0x54]
    void *const selfSaved = self;               // [ebp-0x4C]

    if ((ios->flags & 0x4000u) == 0) {          // 0x008C1C64  boolalpha clear
        // 0x008C1C66-76: forward the six argument words to vtable slot at
        // +0x1C and return the first word unchanged.
        typedef uint32_t (*DoPutLong)(void *, OutIterPairIo8 *, uint32_t,
                                      uint32_t, basic_ios_io8 *, uint32_t,
                                      uint32_t);
        DoPutLong putLong = reinterpret_cast<DoPutLong>(
            (*reinterpret_cast<void ***>(self))[7]); // [edx+0x1C]
        putLong(self, out, a0C, a10, ios, fill, value);
        return reinterpret_cast<uint32_t>(outSaved); // 0x008C1C79
    }

    // 0x008C1C80-9D: copy the locale out of the ios object, fetch the facet
    // from it and destroy the copy.
    void *localeTmp = nullptr;                 // [ebp-0x60]
    helper_num_get_00429700(ios, &localeTmp);  // 0x008C1C86
    void *facet = msg_bad_cast_008B82E8(&localeTmp); // 0x008C1C91
    void *const facetSaved = facet;             // [ebp-0x58]
    helper_num_get_0042A0D0(&localeTmp);        // 0x008C1C9D

    // 0x008C1CA4-AE: default-construct the 2-byte-char string (SSO, cap 7).
    StringTempIo8 text;                        // [ebp-0x2C]
    text.cap = 7;                              // 0x008C1CA4
    text.size = 0;                             // 0x008C1CAB
    text.storage[0] = 0;                       // 0x008C1CAE

    // 0x008C1CB2-D8: fetch the facet's true/false text into a temporary.
    StringTempIo8 tmp;                         // [ebp-0x48]
    if (value != 0)
        std_positive_sign_008B8B10(facetSaved, &tmp); // 0x008C1CC4 (vtable +0x14)
    else
        std_curr_symbol_008B8F82(facetSaved, &tmp);   // 0x008C1CCF (vtable +0x10)
    // 0x008C1CD8-DC: assign the temporary into the working string, then
    // 0x008C1CE1-EC: destroy the temporary.
    money_get__helper_008C0A8A(&text, &tmp);    // 0x008C1CDC
    money_get__tidy_008B6CC8(&tmp, 1, 0);       // 0x008C1CEA

    // 0x008C1CEF-09: padding count from width, precision and text length.
    const uint32_t width = ios->width;          // 0x008C1CEF
    uint32_t pad = 0;                          // edi
    if ((int32_t)ios->precision >= 0) {         // 0x008C1CF5  jl
        if ((int32_t)ios->precision > 0 || width != 0) { // 0x008C1CF7 jg / 1CFB jbe
            if (width > text.size)             // 0x008C1D00  jbe
                pad = width - text.size;       // 0x008C1D02-05
        }
    }

    // 0x008C1D0B-3C: unless the adjust field is left, pad before the text.
    if ((ios->flags & 0x1C0u) != 0x40u) {       // 0x008C1D16  je
        OutIterPairIo8 padded;                 // [ebp-0x64]
        OutIterPairIo8 *r = helper_num_put_008B7962(
            selfSaved, &padded, a0C, a10, fillSaved, pad); // 0x008C1D29
        a0C = r->first;                        // 0x008C1D2E
        a10 = r->second;                       // 0x008C1D33
        pad = 0;                               // 0x008C1D3C
    }

    // 0x008C1D3E-4A: the string's data, honouring the SSO threshold (cap 8).
    const uint16_t *data = text.cap >= 8
        ? *reinterpret_cast<const uint16_t *const *>(text.storage)
        : text.storage;                        // 0x008C1D45  jae

    // 0x008C1D4A-82: write the text, reset width/precision, pad the rest.
    OutIterPairIo8 written;                    // [ebp-0x5C]
    OutIterPairIo8 *w = std_put_008B792A(
        selfSaved, &written, a0C, a10, data, text.size); // 0x008C1D5B
    a0C = w->first;                            // 0x008C1D60
    a10 = w->second;                           // 0x008C1D69
    ios->width = 0;                            // 0x008C1D77
    ios->precision = 0;                        // 0x008C1D7A
    helper_num_put_008B7962(selfSaved, out, a0C, a10, fillSaved, pad); // 0x008C1D7D

    money_get__tidy_008B6CC8(&text, 1, 0);      // 0x008C1D8B
    uint32_t result = reinterpret_cast<uint32_t>(outSaved); // 0x008C1D90
    __security_check_cookie_report();          // 0x008C1D93
    return result;
}
// ===========================================================================
// 0x004BCC20 - printf conversion-spec builder (cdecl)
// ===========================================================================
// @lift 004BCC20
// @branches 5
// @indirect 0
char *helper_num_put_004BCC20(char *buf, const char *modifier, uint32_t flags)
{
    *buf = '%';                                // 0x004BCC29
    char *p = buf + 1;                          // 0x004BCC2C
    if (flags & 0x20u)                          // 0x004BCC2F..32  showpos
        *p++ = '+';                            // 0x004BCC34..37
    if (flags & 0x8u)                           // 0x004BCC38..3B  showbase
        *p++ = '#';                            // 0x004BCC3D..40
    if (*modifier != 'L') {                     // 0x004BCC49..4C
        *p++ = *modifier;                      // 0x004BCC4E..50
    } else {
        *reinterpret_cast<uint16_t *>(p) = 0x3649u; // 0x004BCC53  "I6"
        p[2] = '4';                            // 0x004BCC58
        p += 3;                                // 0x004BCC5C
    }
    uint32_t base = flags & 0xE00u;             // 0x004BCC61  basefield
    if (base == 0x400u) {                       // 0x004BCC67..6D  oct
        *p = 'o';                              // 0x004BCC70..73
    } else if (base != 0x800u) {                // 0x004BCC7C..82  not hex
        // 0x004BCC92-A2: the conversion letter from the uppercase flag; the
        // bytes always produce 'x' (0x78) or 'X' (0x58) here.
        uint8_t dl = static_cast<uint8_t>(flags);
        dl = static_cast<uint8_t>(dl + dl);
        dl = static_cast<uint8_t>(dl + dl);
        dl = static_cast<uint8_t>(dl + dl);
        dl = static_cast<uint8_t>(~dl);
        dl = static_cast<uint8_t>(dl & 0x20u);
        dl = static_cast<uint8_t>(dl | 0x58u);
        *p = static_cast<char>(dl);             // 0x004BCCA2
    } else {                                   // hex
        *p = modifier[1];                      // 0x004BCC84..89
    }
    p[1] = 0;                                  // 0x004BCC75 / 8B / A4
    return buf;                                // eax unchanged
}
    }
}
