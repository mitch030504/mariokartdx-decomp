// ---------------------------------------------------------------------------
// msg_batch18.cpp - continuation B04-std (cont-msg11), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_batch18.h"
namespace mkdx {
    namespace stdx {
// @lift 007AC570
// @this esi   (this arrives in ecx)
// @class MsgPopupObject
// @extra 0x0C   (lea-only: the context passed to 0x004032E0)
// @branches 5
// @indirect 5
void popup_select_7AC570(MsgPopupObject *self, std::uint32_t selector)
{
    self->_State8C = selector;                              // +0x8C
    if (selector == 0) {
        self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64,
                                          0x2EBF051B, 1);
        return;
    }
    std::uint32_t index = 1;                                 // ecx default
    if (selector == 1)
        index = 0;
    else if (selector == 2)
        index = selector;
    else if (selector == 3)
        index = selector;
    if (self->_Table98 != 0) {                               // +0x98
        std::uint32_t *record = self->_Table98->_Base40 + index * 5; // +0x40
        print_4032E0(&self->_ContextC, g_recordFormat9FA928, record);    // 0x004032E0, +0x0C
    }
    self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0x4E81DD6D, 0);
    self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0x87058538, 1);
    self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0x55434B18, 1);
    self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0x1AF1BA9D, 1);
}
    }
}
