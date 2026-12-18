// ---------------------------------------------------------------------------
// clSequenceMenuNetBase.cpp - menu-net base teardown (RTTI
// clSequenceMenuNetBase, vtable 0x009F5948).  The ctor 0x00765A20 is in the
// clSequenceBase group.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
// 0x00765BA0: releases the 8-byte net-slot helper at +0x2C.
void ReleaseSequenceNetSlots(SequenceNetSlots *slots);
// @lift 00762830
// @this esi
// @class clSequenceMenuNetBase
// @branches 2
// @indirect 1
void clSequenceMenuNetBase::ReleaseResources()
{
    // Destructor body without the free step (restores the base vtable).
    if (slots_2C) {
        ReleaseSequenceNetSlots(slots_2C);
        slots_2C = nullptr;
    }
    if (netState_28) {
        --g_crtBlockCount;
        g_netState = nullptr;
        FreeGuestBlock(netState_28);
        netState_28 = nullptr;
    }
}
// @lift 00765A90
// @this esi
// @class clSequenceMenuNetBase
// @branches 3
// @indirect 2
void clSequenceMenuNetBase::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0).
    if (slots_2C) {
        ReleaseSequenceNetSlots(slots_2C);
        slots_2C = nullptr;
    }
    if (netState_28) {
        --g_crtBlockCount;
        g_netState = nullptr;
        FreeGuestBlock(netState_28);
        netState_28 = nullptr;
    }
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 00765B00
// @this esi
// @class clSequenceMenuNetBase
// @branches 2
// @indirect 1
void clSequenceMenuNetBase::DestroyMembers()
{
    if (slots_2C) {
        ReleaseSequenceNetSlots(slots_2C);
        slots_2C = nullptr;
    }
    if (netState_28) {
        --g_crtBlockCount;
        g_netState = nullptr;
        FreeGuestBlock(netState_28);
        netState_28 = nullptr;
    }
}
}
