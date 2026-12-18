// ---------------------------------------------------------------------------
// msg_batch39.cpp - continuation B04-std (cont-msg14), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch39.h"
namespace mkdx {
    namespace stdx {
// @lift 007DC8C0
// @this esi   (this arrives in ecx)
// @class MsgHost39
// @branches 2
// @indirect 1
// @delegated 0x1C   (record array of the interface; esi is reloaded with it)
// @extra 0xF0   (only an address taken with lea)
void msg_record_entry_7DC8C0(MsgHost39 *self)
{
    float zero = 0.0f;                                      // fldz
    float one = 1.0f;                                       // fld1

    std::uint32_t index = self->_IndexE0;                    // +0xE0
    unsigned char flag =
        ((char *)self->_TableEC)[index * 0x50 + 0x40] == 0;  // +0xEC, sete bl

    MsgOwnerD439 *owner = self->_OwnerD4;                    // +0xD4
    void *mapBase = *(void **)((char *)owner->_Sub8 + 0xD4); // +8, +0xD4
    if (mapBase != nullptr) {                                // 007DC8F5
        std::uint32_t key = 0x2B176641;
        void *slot = std_map_get_or_insert((char *)mapBase + 0x20,
                                           &key);               // 0x00891070
        *(void **)slot = &self->_FieldF0;                    // 007DC90F
    }

    // The lift computes the selector as neg/sbb/and 0xFFFFFFEF/lea
    // [eax+eax*4+0x64], which yields 0x0F for flag 1 and 0x64 for flag 0.
    std::uint32_t selector = flag != 0 ? 0x0F : 0x64;
    char *record = self->_FieldD8->_Field40 + selector * 4;  // +0xD8 -> +0x40

    RecordIface39 *iface = owner->_Sub8->_Iface70;           // +0x70
    if (iface != nullptr) {                                 // 007DC941
        std::uint32_t slot = iface->_Vtbl0->_Lookup24(iface, g_text9DA854);
        Record14B *entry = (Record14B *)(iface->_Records1C + slot * 0x14);
        entry->_Field0 = record;
        entry->_Field4 = zero;
        entry->_Field8 = zero;
        entry->_FieldC = one;
        entry->_Field10 = one;
    }
}
    }
}
