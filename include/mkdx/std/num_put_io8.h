#pragma once
// ---------------------------------------------------------------------------
// num_put_io8.h - num_put continuation (B04-std cont-io8).
//
// Covers slot 8 of the two num_put facets:
//   0x00944B70  num_put<wchar_t>        -> 0x008BF89B
//   0x00944C40  num_put<unsigned short> -> 0x008C1C3E
// (the RTTI names come from the PE type descriptors of the two vtables, read
// with tools/pe_probe.py; the parent symbol map only says vslot8_<vtable>).
//
// Both rows are the same body apart from their helper targets, so the two
// reconstructions share one header.  Offsets are guest byte offsets; roles are
// CONFIRMED only where the body shows them, otherwise LIKELY / not
// established.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// The words of the ios object (fourth argument, esi) the rows read:
// fmtflags at +0x14, width at +0x20, precision at +0x24.  The body resets
// width/precision to 0 after using them.
struct basic_ios_io8 {
    uint8_t pad00[0x14]; // +0x00
    uint32_t flags;     // +0x14  fmtflags (boolalpha 0x4000, adjustfield 0x1C0)
    uint8_t pad18[8];   // +0x18
    uint32_t width;     // +0x20
    uint32_t precision; // +0x24
};
// The 2-byte-character string the boolalpha arm builds: 16-byte SSO storage,
// size at +0x10, capacity at +0x14.  Capacity 7 is the SSO default; capacity
// >= 8 means the heap pointer sits in the first storage word.
struct StringTempIo8 {
    uint16_t storage[8]; // +0x00
    uint32_t size;       // +0x10
    uint32_t cap;        // +0x14
};
// Two-word output iterator / iterator pair threaded through the pad and write
// helpers; the helpers receive a pointer to it and return that pointer.
struct OutIterPairIo8 {
    uint32_t first;  // +0x0
    uint32_t second; // +0x4
};
// The facet object: the rows only read its vtable ([ecx]) to make one
// indirect call, no field is accessed through it.
struct num_put_facet_io8 {
};
// --- SEH scaffolding (the fs:[0] chain is not modelled) ----------------------
void __EH_prolog3_GS(uint32_t frameSize, void *handler); // 0x008C6EC5
void __security_check_cookie_report();                  // 0x008C6F0F
// --- out-of-batch callees ----------------------------------------------------
// Names are the parent symbol map's, verbatim (placeholders included); the
// comment after each says what this body shows, nothing more.
uint32_t helper_num_get_00429700(void *obj, void *localeOut); // 0x00429700 locale copy
void helper_num_get_0042A0D0(void *localeRef);                // 0x0042A0D0 locale dtor
void *msg_bad_cast_008B7E00(void *localeRef);                  // 0x008B7E00 facet getter
void *msg_bad_cast_008B82E8(void *localeRef);                  // 0x008B82E8 facet getter
uint32_t std_positive_sign_008B8B10(void *facet, void *out);   // 0x008B8B10 2-byte string getter, vtable +0x14
uint32_t std_curr_symbol_008B8F82(void *facet, void *out);     // 0x008B8F82 2-byte string getter, vtable +0x10
uint32_t uses_crt_00469800(void *dest, void *src);             // 0x00469800 string assign
uint32_t money_get__helper_008C0A8A(void *dest, void *src);    // 0x008C0A8A string assign
uint32_t money_get__helper_0040FEA0(void *self, uint32_t one, uint32_t zero); // 0x0040FEA0 string dtor
uint32_t money_get__tidy_008B6CC8(void *self, uint32_t one, uint32_t zero);   // 0x008B6CC8 string dtor
// Pad with `count` copies of `fill` and write `size` 2-byte characters of
// `text`; both take and return the pair pointer.
OutIterPairIo8 *helper_num_put_008B7888(void *self, OutIterPairIo8 *out,
                                        uint32_t iter1, uint32_t iter2,
                                        uint16_t fill, uint32_t count); // 0x008B7888
OutIterPairIo8 *std_put_008B7850(void *self, OutIterPairIo8 *out,
                                 uint32_t iter1, uint32_t iter2,
                                 const uint16_t *text, uint32_t size); // 0x008B7850
OutIterPairIo8 *helper_num_put_008B7962(void *self, OutIterPairIo8 *out,
                                        uint32_t iter1, uint32_t iter2,
                                        uint16_t fill, uint32_t count); // 0x008B7962
OutIterPairIo8 *std_put_008B792A(void *self, OutIterPairIo8 *out,
                                 uint32_t iter1, uint32_t iter2,
                                 const uint16_t *text, uint32_t size); // 0x008B792A
// --- this continuation ------------------------------------------------------
// thiscall: self is the hidden ecx argument, ret 0x18 (six stack words).
// out is the first word (an iterator/pair pointer, returned unchanged); a0C /
// a10 are two more iterator words threaded through the helpers; ios carries
// the flags/width/precision; fill is a 2-byte character; value is the byte
// the boolalpha arm turns into the facet's true/false text.
uint32_t num_put__vslot8_00944B70(OutIterPairIo8 *out, uint32_t a0C,
                                  uint32_t a10, basic_ios_io8 *ios,
                                  uint16_t fill, uint8_t value, void *self);
uint32_t num_put__vslot8_00944C40(OutIterPairIo8 *out, uint32_t a0C,
                                  uint32_t a10, basic_ios_io8 *ios,
                                  uint16_t fill, uint8_t value, void *self);
// 0x004BCC20: builds one printf conversion spec into buf: "%", optional '+'
// (flags 0x20), optional '#' (flags 0x8), the length modifier ("I64" for an
// 'L' modifier, the modifier character otherwise) and the conversion letter
// from the basefield (oct 'o', hex modifier[1], otherwise the x/X formula).
// cdecl, no calls, no globals.
char *helper_num_put_004BCC20(char *buf, const char *modifier, uint32_t flags);
    }
}
