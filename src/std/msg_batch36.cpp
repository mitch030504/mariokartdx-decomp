// ---------------------------------------------------------------------------
// msg_batch36.cpp - continuation B04-std (cont-msg14), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch36.h"
namespace mkdx {
    namespace stdx {
// @lift 007F9480
// @this ecx
// @class HonorHost36
// @branches 1
// @indirect 8
// @delegated 0x40   (read through the reloaded ecx - HonorBase170 - not a field of this)
void msg_record_dispatch_7F9480(HonorHost36 *self)
{
    float zero = 0.0f;                                        // fldz
    float one = 1.0f;                                         // fld1

    HonorOwner36 *owner = self->_Owner154;                    // +0x154
    HonorBase170 *baseObj = self->_Base170;                   // +0x170
    char *base = baseObj->_Base40 + 0x64;                     // [ecx+0x40] + 0x64

    HonorRecordIface36 *iface = owner->_Sub8->_Iface70;       // +0x08, +0x70
    if (iface != nullptr) {                                   // 007F94B1 test esi,esi
        std::uint32_t slot =
            iface->_Vtbl0->_Lookup24(iface, g_recordFormat9FA928); // vtable +0x24
        Record14 *record = (Record14 *)(iface->_Records1C + slot * 0x14); // +0x1C
        record->_Field0 = base;
        record->_Field4 = zero;
        record->_Field8 = zero;
        record->_FieldC = one;
        record->_Field10 = one;
    }

    // Seven dispatch entries on the sink embedded at [owner+0x58].
    owner->_Dispatch58._Vtbl0->_Dispatch14(&owner->_Dispatch58, 0x87058538u, 1);
    owner->_Dispatch58._Vtbl0->_Dispatch14(&owner->_Dispatch58, 0x4E81DD6Du, 2);
    owner->_Dispatch58._Vtbl0->_Dispatch14(&owner->_Dispatch58, 0x3CB1AE64u, 1);
    owner->_Dispatch58._Vtbl0->_Dispatch14(&owner->_Dispatch58, 0xEED6380Eu, 0);
    owner->_Dispatch58._Vtbl0->_Dispatch14(&owner->_Dispatch58, 0x55434B18u, 1);
    owner->_Dispatch58._Vtbl0->_Dispatch14(&owner->_Dispatch58, 0x1AF1BA9Du, 0);
    owner->_Dispatch58._Vtbl0->_Dispatch14(&owner->_Dispatch58, 0xAB2F97A5u, 2);
}
    }
}
