// ---------------------------------------------------------------------------
// clRaceStateInterface.cpp - base class of the ten race states.
// RTTI clRaceStateInterface, vtable 0x009F42BC, 5 slots.
// ---------------------------------------------------------------------------
#include "race_common.h"
namespace mkdx {
// 0x0074FC60 - base constructor: install the interface vtable.
// @lift 0074FC60
// @this ecx
// @class clRaceStateInterface
// @branches 0
// @indirect 0
clRaceStateInterface::clRaceStateInterface()
{
    // vtable store at [ecx] (no member: the vtable pointer is not modelled)
}
// 0x00754D80 - deleting destructor (slot 0): reinstall the vtable and free
// the object when flag bit 0 is set (ret 4).
// @lift 00754D80
// @this esi   (esi = ecx at entry)
// @class clRaceStateInterface
// @branches 1
// @indirect 1
clRaceStateInterface *clRaceStateInterface::Destroy(bool deleteThis)
{
    if (deleteThis & 1) {
        --g_liveBlockCount;
        ::operator delete(this);
    }
    return this;
}
}
