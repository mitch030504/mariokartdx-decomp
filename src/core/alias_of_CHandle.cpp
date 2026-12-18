// alias_of_CHandle.cpp - see include/mkdx/core/alias_of_CHandle.h.
#include "mkdx/core/alias_of_CHandle.h"
namespace mkdx {
void *g_netGlobalA = nullptr;
void *g_netGlobalB = nullptr;
// 0x0076A3F0 - the only wrapper with explicit arguments: forwards (ecx, arg)
// to 0x004B75D0, substituting -1 for an unset ecx.
// @lift 0076A3F0
// @this none
// @branches 2
// @indirect 0
void AliasCHandleCallA(void *self, void *arg)
{
    if (g_netGlobalA == nullptr)
        return;
    void *first = (self == (void *)0xFFFFFFFF) ? nullptr : self;
    ForwardToSub4B75D0(arg, first);      // 0x004B75D0
}
// 0x007824C0 - forwards to 0x004B75D0, then releases the map entry at +0x64.
// @lift 007824C0
// @this esi   (the object is passed in ESI)
// @class AliasCHandleObject
// @branches 1
// @indirect 1
void AliasCHandleObject::CallB()
{
    if (g_netGlobalA != nullptr)
        ForwardToSub4B75D0((void *)0x746, g_netGlobalA); // 0x004B75D0
    void *entry = entry64;                              // +0x64
    ((void (*)(void *, u32, int))(*(void ***)entry)[0x14 / 4])(entry, 0x7A063352u, 1);
    field8C = 0xFFFFFFFF;                               // +0x8C
}
// 0x00800BE0 - forwards [0x00EAEE70]+0x8C.
// @lift 00800BE0
// @this none
// @branches 1
// @indirect 0
void AliasCHandleCallC()
{
    if (g_netGlobalA == nullptr)
        return;
    void *owner = g_netGlobalB;
    ForwardToSub4B75D0(*(void **)((u8 *)owner + 0x8C), g_netGlobalA); // 0x004B75D0
}
// 0x00800C10 - forwards [0x00EAEE70]+0x90.
// @lift 00800C10
// @this none
// @branches 1
// @indirect 0
void AliasCHandleCallD()
{
    if (g_netGlobalA == nullptr)
        return;
    void *owner = g_netGlobalB;
    ForwardToSub4B75D0(*(void **)((u8 *)owner + 0x90), g_netGlobalA); // 0x004B75D0
}
// 0x00800C40 - forwards [0x00EAEE70]+0x94.
// @lift 00800C40
// @this none
// @branches 1
// @indirect 0
void AliasCHandleCallE()
{
    if (g_netGlobalA == nullptr)
        return;
    void *owner = g_netGlobalB;
    ForwardToSub4B75D0(*(void **)((u8 *)owner + 0x94), g_netGlobalA); // 0x004B75D0
}
// 0x00800C70 - forwards [0x00EAEE70]+0x98.
// @lift 00800C70
// @this none
// @branches 1
// @indirect 0
void AliasCHandleCallF()
{
    if (g_netGlobalA == nullptr)
        return;
    void *owner = g_netGlobalB;
    ForwardToSub4B75D0(*(void **)((u8 *)owner + 0x98), g_netGlobalA); // 0x004B75D0
}
}
