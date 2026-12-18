// ---------------------------------------------------------------------------
// msg_batch55.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch55.h"
namespace mkdx {
    namespace stdx {
// @lift 007FFBA0
// @this esi   (this is already in esi; the extent never saves or sets it)
// @class PopupWindowObj
// @branches 0
// @indirect 10
void popup_window_update_7FFBA0(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;        // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9F6370,
                 reinterpret_cast<std::uint32_t *>(
                     reinterpret_cast<char *>(self->_SubC04->_Table4C->_Base40) +
                     0x78));                                // 0x004032E0

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x5C76F347u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xD6549AFAu, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x79E3072Fu, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x5EEA690Du, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x2E63FCD5u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1B040AC7u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xE10233CFu, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xBB944A6Eu, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x616A9DF0u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xBF59D5E5u, 0);
}
// @lift 007FFCE0
// @this esi   (this is already in esi; the extent never saves or sets it)
// @class PopupWindowObj
// @branches 0
// @indirect 12
void popup_window_update_7FFCE0(PopupWindowObj *self)
{
    PopupDispatchHost *host = self->_SubC04->_Host44;        // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9F6370,
                 reinterpret_cast<std::uint32_t *>(
                     reinterpret_cast<char *>(self->_SubC04->_Table4C->_Base40) +
                     0xDC));                                // 0x004032E0

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x5C76F347u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xD6549AFAu, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x79E3072Fu, 0);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x5EEA690Du, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x2E63FCD5u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1B040AC7u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xE10233CFu, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xBB944A6Eu, 2);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x5A121921u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x718DFCCDu, 2);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x616A9DF0u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xBF59D5E5u, 0);
}
    }
}
