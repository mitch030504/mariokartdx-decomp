#pragma once
#include "cont_common.h"
namespace mkdx {
    namespace stdx {
// time_get facet.  The bodies reach +0x14 and hand it to the widening helper
// as its locale-info argument (LIKELY _Locinfo of the facet's parent).
struct time_get_facet {
    std::uint8_t pad00[0x14];  // +0x00..+0x13
    void *locinfo14;          // +0x14
    std::uint32_t field10;    // +0x10  // recovered from batch variant
    std::uint32_t handle08;   // +0x08  first handle word  // recovered from batch variant
    std::uint32_t handle0C;   // +0x0C  second handle word  // recovered from batch variant
    std::int32_t refs;        // +0x04  // recovered from batch variant
    void *vptr;               // +0x00  vtable  // recovered from batch variant
};
// Iterator state of the byte helpers.
struct time_get_iter {
    void *field00;            // +0x00  stream/position object
    std::uint8_t f04;         // +0x04  eof flag
    std::uint8_t f05;         // +0x05  peeked byte
};
// struct tm fields touched by this group (MSVC layout).
struct tm_fields {
    std::int32_t tm_sec;      // +0x00
    std::int32_t tm_min;      // +0x04
    std::int32_t tm_hour;     // +0x08
    std::int32_t tm_mday;     // +0x0C
    std::int32_t tm_mon;      // +0x10
    std::int32_t tm_year;     // +0x14
    std::int32_t tm_wday;     // +0x18
    std::int32_t tm_yday;     // +0x1C
    std::int32_t tm_isdst;    // +0x20
};
// Out-of-batch helpers (names from the parent MAPPING; signatures where the
// call site does not establish them are left open).
extern void std_init_008B78B3(void *arg);                 // 0x008B78B3
extern void std_init_008C3634(void *arg);                 // 0x008C3634
extern int std_sbumpc_008B693E(void *self);               // 0x008B693E
extern int helper_time_get_008B8C5F(...);                 // 0x008B8C5F
extern int std_getint_008C3C2D(...);                      // 0x008C3C2D
extern int time_get__member_008BB03F(...);                // 0x008BB03F
extern int helper_time_get_008B4C3A(...);                 // 0x008B4C3A
// In-batch functions, in VA order.
int get_byte_00835500(time_get_iter *self);               // 0x00835500
int peek_byte_00835550(time_get_iter *self);              // 0x00835550
void facet_release_members_008B6064(time_get_facet *self); // 0x008B6064
int iterator_getc_008B6E9D(time_get_iter *self);          // 0x008B6E9D
time_get_facet *time_get_ctor_A(time_get_facet *self,
    void *arg, std::uint32_t refs);                        // 0x008B87EF
std::uint32_t time_get_field10_A(time_get_facet *self);   // 0x008B8822
time_get_facet *time_get_dtor_delete_A(time_get_facet *self,
    bool deleting);                                       // 0x008B8826
time_get_facet *time_get_ctor_B(time_get_facet *self,
    void *arg, std::uint32_t refs);                        // 0x008B8A2E
time_get_facet *time_get_dtor_delete_B(time_get_facet *self,
    bool deleting);                                       // 0x008B8A61
int *time_get_year_B(time_get_facet *self, int *out, int *first, int *last,
    int *pos, int unused18, int unused1C, int *state, tm_fields *t); // 0x008B9A0A
int *time_get_weekday_B(time_get_facet *self, int *out, int *first, int *last,
    int *pos, int unused18, int unused1C, int *state, tm_fields *t); // 0x008BB66F
int *time_get_monthname_B(time_get_facet *self, int *out, int *first,
    int *last, int *pos, int unused18, int unused1C, int *state,
    tm_fields *t);                                        // 0x008BBBEF
time_get_facet *time_get_ctor_C(time_get_facet *self,
    void *arg, std::uint32_t refs);                        // 0x008C3A4B
time_get_facet *time_get_dtor_delete_C(time_get_facet *self,
    bool deleting);                                       // 0x008C3A7E
int *time_get_year_C(time_get_facet *self, int *out, int *first, int *last,
    int *pos, int unused18, int unused1C, int *state, tm_fields *t); // 0x008C445D
int *time_get_weekday_C(time_get_facet *self, int *out, int *first,
    int *last, int *pos, int unused18, int unused1C, int *state,
    tm_fields *t);                                        // 0x008C44C5
int *time_get_monthname_C(time_get_facet *self, int *out, int *first,
    int *last, int *pos, int unused18, int unused1C, int *state,
    tm_fields *t);                                        // 0x008C4505
// Parsed-field record the do_get parser fills (tm-like).  Only the offsets
// reached through the caller's pointer in the lift are named; the roles
// (hours/minutes/seconds candidates) are LIKELY from the 0x17/0x3B limits.
struct time_get_fields {
    std::uint32_t f00; // +0x00
    std::uint32_t f04; // +0x04
    std::uint32_t f08; // +0x08
};
// Two-dword iterator pair returned through the caller's out pointer.
// Integer field parser: parses one numeric field from an iterator range.
// Exact argument roles are not established (see REPORT); the limits are.
std::uint32_t std_getint_008C3C2D(void *self, void *first, void *last,
                                  int lo, int hi, void *value); // 0x008C3C2D
// Iterator advance helpers (called with the iterator pair address).
void helper_time_get_00835550(void *it);                        // 0x00835550
void helper_time_get_00835500(void *it);                        // 0x00835500
std::uint16_t std_maklocchr_008B5F15(int ch, int, void *out);    // 0x008B5F15
std::uint32_t helper_time_get_008B8C5F(void *self, void *first, void *last,
                                       int lo, int hi, void *value); // 0x008B8C5F
void locale_facet_cache_init(void *it);                          // 0x008B6E6D
void helper_time_get_008B6E9D(void *it);                         // 0x008B6E9D
// do_get case for a time format: parse field, ':', field, ':', field.
void time_get_do_get_time_008C3F74(void *self, iter_pair *out,
                                   void *first, void *next, void *last,
                                   void *arg18, void *arg1C,
                                   std::uint32_t *err,
                                   time_get_fields *fields);   // 0x008C3F74
void time_get_do_get_time_008B9472(void *self, iter_pair *out,
                                   void *first, void *next, void *last,
                                   void *arg18, void *arg1C,
                                   std::uint32_t *err,
                                   time_get_fields *fields);   // 0x008B9472
// Input-state object the iterator helpers drive ([ebp+0xC] in the parser):
// a byte at +0x04 ("already filled" latch) and the current element at +0x06.
struct time_iter_state {
    std::uint32_t field00;    // +0x00
    std::uint8_t  filled04;   // +0x04
    std::uint8_t  pad05;      // +0x05
    std::uint16_t ch06;       // +0x06
};
// Helpers.
std::uint16_t widen_char(int ch, int zero, void *locinfo);    // 0x008B5F15
bool iterator_equal(void *a, void *b);                        // 0x008B6EC6
void iterator_fill(void *it);                                 // 0x008B6E6D
void iterator_advance(void *it);                              // 0x008B6E9D
int strtol_ex(const char *s, char **start, int base, char **end); // 0x008B3AA6
void security_check_cookie(std::uint32_t cookie);            // 0x008C68A1
// ---------------------------------------------------------------------------
// Six-argument integer field parser.  Packing CONFIRMED from the body:
//   +0x08 self (only self+0x14 used), +0x0C first, +0x10 last,
//   +0x14 low limit, +0x18 high limit, +0x1C int* value.
// Returns an iostate mask: bit 0 = input exhausted, bit 1 = parse/range error.
// ---------------------------------------------------------------------------
std::uint32_t time_get_getint_008B8C5F(time_get_facet *self,
                                       time_iter_state *first,
                                       time_iter_state *last,
                                       int lo, int hi, int *value);
void wstring_tidy_b(msvc_wstring *self, int built, std::uint32_t newsize); // 0x00404A90
void wstring_runtime_00428C30(msvc_wstring *self, std::uint32_t n,
                             std::uint16_t ch);              // 0x00428C30
void security_check_cookie_report();                         // 0x008C6F0F
void eh_prolog3();                                           // 0x008C6EC5
// Second field parser instantiation (same packing, other facet type).
std::uint32_t time_get_getint_b_008C3C2D(void *self, time_iter_state *first,
                                        time_iter_state *last, int lo,
                                        int hi, int *value);  // 0x008C3C2D
int time_get_strtol_b_008C3B2D(const char *s, char **start, int base,
                              char **end);                   // 0x008C3B2D
// Iterator helpers of the char instantiation.
bool iterator_equal_00835760(void *a, void *b);               // 0x00835760
void iterator_fill_b(void *it);                               // 0x00835550
void iterator_advance_b(void *it);                            // 0x00835500
// Format-name helpers used by the do_get dispatchers.
void time_get_name_a_008B8B29(void *facet, void *out);        // 0x008B8B29
void time_get_name_b_008B8E33(void *facet, void *out);        // 0x008B8E33
// Date-order matcher: groups a format-letter table by first letter and
// returns the index of the entry matching the input, -2 when none.
int time_get_order_match_008B4C3A(void *self, void *first, void *last,
                                 int count, const char *table); // 0x008B4C3A
int time_get_order_match_008BB03F(void *self, void *first, void *last,
                                 int count, const char *table); // 0x008BB03F
int time_get_order_match_008BB1B5(void *self, void *first, void *last,
                                 int count, const char *table); // 0x008BB1B5
// do_get dispatchers over the 0x39-entry format table ('A'..'y').
std::uint32_t time_get_do_get_008BB6AF(void *self, void *first, void *last,
                                      void *ios, std::uint32_t *state,
                                      char fmt);             // 0x008BB6AF
std::uint32_t time_get_do_get_008BBC2F(void *self, void *first, void *last,
                                      void *ios, std::uint32_t *state,
                                      char fmt);             // 0x008BBC2F
std::uint32_t time_get_do_get_008C4545(void *self, void *first, void *last,
                                      void *ios, std::uint32_t *state,
                                      char fmt);             // 0x008C4545
// Date-only do_get bodies.
std::uint32_t time_get_date_008B954A(void *self, void *first, void *last,
                                    void *ios, std::uint32_t *state,
                                    void *tm);               // 0x008B954A
std::uint32_t time_get_date_008C4032(void *self, void *first, void *last,
                                    void *ios, std::uint32_t *state,
                                    void *tm);               // 0x008C4032
    }
}
