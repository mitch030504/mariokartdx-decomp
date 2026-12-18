#pragma once
#include "cont_common.h"
namespace mkdx {
    namespace stdx {
struct iter_state;
// money_get facet: only +0x08 (locale info handed to the widening helper) is
// reached through the facet pointer in these bodies.
struct money_get_facet {
    void *vptr00;              // +0x00
    std::uint32_t refs04;      // +0x04
    void *locinfo08;           // +0x08
    std::uint32_t handle08;   // +0x08  first handle word  // recovered from batch variant
    std::uint32_t handle0C;   // +0x0C  second handle word  // recovered from batch variant
    std::int32_t refs;        // +0x04  reference count  // recovered from batch variant
    void *vptr;               // +0x00  vtable  // recovered from batch variant
};
// Out-of-batch helpers (short aliases; see MAPPING-fragment.tsv).
extern std::uint64_t crt_getcoll(void *loc);                // 0x008B3631
extern msvc_string *sub_469800(msvc_string *self, const void *src); // 0x00469800 (LIKELY string assign)
extern void *memmove_w_008C6914(void *dst, const void *src,
    std::size_t bytes);                                 // 0x008C6914 (LIKELY wide memmove)
// In-batch functions, in VA order.
msvc_string *wstring_init_0046A5A0(msvc_string *self, const void *src); // 0x0046A5A0
void wstring_tidy_008B6CC8(msvc_string *self, bool keep,
    std::uint32_t newSize);                             // 0x008B6CC8
void money_get_make_A(money_get_facet **pptr, const void *loc); // 0x008B7356
void money_get_make_B(money_get_facet **pptr, const void *loc); // 0x008B76B4
msvc_string *wstring_move_assign_008C0A8A(msvc_string *self,
    msvc_string *src);                                  // 0x008C0A8A
msvc_string *wstring_ctor_008C2314(msvc_string *self,
    msvc_string *src);                                  // 0x008C2314
void money_get_make_C(money_get_facet **pptr, const void *loc); // 0x008C3498
// ---------------------------------------------------------------------------
// Shared stack frame of the money_get parse family (008BFB66 and the slices).
//
// 008BFB66 is the whole engine (793 lift lines, ret 0x14);
//  008BFC40  = callable slice from label 008BFC40 to the epilogue (pattern loop)
//  008BFECA  = slice from label 008BFECA to the shared epilogue (grouping check)
//  008C03CB  = slice from label 008C03CB (tidy + final phase)
//  008C0411  = slice from label 008C0411 (pattern-index advance + final phase)
// Each slice is a separate VA in the symbol map but shares ebp with 008BFB66,
// so it reads caller-frame slots its own prologue never created.
//
// Argument slots (positive, from the engine's own prologue):
//   [ebp+0x08] _Str&  out (wide string receiving the parsed text)
//   [ebp+0x0C] _First (iterator state object; kept in esi)
//   [ebp+0x10] _Last  (iterator state object)
//   [ebp+0x14] bool _Intl
//   [ebp+0x18] ios_base*
// this arrives in ecx (thiscall) and is saved at ebp-0x18C.
//
// Local frame, ebp-relative (negative).  wstring slots have _Bx at +0x00,
// _Mysize at +0x10, _Myres at +0x14 and are 0x1C bytes apart (the last dword
// of each slot is never touched by these bodies).
// ---------------------------------------------------------------------------
struct money_get_frame {
    msvc_wstring *out;         // ebp-0x188  [ebp+0x08]
    money_get_facet *self;     // ebp-0x18C  ecx
    void *ios;                 // ebp-0x190  [ebp+0x18]
    iter_state *last;          // ebp-0x16C  [ebp+0x10]
    iter_state *first;         // (esi, never spilled)
    void *punct;               // ebp-0x174  selected moneypunct facet
    std::uint16_t decPoint;    // ebp-0x178  widened '.'
    std::uint32_t digitCount;  // ebp-0x17C  digits collected in the value part
    std::uint32_t wantDigits;  // ebp-0x184  moneypunct::frac_digits()
    std::uint32_t patIndex;    // ebp-0x180  index into pattern (0..3)
    std::uint32_t signFlags;   // ebp-0x168  bit0/1 positive sign, 2/3 negative
    std::uint8_t  matchFlag;   // ebp-0x16E  sign element matched
    std::uint8_t  negFlag;     // ebp-0x16D  a negative sign was taken
    std::uint8_t  stopFlag;    // ebp-0x161  parsing stopped/failed
    std::uint8_t  pattern[4];  // ebp-0x198  moneypunct format pattern bytes
    void *locA;                // ebp-0x194  locale temporary (international)
    void *locB;                // ebp-0x19C  locale temporary (domestic)
    void *locC;                // ebp-0x1A0  locale temporary (' ' part)
    std::uint32_t sehState;    // ebp-0x004  EH state word (scaffolding)
    // ebp-0x02C is one recycled slot: basic_string<wchar_t> while the symbol
    // and sign parts run, basic_string<char> during the value/grouping part
    // (the two lifetimes do not overlap; heap tests differ: 8 vs 0x10).
    union {
        msvc_wstring wide;    // symbol/sign part text
        msvc_string narrow;   // per-digit group bookkeeping (value part)
    } atom;
    msvc_wstring sign;        // ebp-0x048  matched sign text
    msvc_wstring digits;      // ebp-0x064  collected digit text
    msvc_wstring grouping;    // ebp-0x080  moneypunct::grouping()
    msvc_wstring tmp9C;       // ebp-0x09C  sign scratch
    msvc_wstring tmpB8;       // ebp-0x0B8  sign scratch
    msvc_wstring tmpD4;       // ebp-0x0D4  sign scratch
    msvc_wstring tmpF0;       // ebp-0x0F0  sign scratch
    msvc_wstring tmp10C;      // ebp-0x10C  sign scratch
    msvc_wstring tmp128;      // ebp-0x128  sign scratch
    msvc_wstring tmp144;      // ebp-0x144  sign scratch
    msvc_wstring tmp160;      // ebp-0x160  sign scratch
};
// ---------------------------------------------------------------------------
// Helper facsimiles (VAs in comments).
// ---------------------------------------------------------------------------
void eh_prolog3();                                            // 0x008C6EC5
void security_check_cookie_report();                          // 0x008C6F0F
void ios_getloc(void *ios, void *locale_out);                 // 0x00429700
void locale_dtor(void *locale);                               // 0x0042A0D0
void *use_facet_moneypunct_intl(void *locale);                // 0x008B9161
void *use_facet_moneypunct_dom(void *locale);                 // 0x008B90C4
std::uint16_t widen_char(int ch, int zero, void *locinfo);    // 0x008B5F15
void wstring_tidy(msvc_wstring *self, int built, std::uint32_t newsize); // 0x0040FEA0
void wstring_tidy_b(msvc_wstring *self, int built, std::uint32_t newsize); // 0x00404A90
void wstring_assign_range_0040FBB0(msvc_wstring *self,
                                   const std::uint16_t *s,
                                   std::uint32_t pos, std::uint32_t n); // 0x0040FBB0
void wstring_append_n(msvc_wstring *self, std::uint32_t count,
                      std::uint16_t ch);                      // 0x0074D710
void wstring_append_fill(msvc_wstring *self, std::uint32_t count,
                         std::uint16_t ch);                   // 0x00428320
void wstring_insert_n(msvc_wstring *self, std::uint32_t pos,
                      std::uint32_t count, std::uint16_t ch); // 0x008B9F3D
void wstring_assign_cstr(msvc_wstring *self, const std::uint16_t *s,
                         std::uint32_t n);                    // 0x0040FB20
bool iterator_equal(void *a, void *b);                        // 0x008B6EC6
void iterator_advance(void *it);                              // 0x008B6E9D
void iterator_fill( void *it);                                // 0x008B6E6D
void locale_tmp_ctor(void *out, void *facet);                 // 0x00429990
void locale_tmp_dtor(void *tmp);                              // 0x00429A60
void money_put_append(msvc_wstring *self, std::uint32_t count,
                      std::uint16_t ch);                      // 0x0074D710
void string_assign_n(msvc_wstring *self, const std::uint16_t *s,
                     std::uint32_t n);                        // 0x00404A90
void string_copy(msvc_wstring *dst, const msvc_wstring *src);  // 0x00469800
void string_ctor(msvc_wstring *dst, const std::uint16_t *s,
                 std::uint32_t n);                            // 0x0046A5A0
void num_get_helper_00429210(void *self, int n);               // 0x00429210
void num_get_tail_008C6416(const std::uint16_t *s,
                          const std::uint16_t **end, int,
                          std::uint32_t *err);                 // 0x008C6416
// The parse engine and its shared entries/epilogue.
void money_get_do_get_008BFB66(msvc_wstring *out, void *first, void *last,
                              bool intl, void *ios);           // 0x008BFB66
void money_get_parse_mid_008BFC40();                           // 0x008BFC40
void money_get_parse_mid_008BFECA();                           // 0x008BFECA
void money_get_cleanup_008C0441();                             // 0x008C0441
long double fpu_st0();                                        // x87 st(0) after conversion
// The 9-dword entry points: (_OutIt* out, _Iter first[2], _Iter last[2],
// bool intl, ios_base& ios, _Elem& state, basic_string& str).
void money_get_read_008C19BF(void *out, void *first0, void *first1,
                             void *last0, void *last1, bool intl, void *ios,
                             std::uint32_t *state, msvc_wstring *str);
void money_get_get_008C186B(void *out, void *first0, void *first1,
                            void *last0, void *last1, bool intl, void *ios,
                            std::uint32_t *state, msvc_wstring *str);
// ---------------------------------------------------------------------------
// Input-state object driven by the iterator helpers (esi in the parse
// engine): a "already filled" latch at +0x04 and the current element at
// +0x06.  Same shape as time_get's time_iter_state.
// ---------------------------------------------------------------------------
struct iter_state {
    std::uint32_t field00;    // +0x00
    std::uint8_t  filled04;   // +0x04
    std::uint8_t  pad05;      // +0x05
    std::uint16_t ch06;       // +0x06
};
void wstring_erase_0040FB20(msvc_wstring *self, std::uint32_t pos,
                           std::uint32_t n);                 // 0x0040FB20
void wstring_runtime_00428C30(msvc_wstring *self, std::uint32_t n,
                             std::uint16_t ch);              // 0x00428C30
void wstring_copy(msvc_wstring *dst, const msvc_wstring *src); // 0x00469800
void string_ctor(msvc_wstring *dst, const msvc_wstring *src);  // 0x0046A5A0
void *msg_bad_cast_0046BAD0(void *locale);                   // 0x0046BAD0
bool iterator_equal_00835760(void *a, void *b);            // 0x00835760
void moneypunct_grouping(void *facet, msvc_wstring *out);     // 0x008B8F69
void moneypunct_curr_symbol(void *facet, msvc_wstring *out);  // 0x008B8F82
void moneypunct_positive_sign(void *facet, msvc_wstring *out); // 0x008B8B10
void moneypunct_negative_sign(void *facet, msvc_wstring *out); // 0x008B8F9B
// moneypunct vtable as the engine dispatches it (only the slots used):
//   +0x04 do_decimal_point, +0x08 do_thousands_sep, +0x1C do_frac_digits,
//   +0x24 do_neg_format (LIKELY: only this slot is called for the pattern).
struct moneypunct_vtable {
    void *dtor00;             // +0x00
    std::uint16_t (*decimal_point)(void *self);   // +0x04
    std::uint16_t (*thousands_sep)(void *self);   // +0x08
    void *grouping0C;         // +0x0C
    void *curr_symbol10;      // +0x10
    void *positive_sign14;    // +0x14
    void *negative_sign18;    // +0x18
    int (*frac_digits)(void *self);               // +0x1C
    void *pos_format20;       // +0x20
    void (*neg_format)(void *self, void *pat);    // +0x24
};
// ctype vtable prefix: only is(mask, elem) at +0x08 is used.
struct ctype_vtable {
    void *dtor00;             // +0x00
    void *is04;               // +0x04
    bool (*is)(void *self, std::uint32_t mask, std::uint16_t ch); // +0x08
};
// ---------------------------------------------------------------------------
// Functions reconstructed in this file, VA order.
// ---------------------------------------------------------------------------
// The engine (money_get<wchar_t, ...>::do_get): parses one monetary field
// from the iterator range into `out`, honouring the moneypunct pattern.
void money_get_do_get_008BFB66(money_get_facet *self, msvc_wstring *out,
                              iter_state *first, iter_state *last,
                              bool intl, void *ios);
// Callable slices of the same body (they share the engine's ebp frame).
void money_get_parse_loop_008BFC40(money_get_frame *f);   // 0x008BFC40
void money_get_group_check_008BFECA(money_get_frame *f);  // 0x008BFECA
void shared_epilogue_008BFEB5(money_get_frame *f);        // 0x008BFEB5
void money_get_tidy_tail_008C03CB(money_get_frame *f);    // 0x008C03CB
void money_get_advance_tail_008C0411(money_get_frame *f); // 0x008C0411
// Second instantiation of the same engine (narrow string helpers:
// tidy 008B6CC8, erase 008B7ABB, insert 008BAF6B, string ctor 008C2314,
// copy 008C0A8A, use_facet 008B9338/008B929B/008B7C29, append 008B9E88).
void money_get_do_get_narrow_008C25CA(money_get_facet *self, msvc_wstring *out,
                                      iter_state *first, iter_state *last,
                                      bool intl, void *ios); // 0x008C25CA
void money_get_parse_loop_narrow_008C26A4(money_get_frame *f); // 0x008C26A4
void money_get_tidy_tail_008C2E2F(money_get_frame *f);    // 0x008C2E2F
void money_get_advance_tail_008C2E75(money_get_frame *f); // 0x008C2E75
void money_get_sign_tail_008C2EA5(money_get_frame *f);    // 0x008C2EA5
// money_get::get entry points (9 stack dwords, ret 0x24):
//   +0x08 out pair, +0x0C/+0x10 _First, +0x14/+0x18 _Last, +0x1C _Intl,
//   +0x20 ios_base*, +0x24 state word*, +0x28 value (double* or string*).
void money_get_get_double_008C2F75(void *self, void *out, void *first0,
                                  void *first1, void *last0, void *last1,
                                  bool intl, void *ios, std::uint32_t *state,
                                  double *val);           // 0x008C2F75
void money_get_read_008C30C9(void *self, void *out, void *first0,
                            void *first1, void *last0, void *last1,
                            bool intl, void *ios, std::uint32_t *state,
                            msvc_wstring *str);           // 0x008C30C9
void money_get_get_double_008C5DF1(void *self, void *out, void *first0,
                                  void *first1, void *last0, void *last1,
                                  bool intl, void *ios, std::uint32_t *state,
                                  double *val);           // 0x008C5DF1
void money_get_read_008C5F1F(void *self, void *out, void *first0,
                            void *first1, void *last0, void *last1,
                            bool intl, void *ios, std::uint32_t *state,
                            msvc_wstring *str);           // 0x008C5F1F
void money_get_do_get_b_008C4F2F(money_get_facet *self, msvc_wstring *out,
                                iter_state *first, iter_state *last,
                                bool intl, void *ios);     // 0x008C4F2F
// Narrow-string helper facsimiles of the second instantiation.
void wstring_tidy_narrow(msvc_wstring *self, int built, std::uint32_t newsize); // 0x008B6CC8
void wstring_erase_narrow(msvc_wstring *self, std::uint32_t pos, std::uint32_t n); // 0x008B7ABB
void wstring_insert_narrow(msvc_wstring *self, std::uint32_t pos,
                           std::uint32_t count, std::uint16_t ch); // 0x008BAF6B
void string_ctor_narrow(msvc_wstring *dst, const msvc_wstring *src); // 0x008C2314
void wstring_assign_narrow(msvc_wstring *dst, const std::uint16_t *s,
                           std::uint32_t pos, std::uint32_t n); // 0x008BADFD
void wstring_assign_narrow_b(msvc_wstring *dst, const std::uint16_t *s,
                             std::uint32_t pos, std::uint32_t n); // 0x004047D0
void wstring_copy_b(msvc_wstring *dst, const msvc_wstring *src); // 0x008C0A8A
void *use_facet_moneypunct_intl_b(void *locale);           // 0x008B9338
void *use_facet_moneypunct_dom_b(void *locale);            // 0x008B929B
void *use_facet_ctype_008B7C29(void *locale);              // 0x008B7C29
void wstring_append_n_b(msvc_wstring *self, std::uint32_t count,
                        std::uint16_t ch);                 // 0x008B9E88
    }
}
