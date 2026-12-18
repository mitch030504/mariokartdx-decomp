// ---------------------------------------------------------------------------
// clEndingRollObjBase.h - ending-roll object (vtable 0x00A03CC8/0x00A03CAC).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// Menu-animation sub-object at +0x10 of the roll object.
class MenuAnimationBase {
public:
    u8 pad00[0x80];
    u32 field90;                        // +0x90
    u32 field94;                        // +0x94
    u32 field98;                        // +0x98
};

class clEndingRollObjBase {
public:
    clEndingRollObjBase(void *src, void *owner, int arg14, int arg18, int index); // 0x007C36A0
    void *Release(bool deleteThis);     // 0x007C3B20
    void SetVtable();                   // 0x007C3B50

    void *vtable;                       // +0x00
    u32 field04;                        // +0x04
    u32 field08;                        // +0x08
    u8 pad0C;
    u8 field0D;                         // +0x0D
    u8 pad0E[2];
    MenuAnimationBase anim;             // +0x10
    u32 field2B4;                       // +0x2B4
    u32 field2B8;                       // +0x2B8
    u8 field2BC;                        // +0x2BC
    u8 pad2BD[3];
    u32 field2C0;                       // +0x2C0
    u32 field2C4;                       // +0x2C4
    u32 field2C8;                       // +0x2C8
    u16 keyMap[0x100];                  // +0x2CC
};

void MenuAnimationInit(void *object);   // 0x007C3510
void UiAssetLoader(void *a, void *b);    // 0x00402F90

// IAT-resolved CRT helpers (identity not established).
void InitKeySource(int a, const void *b);  // [0x00943368]
int FormatKeyString(char *dst, const char *fmt, size_t size, int value, int flags); // [0x00943398]

} // namespace mkdx
