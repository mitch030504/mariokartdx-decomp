// ---------------------------------------------------------------------------
// msg_batch48.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch48.h"
namespace mkdx {
    namespace stdx {
// @lift 00771A60
// @this none   (free function; no register arguments are consumed)
// @branches 5
// @indirect 6
void update_time_text_00771A60()
{
    MsgStateEC29C8 *state = g_ptrEC29C8;                   // 00771A73
    if (state->_Byte32 == 0)                               // 00771A78: cmp byte [eax+0x32], 0
        return;                                           // 00771A7C: je

    MsgOwner48 *owner = static_cast<MsgOwner48 *>(g_msgState); // 0x00EC29F4
    std::uint32_t bits = owner->_Inner4->_Flags48 & 0x40000u; // 00771A8B, 00771A8E
    if (bits != 0) {                                      // 00771A97: je skips the block
        if (g_byteEC3870 == 0) {                           // 00771A9D: cmp [0xEC3870], cl
            std::int32_t time = 0;                         // [ebp-0x110]
            g_byteEC3870 = 1;                             // 00771AB0
            g_wordEC3874 = 0;                             // 00771AB7
            g_time9433AC(&time);                          // 0x009433AC
            GuestTm *tm = static_cast<GuestTm *>(g_localtime9433A0(&time)); // 0x009433A0

            DinkumStringView *text = &state->_StringC;     // 00771AD6: ecx = [0xEC29C8]+0xC
            char *textData = text->_Capacity14 >= 0x10
                                 ? *reinterpret_cast<char **>(&text->_BufOrPtr0) // 00771AE2
                                 : text->_BufOrPtr0;      // 00771AE0: jb
            g_sprintf9434C4(g_textEC5448, 0x104, g_format9F62D4, textData,
                            (tm->_Year14 + 0x76C) % 100,  // 00771B07: idiv 100
                            tm->_Mon10 + 1,              // 00771AFA: inc
                            tm->_MdayC, tm->_Hour8, tm->_Min4,
                            tm->_Sec0);                  // 0x009434C4
            g_output94317C(g_textEC5448, 0);              // 0x0094317C
            g_log943660(g_ptrEAF488, g_format9F62F4);     // 0x00943660
        } else {
            g_byteEC3870 = 0;                            // 00771B44
            g_log943660(g_ptrEAF488, g_format9F6304);     // 0x00943660
        }
    }

    if (g_byteEC3870 != 0) {                              // 00771B5C: cmp [0xEC3870], 0
        char local[0x108];                               // [ebp-0x108]
        std::uint32_t counter = g_wordEC3874;             // 00771B65
        g_wordEC3874 = counter + 1;                       // 00771B6B, 00771B7C
        vsprintf_s_260_wrapper_007728B0(g_format9F6314, g_textEC5448,
                                       counter);         // 0x007728B0 (destination in edx)
        texture_save_resource_0040F750(&local);           // 0x0040F750
    }
    __security_check_cookie();                            // 0x008C68A1 (scaffolding)
}
    }
}
