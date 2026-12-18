// ---------------------------------------------------------------------------
// msg_batch61.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch61.h"
namespace mkdx {
    namespace stdx {
// @lift 00607220
// @this edi   (the driver arrives in ecx and is copied to edi)
// @class StateDriverAC
// @branches 6
// @indirect 6
void state_machine_step_00607220(StateDriverAC *self)
{
    std::uint32_t state = self->_StateAC;                     // 0060722E
    if (state == 0) {                                         // 00607237: je 0x60727a
        // ---- build path (L_0060727A) ----
        static_cast<DispatchOwner58 *>(self->_FieldA4)
            ->_Target58->_Slot14(&static_cast<DispatchOwner58 *>(self->_FieldA4)->_Target58,
                                0x0A6ED9BEu, 0);             // 00607291
        std::uint32_t rem = g_fn9434D0();                      // 0x009434D0 at 00607293
        rem &= 0x80000003u;                                   // 0060729B
        if ((rem & 0x80000000u) != 0) {                        // 006072A1: jns
            // sign correction: converts the masked value to the signed
            // remainder in [-3, 0].
            rem = ((rem - 1u) | 0xFFFFFFFCu) + 1u;              // 006072A3..006072A7
        }
        static_cast<DispatchOwner58 *>(self->_FieldA4)
            ->_Target58->_Slot14(&static_cast<DispatchOwner58 *>(self->_FieldA4)->_Target58,
                                0xB3C0C070u, rem);            // 006072BE
        static_cast<DispatchOwner58 *>(self->_FieldA4)
            ->_Target58->_Slot14(&static_cast<DispatchOwner58 *>(self->_FieldA4)->_Target58,
                                0x887797ADu, rem);            // 006072D6
        static_cast<DispatchOwner58 *>(self->_FieldA4)
            ->_Target58->_Slot14(&static_cast<DispatchOwner58 *>(self->_FieldA4)->_Target58,
                                0x371D2BB2u, rem);            // 006072EE
        void *slot[2];                                        // frame scratch ([esp+0x10] / +0x14)
        void **ret = static_cast<void **>(
            asset_avatar_s_pac_00797900(g_ptrEC3758, slot));   // 0x00797900 at 006072FC
        void *object = *ret;                                  // 00607301
        shared_ptr_decref(slot);                               // 0x00606C50 at 00607307
        std::uint32_t *record =
            static_cast<std::uint32_t *>(
                static_cast<AvatarObject40 *>(object)->_Data40) + rem * 5; // 0060730C..00607312
        print_4032E0(self->_FieldA4,
                 reinterpret_cast<const void *>(0x009B9A94u),
                 record);                                 // 0x004032E0 at 00607321
        static_cast<DispatchOwner58 *>(self->_FieldA4)
            ->_Target58->_Slot14(&static_cast<DispatchOwner58 *>(self->_FieldA4)->_Target58,
                                0x2A509249u, rem);            // 0060733C
        self->_StateAC = 1;                                   // 0060733E
    } else if (state == 1) {                                   // 00607239 / 0060723A
        if (g_ptrEAF498 != nullptr &&                         // 00607245
            (g_ptrEAF498->_Flags48 & 0x2000000u) != 0)        // 00607250..00607269
            self->_StateAC = 0;                              // 0060726F
    }

    // ---- common tail (L_00607348) ----
    void *slots[2];                                          // [esp+0x10] / [esp+0x14]
    slots[0] = g_ptr9B9A34;                                   // 0060734E
    slots[1] = g_ptr9B9A74;                                   // 00607356
    void *arg = slots[self->_StateAC];                        // 0060735E
    draw_message_854E70(0x64, 0x64, g_str9B9A80, arg);        // 0x00854E70 at 0060736C
}
    }
}
