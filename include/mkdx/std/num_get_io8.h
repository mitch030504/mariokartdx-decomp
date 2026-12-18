#pragma once
// ---------------------------------------------------------------------------
// num_get_io8.h - num_get continuation (B04-std cont-io8).
//
// Four mid-function entries into the big num_get do_get rows:
//   0x008B4AD4 (narrow)   0x008B5600 (narrow)
//   0x008BC7D4 (2-byte)   0x008BD6AF (2-byte, instruction-identical twin of
//                        0x008BC7D4: a normalized diff of the lifts and the
//                        PE disassemblies shows no difference at all)
//
// None of them is callable standalone.  On entry they read and write slots of
// the enclosing do_get frame, use the caller's esi as the input-iterator
// object (and, for 0x008B4AD4, the caller's edi as the output cursor), and
// end with the enclosing row's SEH epilogue and `ret`.  They are therefore
// modelled as fragments taking a frame bundle by reference, like the
// mid-function num_put entries of cont-io7.
//
// The parser object is shared by all four; each fragment gets its own frame
// struct because the enclosing rows are different functions and the same
// [ebp-0xNN] slot plays different roles in them.  Slot roles are CONFIRMED
// only where the fragment's own instructions show them.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// The input-iterator object (esi) the fragments drive.  +0x04 is a
// "no character available" flag consulted before every character read;
// +0x05 holds the current narrow character and +0x06 the current 2-byte
// character (the narrow rows read +0x05, the 2-byte rows read +0x06).
struct NumGetParserIo8 {
    uint8_t pad00[4]; // +0x00
    uint8_t atEnd;    // +0x04
    uint8_t ch;       // +0x05
    uint16_t wch;     // +0x06
};
// Enclosing frame of 0x008B4AD4 (hex-digit / exponent scan of a narrow do_get).
struct NumGetFrameB4AD4 {
    uint32_t str48;      // [ebp-0x48] string object, destroyed by std_string_assign_n(x,1,0)
    uint8_t flag49;      // [ebp-0x49] "a digit was accepted" flag
    uint8_t flag51;      // [ebp-0x51] second flag (role not established)
    char *out50;         // [ebp-0x50] output cursor
    uint32_t slot58;     // [ebp-0x58] passed to the peek helper 0x00835760
    int32_t count5C;     // [ebp-0x5C] digit counter
    uint32_t slot64;     // [ebp-0x64] value stored through slot68 at the end
    uint32_t *slot68;    // [ebp-0x68] pointer written at the end
    char *savedOut74;    // [ebp-0x74] saved output cursor, restored on failure
    uint32_t arg08;      // [ebp+0x08] enclosing row's first stack argument
};
// Enclosing frame of 0x008B5600 (fraction / exponent tail of a narrow do_get).
struct NumGetFrameB5600 {
    uint32_t str48;      // [ebp-0x48] string object, destroyed by std_string_assign_n(x,1,0)
    uint8_t flag49;      // [ebp-0x49] "a digit was accepted" flag
    uint8_t flag51;      // [ebp-0x51] second flag (role not established)
    char *out50;         // [ebp-0x50] output cursor
    uint32_t slot58;     // [ebp-0x58] compared with 0; passed to the peek helper 0x00835760
    int32_t count5C;     // [ebp-0x5C] exponent adjustment for skipped zeros
    uint32_t slot60;     // [ebp-0x60] passed to the peek helper 0x00835760
    void *facet64;       // [ebp-0x64] object whose vtable slot 1 is called
    char *slot68;        // [ebp-0x68] buffer start, used to terminate on failure
};
// Enclosing frame of 0x008BC7D4 / 0x008BD6AF (fraction / exponent tail of a
// 2-byte-character do_get).
struct NumGetFrameBC7D4 {
    uint32_t str48;      // [ebp-0x48] string object, destroyed by std_string_assign_n(x,1,0)
    uint8_t flag49;      // [ebp-0x49] "a digit was accepted" flag
    uint8_t flag51;      // [ebp-0x51] second flag (role not established)
    char *out50;         // [ebp-0x50] output cursor
    uint32_t zero58;     // [ebp-0x58] the locale's zero digit, low word (the rows compare words)
    int32_t count5C;     // [ebp-0x5C] exponent adjustment for skipped zeros
    uint32_t limit60;    // [ebp-0x60] digit limit / count
    uint32_t end64;      // [ebp-0x64] end iterator passed to 0x008B6EC6
    char *slot68;        // [ebp-0x68] buffer start, used to terminate on failure
    void *loc6C;         // [ebp-0x6C] locale argument of 0x008B5F15
    void *facet70;       // [ebp-0x70] object whose vtable slot 1 is called
};
// The 2-byte-character object 0x008B6EC6 compares against: vtable +0x4 is the
// current character.
struct NumGetIterFacetIo8 {
    void **vptr; // +0x00
};
// ---------------------------------------------------------------------------
// Callees.  Names are the parent symbol map's, verbatim (placeholders
// included); the fragments show only how each is used.
// ---------------------------------------------------------------------------
uint32_t num_get__helper_00835760(void *p, uint32_t end);  // 0x00835760 peek / at-end
void helper_time_get_00835550(void *p);                    // 0x00835550 fetch next
void helper_time_get_00835500(void *p);                    // 0x00835500 consume
uint32_t std_hexdig_008B3D69(uint32_t loc, uint32_t c, uint32_t zero,
                            uint32_t lowerA, uint32_t upperA); // 0x008B3D69
uint32_t std_istreambuf_iterator_equal(void *p, uint32_t other); // 0x008B6EC6
void locale_facet_cache_init(void *p);                      // 0x008B6E6D
void helper_time_get_008B6E9D(void *p);                     // 0x008B6E9D
uint16_t std_maklocchr_008B5F15(uint32_t c, uint32_t zero,
                                void *locale);              // 0x008B5F15
void *thunk_localeconv_008C6B34();                          // 0x008C6B34
void std_string_assign_n(void *self, uint32_t n, uint32_t c); // 0x00404A90
void __security_check_cookie_report();                      // 0x008C6F0F
// --- this continuation ------------------------------------------------------
void num_get__member_008B4AD4(NumGetFrameB4AD4 &f, NumGetParserIo8 &p,
                              char *out);
void num_get__member_008B5600(NumGetFrameB5600 &f, NumGetParserIo8 &p);
void num_get__member_008BC7D4(NumGetFrameBC7D4 &f, NumGetParserIo8 &p);
void num_get__member_008BD6AF(NumGetFrameBC7D4 &f, NumGetParserIo8 &p);
    }
}
// CARRIED OVER from cont-io8/include/mkdx/std/num_get_io8.h (only this note
// added), so cont-io9 compiles standalone; delete the copy when the fragments
// are merged into one tree.
