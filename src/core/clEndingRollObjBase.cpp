// clEndingRollObjBase.cpp - see include/mkdx/core/clEndingRollObjBase.h.
#include "mkdx/core/clEndingRollObjBase.h"
namespace mkdx {
// Virtual-key code -> internal key code, the mapping the original applies to
// every one of the 0x100 entries (repeated inline four times per iteration).
static u16 MapKeyCode(u16 code)
{
    if (code == 0x7C)
        return 0xA9;
    if (code >= 0x21 && code <= 0x7E)
        return (u16)(code - 0x120);
    if (code == 0x20)
        return 0x3000;
    return code;
}
// 0x007C36A0 - constructor: copies two header words from `src`, runs the menu
// animation base init, clears the 0x100-entry key table, maps the key codes
// in place, then resolves the palette entry for `index` and stores the
// 24-bit colour.
// @lift 007C36A0
// @this edi   (edi = [ebp+8]: the object is passed on the stack)
// @class clEndingRollObjBase
// @branches 22
// @indirect 3
// @extra 0x00 (vtable stores `[edi] = ...`),0x10 (menu animation base reached with lea),0x2CC (key table reached with lea)
clEndingRollObjBase::clEndingRollObjBase(void *src, void *owner, int arg14, int arg18, int index)
{
    vtable = (void *)0x00A03CC8;                  // +0x00
    field04 = *(u32 *)src;                        // +0x04
    field08 = *((u32 *)src + 1);                  // +0x08
    field0D = 0;                                 // +0x0D
    vtable = (void *)0x00A03CAC;                  // +0x00
    MenuAnimationInit(&anim);                    // 0x007C3510 (anim at +0x10)

    field2B4 = (u32)owner;                        // +0x2B4
    field2B8 = (u32)index;                        // +0x2B8
    field2BC = 0;                                // +0x2BC
    Memset(keyMap, 0, 0x200);                     // 0x008C6F7E (+0x2CC, 0x100 u16)
    UiAssetLoader((void *)0x00A03C84, &field08);  // 0x00402F90

    anim.field90 = (u32)owner;                    // anim+0x90
    anim.field98 = (u32)arg14;                    // anim+0x98

    // Key-name formatting: [0x943368](0, 0x9BA8C8) then
    // [0x943398](&local, keyMap, 0x100, arg18, -1).
    int local = 0;
    InitKeySource(0, (const void *)0x009BA8C8);
    FormatKeyString((char *)&local, (const char *)keyMap, 0x100, arg18, -1);

    for (int i = 0; i < 0x100; ++i) {
        u16 mapped = MapKeyCode(keyMap[i]);
        keyMap[i] = mapped;
        if (mapped == 0)
            break;                               // the original stops at the first 0
    }

    // Palette lookup (0x007C38D6..0x007C3944): the byte at [0x9434D0]()
    // selects one of three rows, the row is picked modulo 3, and the 24-bit
    // colour is read from the owner's table at index*40.
    u32 selector = ((u32 (*)(void))0x009434D0)() % 3;
    field2C0 = selector;                         // +0x2C0
    u32 offset = (u32)index * 5;
    offset += offset;
    offset += offset;
    offset += offset;                            // index * 40
    u32 colorEntry = *(u32 *)(offset + field2B4 + 0x10);
    field2C4 = colorEntry;                        // +0x2C4
    u32 color = 0xFFFFFF;                         // fallback when the row is null
    if (colorEntry != 0) {
        u32 rgb = *(u32 *)(colorEntry + 0x14);
        color = (((rgb >> 16) & 0xFF) << 16) | (((rgb >> 8) & 0xFF) << 8) | (rgb & 0xFF);
    }
    field2C8 = color;                            // +0x2C8
}
// 0x007C3B20 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 007C3B20
// @this esi   (esi = ecx at entry)
// @class clEndingRollObjBase
// @branches 1
// @indirect 1
void *clEndingRollObjBase::Release(bool deleteThis)
{
    this->~clEndingRollObjBase();
    if (deleteThis & 1) {
        --g_liveBlockCount;                      // 0x00EAF02C
        g_free(this);                            // [0x00943480]
    }
    return this;
}
// 0x007C3B50 - vtable install (this in ECX).
// @lift 007C3B50
// @this ecx
// @class clEndingRollObjBase
// @branches 0
// @indirect 0
// @extra 0x00 (the vtable store is `[ecx] = ...`, with no explicit +0 offset)
void clEndingRollObjBase::SetVtable()
{
    vtable = (void *)0x00A03CC8;
}
}
