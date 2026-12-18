// ---------------------------------------------------------------------------
// clDrawItemObj.h - item draw object (group cldrawitemobj).
//
// RTTI  : none in the corpus. Layout from the lift of 0068C4F0 only.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace xelib {

class clDrawItemObj {
public:
    void Draw(void *arg);                     // 0x0068C4F0

    void *object04;                           // +0x0004  sub-object (its +0x00 is a context)
    u8 pad08[0x40];                           // +0x0008..+0x48
    u8 matrix48[0x40];                         // +0x0048  16 dwords copied to the stack
    u8 pad88[0x18];                           // +0x0088..+0xA0
    f32 fieldA0;                              // +0x00A0  scale written into the matrix
};

extern const char g_itemModule[];             // 0x009D70FC
extern GuestPtr g_itemContextA;               // 0x00EAF4B0
extern GuestPtr g_itemContextB;               // 0x00EAF4C4
extern u8 g_itemFlags;                        // 0x00EAF4C8 (bit 0 selects the alternate interface)

} // namespace xelib
