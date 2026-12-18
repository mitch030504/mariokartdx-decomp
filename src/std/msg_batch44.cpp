// ---------------------------------------------------------------------------
// msg_batch44.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch44.h"
namespace mkdx {
    namespace stdx {
// @lift 00676250
// @this ecx   (thiscall: this arrives in ecx, copied to esi; no stack args)
// @class MsgIdFormatter
// @branches 7
// @indirect 2
// @extra 0x00, 0x1C0
// The buffer pointer this+0x1C0 is returned in eax; the two @extra offsets are
// reached through esi (a copy of this), and the checker counts only ecx.
char *format_message_id_00676250(MsgIdFormatter *self)
{
    char *buffer = self->_Text1C0;                          // esi = this + 0x1C0

    if (g_wordEB8F88 == 1 && g_byteEB8FD8 == 0) {           // 0067626C, 00676278
        std::uint32_t id = self->_Id0;                      // [esi]
        std::uint32_t helper = helper_clResultAreaAndBlockAnimation_00676220(); // 00676288
        std::uint32_t code = g_table996908[id];             // 00676290

        std::uint32_t match = 1;                            // ebx = 1
        if (code == 0xE || code == 0x1A) {                  // 0067629A, 006762AE
            std::uint32_t list[4];
            int count;
            if (code == 0xE) {
                list[0] = 0xD;
                list[1] = code;
                count = 2;
            } else {
                list[0] = code;
                list[1] = 0x1B;
                list[2] = 0x1C;
                count = 3;
            }
            list[count] = 0xFFFFFFFFu;                      // 006762C4
            for (int i = 0; list[i] != 0xFFFFFFFFu; ++i) {  // 006762D4 loop
                if (id == list[i])                         // 006762D4
                    match = static_cast<std::uint32_t>(i) + 1; // 006762D8
            }
        }
        // 0x009434CC (five arguments): buffer, format, helper + 1, code, match.
        g_sprintf(buffer, g_format9BEE98, helper + 1, code, match);
        __security_check_cookie();                         // 0x008C68A1 (scaffolding)
        return buffer;                                     // 00676305: mov eax, esi
    }

    g_sprintf(buffer, g_format9BEE8C);                      // 0x009434CC (two arguments)
    __security_check_cookie();                             // 0x008C68A1 (scaffolding)
    return buffer;                                         // 0067632F: mov eax, esi
}
    }
}
