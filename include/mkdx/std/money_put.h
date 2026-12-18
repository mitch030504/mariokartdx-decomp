#pragma once
#include "cont_common.h"
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// money_put facet object.  Only +0x08 is reached directly by the money_put
// bodies: it is handed to the char-widening helper (_Maklocchr-like) as its
// locale/info argument.  The vptr and the facet refcount precede it.
// ---------------------------------------------------------------------------
struct money_put_facet {
    void *vptr00;              // +0x00  facet vtable (moneypunct/money_put)
    std::uint32_t refs04;      // +0x04  facet reference count
    void *locinfo08;           // +0x08  passed to the widen helper, LIKELY _Locinfo
    std::uint32_t handle08;   // +0x08  first word returned by the handle getter  // recovered from batch variant
    std::uint32_t handle0C;   // +0x0C  second word  // recovered from batch variant
    std::int32_t refs;        // +0x04  reference count  // recovered from batch variant
};
// Out-of-batch helpers.
extern msvc_string *basic_string_assign_w_0040FBB0(msvc_string *self,
    const void *src, std::uint32_t off, std::int32_t n);     // 0x0040FBB0
extern void get_field_0x4_008B6ADB(void *self, std::uint16_t wc); // 0x008B6ADB
extern msvc_string *wstring_assign_range(msvc_string *self,
    const void *src, std::uint32_t off, std::int32_t n);     // 0x008BADFD
extern std::uint64_t crt_getcoll_008B3631(void *loc);        // 0x008B3631
extern int _Grow(msvc_string *self, std::uint32_t newSize, bool trim); // 0x008B8FB4
extern void mem_fill_008B6C87(msvc_string *self, std::uint32_t off,
    std::uint32_t count, const void *src);                   // 0x008B6C87
extern void length_error_throw(void *type);                 // 0x008B2BC6
// In-batch functions, in VA order.
msvc_string *wstring_init_0046B530(msvc_string *self, const void *src); // 0x0046B530
void append_wide_chars(void **out, void *dst, void *extra,
    const std::uint16_t *src, std::uint32_t count);          // 0x008B6B7E
void fill_wide_chars(void **out, void *dst, void *extra,
    std::uint16_t wc, std::uint32_t count);                  // 0x008B6BB1
msvc_string *wstring_ctor_range(msvc_string *self, const void *src); // 0x008BDE24
msvc_string *wstring_append_count(msvc_string *self, std::uint32_t count,
    const void *src);                                       // 0x008B9E88
void money_put_make_A(money_put_facet **pptr, const void *loc); // 0x008B73E0
void money_put_make_B(money_put_facet **pptr, const void *loc); // 0x008B773E
void money_put_make_C(money_put_facet **pptr, const void *loc); // 0x008C3522
// Two-word output object handed to the wide-string append/fill helpers; the
// helper 008B6B06 reads the second word as a character field at +4/+6.
struct wstring_out {
    std::uint32_t w0;         // +0x00
    std::uint32_t w4;         // +0x04
};
// Out-of-batch helpers (short aliases; see MAPPING-fragment.tsv).
extern void get_field_0x4_008B6B06(wstring_out *self, std::uint16_t wc); // 0x008B6B06
extern msvc_string *wstring_reserve_0040FD10(msvc_string *self,
    std::uint32_t newSize, std::uint32_t oldSize);          // 0x0040FD10
extern void wstring_assign_n_0074DDA0(msvc_string *self,
    std::uint32_t off, std::uint32_t count, std::uint16_t ch); // 0x0074DDA0
// In-batch functions, in VA order.
msvc_string *wstring_append_0074D710(msvc_string *self,
    std::uint32_t count, std::uint16_t ch);                 // 0x0074D710
void append_range_w_008B6C29(std::uint32_t *out, wstring_out obj,
    const std::uint16_t *src, std::uint32_t count);         // 0x008B6C29
void fill_range_w_008B6C5C(std::uint32_t *out, wstring_out obj,
    std::uint16_t wc, std::uint32_t count);                 // 0x008B6C5C
// ---------------------------------------------------------------------------
// Stack frame of money_put_putmfld_008C0511, recovered from its two call
// sites (008C1A3E at 0x008C1B4C and 008C1B67 at 0x008C1C22).  Both callers
// push seven dwords and reserve 0x1C bytes below them; the callee ends with
// `ret 0x38`, i.e. it pops the seven arguments *and* the reserved 0x1C bytes,
// which hold the by-value wide `digits` string (0x18) plus one unused dword.
// All roles are from the callee's own uses; names are LIKELY.
// ---------------------------------------------------------------------------
struct putmfld_args {
    iter_pair *out;            // +0x00  [ebp+0x08] final iterator pair (written last)
    void *first;               // +0x04  [ebp+0x0C] in/out iterator
    void *last;                // +0x08  [ebp+0x10] in/out iterator
    bool intl;                 // +0x0C  [ebp+0x14] international format flag
    void *ios;                 // +0x10  [ebp+0x18] ios_base* (flags at +0x14,
                               //                  width at +0x20, member at +0x24)
    std::uint16_t fill;        // +0x14  [ebp+0x1C] fill element (wide value)
    bool negative;             // +0x18  [ebp+0x20] value was negative
    msvc_wstring digits;       // +0x1C  [ebp+0x24] by-value wide digit string
    std::uint32_t unused38;    // +0x34  [ebp+0x3C] reserved, never read
};
// ---------------------------------------------------------------------------
// Helper facsimiles (names are the reconstruction's; VAs in comments).
// ---------------------------------------------------------------------------
// Locale/facet plumbing.
void ios_getloc(void *ios, void *locale_out);                 // 0x00429700
void locale_dtor(void *locale);                               // 0x0042A0D0
void *use_facet_moneypunct_intl(void *locale);                // 0x008B9161
void *use_facet_moneypunct_dom(void *locale);                 // 0x008B90C4
// Char widening through the facet's +0x08 info object (LIKELY _Maklocchr).
std::uint16_t widen_char(int ch, int zero, void *locinfo);    // 0x008B5F15
// moneypunct accessors: thin wrappers over the facet's vtable slots, each
// returning the string through the out pointer.
void moneypunct_grouping(void *facet, msvc_wstring *out);     // 0x008B8F69
void moneypunct_curr_symbol(void *facet, msvc_wstring *out);  // 0x008B8F82
void moneypunct_positive_sign(void *facet, msvc_wstring *out); // 0x008B8B10
void moneypunct_negative_sign(void *facet, msvc_wstring *out); // 0x008B8F9B
// basic_string<wchar_t> out-of-line pieces (Dinkumware _Myt).
void wstring_insert_n(msvc_wstring *self, std::uint32_t pos,
                      std::uint32_t count, std::uint16_t ch);  // 0x008B9F3D
void wstring_copy(msvc_wstring *dst, const msvc_wstring *src); // 0x00469800
void wstring_tidy(msvc_wstring *self, int built, std::uint32_t newsize); // 0x0040FEA0
void wstring_tidy_b(msvc_wstring *self, int built, std::uint32_t newsize); // 0x00404A90
// Output iterator helpers: append one element, a run of one element, or a
// run of elements from a wide string.  Each takes the pair by value and stores
// the updated pair through `out`.
void put_char(iter_pair *out, std::uint16_t ch);              // 0x008B6ADB
void put_repeat(iter_pair *out, void *first, void *last,
                std::uint16_t ch, int count);                 // 0x008B6BB1
void put_wstring(iter_pair *out, void *first, void *last,
                 const std::uint16_t *s, int count);          // 0x008B6B7E
// Compiler/runtime scaffolding.
void eh_prolog3();                                            // 0x008C6EC5
void security_check_cookie_report();                          // 0x008C6F0F
// ---------------------------------------------------------------------------
// Functions reconstructed in this file, VA order.
// ---------------------------------------------------------------------------
// money_put<wchar_t>::_Putmfld - the shared formatting worker: builds the
// monetary text into the in/out iterator pair from the wide digit string.
void money_put_putmfld_008C0511(money_put_facet *self,
                                putmfld_args &args);
// The two wchar_t entry points: 008C1A3E formats the long double with
// "%.0Lf" and widens it; 008C1B67 walks the currency symbol's group run.
void money_put_put_double_008C1A3E(money_put_facet *self,
                                  void *out, void *first, void *last,
                                  bool intl, void *ios, std::uint16_t fill,
                                  double value);
void money_put_put_double_wide_008C1B67(money_put_facet *self,
                                       void *out, void *first, void *last,
                                       bool intl, void *ios,
                                       std::uint16_t fill, msvc_wstring *sym);
// Formatted-output helpers used by the wrappers.
int sprintf_thunk(void *buf, std::size_t size, const char *fmt, ...); // 0x008C6A46
void wstring_append_n(msvc_wstring *self, std::uint32_t count,
                      std::uint16_t ch);                      // 0x0074D710
void wstring_copy_ctor(msvc_wstring *dst, const msvc_wstring *src); // 0x0046B530
void wstring_ctor_range(msvc_wstring *dst, const std::uint16_t *s,
                        std::uint32_t count);                 // 0x0046AEE0
void wstring_assign_range(msvc_wstring *self, const std::uint16_t *s,
                          std::uint32_t pos, std::uint32_t n); // 0x0040FBB0
void wstring_append_fill(msvc_wstring *self, std::uint32_t count,
                         std::uint16_t ch);                   // 0x00428320
void wstring_append_n_b(msvc_wstring *self, std::uint32_t count,
                        std::uint16_t ch);                    // 0x008B9E88
// Narrow-string instantiation used by 008C1D9B and its entries.
void wstring_tidy_narrow(msvc_wstring *self, int built, std::uint32_t newsize); // 0x008B6CC8
void wstring_insert_narrow(msvc_wstring *self, std::uint32_t pos,
                           std::uint32_t count, std::uint16_t ch); // 0x008BAF6B
void wstring_copy_b(msvc_wstring *dst, const msvc_wstring *src); // 0x008C0A8A
void put_char_narrow(iter_pair *out, std::uint16_t ch);       // 0x008B6B06
void put_repeat_narrow(iter_pair *out, void *first, void *last,
                       std::uint16_t ch, int count);           // 0x008B6C5C
void put_wstring_narrow(iter_pair *out, void *first, void *last,
                        const std::uint16_t *s, int count);    // 0x008B6C29
void wstring_copy_ctor_narrow(msvc_wstring *dst, const msvc_wstring *src); // 0x008BDE24
void wstring_ctor_range_narrow(msvc_wstring *dst, const std::uint16_t *s,
                               std::uint32_t count);           // 0x008BDE4E
void wstring_copy_ctor_char(msvc_wstring *dst, const msvc_wstring *src); // 0x00461480
// money_put<char>-style worker behind 008C5F9E / 008C609E (same 14-dword
// frame as 008C0511: out pair, working pair, intl, ios, fill, negative,
// by-value string).
void money_put_putmfld_008C5863(void *self, putmfld_args &args); // 0x008C5863
// Functions reconstructed in this file (continued).
void money_put_putmfld_008C1D9B(money_put_facet *self,
                                putmfld_args &args);          // 0x008C1D9B
void money_put_put_double_008C23CA(money_put_facet *self, void *out,
                                  void *first, void *last, bool intl,
                                  void *ios, std::uint16_t fill,
                                  double value);              // 0x008C23CA
void money_put_put_symbol_008C24F3(money_put_facet *self, void *out,
                                  void *first, void *last, bool intl,
                                  void *ios, std::uint16_t fill,
                                  msvc_wstring *sym);         // 0x008C24F3
void money_put_put_double_008C5F9E(void *self, void *out, void *first,
                                  void *last, bool intl, void *ios,
                                  std::uint16_t fill, double value); // 0x008C5F9E
void money_put_put_string_008C609E(void *self, void *out, void *first,
                                  void *last, bool intl, void *ios,
                                  std::uint16_t fill, msvc_string *src); // 0x008C609E
    }
}
