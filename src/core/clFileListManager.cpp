// clFileListManager.cpp - see include/mkdx/core/clFileListManager.h.
#include "mkdx/core/clFileListManager.h"
namespace mkdx {
// 0x006097D0 - constructor: installs the vtable, initialises the four
// embedded strings and clears the 0x208-byte tail buffer. Original ABI: the
// object is passed on the stack and returned in EAX (`ret 4`).
// @lift 006097D0
// @this none   (this = [ebp+8])
// @class clFileListManager
// @branches 0
// @indirect 0
clFileListManager::clFileListManager()
{
    vtable = (void *)0x009BAD48;
    name04.capacity = 0xF;
    name04.size = 0;
    name04.data.sso[0] = 0;
    StringAssign(&name04, "", 0);               // 0x00404BA0, literal 0x0099CEA0
    name20.capacity = 7;
    name20.size = 0;
    *(u16 *)&name20 = 0;
    StringAssignEx(&name20, "", 0);             // 0x0040FFC0, literal 0x009B0EB4
    name3C.capacity = 0xF;
    name3C.size = 0;
    name3C.data.sso[0] = 0;
    StringAssign(&name3C, "", 0);               // 0x00404BA0
    name58.capacity = 7;
    name58.size = 0;
    *(u16 *)&name58 = 0;
    StringAssignEx(&name58, "", 0);             // 0x0040FFC0
    for (int i = 0; i < 0x82; ++i)               // rep stosd
        buffer74[i] = 0;
}
// 0x006098E0 - destructor: releases the four strings' heap blocks when they
// are over the SSO threshold and resets them.
// @lift 006098E0
// @this esi
// @class clFileListManager
// @branches 4
// @indirect 4
// @delegated 0x14,0x18,0x30,0x34,0x4C,0x50,0x68,0x6C (size/capacity inside the embedded strings)
// @extra 0x00 (the vtable store is `[esi] = ...`, with no explicit +0 offset)
clFileListManager::~clFileListManager()
{
    vtable = (void *)0x009BAD48;
    if (name58.capacity >= 8) {                 // +0x6C
        --g_liveBlockCount;                    // 0x00EAF02C
        g_free(name58.data.heap);              // [0x00943480]
    }
    name58.capacity = 7;
    name58.size = 0;
    *(u16 *)&name58 = 0;
    if (name3C.capacity >= 0x10) {              // +0x50
        --g_liveBlockCount;
        g_free(name3C.data.heap);
    }
    name3C.capacity = 0xF;
    name3C.size = 0;
    name3C.data.sso[0] = 0;
    if (name20.capacity >= 8) {                 // +0x34
        --g_liveBlockCount;
        g_free(name20.data.heap);
    }
    name20.capacity = 7;
    name20.size = 0;
    *(u16 *)&name20 = 0;
    if (name04.capacity >= 0x10) {              // +0x18
        --g_liveBlockCount;
        g_free(name04.data.heap);
    }
    name04.size = 0;
    name04.capacity = 0xF;
    name04.data.sso[0] = 0;
}
}
