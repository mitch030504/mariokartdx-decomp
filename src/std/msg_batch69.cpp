// ---------------------------------------------------------------------------
// msg_batch69.cpp - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch69.h"
namespace mkdx {
    namespace stdx {
// @lift 006070C0
// @this esi   (the driver arrives in ecx and is copied to esi; delta at [ebp+8])
// @class HostAC
// @extra 0xB0   (x87 float accesses are not counted by the checker)
// @branches 9
// @indirect 4
void driver_step_006070C0(HostAC *self, float delta)
{
    // Jump table at 0x00607208, indexed by the state (4 entries, else tail).
    switch (self->_StateAC) {                              // 006070CA..006070DA
    case 0: {
        HostA4Obj *host = static_cast<HostA4Obj *>(self->_FieldA4); // 006070E1..006070EA
        host->_Target58->_Slot14(&host->_Target58, 0x1EE2B9B5u, 0xA); // 006070F8
        self->_FloatB0 = 0.0f;                              // 006070FC (fstp)
        self->_StateAC = 1;                                // 00607102
        break;                                             // 0060710C
    }
    case 1:
        if (get_field_0x48_00606F40())                      // 0x00606F40 at 00607111 (ecx = self)
            self->_StateAC = 2;                            // 0060711E
        break;                                             // 00607128
    case 2: {
        float value = self->_FloatB0 + delta;               // 0060712D / 00607139
        self->_FloatB0 = value;                             // 00607145 (fstp)
        HostA4Obj *host = static_cast<HostA4Obj *>(self->_FieldA4); // 00607133
        std::int32_t result = host->_Target58->_Slot18(&host->_Target58); // 00607150
        if (result > 0) {                                   // 00607154 / 00607156: jg
            std::int32_t converted =
                __ftol2(static_cast<double>(value) / g_dA17738); // 0x008F1A20 at 00607179
            std::int32_t limit = 0xA - converted;           // 0060717E / 00607183
            if (result > limit) {                          // 00607187: jle
                host = static_cast<HostA4Obj *>(self->_FieldA4); // 00607189
                host->_Target58->_Slot14(&host->_Target58, 0xE9EB76F8u, 1); // 006071A0
                host = static_cast<HostA4Obj *>(self->_FieldA4); // 006071A2
                host->_Target58->_Slot14(
                    &host->_Target58, 0x1EE2B9B5u,
                    static_cast<std::uint32_t>(limit));     // 006071B8
            }
        } else if (get_field_0x48_00606F40()) {              // 0x00606F40 at 00607158
            self->_StateAC = 3;                            // 00607161
        }
        break;                                             // 006071BA
    }
    case 3:
        self->_StateAC = 0;                                // 006071BC
        break;
    default:
        break;
    }

    // L_006071C6: tail, 4-word table indexed by the state.
    void *slots[4];                                        // [ebp-0x10] .. [ebp-4]
    slots[0] = g_ptr9B9A34;                                 // 006071CC
    slots[1] = g_ptr9B9A88;                                 // 006071D3
    slots[2] = g_ptr9B9A64;                                 // 006071DA
    slots[3] = g_ptr9B9A74;                                 // 006071E1
    draw_message_854E70(0x64, 0x64, g_str9B9A80,
                        slots[self->_StateAC]);            // 0x00854E70 at 006071F6
}
    }
}
