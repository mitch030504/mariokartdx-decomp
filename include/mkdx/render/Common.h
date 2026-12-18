// ---------------------------------------------------------------------------
// Common.h - shared guest vocabulary for the render family (B12-render).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Every type here mirrors a guest layout documented by the type corpus
// (docs/validation/RE/types/full-1141) or by the lifted bodies in
// games/mariokartdx/generated/recomp_funcs_*.c. Offsets are guest byte
// offsets and stay in comments as `// +0xNN` next to each member.
// ---------------------------------------------------------------------------
#pragma once
#include <cstddef>
#include <cstdint>
#include <new>
// Guest scalar vocabulary (x86-32, little endian). Global on purpose: the
// guest has no namespaces and every group header uses the same spellings.
typedef uint8_t u8;
typedef int8_t s8;
typedef uint16_t u16;
typedef int16_t s16;
typedef uint32_t u32;
typedef int32_t s32;
typedef float f32;
typedef uint32_t GuestPtr;   // a guest VA
// Guest pointer <-> host representation (identity on the guest, explicit here).
inline void *AsPointer(GuestPtr p)
{
    return reinterpret_cast<void *>(static_cast<uintptr_t>(p));
}
inline GuestPtr AsGuestPtr(const void *p)
{
    return static_cast<GuestPtr>(reinterpret_cast<uintptr_t>(p));
}
namespace mkdx {
// ---------------------------------------------------------------------------
// Guest globals touched by this family. Addresses are guest VAs; one spelling
// per global across every group.
// ---------------------------------------------------------------------------
// The process-wide allocator counter: every guest heap block is counted here
// (incremented on allocation, decremented before the block is freed).
extern s32 g_liveBlockCount;                 // 0x00EAF02C
// The D3D10 device used by every draw helper. render-pipeline.md §1.1 reads it
// as `[0xEABAA8]`; global-tables.md lists the same slot as a resource-list head,
// so the role is the pipeline's (from the draw-path disassembly).
extern GuestPtr g_d3d10Device;               // 0x00EABAA8
// The renderer / render-state cache object (mkdx_no_rtti_render_state).
extern GuestPtr g_renderer;                  // 0x00EAF49C
// Screen size record (mkdx_no_rtti_screen_size): +4 width, +8 height.
extern GuestPtr g_screenSize;                // 0x00EC29C0
// Render configuration (mkdx_no_rtti_render_config): +0x28/+0x2C render size.
extern GuestPtr g_renderConfig;              // 0x00EC29C8
// The application singleton (0x1E88 bytes, lazily constructed by 0x0083AFA0).
extern GuestPtr g_application;               // 0x00EAF4EC
// /GS security cookie (global-tables.md §7).
extern u32 g_securityCookie;                 // 0x00A57ABC
// CRT free slot (function pointer): the release half used by container code.
extern void (*g_free)(void *p);               // 0x00943480
// ---------------------------------------------------------------------------
// CRT / runtime helpers the guest calls directly.
// ---------------------------------------------------------------------------
void *OperatorNew(std::size_t size);          // 0x00830CA0 (throwing new wrapper)
void Memset(void *dst, int value, std::size_t n); // 0x008C6F7E
void Memcpy(void *dst, const void *src, std::size_t n); // 0x008C6E50
void SecurityCheckCookie();                  // 0x008C68A1 (/GS epilogue)
// Array helpers (MSVC-style container support).
void ConstructArray(void *dst, std::size_t elemSize, u32 count, void (*ctor)(void *));   // 0x008C6920
void DestroyArray(void *first, std::size_t elemSize, u32 count, void (*dtor)(void *));   // 0x008C69E3 (__ArrayUnwind)
// ---------------------------------------------------------------------------
// Minimal polymorphic view of any guest object released through vtable slot 0
// (MSVC scalar deleting destructor).
// ---------------------------------------------------------------------------
#include "mkdx/Releasable.h" // canonical Releasable (union of the family views)
// A reference-counted COM-like object header: intrusive strong/weak counts.
struct RefCountBlock {
    u32 strongCount;                         // +0x00
    u32 weakCount;                           // +0x04
};
// ---------------------------------------------------------------------------
// Guest math types shared by the render code.
// ---------------------------------------------------------------------------
struct Vec3 {
    f32 x, y, z;                             // +0x00,+0x04,+0x08
};
struct Vec4 {
    f32 x, y, z, w;                          // +0x00..+0x0C
};
struct Mat4 {
    f32 m[16];                               // 4x4, +0x00..+0x3C (order per class)
};
struct Color4 {
    f32 r, g, b, a;                          // +0x00..+0x0C
};
}
// Guest 4-float vector (shared by every group header).
struct Vec4 {
    f32 x, y, z, w;                          // +0x00,+0x04,+0x08,+0x0C
};
using mkdx::OperatorNew;
