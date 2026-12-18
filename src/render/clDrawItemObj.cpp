// ---------------------------------------------------------------------------
// clDrawItemObj.cpp - item draw body (0068C4F0).
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawItemObj.h"
#include "mkdx/render/GiantHelpers.h"
namespace xelib {
// 0x0068C4F0 - item draw. Original ABI: this at [ebp+8] (moved to EBX), an
// argument at [ebp+0xC]. Builds a stack matrix from the +0x48 block scaled by
// +0xA0, runs the matrix helper 0x004188E0, reports through 0x008386E0 and
// dispatches the three interfaces of the +0x04 sub-object through their
// vtables (slot 0x30 or 0x3C of the last one, selected by the 0xEAF4C8 bit 0).
// @lift 0068C4F0
// @this ebx
// @class clDrawItemObj
// @branches 9
// @indirect 5
// @extra 0x48 (the matrix source is reached through lea [ebx+0x48])
// @delegated 0x4, 0xA0 (register repurposed: the fields are read through other registers)
// @delegatedGlobals 0xA57ABC (/GS cookie)
void clDrawItemObj::Draw(void *arg)
{
    if (object04 == nullptr || *static_cast<void **>(object04) == nullptr)
        return;

    // Stack matrix: 16 dwords copied from +0x48, then the +0xA0 scale is
    // written into three diagonal slots and 1.0 into the last one.
    mkdx::Mat4 local;
    for (int i = 0; i < 16; ++i)
        local.m[i] = reinterpret_cast<const f32 *>(matrix48)[i];
    local.m[0] = fieldA0;                      // +0xA0
    local.m[5] = fieldA0;                      // +0xA0
    local.m[10] = fieldA0;                     // +0xA0
    local.m[15] = 1.0f;
    sub_004188E0();                           // 0x0068C590 matrix helper
    ReportLineA(g_itemModule, 0x591, 0);       // 0x0068C5B0

    // The +0x04 sub-object: three interfaces dispatched through their vtables.
    void *sub = object04;
    void *context0 = *static_cast<void **>(sub);
    if (context0 != nullptr) {
        void **vt = *static_cast<void ***>(context0);
        reinterpret_cast<void (*)(void *)>(vt[0x3A])(&local);   // slot 0xE8
    }
    void *context4 = *(static_cast<void **>(sub) + 1);
    if (context4 != nullptr) {
        void **vt = *static_cast<void ***>(context4);
        reinterpret_cast<void (*)(void *)>(vt[0x3A])(&local);   // slot 0xE8
    }
    void *context8 = *(static_cast<void **>(sub) + 2);
    if (context8 != nullptr) {
        void **vt = *static_cast<void ***>(context8);
        reinterpret_cast<void (*)(void *)>(vt[0x17])(&local);   // slot 0x5C
    }

    // Last interface: gated by the +0x18 flag byte and by 0xEAF4C8 bit 0.
    void *owner = *static_cast<void **>(sub);
    if (owner == nullptr || *reinterpret_cast<u8 *>(static_cast<char *>(owner) + 0x18) == 0)
        return;
    void *iface = *static_cast<void **>(owner);
    if ((g_itemFlags & 1) != 0) {
        void *alternate = *(static_cast<void **>(owner) + 1);
        if (alternate != nullptr)
            iface = alternate;
    }
    if (iface == nullptr)
        return;
    if (g_itemContextB == 0) {
        void **vt = *static_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *)>(vt[0xC])(arg);       // slot 0x30
    } else {
        void **vt = *static_cast<void ***>(iface);
        reinterpret_cast<void (*)(GuestPtr, GuestPtr, void *)>(vt[0xF])(
            g_itemContextA, g_itemContextB, arg);               // slot 0x3C
    }
}
}
