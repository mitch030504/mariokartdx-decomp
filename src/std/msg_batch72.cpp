// ---------------------------------------------------------------------------
// msg_batch72.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch72.h"
namespace mkdx {
    namespace stdx {
// @lift 007F2E60
// @this esi   (this arrives in ecx and is copied to esi at 007F2E61)
// @class MsgStateDriver72
// @extra 0xC0 0x284   (0xC0 passed by address only; 0x284 reached with x87 fld/fstp)
// @branches 13
// @indirect 6
void state_step_007F2E60(MsgStateDriver72 *self)
{
    std::uint32_t step = self->_State2A0 + 1;              // 007F2E63..007F2E6A
    if (step > 4)                                         // 007F2E6D: ja
        return;

    switch (step) {                                       // 007F2E74: jmp [eax*4 + 0x7F2FE4]
    case 0:                                               // state -1
        if (self->_Target124._Vtbl0->_Slot18(&self->_Target124, 0xBBCE88E1u) == 1) { // 007F2E90, 007F2E92
            self->_Target124._Vtbl0->_Slot14(&self->_Target124, 0xBBCE88E1u, 2);     // 007F2EAE
            self->_Target25C._Vtbl0->_Slot14(&self->_Target25C, 0xA897EE98u, 1);     // 007F2EC7
            if (g_ptrEC2A34 != 0)                          // 007F2ECE
                report_4B75D0(g_ptrEC2A34, 0x1A);          // 007F2EDD (ecx = 0, edx = 0)
            return;                                       // 007F2EE4
        }
        if (msg_state_is_2_or_4_007AC850(&self->_TargetC0)) // 007F2EEB, 007F2EF0
            return;
        self->_Target124._Vtbl0->_Slot14(&self->_Target124, 0xE1065DF8u, 0); // 007F2F0F
        self->_Target124._Vtbl0->_Slot14(&self->_Target124, 0xBBCE88E1u, 3); // 007F2F28
        self->_State2A0 = 0;                               // 007F2F2B
        return;

    case 1:                                               // state 0
        if (msg_state_is_2_or_4_007AC850(&self->_TargetC0)) // 007F2F3D, 007F2F42
            return;
        // The guest calls the same predicate a second time and clears the
        // float/byte pair only when it returns 0.
        if (!msg_state_is_2_or_4_007AC850(&self->_TargetC0)) { // 007F2F50, 007F2F55
            self->_Byte289 = 1;                            // 007F2F5B
            self->_Float284 = 0.0f;                        // 007F2F59, 007F2F62
        }
        self->_State2A0 = 1;                               // 007F2F69
        return;

    case 2:                                               // state 1
        if (!(self->_Float284 > g_dA17738))                // 007F2F75..007F2F86: fcomp, test ah, 0x41
            return;
        self->_Target124._Vtbl0->_Slot14(&self->_Target124, 0xBBCE88E1u, 4); // 007F2F9F
        self->_State2A0 = 2;                               // 007F2FA2
        return;

    case 3:                                               // state 2
        if (msg_state_is_2_or_4_007AC850(&self->_TargetC0)) // 007F2FB4, 007F2FB9
            return;
        self->_State2A0 = 3;                               // 007F2FBE
        return;

    case 4:                                               // state 3
        self->_Value294 = 3;                               // 007F2FCA
        self->_State2A0 = 0xFFFFFFFFu;                     // 007F2FD4
        return;
    }
}
    }
}
