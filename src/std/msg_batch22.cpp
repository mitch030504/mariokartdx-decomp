// ---------------------------------------------------------------------------
// msg_batch22.cpp - continuation B04-std (cont-msg12), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_batch22.h"
namespace mkdx {
    namespace stdx {
// @lift 007F9580
// @this ecx   (this arrives in ecx and is reused for the +0x170 sub-object)
// @class PopupSwapObj
// @delegated 0x40   (read through the reloaded table register, not a field of this)
// @branches 1
// @indirect 7
void popup_record_fill_7F9580(PopupSwapObj *self)
{
    PopupHost158 *host = self->_Host158;                    // +0x158
    PopupListItem *item = host->_Inner8->_Item70;           // +0x08 -> +0x70
    std::uint32_t *record_base =
        (std::uint32_t *)((char *)self->_Table170->_Base40 + 0xC8); // +0x170 -> +0x40

    if (item != 0) {
        std::uint32_t index =
            item->_Vtbl0->_Slot24(item, g_recordFormat9FA928); // vtable +0x24
        std::uint32_t *record = item->_Base1C + index * 5;  // +0x1C, 0x14-byte record
        record[0] = (std::uint32_t)(std::uintptr_t)record_base;
        record[1] = 0x00000000;                             // 0.0f
        record[2] = 0x00000000;                             // 0.0f
        record[3] = 0x3F800000;                             // 1.0f
        record[4] = 0x3F800000;                             // 1.0f
    }

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x87058538, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4E81DD6D, 2);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x3CB1AE64, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xEED6380E, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x55434B18, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1AF1BA9D, 0);
}
    }
}
