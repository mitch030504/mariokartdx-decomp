#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// Formatting-state object read by the num_put engines.  Offsets are from the
// lifts; roles are LIKELY from the Dinkum call shapes:
//   +0x14  fmtflags   (0x1C0 adjustfield and 0x3000 floatfield are tested)
//   +0x18  64-bit precision (streamsize is 64-bit in this MSVC 8 runtime)
//   +0x20  64-bit width
//   +0x30  refcounted locale representation (helper_num_get_00429700)
struct ios_base_fmt {
    std::uint32_t unknown00;    // +0x00
    std::uint32_t unknown04;    // +0x04
    std::uint32_t unknown08;    // +0x08
    std::uint32_t unknown0C;    // +0x0C
    std::uint32_t unknown10;    // +0x10
    std::uint32_t flags;        // +0x14  fmtflags
    std::uint32_t precisionLo;  // +0x18
    std::uint32_t precisionHi;  // +0x1C
    std::uint32_t widthLo;      // +0x20
    std::uint32_t widthHi;      // +0x24
    std::uint32_t unknown28;    // +0x28
    std::uint32_t unknown2C;    // +0x2C
    void *locale;               // +0x30  LIKELY locale representation
};
// std::string facsimile (MSVC 8, 28 bytes): 16-byte SSO buffer, size at +0x10,
// capacity at +0x14.  Only the c_str() SSO test is modelled.
struct string_sso {
    char buf[16];               // inline buffer or heap pointer
    std::uint32_t size;        // +0x10
    std::uint32_t capacity;    // +0x14
};
// Out-of-batch / parent-batch helpers referenced by these engines.
void *helper_num_get_00429700(void *self, void **out);   // 0x00429700
void helper_num_get_0042A0D0(void *obj);                  // 0x0042A0D0
void *msg_bad_cast_008B7E00(void *locale);                // 0x008B7E00
void *msg_bad_cast_008B82E8(void *locale);                // 0x008B82E8
void std_grouping_008B8F69(void *locinfo, void *out);        // 0x008B8F69
void __EH_prolog3_GS(std::uint32_t frame, void *handler); // 0x008C6EC5
void __security_check_cookie_report(void *);              // 0x008C6F0F
void __security_check_cookie(std::uint32_t);             // 0x008C68A1
int thunk_memmove_s_008C6B40(void *dst, std::size_t dstSize, const void *src, std::size_t count); // 0x008C6B40
int thunk_sprintf_s_008C6A46(char *buf, std::size_t size, ...); // 0x008C6A46
void std_string_assign_n(string_sso *s, std::uint32_t n, char c); // 0x00404A90
// num_put helpers (some already reconstructed in cont-io).
void num_put_fill_pad_a_008B7888(int, void **out, int it_a, int it_b, int fill, unsigned int count); // 0x008B7888
void num_put_fill_pad_b_008B7962(int, void **out, int it_a, int it_b, int fill, unsigned int count); // 0x008B7962
void std_putc_008B6B31(int, void **out, int it_a, int it_b, const char *src, int count); // 0x008B6B31
void std_putc_008B6BDC(int, void **out, int it_a, int it_b, const char *src, int count); // 0x008B6BDC
void std_putgrouped_008B7997(int, void **out, int it_a, int it_b, const char *src, int count, int sep); // 0x008B7997
void std_putgrouped_008B7A29(int, void **out, int it_a, int it_b, const char *src, int count, int sep); // 0x008B7A29
// num_put<char> do_put wrappers (vtable 0x00944930, slots 7..4).
extern void *const g_vt_9B3DD0;   // 0x009B3DD0
extern void *const g_vt_9B3DD4;   // 0x009B3DD4
extern void *const g_vt_9B3DD8;   // 0x009B3DD8
extern void *const g_vt_9B3DDC;   // 0x009B3DDC
extern int (*g_sprintfFn)(char *, std::size_t, ...); // 0x009434C4
int helper_num_put_004BCC20(void *self, char *buf, void *tag, int field, int p1C); // 0x004BCC20
void helper_num_put_004BCCB0(void *self, int p08, int p0C, int p10, void *p14, int p18, char *buf, int n); // 0x004BCCB0
void num_put_char_put_a(void *self, int p08, int p0C, int p10, void *p14, int p18, int p1C); // 0x004BBE90
void num_put_char_put_b(void *self, int p08, int p0C, int p10, void *p14, int p18, int p1C); // 0x004BBF10
void num_put_char_put_c(void *self, int p08, int p0C, int p10, void *p14, int p18, int p1C); // 0x004BBF90
void num_put_char_put_d(void *self, int p08, int p0C, int p10, void *p14, int p18, int p1C); // 0x004BC020
// This continuation.
void helper_num_put_008B9A72(int p08, int p0C, int p10, int p14, void *fmtState, int fillWord, const char *digits, int len); // 0x008B9A72
void helper_num_put_008B9C7D(int p08, int p0C, int p10, int p14, void *fmtState, int fillWord, const char *digits, int len); // 0x008B9C7D
    }
}
