// ---------------------------------------------------------------------------
// msg_batch63.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch63.h"
namespace mkdx {
    namespace stdx {
// @lift 007F3430
// @this edi   (the host arrives in ecx and is copied to edi)
// @class HostB0
// @extra 0x154, 0x160, 0x284   (lea-only addresses and the x87 float accesses)
// @branches 12
// @indirect 4
void host_step_007F3430(HostB0 *self)
{
    std::uint32_t state = self->_State2B0;                  // 007F3433
    void *global = g_msgGlobal;                            // 007F3439 (ecx from here on)

    // Jump table at 0x007F35C4, indexed by state + 1 (5 entries, else return).
    switch (state + 1) {                                   // 007F343F..007F3449
    case 0:                                                // L_007F3450 (state -1)
        self->_State2B0 = 0;                               // 007F3450
        return;                                            // 007F345B
    case 1:                                                // L_007F345C (state 0)
        static_cast<MsgGlobalObject63 *>(global)->_Byte165 = 1; // 007F345C
        if (self->_Field2C4 == 1) {                         // 007F3469
            msg_popup_atrco_window_swtex01_007AC570(
                &self->_Field154, 2);                      // 0x007AC570 at 007F3479
        } else if (self->_Field2C4 == 2) {                  // 007F3483
            void *owner = self->_Field1EC;                  // 007F348C
            self->_Field1E0 = 3;                           // 007F3492
            if (owner != nullptr) {                        // 007F349E
                print_4032E0(
                    &self->_Text160, g_popupFormat,
                    reinterpret_cast<char *>(
                        static_cast<ObjAt1EC *>(owner)->_Data40) + 0x3C); // 0x004032E0 at 007F34B2
            }
            SlotTarget63 *target = self->_Field1B8;         // 007F34B7
            target->_Slot14(&self->_Field1B8, 0x4E81DD6Du, 0); // 007F34CE
            target = self->_Field1B8;                       // 007F34D0
            target->_Slot14(&self->_Field1B8, 0x87058538u, 1); // 007F34E7
            target = self->_Field1B8;                       // 007F34E9
            target->_Slot14(&self->_Field1B8, 0x55434B18u, 1); // 007F3500
            target = self->_Field1B8;                       // 007F3502
            target->_Slot14(&self->_Field1B8, 0x1AF1BA9Du, 1); // 007F3519
        }
        // L_007F351B
        self->_Float284 = 0.0f;                             // 007F3522 (fstp)
        self->_Byte289 = 1;                                // 007F3528
        if (g_ptrEC2A34 != nullptr) {                       // 007F3531
            CHandle__vtable_init_004B75D0(0, 3, g_ptrEC2A34, 7); // 0x004B75D0 at 007F353B
        }
        self->_State2B0 = 1;                               // 007F3540
        return;                                            // 007F354B
    case 2: {                                              // L_007F354C (state 1)
        // fcomp of g_f996E80 against the +0x284 float, tested through the
        // parity of (C3|C0): PF set means greater-or-unordered.
        if (!(g_f996E80 <= self->_Float284)) {              // 007F354C..007F355D
            void *owner = self->_Field3C;                   // 007F355F
            if (static_cast<ObjAt3C *>(owner)->_Byte6B == 0) // 007F3562
                return;                                    // 007F3566 -> L_007F35C1
        }
        self->_Byte289 = 0;                                // 007F3568
        self->_State2B0 = 2;                               // 007F356F
        static_cast<MsgGlobalObject63 *>(global)->_Byte165 = 0; // 007F3579
        return;                                            // 007F3581
    }
    case 3:                                                // L_007F3582 (state 2)
        clQRReadScene__helper_007AC620(&self->_Field154);   // 0x007AC620 at 007F3588
        self->_State2B0 = 3;                               // 007F358D
        return;                                            // 007F3598
    case 4: {                                              // L_007F3599 (state 3)
        void *scene = self->_Field38;                       // 007F359A
        int frames = clScene__elapsed_frames(scene);        // 0x007FB820 at 007F359D
        self->_State2B0 = 0xFFFFFFFFu;                      // 007F35A9
        std::uint32_t done = (frames <= 0) ? 1u : 0u;       // 007F35A6: setle cl
        self->_Field294 = done * 4 + 1;                     // 007F35B4 / 007F35BB
        return;                                            // 007F35C2
    }
    default:                                               // L_007F35C1
        return;
    }
}
    }
}
