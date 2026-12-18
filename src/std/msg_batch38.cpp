// ---------------------------------------------------------------------------
// msg_batch38.cpp - continuation B04-std (cont-msg14), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch38.h"
namespace mkdx {
    namespace stdx {
// @lift 007F32B0
// @this esi   (this arrives in ecx)
// @class MsgHost38
// @branches 11   (6 conditional branches + the 5 jump-table comparisons the checker counts)
// @indirect 4
// @extra 0x154, 0x160, 0x284   (two lea-only addresses and the float field touched only by x87 fld/fstp)
void msg_state_machine_7F32B0(MsgHost38 *self)
{
    MsgGlobal08 *global = (MsgGlobal08 *)g_msgGlobal;       // 0x00EC2A08

    switch ((std::int32_t)self->_State2AC) {
    case -1:                                                // jump table index 0
        self->_State2AC = 0;
        return;

    case 0:                                                 // jump table index 1
        global->_Byte165 = 1;                               // 007F32DC
        self->_Word1E0 = 4;                                 // 007F32E9
        if (self->_Field1EC != nullptr) {                    // 007F32F5
            print_4032E0(&self->_Context160, g_recordFormat9FA928,
                         (std::uint32_t *)(self->_Field1EC->_Field40
                                           + 0x14));        // 0x004032E0
        }

        self->_Dispatch1B8._Vtbl0->_Slot14(&self->_Dispatch1B8, 0x4E81DD6D, 0);
        self->_Dispatch1B8._Vtbl0->_Slot14(&self->_Dispatch1B8, 0x87058538, 1);
        self->_Dispatch1B8._Vtbl0->_Slot14(&self->_Dispatch1B8, 0x55434B18, 1);
        self->_Dispatch1B8._Vtbl0->_Slot14(&self->_Dispatch1B8, 0x1AF1BA9D, 1);

        self->_Float284 = 0.0f;                              // 007F3379 fstp
        self->_Byte289 = 1;                                 // 007F337F
        if (g_ptrEC2A34 != 0)                               // 0x00EC2A34
            report_4B75D0(g_ptrEC2A34, 7, 0, 3);             // 0x004B75D0 (ecx=0, edx=3)
        self->_State2AC = 1;                                // 007F3397
        return;

    case 1:                                                 // jump table index 2
        // fld [0x996E80]; fcomp [this+0x284]; fnstsw ax; test ah,0x41; jnp
        if (!(g_float996E80 <= self->_Float284)) {
            // parity even: greater or unordered
        } else if (self->_Field3C->_Byte6B != 0) {           // 007F33B6
            // falls into the block below
        } else {
            return;                                         // 007F33BD je epilogue
        }
        self->_Byte289 = 0;                                 // 007F33BF
        self->_State2AC = 2;                                // 007F33C6
        global->_Byte165 = 0;                               // 007F33D0
        return;

    case 2:                                                 // jump table index 3
        helper_7AC620(&self->_Field154);                    // 0x007AC620
        self->_State2AC = 3;                                // 007F33E4
        return;

    case 3:                                                 // jump table index 4
        if (helper_7AC670(&self->_Field154))                 // 0x007AC670 (address in eax)
            return;                                         // 007F33FD jne
        self->_Field294 = 7;                                // 007F33FF
        self->_State2AC = 0xFFFFFFFFu;                       // 007F3409
        return;

    default:                                                // 007F3413
        return;
    }
}
    }
}
