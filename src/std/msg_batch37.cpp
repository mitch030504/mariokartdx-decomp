// ---------------------------------------------------------------------------
// msg_batch37.cpp - continuation B04-std (cont-msg14), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch37.h"
namespace mkdx {
    namespace stdx {
// @lift 007FE2D0
// @this esi   (this arrives in ecx)
// @class PopupWindowObj
// @branches 1
// @indirect 7
void popup_window_update_7FE2D0(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;       // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9FA928,
                 (std::uint32_t *)((char *)self->_SubC04->_Table4C->_Base40
                                   + 0x1F4));               // 0x004032E0

    helper_7FB330(2, 0);                                     // 0x007FB330

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x87058538, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4E81DD6D, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x3CB1AE64, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xEED6380E, 2);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x55434B18, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1AF1BA9D, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xE501D072, 5);

    PopupField8Owner *field8 = (PopupField8Owner *)host->_Field8; // +0x08
    if (field8->_FieldD4 != 0) {                             // 007FE3D9 test eax,eax
        void *map = (char *)field8->_FieldD4 + 0x20;         // 007FE3DD add eax,0x20
        std::uint32_t key = 0xE501D072;                      // [ebp-4]
        void *slot = std_map_get_or_insert(map, &key);       // 0x00891070 (eax=map, edx=&key)
        *(void **)slot = (void *)((char *)self + 0x1046);    // 007FE3F5
    }
}
// @lift 007FEBF0
// @this esi   (this arrives in ecx)
// @class PopupWindowObj
// @indirect 10
void popup_window_update_7FEBF0(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;       // +0xC04 -> +0x44
    self->_ByteEC1 = 0;                                      // +0xEC1

    print_4032E0(host, g_recordFormat9FA928,
                 (std::uint32_t *)((char *)self->_SubC04->_Table4C->_Base40
                                   + 0xDC));                // 0x004032E0

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4339F01B, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4E81DD6D, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x87058538, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xAB2F97A5, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x3CF36FA3, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xA2367105, 2);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x27B5C307, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x51E428F, 5);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x55434B18, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1AF1BA9D, 0);
}
// @lift 007FD9B0
// @this esi   (this arrives in ecx)
// @class PopupWindowObj
// @indirect 10
void popup_window_update_7FD9B0(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;       // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9FA928,
                 (std::uint32_t *)((char *)self->_SubC04->_Table4C->_Base40
                                   + 0xDC));                // 0x004032E0

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4339F01B, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x4E81DD6D, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x87058538, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xAB2F97A5, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x3CF36FA3, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xA2367105, 2);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x27B5C307, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x51E428F, 2);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x55434B18, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1AF1BA9D, 0);
}
    }
}
