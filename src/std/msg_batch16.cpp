// ---------------------------------------------------------------------------
// msg_batch16.cpp - continuation B04-std (cont-msg11), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_batch16.h"
namespace mkdx {
    namespace stdx {
// @lift 007769E0
// @this esi   (this arrives in ecx and is moved to esi)
// @class MsgStateA8
// @branches 2
// @indirect 3
void msg_record_dispatch_7769E0(MsgStateA8 *self)
{
    MsgDispatchOwner *owner = self->_A8;                      // +0xA8
    owner->_Dispatch58._Vtbl0->_Slot14(&owner->_Dispatch58, 0xA37071E2, 6);
    RecordOwner *records = owner->_Ptr8;                      // +0x08
    std::uint32_t index = self->_Index98;                     // +0x98
    std::uint32_t dword = self->_B0->_Base40[index * 5 - 10]; // +0xB0, +0x40
    RecordSub *recordSub = records->_Sub70;                   // +0x70
    if (recordSub) {
        std::uint32_t slot =
            recordSub->_Vtbl0->_Slot24(recordSub, g_recordFormatD); // 0x009F64C0
        AvatarRecord14 *record = &recordSub->_Records1C[slot]; // +0x1C
        record->_Value0 = dword;
        record->_Float4 = 0.0f;
        record->_Float8 = 0.0f;
        record->_FloatC = 1.0f;
        record->_Float10 = 1.0f;
    }
    owner->_Dispatch58._Vtbl0->_Slot14(&owner->_Dispatch58, 0x2EBF051B, 1);
    if (g_ptrEC2A34 != 0)                                     // 0x00EC2A34
        report_4B75D0(g_ptrEC2A34, 0x623);                    // 0x004B75D0 (ecx = 0, edx = 5)
    self->_State8C = 6;                                      // +0x8C
}
    }
}
