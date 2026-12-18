#pragma once
// ---------------------------------------------------------------------------
// num_put_io6.h - num_put continuation (B04-std cont-io6).
// Offsets are guest byte offsets; roles are CONFIRMED only where the body
// shows them, otherwise LIKELY / not established.
// ---------------------------------------------------------------------------
#include <cstddef>
#include <cstdint>
#include "mkdx/std/x87_facsimile.h"
namespace mkdx {
    namespace stdx {
// The facet object: 0x008BE7B6 only forwards `this` (ecx) to the helpers and
// never reads a field through it, so the facsimile has no members.
struct num_put_facet_io6 {
};
// basic_ios/ios_base words read through the fourth stack argument of
// 0x008BE7B6.  +0x14 is the fmtflags word (floatfield 0x3000, fixed 0x2000).
// The roles of +0x18 / +0x1C are not established: this body uses them as two
// counts (one clamped to 0x24 and handed to "%.*f" as the precision), while the
// sibling num_put body reads +0x20 / +0x24 for width/precision
// (num_put_io4.h) - so the exact members differ between readings.
struct basic_ios_io6 {
    void *vptr;        // +0x00
    uint32_t pad04[4]; // +0x04
    uint32_t flags;    // +0x14
    uint32_t field18;  // +0x18
    uint32_t field1C;  // +0x1C
};
// --- guest constants (read-only .rdata doubles) -----------------------------
extern double g_fpHalf;      // 0x00A177D8  0.5
extern double g_fp1e35;      // 0x00A18400  1e35
extern double g_fp1e10;      // 0x00A183F8  1e10
extern double g_fp1eMinus35; // 0x00A183F0  1e-35
// --- out-of-batch callees ----------------------------------------------------
// Builds the printf format "%[+][#].*<mod><conv>" in `out` and returns it.
// It reads only out ([ebp+0xC]), modifier ([ebp+0x10], appended after ".*"
// when non-zero) and flags ([ebp+0x14]); 0x008BE7B6 calls it with modifier 0
// and the ios fmtflags.
char *helper_num_put_008B6649(char *out, uint32_t modifier, uint32_t flags); // 0x008B6649
// MSVCR100 sprintf_s, reached through the import thunk [0x009434C4].
int thunk_sprintf_s_008C6A46(char *buffer, std::size_t sizeOfBuffer,
                            const char *format, ...);                       // 0x008C6A46
// The emit engine (reconstructed in cont-io4), 11 word arguments; 0x008BE7B6
// passes self, a08, a0C, a10, ios, a18, buffer, counter80, counter84, countLow
// and the sprintf_s return value.
void helper_num_put_008BCAAB(uint32_t p08, uint32_t p0C, uint32_t p10,
                             uint32_t p14, uint32_t p18, uint32_t p1C,
                             uint32_t p20, uint32_t p24, uint32_t p28,
                             uint32_t p2C, uint32_t p30);               // 0x008BCAAB
// Stack-cookie check (SEH scaffolding; the fs:[0] chain is not modelled).
void __security_check_cookie();                                     // 0x008C68A1
// --- this continuation ------------------------------------------------------
uint32_t num_put__vslot3_00944B70(uint32_t a08, uint32_t a0C, uint32_t a10,
                                  basic_ios_io6 *ios, uint32_t a18,
                                  double value, uint32_t self);
uint32_t num_put__vslot2_00944B70(uint32_t a08, uint32_t a0C, uint32_t a10,
                                  basic_ios_io6 *ios, uint32_t a18,
                                  double value, uint32_t self);
    }
}
