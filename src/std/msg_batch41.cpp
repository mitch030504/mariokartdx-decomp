// ---------------------------------------------------------------------------
// msg_batch41.cpp - continuation B04-std (cont-msg14), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch41.h"
namespace mkdx {
    namespace stdx {
// @lift 006A55D0
// @this esi   (this is already in esi; the extent never saves or sets it)
// @class MsgHost41
// @branches 1
// @indirect 2
void race_start_swtex_course_006A55D0(MsgHost41 *self)
{
    float zero = 0.0f;                                       // fldz
    float one = 1.0f;                                        // fld1

    self->_Dispatch114._Vtbl0->_Slot14(&self->_Dispatch114,
                                      0xADA7ADF9u, 1);

    // 20-dword selector table at [ebp-0x54]; the global index is not
    // range-checked in the lift.
    const std::uint32_t table[20] = {
        1, 0, 3, 2, 5, 4, 7, 6, 9, 8, 0xB, 0xA, 0xD, 0xC, 1, 0, 1, 0, 1, 0
    };
    char *record = self->_OwnerA4->_Base40 + table[g_indexEB8FA4] * 0x14;

    RecordIface39 *iface = self->_OwnerC4->_Iface70;          // +0xC4 -> +0x70
    if (iface != nullptr) {                                  // 006A56A3
        std::uint32_t slot = iface->_Vtbl0->_Lookup24(iface, g_text9DA290);
        Record14B *entry = (Record14B *)(iface->_Records1C + slot * 0x14);
        entry->_Field0 = record;
        entry->_Field4 = zero;
        entry->_Field8 = zero;
        entry->_FieldC = one;
        entry->_Field10 = one;
    }

    self->_Byte46 = 1;                                      // 006A56DD bl = 1
    self->_Field968 = 1;                                    // 006A56E0
    security_check_cookie();                                // 0x008C68A1
}
    }
}
