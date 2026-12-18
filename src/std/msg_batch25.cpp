// ---------------------------------------------------------------------------
// msg_batch25.cpp - continuation B04-std (cont-msg12), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_batch25.h"
namespace mkdx {
    namespace stdx {
// @lift 006C9C10
// @this esi   (this arrives in esi and is never reloaded)
// @class MsgPanelObj
// @branches 7
// @indirect 1
void panel_state_update_6C9C10(MsgPanelObj *self)
{
    std::int32_t remaining = g_bootEAEE5C->_ValueE8;         // 0x00EAEE5C -> +0xE8
    std::int32_t index = 0;

    do {
        std::int32_t limit = g_tableA8F024[index];            // 0x00A8F024
        if (limit == -1)
            break;
        if (remaining < limit)                               // signed
            break;
        ++index;
        remaining -= limit;
        self->_State98 = (std::uint32_t)index;                // +0x98
    } while (index < 6);

    if ((std::int32_t)self->_State98 <= 0) {                  // +0x98, signed jg
        self->_State94 = 0xA;                                 // +0x94
        return;
    }

    std::uint32_t slot_index = self->_State98;
    PopupListItem *item = self->_Inner14->_Item70;           // +0x14 -> +0x70
    std::uint32_t *record =
        self->_Table8C->_Base40 + (slot_index - 1) * 5;       // +0x8C -> +0x40

    if (item != 0) {
        std::uint32_t slot = item->_Vtbl0->_Slot24(item, g_text9DC09C);
        std::uint32_t *target = item->_Base1C + slot * 5;     // +0x1C
        target[0] = (std::uint32_t)(std::uintptr_t)record;
        target[1] = 0x00000000;                               // 0.0f
        target[2] = 0x00000000;                               // 0.0f
        target[3] = 0x3F800000;                               // 1.0f
        target[4] = 0x3F800000;                               // 1.0f
    }

    if (self->_State98 == 5 && g_atEB8FB4 == 5)               // 0x00EB8FB4
        self->_State94 = 6;
    else
        self->_State94 = 2;

    MsgGlobalObj *global = (MsgGlobalObj *)g_msgGlobal;      // 0x00EC2A08
    global->_Word16C = 1;                                    // +0x16C
    global->_Byte165 = 0;                                    // +0x165
}
    }
}
