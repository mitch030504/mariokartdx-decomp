// ---------------------------------------------------------------------------
// clGameDemoCarManager.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoCarManager.h"
namespace mkdx {
// 0x00613250 - constructor (this in EAX): installs vtable 0x009BB564, clears
// +0x04, fills the eight 0x10-byte slots with {-1, 0, 0, 0} and clears the
// eight owned pointers at +0x88.
// @lift 00613250
// @this eax
// @class clGameDemoCarManager
// @branches 0
// @indirect 0
// @delegated 0xC,0x10,0x14,0x18,0x1C,0x20,0x24,0x28,0x2C,0x30,0x34,0x38,0x3C,0x40,0x44,0x48,0x4C,0x50,0x54,0x58,0x5C,0x60,0x64,0x68,0x6C,0x70,0x74,0x78,0x7C,0x80,0x84,0x8C,0x90,0x94,0x98,0x9C,0xA0,0xA4
void clGameDemoCarManager::Construct()
{
    vtable = reinterpret_cast<void *>(0x009BB564);  // +0x0
    i04 = 0;                                        // +0x04
    for (int i = 0; i < 8; ++i) {
        slots[i].a = -1;
        slots[i].b = 0;
        slots[i].c = 0;
        slots[i].d = 0;
    }
    for (int i = 0; i < 8; ++i)
        owners[i] = nullptr;                        // +0x88
}
// 0x00613330 - release (this in ECX): reinstalls the vtable, clears +0x04 and
// calls slot 0 (with argument 1) on every owned pointer, then clears it.
// @lift 00613330
// @this ecx
// @class clGameDemoCarManager
// @branches 2
// @indirect 1
// @extra 0x88
void clGameDemoCarManager::Release()
{
    vtable = reinterpret_cast<void *>(0x009BB564);  // +0x0
    i04 = 0;                                        // +0x04
    for (int i = 0; i < 8; ++i) {
        CarOwner *owner = owners[i];                // +0x88
        if (owner != nullptr)
            owner->Release(1);                      // vtable slot 0
        owners[i] = nullptr;
    }
}
}
