// alias_of_clNBGPGNRequestRoom - ICF aliases of clNBGPGNRequestRoom helpers.
#include "mkdx/net/alias_of_clNBGPGNRequestRoom.h"
namespace mkdx {
    namespace net {
int32_t vtable_init_00717CF0();                 // externals: 0x00717CF0
int32_t vtable_init_00717F80(void *object);     // externals: 0x00717F80
// @lift 0071D3E0
// @branches 2
// @indirect 0
//
//   if (g_netSyncFlag != 0 && g_netSyncObject != 0)
//       return vtable_init_00717CF0();   // receiver in ECX = g_netSyncObject
//   return -1;
// ECX is saved on the stack only to be restored before returning.
int RequestRoom_CheckSyncObject()
{
    if (g_netSyncFlag != 0 && g_netSyncObject != nullptr)
        return vtable_init_00717CF0();
    return -1;
}
// @lift 0071D560
// @branches 3
// @indirect 0
//
//   if (g_netSyncFlag == 0) return false;
//   if (g_netSyncObject == 0) return false;
//   g_netSyncByte = 0;
//   for (i = 0; i < 4; ++i)
//       g_syncSlotTable[i] = (i == (uint32_t)g_testModeNetwork);
//   return vtable_init_00717F80(g_netSyncObject);
// The loop compare is signed (`jl`); i stays 0..4 so it is equivalent.
bool RequestRoom_MarkSlots()
{
    if (g_netSyncFlag == 0)
        return false;
    if (g_netSyncObject == nullptr)
        return false;
    uint32_t owner = reinterpret_cast<uint32_t>(g_testModeNetwork);
    g_netSyncByte = 0;
    for (int32_t i = 0; i < 4; ++i)
        g_syncSlotTable[i] = static_cast<uint8_t>(i == static_cast<int32_t>(owner));
    return vtable_init_00717F80(g_netSyncObject) != 0;
}
    }
}
