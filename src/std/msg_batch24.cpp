// ---------------------------------------------------------------------------
// msg_batch24.cpp - continuation B04-std (cont-msg12), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_batch24.h"
namespace mkdx {
    namespace stdx {
// @lift 007A8180
// @this esi   (this arrives in esi and is never reloaded)
// @class PopupFrameObj
// @branches 7
// @indirect 2
void frame_update_7A8180(PopupFrameObj *self)
{
    std::int32_t index = g_atA7AF18;                         // 0x00A7AF18
    if (index == -1)
        index = 0;

    PopupHostInner *inner = self->_Inner14;                  // +0x14
    PopupRecordTable *table = self->_Table94;                // +0x94
    std::uint32_t *record = table->_Base40 + index * 5;     // +0x40, 0x14-byte record
    PopupListItem *item = inner->_Item70;                    // +0x70

    if (item != 0) {
        std::uint32_t slot = item->_Vtbl0->_Slot24(item, g_text9F6504);
        std::uint32_t *target = item->_Base1C + slot * 5;    // +0x1C
        target[0] = (std::uint32_t)(std::uintptr_t)record;
        target[1] = 0x00000000;                              // 0.0f
        target[2] = 0x00000000;                              // 0.0f
        target[3] = 0x3F800000;                              // 1.0f
        target[4] = 0x3F800000;                              // 1.0f
    }

    if (self->_FlagDC == 0) {                                // +0xDC
        if (self->_StateD4 <= 3)                             // +0xD4, signed
            self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64,
                                             0xBC42075F, 3);
        if (self->_FlagD8 != 0) {                            // +0xD8
            void *context = self->_Inner14;                  // eax argument
            self->_FlagD8 = 0;                              // store before the call
            format_886730(context, g_text9FABA4);            // 0x00886730
            if (self->_StateD4 > 3)
                self->_FlagDE = 1;                          // +0xDE
        }
    }

    if (g_ptrEC2A34 != 0)                                    // 0x00EC2A34
        report_4B75D0(g_ptrEC2A34, 0x6BC, 0, 0);            // 0x004B75D0
}
    }
}
