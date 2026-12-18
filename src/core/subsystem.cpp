// subsystem.cpp - see include/mkdx/core/subsystem.h.
#include "mkdx/core/subsystem.h"
namespace mkdx {
bool Subsystem::IsReady() { return true; }
// 0x00775C60 - true when every subsystem in the chain reports ready:
// the two leading arrays' first entries, the +0x44 slot, then the +0x4C,
// +0x54 and +0x5C objects through their vtable slot at +0x04.
// @lift 00775C60
// @this esi
// @class SubsystemChain
// @branches 6
// @indirect 3
// @extra 0x00 (the first slot array is read as [esi], with no explicit +0 offset)
bool SubsystemChain::SubsystemIsReady()
{
    if (slots0->first->ready40 == 0)
        return false;
    if (slots4->first->ready40 == 0)
        return false;
    if (sub44->ready74 == 0)
        return false;
    if (!sub4C->IsReady())
        return false;
    if (!sub54->IsReady())
        return false;
    if (!sub5C->IsReady())
        return false;
    return true;
}
}
