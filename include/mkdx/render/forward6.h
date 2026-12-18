// ---------------------------------------------------------------------------
// forward6.h - d3d10-resource group (continuation pass cont-backend6-res):
// layouts for the two interface-forwarding bodies 0x0041B120 and 0x004263D0.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Both bodies drive the same cast: a big renderer object (first stack
// argument), the scene root [0xEAD0B0], the render context [0xEAF49C], the
// device wrapper [0xEABAA8] and the projection source [0xEC29C0]. Every
// interface pointer is called through its vtable; the slot offsets are given
// at each call, the interface classes themselves are not established.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"
#include "VtableCall6.h"

namespace d3d10_res {

// --- guest globals ---------------------------------------------------------
extern GuestPtr g_pDeviceWrapper;    // 0x00EABAA8
extern GuestPtr g_pSceneRoot;        // 0x00EAD0B0
extern GuestPtr g_pRenderContext;    // 0x00EAF49C
extern GuestPtr g_pRenderer;         // 0x00EAF4B0
extern GuestPtr g_pEffectSource;     // 0x00EAF4B8
extern GuestPtr g_projectionSource;  // 0x00EC29C0

// --- out-of-batch functions ------------------------------------------------
// Camera/effect transform batch (symbol map: camera_effect_transform_batch).
// Called with ESI = one 0x40-byte matrix local and EAX = another; the pointer
// it returns is copied back over the EAX block by the caller. Which argument
// is input and which is output is not established.
void *camera_effect_transform_batch(void *matrixA, void *matrixB); // 0x00837340
// Generic technique executor (symbol map: render_apply_technique_pass,
// confirmed). The two middle values arrive in EDX/EAX, the rest on the stack.
void render_apply_technique_pass(void *target, u32 regEdx, u32 regEax,
                                 u32 a, u32 b, u32 filter);       // 0x0040F3E0

// --- the renderer object (first stack argument of both bodies) ------------
// Only the offsets touched directly through the argument register are listed;
// the pointer-typed ones are called through their vtable.
struct Renderer11100 {
    u32 field10628;                     // +0x10628  object, dereferenced at +0x10C
    u32 object1062C;                    // +0x1062C  object, dereferenced at +0x10C
    u32 object10634;                    // +0x10634  object, dereferenced at +0x10C
    u32 iface10668;                     // +0x10668  vtable +0x64 (matrix argument)
    u32 iface106CC;                     // +0x106CC  vtable +0x64
    u32 iface106D0;                     // +0x106D0  vtable +0x64
    u32 iface106DC;                     // +0x106DC  vtable +0x64
    u32 iface106F0;                     // +0x106F0  vtable +0x6C (vector argument)
    u32 iface106F4;                     // +0x106F4  vtable +0x6C (vector argument)
    u32 iface106F8;                     // +0x106F8  vtable +0x6C (vector argument)
    u32 iface106FC;                     // +0x106FC  vtable +0x6C (pointer argument)
    u32 iface10700;                     // +0x10700  vtable +0x64 (float argument)
    u32 iface10708;                     // +0x10708  vtable +0x6C (vector argument)
    u32 object1071C;                    // +0x1071C  vtable +0x10, then +0x1C of the result
    u32 field10AFC;                     // +0x10AFC
    u32 field10C40;                     // +0x10C40
    u32 field10EC8;                     // +0x10EC8
    u32 object110E8;                    // +0x110E8  vtable +0x10, then +0x1C of the result
    u32 iface11138;                     // +0x11138  vtable +0x64 (matrix argument)
    u32 iface1113C;                     // +0x1113C  vtable +0x64
    u32 iface11140;                     // +0x11140  vtable +0x64
    u32 iface11144;                     // +0x11144  vtable +0x64
    u32 iface11148;                     // +0x11148  vtable +0x64
    u32 iface1114C;                     // +0x1114C  vtable +0x64
    u32 iface11150;                     // +0x11150  vtable +0x74 (u32 argument)
    u32 iface11154;                     // +0x11154  vtable +0x6C (vector argument)
};

// --- the scene root [0xEAD0B0] --------------------------------------------
struct SceneRoot110 {
    u32 object4470;                     // +0x4470  pointer to an object with +0x1062C
    u32 field449C;                      // +0x449C  passed by value into the begin block
    u32 field8B0;                      // +0x8B0
    u32 field8B8;                      // +0x8B8
};

// --- the render main object [0xEAF4B0] ------------------------------------
struct RenderMain110 {
    u32 fieldEE8;                       // +0xEE8  camera/transform block base
};

// --- the render context [0xEAF49C] ----------------------------------------
struct RenderContext110 {
    u32 field0B4;                       // +0xB4
};

// --- the effect source [0xEAF4B8] (0x004263D0) ----------------------------
struct EffectSource110 {
    f32 vec488;                         // +0x488
    f32 vec48C;                         // +0x48C
    f32 vec490;                         // +0x490
    f32 vec498;                         // +0x498
    f32 vec49C;                         // +0x49C
    f32 vec4A0;                         // +0x4A0
    f32 vec4A8;                         // +0x4A8
    f32 vec4AC;                         // +0x4AC
    f32 vec4B0;                         // +0x4B0
    u32 field4C4;                       // +0x4C4  start of the block whose address is passed
    f32 field4D8;                       // +0x4D8
};

// --- the projection source [0xEC29C0] -------------------------------------
struct ProjectionSource110 {
    u32 field00;                        // +0x00
    u32 field04;                        // +0x04  EDX input of the technique executor
    u32 field08;                        // +0x08  EAX input of the technique executor
};

// --- objects reached through a pointer field ------------------------------
struct Object10C {
    u32 field10C;                       // +0x10C
};

struct Object1062C {
    u32 field1062C;                     // +0x1062C
};

// --- the 0x20-byte begin block pushed to device vtable +0x60 ---------------
// +0x00 = [scene+0x449C], +0x04..+0x1C zeroed. The callee receives
// (8, &block, [scene+0x8B8]).
struct PassBeginBlock {
    u32 object;                         // +0x00
    u32 zero04;                         // +0x04
    u32 zero08;                         // +0x08
    u32 zero0C;                         // +0x0C
    u32 zero10;                         // +0x10
    u32 zero14;                         // +0x14
    u32 zero18;                         // +0x18
    u32 zero1C;                         // +0x1C
};

} // namespace d3d10_res
