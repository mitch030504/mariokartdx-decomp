// ---------------------------------------------------------------------------
// clEventDashPanelSwitchAir.h - event object (group clEventDashPanelSwitchAir)
//
// RTTI vftable 0x009D9C54. This chunk has slot 21 (0x00692490), slot 10
// (0x00692530) and the deleting destructor (0x0069CE00).
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

extern int32_t g_eaf02c;                // 0x00EAF02C
extern float g_996e80;                  // 0x00996E80
extern float g_a176e8;                  // 0x00A176E8
extern float g_a8cfe4;                  // 0x00A8CFE4

// Indirect-call targets (resolved through the guest IAT; stubs here).
int SprintfS(char *buffer, size_t size, const char *format);  // [0x009434C4]
void fn_0065C4C0();                                           // 0x0065C4C0
void fn_0069ACD0();                                           // 0x0069ACD0
void FreeMemory(void *block);                                 // [0x00943480]

// The object slot 10 receives: [arg] -> inner object with the flags word.
struct DashPanelInner {
    uint8_t pad00[0x810];               // +0x0..0x810
    uint32_t flags810;                 // +0x810
};
struct DashPanelOwner {
    DashPanelInner *inner;             // +0x0
};

class clEventDashPanelSwitchAir {
public:
    void Slot21();                     // 0x00692490 - vtable slot 21
    void Slot10(DashPanelOwner *owner); // 0x00692530 - vtable slot 10 (stdcall, 4)
    void Release(bool deleting);       // 0x0069CE00 - slot 0, deleting destructor

    void *vtable;                      // +0x0 (0x009D9C54)
    char name28[0x20];                 // +0x28 - formatted by SprintfS
    float f48;                         // +0x48
    float f4C;                         // +0x4C
    float f50;                         // +0x50
    uint32_t i3CC;                     // +0x3CC
    uint32_t *bits480;                 // +0x480 - bitset words
    uint32_t count484;                 // +0x484 - bit count (bitset divisor)
};

} // namespace mkdx
