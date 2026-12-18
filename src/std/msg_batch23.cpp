// ---------------------------------------------------------------------------
// msg_batch23.cpp - continuation B04-std (cont-msg12), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstring>
#include "mkdx/std/msg_batch23.h"
namespace mkdx {
    namespace stdx {
// @lift 007E88E0
// @this esi   (this arrives in ecx)
// @class PopupMsgObj
// @delegated 0x64   (dispatch object of the +0x158 host, read after esi reload)
// @branches 4
// @indirect 2
void popup_message_update_7E88E0(PopupMsgObj *self)
{
    PopupHost158 *host = self->_Host158;                     // +0x158
    msg_sw_panel_007A6FC0(host, self->_Handle20C, 0);        // 0x007A6FC0, +0x20C

    MsgStackString text;                                      // [ebp-0x2C]
    text._Capacity = 0xF;
    text._Size = 0;
    text._Buf[0] = 0;
    string_assign_404BA0(&text, g_text9FA954, 9);            // 0x00404BA0
    const char *suffix = (self->_Handle20C != 0) ? g_text9FA988
                                                : g_text9FA978;
    append_403860(&text, suffix, std::strlen(suffix));       // 0x00403860
    const char *chars = (text._Capacity >= 0x10)
        ? *reinterpret_cast<const char **>(text._Buf) : text._Buf;
    std::uint32_t result = helper_clMatchingScene_00855220(chars); // 0x00855220
    host->_Dispatch64._Vtbl0->_Slot14(&host->_Dispatch64, result, 1);

    if (text._Capacity >= 0x10) {
        --g_liveBlockCount;                                 // 0x00EAF02C
        g_opDelete(*reinterpret_cast<void **>(text._Buf));  // 0x00943480
    }
    __security_check_cookie();                              // 0x008C68A1 (scaffolding)
}
    }
}
