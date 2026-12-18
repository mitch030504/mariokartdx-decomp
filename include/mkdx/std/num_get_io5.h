#pragma once
// ---------------------------------------------------------------------------
// num_get_io5.h - facsimiles for the num_get continuation (B04-std cont-io5).
// Reconstructed from the lifted bodies under
// decomp-batches/B04-std/lift/ (MK_AGP3_FINAL.exe v1.18.16).
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// --- this continuation ------------------------------------------------------
// 0x008B4911: grouping scan of the integer parser (see num_get_io5.cpp).
struct num_get_parse_frame;                            // num_get_io4.h
// String-like temporary used by the num_get slot bodies: a 8-byte SSO buffer
// (the first word is the heap pointer once grown), size at +0x10, capacity at
// +0x14.  The lift shows an initial capacity of 7 and an SSO test against 8;
// the exact std::string flavour is not established, so no SSO size is claimed
// beyond what those two constants show.
struct string_temp {
    char buf[16];              // +0x00  inline buffer or heap pointer
    uint32_t size;             // +0x10
    uint32_t cap;              // +0x14
};
inline char *string_temp_data(string_temp &s)
{
    return s.cap < 8 ? s.buf : *reinterpret_cast<char **>(s.buf);
}
// --- callees (symbol map names, verbatim; placeholders kept as placeholders) --
void __EH_prolog3_GS(void);                             // 0x008C6EC5
// 0x008C6F0F __security_check_cookie_report is declared in num_get_io4.h.
uint32_t helper_num_get_00429700(void *localeTemp);     // 0x00429700
void helper_num_get_0042A0D0(void *localeTemp);         // 0x0042A0D0
void money_get__helper_0040FEA0(string_temp *s, uint32_t n, char c); // 0x0040FEA0
void msg_invalid_string_position_0046A1D0(string_temp *s, const void *p,
                                          uint32_t n, int32_t i);       // 0x0046A1D0
void helper_money_put_0074D710(string_temp *s, uint32_t n, char c);    // 0x0074D710
void num_get__set_field_0x10_008B9EEC(string_temp *s, uint32_t n, char c); // 0x008B9EEC
uint32_t std_curr_symbol_008B8F82(void *facet, string_temp *out);      // 0x008B8F82
uint32_t std_positive_sign_008B8B10(void *facet, string_temp *out);    // 0x008B8B10
uint32_t msg_0123456789abcdefabcdef_008BC06E(void *self, void *s, void *p0C,
                                         void *p14, uint32_t flags,
                                         uint32_t loc, uint32_t *used); // 0x008BC06E
uint32_t __Stoulx(void *s, uint32_t *end, uint32_t base);              // 0x008B5D5F
uint32_t time_get__member_008BB03F(void *p0C, void *p14, uint32_t n,
                                  const char *text);                  // 0x008BB03F
uint8_t std_istreambuf_iterator_equal(void *p0C, void *p14);           // 0x008B6EC6
void num_get__member_008B4911(num_get_parse_frame &f, int count,
                              const char *groupingSpec, char cl);      // 0x008B4911
// 0x008BDEAB / 0x008BEB90: num_get vtable slot 11 bodies (0x00944B3C and
// 0x00944C0C vtable families; not twins - different callee sets).
void num_get__vslot11_00944B3C(uint32_t p08, uint32_t p0C, uint32_t p10,
                               uint32_t p14, uint32_t p18, uint32_t p1C,
                               uint32_t p20, uint32_t p24, uint32_t self); // 0x008BDEAB
    }
}
