// ---------------------------------------------------------------------------
// msg_batch54.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch54.h"
namespace mkdx {
    namespace stdx {
// @lift 007FFE60
// @this esi   (this is already in esi; the extent never saves or sets it)
// @class PopupWindowObj
// @branches 0
// @indirect 11
void popup_window_update_7FFE60(PopupWindowObj *self)
{
    self->_ByteEC1 = 0;                                     // 007FFE66
    PopupDispatchHost *host = self->_SubC04->_Host44;        // +0xC04 -> +0x44
    print_4032E0(host, g_recordFormat9F6370,
                 reinterpret_cast<std::uint32_t *>(
                     reinterpret_cast<char *>(self->_SubC04->_Table4C->_Base40) +
                     0xDC));                                // 0x004032E0

    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x5C76F347u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xD6549AFAu, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x5EEA690Du, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x2E63FCD5u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x1B040AC7u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xE10233CFu, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xBB944A6Eu, 2);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x5A121921u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x718DFCCDu, 5);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0x616A9DF0u, 1);
    host->_Dispatch58._Vtbl0->_Slot14(&host->_Dispatch58, 0xBF59D5E5u, 0);
}
    }
}
