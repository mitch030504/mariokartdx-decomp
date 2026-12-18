// ---------------------------------------------------------------------------
// clInputManagerInterface.cpp - interface lifecycle and DirectInput8 setup
// ---------------------------------------------------------------------------
#include "mkdx/game/input/clInputManagerInterface.h"
#include "mkdx/game/input/common.h"
namespace mkdx {
// 0x0084DF80 - scalar deleting destructor of the interface (vtable slot 0).
// @lift 0084DF80
// @this ecx   (ecx = the interface object)
// @class clInputManagerInterface
// @branches 1
// @indirect 1
clInputManagerInterface *clInputManagerInterface::Release(bool deleteThis)
{
    if (deleteThis & 1) {
        --g_liveBlockCount;              // 0x00EAF02C
        GuestFree(this);                 // [0x00943480]
    }
    return this;
}
// 0x0084DFB0 - create the process-wide DirectInput8W object.
// Duplicated at 0x0042FFD0/0x0042FFD9 (see clInputManager.cpp).
// @lift 0084DFB0
// @this none   (the method ignores its receiver)
// @class clInputManagerInterface
// @branches 0
// @indirect 1
bool CreateDirectInput8()
{
    int32_t hr = g_DirectInput8Create(g_hInstance, 0x800, g_IID_IDirectInput8W,
                                     reinterpret_cast<void **>(&g_pDirectInput),
                                     nullptr);
    return hr >= 0;                      // setns: the lift returns !sign
}
// 0x0084DFE0 - release the DirectInput8W object.
// @lift 0084DFE0
// @this none
// @class clInputManagerInterface
// @branches 1
// @indirect 1
void ReleaseDirectInput8()
{
    if (g_pDirectInput != nullptr)
        g_pDirectInput->Release();       // vtable slot 2
    g_pDirectInput = nullptr;
}
}
