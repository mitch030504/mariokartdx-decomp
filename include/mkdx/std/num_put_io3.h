#pragma once
// ---------------------------------------------------------------------------
// num_put_io3.h - continuation of the num_put reconstruction (B04-std).
// Offsets are guest byte offsets; roles are CONFIRMED only where the lift
// shows them, otherwise LIKELY / not established.
// ---------------------------------------------------------------------------
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// CRT sprintf slot and the static format string used by 0x004BC4C0.
extern int (*g_sprintfFn)(char *, std::size_t, const char *, ...); // 0x009434C4
extern void *const g_fmt_9B3DE0;                                  // 0x009B3DE0
// --- out-of-batch callees ----------------------------------------------------
void helper_num_put_004BCCB0(void *self, int p08, int p0C, int p10, void *p14,
                             int p18, char *buf, int n);          // 0x004BCCB0
void __security_check_cookie();                                  // 0x008C68A1
void locale_tmp_ctor(void *out, void *loc);                       // 0x00429990
void locale_tmp_dtor(void *self);                                 // 0x00429A60
long long crt_getcoll_008B3631();                                 // 0x008B3631
// --- this continuation ------------------------------------------------------
void num_put_char_vslot2(void *self, int p08, int p0C, int p10, int p14,
                         int p18, int p1C);                      // 0x004BC4C0
void helper_num_put_004BD000(int p08, int *outPair, int &state, void *stream,
                             char ch, int count);                 // 0x004BD000
void num_put_char_ctor(void **out, void *locale);                 // 0x004BDB80
    }
}
