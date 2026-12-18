#pragma once
// ---------------------------------------------------------------------------
// num_put_io4.h - continuation of the num_put reconstruction (B04-std).
// Offsets are guest byte offsets; roles are CONFIRMED only where the lift
// shows them, otherwise LIKELY / not established.
// ---------------------------------------------------------------------------
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// Facsimile of the basic_ios/ios_base words the double do_put reads.
struct basic_ios_io4 {
    void *vptr;                 // +0x00
    void *field04;              // +0x04
    uint32_t field08;           // +0x08
    uint32_t field0C;           // +0x0C
    uint32_t field10;           // +0x10
    uint32_t flags;             // +0x14  fmtflags (0x1C0 mask tested)
    uint32_t field18;           // +0x18
    uint32_t field1C;           // +0x1C
    uint32_t width;             // +0x20  LIKELY width (padded count, reset to 0)
    uint32_t field24;           // +0x24  LIKELY precision (gates padding, reset to 0)
};
// --- guest globals ----------------------------------------------------------
extern char g_localeDecimal[];        // 0x009B3DE4  "." in the C locale (LIKELY)
extern char g_localeThousands[];      // 0x009B3DE8  "," in the C locale (LIKELY)
// --- out-of-batch callees ----------------------------------------------------
void __EH_prolog3_GS();                                      // 0x008C6EC5
void __security_check_cookie();                              // 0x008C68A1
void __security_check_cookie_report(void *cookie);            // 0x008C6F0F
uint32_t sub_429700(void *ios, void *localeTmp);               // 0x00429700
uint32_t msg_bad_cast_008B7E00(uint32_t locale);               // 0x008B7E00
void helper_num_get_0042A0D0(void *localeTmp);                 // 0x0042A0D0
void std_grouping_008B8F69(void *facet, void *outString);      // 0x008B8F69
uint32_t std_maklocchr_008B5F15(void *locRep, uint32_t zero, uint32_t ch); // 0x008B5F15
void *thunk_localeconv_008C6B34();                             // 0x008C6B34
void *thunk_memchr_008C6B2E(const void *s, int ch, uint32_t n); // 0x008C6B2E
uint32_t thunk_strcspn_008C6B3A(const char *s, const char *reject); // 0x008C6B3A
void *stl_string_runtime_00403860(void *self, uint32_t n, const char *s); // 0x00403860
void *stl_string_runtime_00428320(void *self, uint32_t n, uint32_t ch);   // 0x00428320
void *msg_invalid_string_position_004BDE50(void *self, uint32_t n, uint32_t ch,
                                           void *s);          // 0x004BDE50
void *std_putc_008B6B31(void *it, void *out, ...);              // 0x008B6B31
void *helper_num_put_008B7888(void *it, void *out, ...);        // 0x008B7888
void *std_putgrouped_008B7997(void *it, void *out, ...);        // 0x008B7997
void *get_field_0x4_008B6ADB(void *pair, uint32_t n);          // 0x008B6ADB
// The 0x008BD986 twin reaches the neighbouring instantiations of the same
// five helpers (verified: the two lifts are identical except these calls).
uint32_t msg_bad_cast_008B82E8(uint32_t locale);               // 0x008B82E8
void *std_putc_008B6BDC(void *it, void *out, ...);              // 0x008B6BDC
void *helper_num_put_008B7962(void *it, void *out, ...);        // 0x008B7962
void *std_putgrouped_008B7A29(void *it, void *out, ...);        // 0x008B7A29
void *alias_of_std_sputc_008B696F_008B6B06(void *pair, uint32_t n); // 0x008B6B06
void std_string_assign_n(void *self, uint32_t n, uint32_t ch); // 0x00404A90
// Virtual call facsimile (slot index into the guest vtable).
uint32_t vcall(void *self, int slot);
// --- this continuation ------------------------------------------------------
void helper_num_put_008BCAAB(uint32_t p08, uint32_t p0C, uint32_t p10,
                             uint32_t p14, uint32_t p18, uint32_t p1C,
                             uint32_t p20, uint32_t p24, uint32_t p28,
                             uint32_t p2C, uint32_t p30);      // 0x008BCAAB
void helper_num_put_008BD986(uint32_t p08, uint32_t p0C, uint32_t p10,
                             uint32_t p14, uint32_t p18, uint32_t p1C,
                             uint32_t p20, uint32_t p24, uint32_t p28,
                             uint32_t p2C, uint32_t p30);      // 0x008BD986
    }
}
