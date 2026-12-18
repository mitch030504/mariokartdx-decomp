#pragma once
// ---------------------------------------------------------------------------
// num_put_io9.h - num_put continuation (B04-std cont-io9).
//
// Three rows of num_put<char, ostreambuf_iterator<char>> - vtable 0x00944930,
// RTTI name `.?AV?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@`
// read from the PE type descriptor with tools/pe_probe.py:
//
//   0x004BBC20  slot 8  boolalpha do_put row: forwards to slot 7 when the
//                       boolalpha flag is clear, else writes the facet's
//                       true/false name padded to the width
//   0x004BC0B0  slot 3  floating-point do_put row (one qword argument)
//   0x004BC2C0  slot 2  floating-point do_put row (one qword argument)
//
// The slot numbers are the parent MAPPING's; which C++ overload each one is
// is not established from the bodies (both floating rows take one qword).
// Offsets are guest byte offsets; roles are CONFIRMED only where the body
// shows them.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// The words of the ios object the rows read (fourth stack argument).
// 0x004BBC20 reads fmtflags at +0x14 and width/precision at +0x20/+0x24;
// 0x004BC0B0 / 0x004BC2C0 read fmtflags at +0x14 and two more words at
// +0x18/+0x1C.
struct basic_ios_io9 {
    uint8_t pad00[0x14]; // +0x00
    uint32_t flags;     // +0x14  fmtflags (boolalpha 0x4000, adjustfield 0x1C0,
                        //        floatfield 0x3000, showpos 0x20, showpoint 0x10)
    uint32_t field18;   // +0x18  read by the floating rows
    uint32_t field1C;   // +0x1C  read by the floating rows
    uint32_t width;     // +0x20  read by 0x004BBC20
    uint32_t precision; // +0x24  read by 0x004BBC20
};
// MSVC std::string layout, proven by 0x00404690's body (it compares +0x14
// with 0x10, reads the buffer at +0, size at +0x10).
struct StringIo9 {
    union {
        char sso[16]; // +0x00  small-string storage
        char *ptr;    // +0x00  heap pointer when capacity >= 0x10
    } bx;
    uint32_t size;     // +0x10
    uint32_t capacity; // +0x14
    uint8_t pad18[4];  // +0x18
};
// Two-word output iterator / iterator pair threaded through the helpers.
struct OutIterPairIo9 {
    uint32_t first;  // +0x0
    uint32_t second; // +0x4
};
// The facet object: only its vtable is read ([ecx] then [vtable+0x1C]).
struct num_put_facet_io9 {
};
// The refcounted locale copy 0x00429700 builds at [ebp+0x18]: word 0 is the
// _Locimp pointer, word 1 the reference count 0x004BBCB9-F0 decrements.
struct LocaleIo9 {
    void *imp;     // +0x00
    uint32_t refs; // +0x04
};
// Tail scratch of the floating rows, anchored at the first read slot E =
// esp when the format string is built.  Slots marked "read only" are read
// here but written outside the lifted extent; "digits" and the format string
// are written by the row itself.
struct SprintfTailIo9 {
    uint32_t slot00;  // +0x00  [E+0x24] read only
    uint8_t pad04[8]; // +0x04
    uint32_t slot0C;  // +0x0C  [E+0x30] read only
    uint32_t digits;  // +0x10  [E+0x34] precision handed to sprintf_s
    uint32_t slot14;  // +0x14  [E+0x38] read only
    uint8_t pad18[4]; // +0x18
    char fmt[8];      // +0x1C  [E+0x40] format string ("%.*f" etc.)
    char buf[0x6C];   // +0x24  [E+0x48] sprintf_s destination
};
// --- guest globals ----------------------------------------------------------
extern uint32_t g_crtBlockCount;   // 0x00EAF02C CRT allocation counter
extern uint32_t g_securityCookie; // 0x00A57ABC /GS cookie
extern void (*g_free)(void *);     // 0x00943480 IAT, MSVCR100!free
extern int (*g_sprintf_s)(char *, std::size_t, const char *, ...); // 0x009434C4 IAT, MSVCR100!sprintf_s
extern const double g_constHalf;      // 0x00A177D8 0.5
extern const double g_const1e35;      // 0x00A18400 1e35
extern const double g_const1e10;      // 0x00A183F8 1e10
extern const double g_const1eMinus35; // 0x00A183F0 1e-35
// --- callees ----------------------------------------------------------------
// Names are the parent symbol map's, verbatim (placeholders included).
uint32_t helper_num_get_00429700(void *obj, void *localeOut); // 0x00429700 locale copy
void *msg_bad_cast_004BDA20(void *localeRef);             // 0x004BDA20 facet getter
void table_AAA538_set(void *idObj, uint32_t value);       // 0x008B2F71
uint32_t table_AAA538_lookup(void *idObj);                // 0x008B2F99
uint32_t get_field_0x14_004BD090(void *facet, void *out); // 0x004BD090 vtable +0x14 getter
uint32_t get_field_0x10_004BD070(void *facet, void *out); // 0x004BD070 vtable +0x10 getter
uint32_t uses_crt_00404690(StringIo9 *dest, StringIo9 *src); // 0x00404690 string move-assign
// First two words are opaque at the call sites (a pair pointer or a scratch
// word), so they stay 32-bit words here.
OutIterPairIo9 *helper_num_put_004BD000(uint32_t w0, uint32_t w1,
                                       uint32_t a0C, uint32_t a10,
                                       uint32_t fill, uint32_t count); // 0x004BD000
OutIterPairIo9 *streambuf_sputn_004BCF90(void *stream, OutIterPairIo9 *out,
                                        uint32_t a0C, uint32_t a10,
                                        const char *text, uint32_t size); // 0x004BCF90
// 11-argument writer; only the positions are known (see the call sites).
void helper_num_put_004BC640(uint32_t a1, uint32_t a2, uint32_t a3,
                             uint32_t a4, uint32_t a5, uint32_t a6,
                             uint32_t a7, uint32_t a8, uint32_t a9,
                             uint32_t a10, uint32_t a11); // 0x004BC640
void __security_check_cookie(uint32_t cookie);            // 0x008C68A1
// --- this continuation ------------------------------------------------------
// 0x004BBC20: thiscall, ret 0x18 (six stack words), this = the num_put facet.
uint32_t num_put__vslot8_00944930(OutIterPairIo9 *out, uint32_t a0C,
                                  uint32_t a10, basic_ios_io9 *ios,
                                  uint8_t fill, uint8_t value, void *self);
// 0x004BC0B0 / 0x004BC2C0: thiscall, ret 0x1C (seven stack words: two out
// words, a0C, a10, ios, fill and one qword).  Return the first out word.
uint32_t num_put__vslot3_00944930(OutIterPairIo9 *out, uint32_t a0C,
                                  uint32_t a10, basic_ios_io9 *ios,
                                  uint32_t fill, double value, void *self);
uint32_t num_put__vslot2_00944930(OutIterPairIo9 *out, uint32_t a0C,
                                  uint32_t a10, basic_ios_io9 *ios,
                                  uint32_t fill, double value, void *self);
    }
}
