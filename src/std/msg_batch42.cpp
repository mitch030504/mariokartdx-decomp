// ---------------------------------------------------------------------------
// msg_batch42.cpp - continuation B04-std (cont-msg14), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch42.h"
namespace mkdx {
    namespace stdx {
// @lift 00790F40
// @this esi   (this is already in esi; the extent never saves or sets it)
// @class MsgHost42
// @branches 3
// @indirect 3
// @extra 0x04   (float store goes through x87 fstp, which the checker does not count)
void popup_get_qr_swtex_panel_00790F40(MsgHost42 *self)
{
    float zero = 0.0f;                                      // fldz
    float one = 1.0f;                                       // fld1

    if (self->_State8C != 0)                                 // 00790F46
        return;

    std::int32_t sel = self->_Byte90 == 0;                   // sete cl
    self->_State8C = 1;                                     // 00790F60

    self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64,
                                      0xA37071E2u, sel + 7); // 00790F7D
    self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64,
                                      0x2EBF051Bu, 1);       // 00790F90

    char *record = self->_Owner94->_Base40 + sel * 0x14;     // +0x94 -> +0x40

    RecordIface39 *iface = self->_Owner14->_Iface70;          // +0x14 -> +0x70
    if (iface != nullptr) {                                  // 00790FC4
        std::uint32_t slot = iface->_Vtbl0->_Lookup24(iface, g_text9F64C0);
        Record14B *entry = (Record14B *)(iface->_Records1C + slot * 0x14);
        entry->_Field0 = record;
        entry->_Field4 = zero;
        entry->_Field8 = zero;
        entry->_FieldC = one;
        entry->_Field10 = one;
    }

    self->_Float04 = 1.0f;                                  // 00791000 fstp [esi+4]
    self->_Byte08 = 1;                                      // 00791003
    if (g_ptrEC2A34 != 0)                                    // 0x00EC2A34
        report_4B7AC0(g_ptrEC2A34, 5, 3, 0);                 // 0x004B7AC0
}
    }
}
