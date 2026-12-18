// ---------------------------------------------------------------------------
// msg_batch27.cpp - continuation B04-std (cont-msg13), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch27.h"
namespace mkdx {
    namespace stdx {
// @lift 007897B0
// @this edi
// @class MsgArrowTableHost
// @branches 4
// @indirect 3
void msg_select5_arrow_table_007897B0(MsgArrowTableHost *self)
{
    // [this+0x98] indexes the pointer table at 0xA78CF4; each entry is the
    // head of a dword list terminated by 0x16.
    std::uint32_t *entry = g_arrowTableA78CF4[self->_Index98]; // 0x00A78CF4
    std::int32_t n = 0;
    while (*entry != 0x16) {
        char text[0x40];

        g_snprintf9434C4(text, 0x40, g_fmt9F960C, n + 1);      // 0x009434C4, 0x009F960C
        // Argument roles LIKELY: ecx=this, edx=entry value, stack=(text, +0x98==2).
        msg_s_swtbl_difficulty_007891A0(self, text, (std::int32_t)*entry,
                                     self->_Index98 == 2);     // 0x007891A0
        g_snprintf9434C4(text, 0x40, g_fmt9F9620, text);       // 0x009434C4, 0x009F9620

        // CRC32 of the current text (init -1, reflected table 0xA5C3B0, final not).
        std::uint32_t hash = 0xFFFFFFFFu;
        for (const char *p = text; *p != 0; ++p)
            hash = (hash >> 8) ^
                   g_crc32TableA5C3B0[(hash ^ (std::uint32_t)(unsigned char)*p) & 0xFF];

        ArrowTableSink *sink = self->_Owner84->_Sink58;        // +0x84, +0x58
        sink->_Vtbl0->_Dispatch14(sink, ~hash, n >= 7 ? 7 : 5); // vtable +0x14

        ++n;
        ++entry;
    }

    __security_check_cookie();                                // 0x008C68A1 (scaffolding)
}
    }
}
