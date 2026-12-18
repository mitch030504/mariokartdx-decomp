// ---------------------------------------------------------------------------
// scene_graph.h - scene graph accessors (group scene-graph, partial).
//
// The small bodies of this group are critical-section-guarded accessors of one
// application-side object: a byte flag at 0x00A5C33F says whether the section
// at 0x00EABAAC is live, and the enter/leave routines are import slots.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

extern u8 g_lockInitialized;                  // 0x00A5C33F
extern u8 g_criticalSection[0x18];             // 0x00EABAAC
extern void (*g_enterCriticalSection)(void *); // 0x00943170
extern void (*g_leaveCriticalSection)(void *); // 0x0094316C

// The application-side object the accessors read (fields at +0x2C0, +0x2FE,
// +0x35C, +0x370). Identity not established; the pointer is an argument.
struct SceneGraphObject {
    u8 pad000[0x2C0];                          // +0x000
    u32 field2C0;                             // +0x2C0
    u8 pad2C4[0x3A];                           // +0x2C4..+0x2FE
    u8 field2FE;                              // +0x2FE
    u8 pad2FF[0x5D];                           // +0x2FF..+0x35C
    u32 field35C;                             // +0x35C
    u8 pad360[0x10];                           // +0x360..+0x370
    u32 field370;                             // +0x370
};

void SetObjectField2C0(SceneGraphObject *object, u32 value);  // 0x00839740
u32 GetObjectField2C0(SceneGraphObject *object);               // 0x00839780
u8 GetObjectByte2FE(SceneGraphObject *object);                 // 0x00839B10
u32 GetObjectField35C(SceneGraphObject *object);               // 0x0083A790
u32 GetObjectField370(SceneGraphObject *object);               // 0x0083A8D0

} // namespace render
