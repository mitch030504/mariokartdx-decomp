#include "num_put_io2.h"
namespace mkdx {
    namespace stdx {
namespace {

inline std::uint32_t rd32(const char *p)
{
    return *reinterpret_cast<const std::uint32_t *>(p);
}

inline void wr32(char *p, std::uint32_t v)
{
    *reinterpret_cast<std::uint32_t *>(p) = v;
}

// c_str() of the SSO string facsimile: capacity < 0x10 means the inline buffer.
inline char *sso_data(string_sso &s)
{
    return (s.capacity < 0x10) ? s.buf : *reinterpret_cast<char **>(s.buf);
}

} // namespace
// Integer digit formatting for num_put: inserts the locale's grouping into the
// digit buffer, computes the width padding and emits the result through the
// facet.
//
// Formatting state (LIKELY, see ios_base_fmt): flags at +0x14 (adjustfield
// 0x1C0 is tested), 64-bit width at +0x20.  The grouping string is read as an
// SSO string (capacity at +0x14 of the object at [ebp-0x2C]); a grouping entry
// of CHAR_MAX (0x7F) ends the loop.  After the memmove the group-boundary byte
// is set to 0, exactly as the lift does (its role is not established).
// The virtual call [vptr+8] on the facet is LIKELY numpunct::thousands_sep.
// The SEH frame is scaffolding and is not reproduced beyond the two prolog /
// epilog calls.
// @lift 008B9A72
// @branches 20
// @indirect 1
void helper_num_put_008B9A72(int p08, int p0C, int p10, int p14,
                             void *fmtState, int fillWord,
                             const char *digits, int len)
{
    __EH_prolog3_GS(0x4C, reinterpret_cast<void *>(0x008F205E)); // SEH prolog

    char *fmt = static_cast<char *>(fmtState);
    int fill = fillWord & 0xFFFF;       // movzx of the word at [ebp+0x1C]
    int savedLen = len;                // [ebp-0x34]
    int savedB = p0C;                  // [ebp-0x44]
    int savedA = p08;                  // [ebp-0x48]

    // Copy the locale out of fmt+0x30 (refcounted), look the facet up, then
    // release the temporary (LIKELY use_facet sequence).
    void *localeCopy = nullptr;                  // [ebp-0x50]
    helper_num_get_00429700(fmt, &localeCopy);   // 0x00429700
    void *facet = msg_bad_cast_008B7E00(&localeCopy); // 0x008B7E00
    helper_num_get_0042A0D0(&localeCopy);        // 0x0042A0D0

    // Grouping spec of the facet's numpunct.
    string_sso grouping = {};
    std_grouping_008B8F69(facet, &grouping);        // 0x008B8F69

    char *pg = sso_data(grouping);
    int prefixLen = 0;                          // [ebp-0x38]
    const char first = digits[0];
    if (first == '+') {
        prefixLen = 1;
    } else if (first == '-') {
        prefixLen = 1;
    } else if (first == '0' && (digits[1] == 'x' || digits[1] == 'X')) {
        prefixLen = 2;
    }

    // Insert group boundaries from the right while the grouping entry fits
    // before the prefix.
    if (*pg != 0x7F) {                          // CHAR_MAX
        for (char *p = pg; *p != 0x7F && *p > 0; ++p) {
            const int g = *p;
            if (static_cast<unsigned>(g) >=
                static_cast<unsigned>(len - prefixLen))
                break;
            len -= g;
            const int n = savedLen - len + 1;
            thunk_memmove_s_008C6B40(             // 0x008C6B40
                const_cast<char *>(digits) + len + 1,
                static_cast<std::size_t>(n),
                const_cast<char *>(digits) + len,
                static_cast<std::size_t>(n));
            const_cast<char *>(digits)[len] = 0; // lift writes 0, not the separator
            ++savedLen;
        }
    }

    // Width padding: 64-bit width at +0x20; only its low word is subtracted.
    int pad = 0;                               // [ebp-0x30]
    if (static_cast<std::int32_t>(rd32(fmt + 0x24)) >= 0
        && (rd32(fmt + 0x24) != 0 || rd32(fmt + 0x20) != 0)
        && rd32(fmt + 0x20) > static_cast<std::uint32_t>(len))
        pad = static_cast<int>(rd32(fmt + 0x20)) - len;

    // Write-back slots for the iterators (two dwords each).
    int iterA = p10;                           // [ebp+0x10]
    int iterB = p14;                           // [ebp+0x14]
    int fillOut[2] = {0, 0};                    // [ebp-0x4C]
    int groupOut[2] = {0, 0};                   // [ebp-0x58]

    const std::uint32_t adjust = rd32(fmt + 0x14) & 0x1C0;
    if (adjust == 0x40) {
        // left: nothing before the digits
    } else if (adjust == 0x100) {
        // internal: sign/prefix first, then the fill
        std_putc_008B6B31(savedA, reinterpret_cast<void **>(fillOut),
                          iterA, iterB, digits, prefixLen); // 0x008B6B31
        iterA = fillOut[0];
        iterB = fillOut[1];
        digits += prefixLen;
        len -= prefixLen;
        num_put_fill_pad_a_008B7888(savedA, reinterpret_cast<void **>(fillOut),
                                    iterA, iterB, fill, static_cast<unsigned>(pad)); // 0x008B7888
    } else {
        // right: fill first
        num_put_fill_pad_a_008B7888(savedA, reinterpret_cast<void **>(fillOut),
                                    iterA, iterB, fill, static_cast<unsigned>(pad)); // 0x008B7888
    }

    if (adjust != 0x40) {
        iterA = fillOut[0];
        iterB = fillOut[1];
        pad = 0;
    } else {
        // left path enters the emit code with the padding still pending
    }

    // Emit the digits with grouping.
    void **facetVptr = *reinterpret_cast<void ***>(facet);
    typedef int (*thousands_sep_fn)(void *);
    thousands_sep_fn thousands_sep =
        reinterpret_cast<thousands_sep_fn>(facetVptr[2]); // [vptr+8], LIKELY
    const int sep = static_cast<unsigned short>(thousands_sep(facet));

    std_putgrouped_008B7997(savedA, reinterpret_cast<void **>(groupOut),
                            iterA, iterB, digits, len, sep); // 0x008B7997
    const int outA = groupOut[0];
    const int outB = groupOut[1];
    wr32(fmt + 0x20, 0);                       // width is consumed
    wr32(fmt + 0x24, 0);
    num_put_fill_pad_a_008B7888(savedA,
                                reinterpret_cast<void **>(static_cast<std::intptr_t>(savedB)),
                                outA, outB, fill, static_cast<unsigned>(pad)); // 0x008B7888

    std_string_assign_n(&grouping, 1, 0);     // 0x00404A90 (clears the string, LIKELY)
    __security_check_cookie_report(reinterpret_cast<void *>(savedB)); // 0x008C6F0F
}
// Same body as 0x008B9A72 for the other character instantiation: the fill /
// grouping / put helpers are the 0x008B79xx / 0x008B6Bxx / 0x008B82xx family.
// @lift 008B9C7D
// @branches 20
// @indirect 1
void helper_num_put_008B9C7D(int p08, int p0C, int p10, int p14,
                             void *fmtState, int fillWord,
                             const char *digits, int len)
{
    __EH_prolog3_GS(0x4C, reinterpret_cast<void *>(0x008F205E)); // SEH prolog

    char *fmt = static_cast<char *>(fmtState);
    int fill = fillWord & 0xFFFF;
    int savedLen = len;
    int savedB = p0C;
    int savedA = p08;

    void *localeCopy = nullptr;
    helper_num_get_00429700(fmt, &localeCopy);   // 0x00429700
    void *facet = msg_bad_cast_008B82E8(&localeCopy); // 0x008B82E8
    helper_num_get_0042A0D0(&localeCopy);        // 0x0042A0D0

    string_sso grouping = {};
    std_grouping_008B8F69(facet, &grouping);        // 0x008B8F69

    char *pg = sso_data(grouping);
    int prefixLen = 0;
    const char first = digits[0];
    if (first == '+') {
        prefixLen = 1;
    } else if (first == '-') {
        prefixLen = 1;
    } else if (first == '0' && (digits[1] == 'x' || digits[1] == 'X')) {
        prefixLen = 2;
    }

    if (*pg != 0x7F) {                          // CHAR_MAX
        for (char *p = pg; *p != 0x7F && *p > 0; ++p) {
            const int g = *p;
            if (static_cast<unsigned>(g) >=
                static_cast<unsigned>(len - prefixLen))
                break;
            len -= g;
            const int n = savedLen - len + 1;
            thunk_memmove_s_008C6B40(             // 0x008C6B40
                const_cast<char *>(digits) + len + 1,
                static_cast<std::size_t>(n),
                const_cast<char *>(digits) + len,
                static_cast<std::size_t>(n));
            const_cast<char *>(digits)[len] = 0;
            ++savedLen;
        }
    }

    int pad = 0;
    if (static_cast<std::int32_t>(rd32(fmt + 0x24)) >= 0
        && (rd32(fmt + 0x24) != 0 || rd32(fmt + 0x20) != 0)
        && rd32(fmt + 0x20) > static_cast<std::uint32_t>(len))
        pad = static_cast<int>(rd32(fmt + 0x20)) - len;

    int iterA = p10;
    int iterB = p14;
    int fillOut[2] = {0, 0};
    int groupOut[2] = {0, 0};

    const std::uint32_t adjust = rd32(fmt + 0x14) & 0x1C0;
    if (adjust == 0x40) {
    } else if (adjust == 0x100) {
        std_putc_008B6BDC(savedA, reinterpret_cast<void **>(fillOut),
                          iterA, iterB, digits, prefixLen); // 0x008B6BDC
        iterA = fillOut[0];
        iterB = fillOut[1];
        len -= prefixLen;
        num_put_fill_pad_b_008B7962(savedA, reinterpret_cast<void **>(fillOut),
                                    iterA, iterB, fill, static_cast<unsigned>(pad)); // 0x008B7962
    } else {
        num_put_fill_pad_b_008B7962(savedA, reinterpret_cast<void **>(fillOut),
                                    iterA, iterB, fill, static_cast<unsigned>(pad)); // 0x008B7962
    }

    if (adjust != 0x40) {
        iterA = fillOut[0];
        iterB = fillOut[1];
        pad = 0;
    }

    void **facetVptr = *reinterpret_cast<void ***>(facet);
    typedef int (*thousands_sep_fn)(void *);
    thousands_sep_fn thousands_sep =
        reinterpret_cast<thousands_sep_fn>(facetVptr[2]); // [vptr+8], LIKELY
    const int sep = static_cast<unsigned short>(thousands_sep(facet));

    std_putgrouped_008B7A29(savedA, reinterpret_cast<void **>(groupOut),
                            iterA, iterB, digits, len, sep); // 0x008B7A29
    const int outA = groupOut[0];
    const int outB = groupOut[1];
    wr32(fmt + 0x20, 0);
    wr32(fmt + 0x24, 0);
    num_put_fill_pad_b_008B7962(savedA,
                                reinterpret_cast<void **>(static_cast<std::intptr_t>(savedB)),
                                outA, outB, fill, static_cast<unsigned>(pad)); // 0x008B7962

    std_string_assign_n(&grouping, 1, 0);     // 0x00404A90
    __security_check_cookie_report(reinterpret_cast<void *>(savedB)); // 0x008C6F0F
}
// num_put<char> do_put wrapper (vtable 0x00944930, slot 7): builds the
// printf format for the value with 0x004BCC20 (type tag 0x009B3DD0), renders it into
// a 0x40-byte stack buffer through the CRT sprintf slot [0x009434C4], then
// emits it with 0x004BCCB0.  The public argument roles beyond their positions
// are not established.  ret 0x18.
// @lift 004BBE90
// @this ecx
// @branches 0
// @indirect 1
void num_put_char_put_a(void *self, int p08, int p0C, int p10, void *p14, int p18, int p1C)
{
    alignas(8) char stack[0x54];
    char *const buf = stack;            // 0x40-byte formatting buffer
    const int tagField = *reinterpret_cast<int *>(static_cast<char *>(p14) + 0x14);
    int fmt = helper_num_put_004BCC20(self, buf + 4, g_vt_9B3DD0, tagField, p1C); // 0x004BCC20
    int n = g_sprintfFn(buf + 0xC, 0x40, fmt);       // [0x009434C4]
    helper_num_put_004BCCB0(self, p08, p0C, p10, p14, p18, buf, n); // 0x004BCCB0
    std::uint32_t gs = 0;              // stack-cookie check (scaffolding)
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
}
// num_put<char> do_put wrapper (vtable 0x00944930, slot 6): builds the
// printf format for the value with 0x004BCC20 (type tag 0x009B3DD4), renders it into
// a 0x40-byte stack buffer through the CRT sprintf slot [0x009434C4], then
// emits it with 0x004BCCB0.  The public argument roles beyond their positions
// are not established.  ret 0x18.
// @lift 004BBF10
// @this ecx
// @branches 0
// @indirect 1
void num_put_char_put_b(void *self, int p08, int p0C, int p10, void *p14, int p18, int p1C)
{
    alignas(8) char stack[0x54];
    char *const buf = stack;            // 0x40-byte formatting buffer
    const int tagField = *reinterpret_cast<int *>(static_cast<char *>(p14) + 0x14);
    int fmt = helper_num_put_004BCC20(self, buf + 4, g_vt_9B3DD4, tagField, p1C); // 0x004BCC20
    int n = g_sprintfFn(buf + 0xC, 0x40, fmt);       // [0x009434C4]
    helper_num_put_004BCCB0(self, p08, p0C, p10, p14, p18, buf, n); // 0x004BCCB0
    std::uint32_t gs = 0;              // stack-cookie check (scaffolding)
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
}
// num_put<char> do_put wrapper (vtable 0x00944930, slot 5): builds the
// printf format for the value with 0x004BCC20 (type tag 0x009B3DD8), renders it into
// a 0x40-byte stack buffer through the CRT sprintf slot [0x009434C4], then
// emits it with 0x004BCCB0.  The public argument roles beyond their positions
// are not established.  ret 0x18.
// @lift 004BBF90
// @this ecx
// @branches 0
// @indirect 1
void num_put_char_put_c(void *self, int p08, int p0C, int p10, void *p14, int p18, int p1C)
{
    alignas(8) char stack[0x54];
    char *const buf = stack;            // 0x40-byte formatting buffer
    const int tagField = *reinterpret_cast<int *>(static_cast<char *>(p14) + 0x14);
    int fmt = helper_num_put_004BCC20(self, buf + 4, g_vt_9B3DD8, tagField, p1C); // 0x004BCC20
    int n = g_sprintfFn(buf + 0xC, 0x40, fmt);       // [0x009434C4]
    helper_num_put_004BCCB0(self, p08, p0C, p10, p14, p18, buf, n); // 0x004BCCB0
    std::uint32_t gs = 0;              // stack-cookie check (scaffolding)
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
}
// num_put<char> do_put wrapper (vtable 0x00944930, slot 4): builds the
// printf format for the value with 0x004BCC20 (type tag 0x009B3DDC), renders it into
// a 0x40-byte stack buffer through the CRT sprintf slot [0x009434C4], then
// emits it with 0x004BCCB0.  The public argument roles beyond their positions
// are not established.  ret 0x18.
// @lift 004BC020
// @this ecx
// @branches 0
// @indirect 1
void num_put_char_put_d(void *self, int p08, int p0C, int p10, void *p14, int p18, int p1C)
{
    alignas(8) char stack[0x54];
    char *const buf = stack;            // 0x40-byte formatting buffer
    const int tagField = *reinterpret_cast<int *>(static_cast<char *>(p14) + 0x14);
    int fmt = helper_num_put_004BCC20(self, buf + 4, g_vt_9B3DDC, tagField, p1C); // 0x004BCC20
    int n = g_sprintfFn(buf + 0xC, 0x40, fmt);       // [0x009434C4]
    helper_num_put_004BCCB0(self, p08, p0C, p10, p14, p18, buf, n); // 0x004BCCB0
    std::uint32_t gs = 0;              // stack-cookie check (scaffolding)
    __security_check_cookie(gs ^ reinterpret_cast<std::uint32_t>(&gs)); // 0x008C68A1
}
    }
}
