// ---------------------------------------------------------------------------
// msg_batch84.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch84.h"
namespace mkdx {
    namespace stdx {
// @lift 00790190
// @this esi
// @class MsgMenuObject84
// @extra 0x0C   (only its address is taken with lea)
// @branches 10
// @indirect 3
bool round_select_step_00790190(MsgMenuObject84 *self)
{
    Eaee6cObject84 *owner = reinterpret_cast<Eaee6cObject84 *>(g_ptrEAEE6C); // 00790194
    std::uint32_t step = owner->_State10 - 2;                // 00790199 / 0079019C
    if (step > 3)                                           // 007901A2: ja
        return false;                                      // 007902CD: xor al, al

    switch (step) {                                        // 007901A8: jmp [eax*4 + 0x7902D4]

    case 0: {                                              // L_007901AF
        Eaee58Object84 *scene = reinterpret_cast<Eaee58Object84 *>(g_ptrEAEE58); // 007901AF
        if (scene == 0)                                    // 007901B6
            return false;
        std::uint32_t kind = scene->_Field3C;               // 007901BC
        if (kind == 0x17) {                                // 007901C2
            std::uint32_t r = sub_4032B0(&self->_Field0C, 0xF021BD06); // 007901CD
            return r == 0;                                 // 007901D6: sete
        }
        if (kind != 0x18)                                  // 007901E0
            return false;
        {
            std::uint32_t r = sub_4032B0(&self->_Field0C, 0xE3B57707); // 007901F0
            std::uint8_t flag = r == 0 ? 1 : 0;             // 007901F7 / 007901FA
            if (flag == 0)                                 // 007901FF
                return flag;
            MsgDispatch84 *d = &self->_Dispatch64;         // 00790205
            std::uint32_t extra = self->_ByteA4 != 0 ? 1u : 0u; // 0079020D: setne
            d->_Vtbl0->_Slot14(d, 0xA1ACB37B, extra + extra + 1); // 00790225
            d = &self->_Dispatch64;                        // 00790227
            d->_Vtbl0->_Slot14(d, 0x71817E3D, 2);           // 00790238
            print_4032E0(&self->_Field0C, g_str9F9EC0,
                         get_field_0x40_00790BA0(
                             self, 0,
                             reinterpret_cast<void *>(self->_Field94),
                             self->_Field90));             // 00790257: ecx = +0x94, eax = +0x90
            print_4032E0(&self->_Field0C, g_str9F9E90,
                         get_field_0x40_00790BA0(
                             self, 1,
                             reinterpret_cast<void *>(self->_Field94),
                             self->_Field90));             // 00790279
            self->_Field98 = 2;                            // 00790281
            return flag != 0;                              // 0079028C: al reloaded from [ebp-1]
        }
    }

    case 1:                                                // L_00790291
        return true;                                       // 00790291: mov al, 1

    case 2: {                                              // L_00790297
        MsgDispatch84 *d = &self->_Dispatch64;             // 00790297 / 0079029A
        std::uint32_t r = d->_Vtbl0->_Slot28(d, 0xF021BD06); // 007902A6
        return r == 2 || r == 4;                            // 007902A8..007902C6
    }

    default:
        return false;
    }
}
    }
}
