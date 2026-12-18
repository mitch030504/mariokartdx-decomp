// ---------------------------------------------------------------------------
// msg_batch19.cpp - continuation B04-std (cont-msg11), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_batch19.h"
namespace mkdx {
    namespace stdx {
// @lift 00606F70
// @this esi   (this arrives in ecx)
// @class StateObj606F
// @branches 10   (6 are the jump-table arms the lift renders as if-goto lines)
// @indirect 3
void state_machine_606F70(StateObj606F *self)
{
    switch (self->_StateAC) {                               // +0xAC, table 0x0060709C
    case 0:
        self->_SubA4->_Dispatch58._Vtbl0->_Slot14(
            &self->_SubA4->_Dispatch58, 0x4CB67C23, 0);
        self->_StateAC = 1;
        break;
    case 1:
        if (sub_606F40(self)) {                              // 0x00606F40
            self->_SubA4->_Dispatch58._Vtbl0->_Slot14(
                &self->_SubA4->_Dispatch58, 0x6F7F0456, 1);
            self->_StateAC = 2;
        }
        break;
    case 2:
        if (sub_606F40(self))                               // 0x00606F40
            self->_StateAC = 3;
        break;
    case 3:
        self->_SubA4->_Dispatch58._Vtbl0->_Slot14(
            &self->_SubA4->_Dispatch58, 0x6F7F0456, 3);
        self->_StateAC = 4;
        break;
    case 4:
        if (!sub_4032B0(self->_SubA4, 0x6F7F0456))          // 0x004032B0
            self->_StateAC = 5;
        break;
    case 5:
        self->_StateAC = 0;
        break;
    }
    const char *const messages[6] = {
        g_msg9B9A34, g_msg9B9A40, g_msg9B9A4C,
        g_msg9B9A58, g_msg9B9A64, g_msg9B9A74
    };
    draw_message_854E70(0x64, 0x64, g_msg9B9A80,
                        messages[self->_StateAC]);          // 0x00854E70
}
    }
}
