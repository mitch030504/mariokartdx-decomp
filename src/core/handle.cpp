// handle.cpp - see include/mkdx/core/handle.h.
#include "mkdx/core/handle.h"
namespace mkdx {
CHandleSystem *g_handleSystem = nullptr;
// 0x00405AF0 - true when the handle's bit is set (or when the registry is
// absent / the handle is flagged, which both mean "always valid").
// @lift 00405AF0
// @this esi   (esi = eax: the handle is passed in EAX)
// @class CHandle
// @branches 4
// @indirect 0
bool CHandle::IsBitSet()
{
    if (g_handleSystem == nullptr)
        return true;
    if (flag18 != 0)
        return true;

    u32 index = (u32)g_handleSystem->field5FB0;
    if (index == 0xFFFFFFFFu)
        index = value;                  // no global override: use the handle id
    u32 bit = index % width;            // div [esi + 0xc]
    return (bitmap[index / width] & (1u << bit)) != 0;
}
}
