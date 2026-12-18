#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
// std::basic_stringbuf<char> (vtable 0x009B3DFC): only the fields touched by
// the functions reconstructed here.  Roles are LIKELY - the 0x004BB4D0 /
// 0x004BB520 pair behaves like pbackfail / sgetc on the get area:
//   +0x10  pointer to the area-begin pointer
//   +0x20  pointer to the current pointer
//   +0x24  pointer to a second area pointer
//   +0x30  pointer to a counter
//   +0x3C  a length
//   +0x40  mode byte (bits 2 and 4 tested: in / out / ate style flags)
struct basic_stringbuf {
    std::uint32_t *field10;    // +0x10
    std::uint32_t *getCur;     // +0x20
    std::uint32_t *field24;    // +0x24
    std::uint32_t *field30;    // +0x30
    std::uint32_t length3C;    // +0x3C
    std::uint8_t mode40;       // +0x40
};
// basic_stringbuf_init / basic_streambuf_vtable_init / g_opDelete /
// g_liveBlockCount / g_vt_9B3DFC come from std_common.h.
// This continuation.
void *basic_stringbuf_char_deleting_dtor(void *self, unsigned int flags); // 0x004BBA10
int basic_stringbuf_char_pbackfail_004BB4D0(basic_stringbuf *self, int meta); // 0x004BB4D0
int basic_stringbuf_char_sgetc_004BB520(basic_stringbuf *self);            // 0x004BB520
    }
}
