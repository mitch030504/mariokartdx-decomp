// ---------------------------------------------------------------------------
// shader6.h - the shader reflection body 0x008AA1E0 (continuation pass
// cont-backend6-res).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Symbol map: 008AA1E0 d3d10_shader_reflect (confirmed, thiscall 12):
// "reflects a compiled shader to recover the WorldMatrix/ProjMatrix variable
// bindings" - the two name tables below are the reflected variable names.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"
#include "VtableCall6.h"

namespace d3d10_draw {

// --- guest globals ---------------------------------------------------------
extern GuestPtr g_pD3D10DeviceEC337C; // 0x00EC337C
extern GuestPtr g_fn94375C;          // 0x0094375C  indirect helper (3 args)
extern GuestPtr g_nameTableA58BB8;   // 0x00A58BB8  first name table base
extern GuestPtr g_nameTableEndA58C84; // 0x00A58C84 first name table end
extern GuestPtr g_nameTableA58C88;   // 0x00A58C88  second name table base
extern GuestPtr g_nameTableEndA58CCC; // 0x00A58CCC second name table end

// --- the shader object (ECX, moved to ESI) ---------------------------------
struct ShaderReflectObject {
    u32 field04;                        // +0x04  released on failure
    u32 field08;                        // +0x08  interface, released on failure
    u32 field0C;                        // +0x0C  interface, released on failure
    u32 field10;                        // +0x10  interface, released on failure
    u32 field14;                        // +0x14  interface, released on failure
    u32 resource20;                    // +0x20  created by the reflection
    u32 resource24;                    // +0x24  created by the reflection
    u32 nameTableB8[51];               // +0xB8  per-name reflected handles
    u32 nameTable184;                 // +0x184 second table base
};

// --- the 4x4 helper record [ebp-0x214] filled per element ------------------
struct ElementDesc {
    u32 pad00[0x1B];                    // +0x00..0x6B
    u32 field6C;                        // +0x6C
};

// --- the descriptor [ebp-0x284] filled by vtable +0x0C ---------------------
struct ShaderDesc {
    u32 pad00[3];                       // +0x00..0x08
    u32 count0C;                        // +0x0C  number of elements
    u32 pad10[0x1B];                    // +0x10..0x78
    u32 field7C;                        // +0x7C
};

// --- MSVC std::string (0x1C bytes, SSO) ------------------------------------
struct GuestString {
    char buffer[0x10];                  // +0x00
    u32 size;                           // +0x10
    u32 capacity;                       // +0x14
};

// --- out-of-batch functions ----------------------------------------------
// 0x404BA0 std::string assign (this ECX, text/length on the stack).
void StdStringAssign(GuestPtr self, const char *text, u32 length);
u32 d3d10_draw_helper_008A9880(GuestPtr self, u32 argument,
                              GuestString string); // 0x008A9880
u32 d3d10_draw_helper_008A9A60(GuestPtr self, u32 argument,
                              GuestString string); // 0x008A9A60
// EAX = destination record, EDX = index array element, one stack argument.
u32 shader_semantic_name(GuestPtr dest, const u32 *indexPtr, u32 base); // 0x008A9C50
void Shader__helper_008AA630();       // 0x008AA630 cleanup on the failure path

} // namespace d3d10_draw
