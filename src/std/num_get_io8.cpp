// ---------------------------------------------------------------------------
// num_get_io8.cpp - four mid-function entries of the num_get do_get rows
// (B04-std cont-io8).
//
// Every row here is a fragment: it reads and writes slots of the enclosing
// do_get frame, drives the caller's input-iterator object (esi) and ends with
// the enclosing row's SEH epilogue and `ret`.  The frame bundles in
// num_get_io8.h document each [ebp-0xNN] slot the fragment touches; the
// parser object is shared.  No behaviour is invented: where a slot's role is
// not shown by the fragment it is named neutrally and marked so.
// ---------------------------------------------------------------------------
#include "mkdx/std/num_get_io8.h"
namespace mkdx {
    namespace stdx {
// ===========================================================================
// 0x008B4AD4 - hex-digit / exponent scan tail of a narrow do_get
// ===========================================================================
// Entered with esi = input iterator, ebp = enclosing frame, edi = output
// cursor.  It keeps scanning hex digits, accepts a 'p'/'P' exponent marker
// with a sign, then decimal exponent digits, and finishes the row: terminate
// the buffer, store the digit count and destroy the string.
// @lift 008B4AD4
// @this esi
// @class NumGetParserIo8
// @branches 25
// @indirect 0
void num_get__member_008B4AD4(NumGetFrameB4AD4 &f, NumGetParserIo8 &p,
                              char *out)
{
    uint32_t digits = 0;                       // ebx: hex-digit count

    if (f.flag49 == 0)                         // 0x008B4AD8  je 0x008B4C0C
        goto finish;
    if (num_get__helper_00835760(&p, f.slot58) != 0) // 0x008B4AE3..EA
        goto finish;
    if (p.atEnd == 0)                          // 0x008B4AF0..F7
        helper_time_get_00835550(&p);
    if (p.ch != 'p') {                         // 0x008B4AFC..00
        if (p.atEnd == 0)                      // 0x008B4B02..08
            helper_time_get_00835550(&p);
        if (p.ch != 'P')                       // 0x008B4B0F..13
            goto finish;
    }
    *out++ = 'p';                             // 0x008B4B19..1E
    helper_time_get_00835500(&p);              // 0x008B4B1F

    // 0x008B4B24-64: optional exponent sign.
    if (num_get__helper_00835760(&p, f.slot58) == 0) {
        f.flag49 = 0;                          // 0x008B4B29
        digits = 0;                            // 0x008B4B2D  xor ebx, ebx
        if (p.atEnd == 0)                       // 0x008B4B38..3F
            helper_time_get_00835550(&p);
        if (p.ch == '+') {                     // 0x008B4B44..4D
            *out = '+';
        } else {
            if (p.atEnd == 0)                  // 0x008B4B4F..56
                helper_time_get_00835550(&p);
            if (p.ch != '-')                   // 0x008B4B5B..5F
                goto afterSign;
            *out = '-';                        // 0x008B4B61
        }
        out++;                                 // 0x008B4B64..66
        helper_time_get_00835500(&p);          // 0x008B4B67
    }
afterSign:
    // 0x008B4B6C-B2: skip leading zeros.
    if (num_get__helper_00835760(&p, f.slot58) == 0) {
        for (;;) {
            if (p.atEnd == 0)                  // 0x008B4B7E..85
                helper_time_get_00835550(&p);
            if (p.ch != '0')                   // 0x008B4B8A..8E
                break;
            f.flag49 = 1;                      // 0x008B4B92
            helper_time_get_00835500(&p);      // 0x008B4B96
            if (num_get__helper_00835760(&p, f.slot58) != 0) // 0x008B4BA5..A7
                break;
        }
        if (f.flag49 != 0) {                   // 0x008B4BA9-AE
            *out++ = '0';
        }
    }
    // 0x008B4BFE-C0A: remaining digits, up to eight kept.
    while (num_get__helper_00835760(&p, f.slot58) == 0) {
        if (p.atEnd == 0)                       // 0x008B4BB4-BB
            helper_time_get_00835550(&p);
        if (static_cast<int8_t>(p.ch) < '0')   // 0x008B4BC5  jl
            goto finish;
        if (p.atEnd == 0)                       // 0x008B4BC7-CE
            helper_time_get_00835550(&p);
        if (static_cast<int8_t>(p.ch) > '9')   // 0x008B4BD8  jg
            goto finish;
        if (digits < 8) {                      // 0x008B4BDD  jge
            if (p.atEnd == 0)                  // 0x008B4BDF-E7
                helper_time_get_00835550(&p);
            *out++ = static_cast<char>(p.ch);   // 0x008B4BEC-F2
            digits++;
        }
        f.flag49 = 1;                          // 0x008B4BF5
        helper_time_get_00835500(&p);          // 0x008B4BF9
    }

finish:
    // 0x008B4C0C-1B: on failure restore the saved cursor.
    if (f.flag51 != 0 || f.flag49 == 0)
        out = f.savedOut74;
    *out = 0;                                  // 0x008B4C21
    *f.slot68 = f.slot64;                      // 0x008B4C26
    std_string_assign_n(&f.str48, 1, 0);        // 0x008B4C2D
    __security_check_cookie_report();          // 0x008B4C34
}
// ===========================================================================
// 0x008B5600 - fraction / exponent tail of a narrow do_get
// ===========================================================================
// Entered with esi = input iterator, ebp = enclosing frame.  It handles the
// decimal point, skips leading zeros while adjusting the exponent, copies up
// to 0x24 significant digits, accepts an 'e'/'E' exponent with sign and up to
// eight exponent digits, then finishes the row.
// @lift 008B5600
// @this esi
// @class NumGetParserIo8
// @branches 41
// @indirect 1
void num_get__member_008B5600(NumGetFrameB5600 &f, NumGetParserIo8 &p)
{
    typedef uint8_t (*CharGetter)(void *);
    uint32_t digits = 0;                        // ebx: significant-digit count

    // 0x008B5600-3C: the decimal point, compared against the facet's own.
    if (num_get__helper_00835760(&p, f.slot58) == 0) {
        if (p.atEnd == 0)                       // 0x008B560E-15
            helper_time_get_00835550(&p);
        void **facetVtbl = *reinterpret_cast<void ***>(f.facet64); // 0x008B561A-1D
        CharGetter facetChar = reinterpret_cast<CharGetter>(facetVtbl[1]);
        if (p.ch == facetChar(f.facet64)) {      // 0x008B5622-27
            const char *decimalPoint = *static_cast<const char *const *>(
                thunk_localeconv_008C6B34());    // 0x008B5629
            *f.out50++ = *decimalPoint;          // 0x008B5630-38
            helper_time_get_00835500(&p);        // 0x008B563C
        }
    }

    // 0x008B5641-88: skip leading zeros, adjusting the exponent.
    uint32_t edi = f.slot60;                     // 0x008B5645
    if (f.slot58 == 0) {
        for (;;) {
            if (num_get__helper_00835760(&p, edi) != 0) // 0x008B5670-77
                break;
            if (p.atEnd == 0)                    // 0x008B564C-54
                helper_time_get_00835550(&p);
            if (p.ch != '0')                    // 0x008B5659-5D
                break;
            f.count5C--;                        // 0x008B565F
            f.flag49 = 1;                       // 0x008B5664
            helper_time_get_00835500(&p);        // 0x008B5668
        }
    }
    if (f.count5C < 0) {                        // 0x008B5679-7D
        *f.out50++ = '0';
        f.count5C++;
    }

    // 0x008B568B-F3: significant digits, up to 0x24 kept.
    if (num_get__helper_00835760(&p, edi) == 0) {
        digits = f.slot58;                      // 0x008B5697
        for (;;) {
            if (p.atEnd == 0)                    // 0x008B569A-A2
                helper_time_get_00835550(&p);
            if (static_cast<int8_t>(p.ch) < '0') // 0x008B56AB  jl
                break;
            if (p.atEnd == 0)                    // 0x008B56AD-B5
                helper_time_get_00835550(&p);
            if (static_cast<int8_t>(p.ch) > '9') // 0x008B56BE  jg
                break;
            if (digits < 0x24) {                 // 0x008B56C3  jge
                if (p.atEnd == 0)               // 0x008B56C5-CD
                    helper_time_get_00835550(&p);
                *f.out50++ = static_cast<char>(p.ch); // 0x008B56D2-DB
                digits++;
            }
            f.flag49 = 1;                        // 0x008B56E0
            helper_time_get_00835500(&p);        // 0x008B56E4
            if (num_get__helper_00835760(&p, edi) != 0) // 0x008B56EC-F3
                break;
        }
    }

    // 0x008B56F5-8C: the exponent marker and its sign.
    if (f.flag49 == 0)                          // 0x008B56F9  je 0x008B583A
        goto finish;
    if (num_get__helper_00835760(&p, edi) != 0) // 0x008B5702-09
        goto finish;
    if (p.atEnd == 0)                            // 0x008B570F-16
        helper_time_get_00835550(&p);
    if (p.ch != 'e') {                          // 0x008B571B-1F
        if (p.atEnd == 0)                       // 0x008B5721-29
            helper_time_get_00835550(&p);
        if (p.ch != 'E')                       // 0x008B572E-32
            goto finish;
    }
    *f.out50++ = 'e';                           // 0x008B5738-40
    helper_time_get_00835500(&p);                // 0x008B5743
    f.flag49 = 0;                               // 0x008B574B
    digits = 0;                                 // 0x008B574F  xor ebx, ebx
    if (num_get__helper_00835760(&p, edi) == 0) {
        if (p.atEnd == 0)                       // 0x008B575A-61
            helper_time_get_00835550(&p);
        if (p.ch == '+') {                      // 0x008B5766-6A
            *f.out50 = '+';                     // 0x008B576F
        } else {
            if (p.atEnd == 0)                   // 0x008B5774-7B
                helper_time_get_00835550(&p);
            if (p.ch != '-')                    // 0x008B5780-84
                goto afterExpSign;
            *f.out50 = '-';                     // 0x008B5789
        }
        f.out50++;                              // 0x008B578C
        helper_time_get_00835500(&p);           // 0x008B5791
    }
afterExpSign:
    // 0x008B5796-DD: exponent leading zeros.
    if (num_get__helper_00835760(&p, edi) == 0) {
        for (;;) {
            if (p.atEnd == 0)                   // 0x008B57A6-AD
                helper_time_get_00835550(&p);
            if (p.ch != '0')                    // 0x008B57B2-B6
                break;
            f.flag49 = 1;                       // 0x008B57BA
            helper_time_get_00835500(&p);        // 0x008B57BE
            if (num_get__helper_00835760(&p, edi) != 0) // 0x008B57CB-CD
                break;
        }
        if (f.flag49 != 0) {                    // 0x008B57CF-D2
            *f.out50++ = '0';
        }
    }
    // 0x008B582E-38: exponent digits, up to eight kept.
    while (num_get__helper_00835760(&p, edi) == 0) {
        if (p.atEnd == 0)                        // 0x008B57DF-E7
            helper_time_get_00835550(&p);
        if (static_cast<int8_t>(p.ch) < '0')    // 0x008B57F0  jl
            goto finish;
        if (p.atEnd == 0)                        // 0x008B57F2-FA
            helper_time_get_00835550(&p);
        if (static_cast<int8_t>(p.ch) > '9')    // 0x008B5803  jg
            goto finish;
        if (digits < 8) {                       // 0x008B5808  jge
            if (p.atEnd == 0)                   // 0x008B580A-12
                helper_time_get_00835550(&p);
            *f.out50++ = static_cast<char>(p.ch); // 0x008B5817-20
            digits++;
        }
        f.flag49 = 1;                           // 0x008B5825
        helper_time_get_00835500(&p);           // 0x008B5829
    }

finish:
    // 0x008B583A-55: terminate at the cursor or at the saved start.
    char *term = (f.flag51 != 0 || f.flag49 == 0) ? f.slot68 : f.out50;
    *term = 0;                                  // 0x008B5855
    std_string_assign_n(&f.str48, 1, 0);         // 0x008B5858
    __security_check_cookie_report();           // 0x008B5860
}
// ===========================================================================
// 0x008BC7D4 - fraction / exponent tail of a 2-byte-character do_get
// ===========================================================================
// Entered with esi = input iterator, ebp = enclosing frame (edi is written
// before it is read).  Same shape as 0x008B5600 but the characters are
// 2-byte words and the iteration helpers are the 0x008B6E* family.
// @lift 008BC7D4
// @this esi
// @class NumGetParserIo8
// @branches 40
// @indirect 1
void num_get__member_008BC7D4(NumGetFrameBC7D4 &f, NumGetParserIo8 &p)
{
    typedef uint16_t (*WCharGetter)(void *);
    uint32_t end = f.end64;                    // ebx, until the exponent marker
    uint32_t digits = 0;                       // edi, then ebx in the exponent

    // 0x008BC7D4-818: the decimal point, compared against the facet's own.
    if (!std_istreambuf_iterator_equal(&p, end)) { // 0x008BC7DA-E1
        if (p.atEnd == 0)                      // 0x008BC7E3-EA
            locale_facet_cache_init(&p);
        void **facetVtbl = *reinterpret_cast<void ***>(f.facet70); // 0x008BC7EF-F2
        WCharGetter facetChar = reinterpret_cast<WCharGetter>(facetVtbl[1]);
        uint16_t w = p.wch;                    // 0x008BC7F4
        if (w == facetChar(f.facet70)) {        // 0x008BC7F8-FE
            const char *decimalPoint = *static_cast<const char *const *>(
                thunk_localeconv_008C6B34());   // 0x008BC800
            *f.out50++ = *decimalPoint;         // 0x008BC805-0F
            helper_time_get_008B6E9D(&p);       // 0x008BC813
        }
    }

    // 0x008BC818-68: leading zeros when the count is zero.
    digits = f.limit60;                        // 0x008BC818
    if (digits == 0) {
        for (;;) {
            if (std_istreambuf_iterator_equal(&p, end)) // 0x008BC84D-54
                break;
            if (p.atEnd == 0)                   // 0x008BC825-2D
                locale_facet_cache_init(&p);
            if (p.wch != static_cast<uint16_t>(f.zero58)) // 0x008BC836-3A
                break;
            f.count5C--;                       // 0x008BC83C
            f.flag49 = 1;                      // 0x008BC841
            helper_time_get_008B6E9D(&p);       // 0x008BC845
        }
        if (f.count5C < 0) {                    // 0x008BC856-5A
            *f.out50++ = '0';
            f.count5C++;
        }
    }

    // 0x008BC86A-D5: significant digits, up to 0x24 kept.
    while (!std_istreambuf_iterator_equal(&p, end)) { // 0x008BC8CB-D5
        if (p.atEnd == 0)                       // 0x008BC86A-72
            locale_facet_cache_init(&p);
        if (f.zero58 > p.wch)                  // 0x008BC87F  ja
            break;
        if (p.atEnd == 0)                       // 0x008BC881-89
            locale_facet_cache_init(&p);
        if (static_cast<int32_t>(p.wch) >
            static_cast<int32_t>(f.zero58 + 9)) // 0x008BC89B  jg
            break;
        if (digits < 0x24) {                    // 0x008BC8A0  jge
            if (p.atEnd == 0)                  // 0x008BC8A2-AA
                locale_facet_cache_init(&p);
            *f.out50++ = static_cast<char>(p.wch - f.zero58 + '0'); // 0x008BC8AF-BD
            digits++;
        }
        f.flag49 = 1;                          // 0x008BC8C2
        helper_time_get_008B6E9D(&p);           // 0x008BC8C6
    }

    // 0x008BC8D7-93E: the exponent marker.
    if (f.flag49 == 0)                          // 0x008BC8DB  je 0x008BCA7F
        goto finish;
    if (std_istreambuf_iterator_equal(&p, end)) // 0x008BC8EB
        goto finish;
    if (p.atEnd == 0)                           // 0x008BC8F1-F8
        locale_facet_cache_init(&p);
    if (p.wch != std_maklocchr_008B5F15('e', 0, f.loc6C)) { // 0x008BC910
        if (p.atEnd == 0)                      // 0x008BC915-1D
            locale_facet_cache_init(&p);
        if (p.wch != std_maklocchr_008B5F15('E', 0, f.loc6C)) // 0x008BC938
            goto finish;
    }
    *f.out50++ = 'e';                          // 0x008BC93E-46
    helper_time_get_008B6E9D(&p);               // 0x008BC949
    f.flag49 = 0;                              // 0x008BC953
    digits = 0;                                // 0x008BC957  xor ebx, ebx

    // 0x008BC94E-BD: exponent sign.
    if (!std_istreambuf_iterator_equal(&p, f.end64)) { // 0x008BC9C8-CF
        if (p.atEnd == 0)                      // 0x008BC962-69
            locale_facet_cache_init(&p);
        if (p.wch == std_maklocchr_008B5F15('+', 0, f.loc6C)) { // 0x008BC981
            *f.out50 = '+';
        } else {
            if (p.atEnd == 0)                  // 0x008BC98E-95
                locale_facet_cache_init(&p);
            if (p.wch != std_maklocchr_008B5F15('-', 0, f.loc6C)) // 0x008BC9AD
                goto afterSign;
            *f.out50 = '-';
        }
        f.out50++;                             // 0x008BC9B8
        helper_time_get_008B6E9D(&p);           // 0x008BC9BD
    }
afterSign:
    // 0x008BC9D5-CA10: exponent leading zeros.
    if (!std_istreambuf_iterator_equal(&p, f.end64)) { // 0x008BC9C8-CF
        for (;;) {
            if (p.atEnd == 0)                  // 0x008BC9D5-DC
                locale_facet_cache_init(&p);
            if (p.wch != static_cast<uint16_t>(f.zero58)) // 0x008BC9E5-E9
                break;
            f.flag49 = 1;                      // 0x008BC9ED
            helper_time_get_008B6E9D(&p);       // 0x008BC9F1
            if (std_istreambuf_iterator_equal(&p, f.end64)) // 0x008BC9F9-CA00
                break;
        }
    }
    if (f.flag49 == 0)                          // 0x008BCA05  je 0x008BCA73
        goto finish;
    *f.out50++ = '0';                          // 0x008BCA07-0D

    // 0x008BCA73-7D / body 0x008BCA12-6E: exponent digits, up to eight kept.
    while (!std_istreambuf_iterator_equal(&p, f.end64)) {
        if (p.atEnd == 0)                       // 0x008BCA12-1A
            locale_facet_cache_init(&p);
        if (f.zero58 > p.wch)                  // 0x008BCA27  ja
            goto finish;
        if (p.atEnd == 0)                       // 0x008BCA29-31
            locale_facet_cache_init(&p);
        if (static_cast<int32_t>(p.wch) >
            static_cast<int32_t>(f.zero58 + 9)) // 0x008BCA43  jg
            goto finish;
        if (digits < 8) {                       // 0x008BCA48  jge
            if (p.atEnd == 0)                  // 0x008BCA4A-52
                locale_facet_cache_init(&p);
            *f.out50++ = static_cast<char>(p.wch - f.zero58 + '0'); // 0x008BCA57-65
            digits++;
        }
        f.flag49 = 1;                          // 0x008BCA6A
        helper_time_get_008B6E9D(&p);           // 0x008BCA6E
    }

finish:
    // 0x008BCA7F-9D: terminate at the cursor or at the saved start.
    char *term = (f.flag51 != 0 || f.flag49 == 0) ? f.slot68 : f.out50;
    *term = 0;                                 // 0x008BCA9A
    std_string_assign_n(&f.str48, 1, 0);        // 0x008BCA9D
    __security_check_cookie_report();          // 0x008BCAA5
}
// ===========================================================================
// 0x008BD6AF - fraction / exponent tail of a 2-byte-character do_get
// (instruction-identical twin of 0x008BC7D4: normalized diff of the lifts
// and of the PE disassemblies shows no difference; same call targets)
// ===========================================================================
// Entered with esi = input iterator, ebp = enclosing frame (edi is written
// before it is read).  Same shape as 0x008B5600 but the characters are
// 2-byte words and the iteration helpers are the 0x008B6E* family.
// @lift 008BD6AF
// @this esi
// @class NumGetParserIo8
// @branches 40
// @indirect 1
void num_get__member_008BD6AF(NumGetFrameBC7D4 &f, NumGetParserIo8 &p)
{
    typedef uint16_t (*WCharGetter)(void *);
    uint32_t end = f.end64;                    // ebx, until the exponent marker
    uint32_t digits = 0;                       // edi, then ebx in the exponent

    // 0x008BD6AF-6F3: the decimal point, compared against the facet's own.
    if (!std_istreambuf_iterator_equal(&p, end)) { // 0x008BD6B5-BC
        if (p.atEnd == 0)                      // 0x008BD6BE-C5
            locale_facet_cache_init(&p);
        void **facetVtbl = *reinterpret_cast<void ***>(f.facet70); // 0x008BD6CA-CD
        WCharGetter facetChar = reinterpret_cast<WCharGetter>(facetVtbl[1]);
        uint16_t w = p.wch;                    // 0x008BD6CF
        if (w == facetChar(f.facet70)) {        // 0x008BD6D3-D9
            const char *decimalPoint = *static_cast<const char *const *>(
                thunk_localeconv_008C6B34());   // 0x008BD6DB
            *f.out50++ = *decimalPoint;         // 0x008BD6E0-EA
            helper_time_get_008B6E9D(&p);       // 0x008BD6EE
        }
    }

    // 0x008BD6F3-743: leading zeros when the count is zero.
    digits = f.limit60;                        // 0x008BD6F3
    if (digits == 0) {
        for (;;) {
            if (std_istreambuf_iterator_equal(&p, end)) // 0x008BD728-2F
                break;
            if (p.atEnd == 0)                   // 0x008BD700-08
                locale_facet_cache_init(&p);
            if (p.wch != static_cast<uint16_t>(f.zero58)) // 0x008BD711-15
                break;
            f.count5C--;                       // 0x008BD717
            f.flag49 = 1;                      // 0x008BD71C
            helper_time_get_008B6E9D(&p);       // 0x008BD720
        }
        if (f.count5C < 0) {                    // 0x008BD731-35
            *f.out50++ = '0';
            f.count5C++;
        }
    }

    // 0x008BD745-B0: significant digits, up to 0x24 kept.
    while (!std_istreambuf_iterator_equal(&p, end)) { // 0x008BD7A6-B0
        if (p.atEnd == 0)                       // 0x008BD745-4D
            locale_facet_cache_init(&p);
        if (f.zero58 > p.wch)                  // 0x008BD75A  ja
            break;
        if (p.atEnd == 0)                       // 0x008BD75C-64
            locale_facet_cache_init(&p);
        if (static_cast<int32_t>(p.wch) >
            static_cast<int32_t>(f.zero58 + 9)) // 0x008BD776  jg
            break;
        if (digits < 0x24) {                    // 0x008BD77B  jge
            if (p.atEnd == 0)                  // 0x008BD77D-85
                locale_facet_cache_init(&p);
            *f.out50++ = static_cast<char>(p.wch - f.zero58 + '0'); // 0x008BD78A-98
            digits++;
        }
        f.flag49 = 1;                          // 0x008BD79D
        helper_time_get_008B6E9D(&p);           // 0x008BD7A1
    }

    // 0x008BD7B2-819: the exponent marker.
    if (f.flag49 == 0)                          // 0x008BD7B6  je 0x008BD95A
        goto finish;
    if (std_istreambuf_iterator_equal(&p, end)) // 0x008BD7C6
        goto finish;
    if (p.atEnd == 0)                           // 0x008BD7CC-D3
        locale_facet_cache_init(&p);
    if (p.wch != std_maklocchr_008B5F15('e', 0, f.loc6C)) { // 0x008BD7EB
        if (p.atEnd == 0)                      // 0x008BD7F0-F8
            locale_facet_cache_init(&p);
        if (p.wch != std_maklocchr_008B5F15('E', 0, f.loc6C)) // 0x008BD813
            goto finish;
    }
    *f.out50++ = 'e';                          // 0x008BD819-21
    helper_time_get_008B6E9D(&p);               // 0x008BD824
    f.flag49 = 0;                              // 0x008BD82E
    digits = 0;                                // 0x008BD832  xor ebx, ebx

    // 0x008BD829-98: exponent sign.
    if (!std_istreambuf_iterator_equal(&p, f.end64)) { // 0x008BD8A3-AA
        if (p.atEnd == 0)                      // 0x008BD83D-44
            locale_facet_cache_init(&p);
        if (p.wch == std_maklocchr_008B5F15('+', 0, f.loc6C)) { // 0x008BD85C
            *f.out50 = '+';
        } else {
            if (p.atEnd == 0)                  // 0x008BD869-70
                locale_facet_cache_init(&p);
            if (p.wch != std_maklocchr_008B5F15('-', 0, f.loc6C)) // 0x008BD888
                goto afterSign;
            *f.out50 = '-';
        }
        f.out50++;                             // 0x008BD893
        helper_time_get_008B6E9D(&p);           // 0x008BD898
    }
afterSign:
    // 0x008BD8B0-D8EB: exponent leading zeros.
    if (!std_istreambuf_iterator_equal(&p, f.end64)) { // 0x008BD8A3-AA
        for (;;) {
            if (p.atEnd == 0)                  // 0x008BD8B0-B7
                locale_facet_cache_init(&p);
            if (p.wch != static_cast<uint16_t>(f.zero58)) // 0x008BD8C0-C4
                break;
            f.flag49 = 1;                      // 0x008BD8C8
            helper_time_get_008B6E9D(&p);       // 0x008BD8CC
            if (std_istreambuf_iterator_equal(&p, f.end64)) // 0x008BD8D4-D8DB
                break;
        }
    }
    if (f.flag49 == 0)                          // 0x008BD8E0  je 0x008BD94E
        goto finish;
    *f.out50++ = '0';                          // 0x008BD8E2-E8

    // 0x008BD94E-58 / body 0x008BD8ED-949: exponent digits, up to eight kept.
    while (!std_istreambuf_iterator_equal(&p, f.end64)) {
        if (p.atEnd == 0)                       // 0x008BD8ED-F5
            locale_facet_cache_init(&p);
        if (f.zero58 > p.wch)                  // 0x008BD902  ja
            goto finish;
        if (p.atEnd == 0)                       // 0x008BD904-0C
            locale_facet_cache_init(&p);
        if (static_cast<int32_t>(p.wch) >
            static_cast<int32_t>(f.zero58 + 9)) // 0x008BD91E  jg
            goto finish;
        if (digits < 8) {                       // 0x008BD923  jge
            if (p.atEnd == 0)                  // 0x008BD925-2D
                locale_facet_cache_init(&p);
            *f.out50++ = static_cast<char>(p.wch - f.zero58 + '0'); // 0x008BD932-40
            digits++;
        }
        f.flag49 = 1;                          // 0x008BD945
        helper_time_get_008B6E9D(&p);           // 0x008BD949
    }

finish:
    // 0x008BD95A-78: terminate at the cursor or at the saved start.
    char *term = (f.flag51 != 0 || f.flag49 == 0) ? f.slot68 : f.out50;
    *term = 0;                                 // 0x008BD975
    std_string_assign_n(&f.str48, 1, 0);        // 0x008BD978
    __security_check_cookie_report();          // 0x008BD980
}
    }
}
