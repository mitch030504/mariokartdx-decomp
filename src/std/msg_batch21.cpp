// ---------------------------------------------------------------------------
// msg_batch21.cpp - continuation B04-std (cont-msg12), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/msg_batch21.h"
namespace mkdx {
    namespace stdx {
// @lift 007FC4D0
// @this esi   (this arrives in ecx)
// @class PopupWindowObj
// @indirect 7
void popup_window_update_7FC4D0(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;       // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9FA928,
                 self->_SubC04->_Table4C->_Base40);          // 0x004032E0

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4339F01B, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4E81DD6D, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x87058538, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xAB2F97A5, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x3CF36FA3, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x55434B18, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1AF1BA9D, 1);
}
// @lift 007FE710
// @this esi   (this arrives in ecx)
// @class PopupWindowObj
// @branches 1
// @indirect 6
void popup_window_update_7FE710(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;       // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9FA928,
                 (std::uint32_t *)((char *)self->_SubC04->_Table4C->_Base40
                                   + 0x230));               // 0x004032E0

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4E81DD6D, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4339F01B, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xAB2F97A5, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x3CF36FA3, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x87058538, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xA2367105, 4);

    if (g_ptrEC2A34 != 0)                                    // 0x00EC2A34
        report_4B75D0(g_ptrEC2A34, 0x6E3, 0, 0);            // 0x004B75D0
}
// @lift 007FE800
// @this esi   (this arrives in ecx)
// @class PopupWindowObj
// @branches 1
// @indirect 6
void popup_window_update_7FE800(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;       // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9FA928,
                 (std::uint32_t *)((char *)self->_SubC04->_Table4C->_Base40
                                   + 0x244));               // 0x004032E0

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4E81DD6D, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4339F01B, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xAB2F97A5, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x3CF36FA3, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x87058538, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xA2367105, 5);

    if (g_ptrEC2A34 != 0)                                    // 0x00EC2A34
        report_4B75D0(g_ptrEC2A34, 0x6E4, 0, 0);            // 0x004B75D0
}
// @lift 007FEA50
// @this esi   (this arrives in ecx)
// @class PopupWindowObj
// @indirect 7
void popup_window_update_7FEA50(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;       // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9FA928,
                 (std::uint32_t *)((char *)self->_SubC04->_Table4C->_Base40
                                   + 0x294));               // 0x004032E0

    helper_7FB330(2, 0);                                     // 0x007FB330

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4339F01B, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4E81DD6D, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x87058538, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xAB2F97A5, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x3CF36FA3, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x55434B18, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1AF1BA9D, 1);
}
// @lift 007FD1F0
// @this esi   (this arrives in ecx)
// @class PopupWindowObj
// @indirect 8
void popup_window_update_7FD1F0(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;       // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9FA928,
                 (std::uint32_t *)((char *)self->_SubC04->_Table4C->_Base40
                                   + 0x78));                // 0x004032E0

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4339F01B, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4E81DD6D, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x87058538, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xAB2F97A5, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x3CF36FA3, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xA2367105, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x55434B18, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1AF1BA9D, 0);
}
// @lift 007FE4F0
// @this esi   (this arrives in ecx)
// @class PopupWindowObj
// @branches 1
// @indirect 7
void popup_window_update_7FE4F0(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;       // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9FA928,
                 (std::uint32_t *)((char *)self->_SubC04->_Table4C->_Base40
                                   + 0x26C));               // 0x004032E0

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4339F01B, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4E81DD6D, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x87058538, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xAB2F97A5, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x3CF36FA3, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x55434B18, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1AF1BA9D, 0);

    if (g_ptrEC2A34 != 0)                                    // 0x00EC2A34
        report_4B75D0(g_ptrEC2A34, 0x6E2, 0, 0);            // 0x004B75D0
}
// @lift 007FE600
// @this esi   (this arrives in ecx)
// @class PopupWindowObj
// @branches 1
// @indirect 7
void popup_window_update_7FE600(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;       // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9FA928,
                 (std::uint32_t *)((char *)self->_SubC04->_Table4C->_Base40
                                   + 0x280));               // 0x004032E0

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4339F01B, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4E81DD6D, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x87058538, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xAB2F97A5, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x3CF36FA3, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x55434B18, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1AF1BA9D, 0);

    if (g_ptrEC2A34 != 0)                                    // 0x00EC2A34
        report_4B75D0(g_ptrEC2A34, 0x6E2, 0, 0);            // 0x004B75D0
}
    }
}
