// ---------------------------------------------------------------------------
// Common.h - shared guest vocabulary for the core (task/boot) family.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Every type here mirrors a guest layout documented by the type corpus
// (docs/validation/RE/types/full-1141) or by the lifted bodies in
// games/mariokartdx/generated/recomp_funcs_*.c. Offsets are guest byte
// offsets, kept in comments as `// +0xNN`.
// ---------------------------------------------------------------------------
#pragma once

#include <cstddef>
#include <cstdint>
#include <new>

namespace mkdx {

// Guest scalar vocabulary (x86-32, little endian).
typedef uint8_t u8;
typedef int8_t s8;
typedef uint16_t u16;
typedef int16_t s16;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint32_t GuestPtr;   // a guest VA

// ---------------------------------------------------------------------------
// Guest globals touched by this family. Addresses are guest VAs; the same
// names are used in every group so a global has exactly one spelling.
// ---------------------------------------------------------------------------

// The process-wide allocator counter: every guest heap block is counted here
// (incremented on allocation, decremented before the block is freed).
extern int32_t g_liveBlockCount;              // 0x00EAF02C

// CRT import slots (function pointers, not code).
extern void *(*g_malloc)(size_t size);        // 0x00943374 MSVCR100.dll!malloc
extern void (*g_free)(void *p);               // 0x00943480 MSVCR100.dll!free

// ---------------------------------------------------------------------------
// C++ runtime helpers the guest calls directly.
// ---------------------------------------------------------------------------
void *OperatorNew(size_t size);              // 0x00830CA0 (throwing new wrapper)
void Memset(void *dst, int value, size_t n);  // 0x008C6F7E
void SecurityCheckCookie(uintptr_t cookie);   // 0x008C68A1 (compiler /GS check)

// SEH-wrapped reverse array destructor: (ptr, elemSize, count, elementDtor).
void ArrayUnwind(void *ptr, u32 elemSize, u32 count, void (*dtor)(void *)); // 0x008C69E3
// SEH-wrapped forward array constructor: (ptr, elemSize, count, ctor, arg).
void ArrayConstruct(void *ptr, u32 elemSize, u32 count, void (*ctor)(void *), void *arg); // 0x008C6920

// Lock helpers (critical-section wrappers) - 0x0084BCC0 init, 0x00853550 destroy.
void LockInit(void *lock);
void DestroyLock();

// FileResource base-class vtable init / destructor - 0x00830F00.
void FileResourceInit();

// std::string::assign(const char*, size_t) - 0x00404BA0 (the lift always
// pushes both the text and the length; the symbol map lists one arg).
void StringAssign(void *dst, const char *text, size_t length);
// STL string runtime helper - 0x0040FFC0 (also takes a length on the stack).
void StringAssignEx(void *dst, const char *text, u32 length);

// Texture child object init - 0x00836AD0 (this in ECX).
void Sub836AD0(void *object);

// IAT function-pointer slot used by the thread/system code - 0x00943190.
extern void *g_iat943190;

// One 0x60-byte ring slot. Reached through LEA from the pool base, so it is
// not the checker's `this`; the offsets are documented for reading.
// Defined once per TU: the same 0x60-byte slot appears in two Common.h
// headers that a TU can include together.
#ifndef MKDX_POOL_SLOT_DEFINED
#define MKDX_POOL_SLOT_DEFINED
struct PoolSlot {
    union { u32 e00; float e00f; };
#endif   // +0x00
    u32 e04;                             // +0x04
    u32 e08;                             // +0x08
    u32 e0C;                             // +0x0C
    u32 e10;                             // +0x10
    u32 e14;                             // +0x14
    union { u32 e18; float e18f; };   // +0x18
    u32 e1C;                             // +0x1C
    u32 e20;                             // +0x20
    union { u32 e24; float e24f; };   // +0x24
    union { u32 e28; float e28f; };   // +0x28
    union { u16 e2Cw; struct { u8 e2Clo, e2D; }; }; // +0x2C
    u8 e2E;                              // +0x2E
    u8 pad2F;                                // +0x2F
    u32 e30;                             // +0x30
    u32 e34;                             // +0x34
    u32 e38;                             // +0x38
    u32 e3C;                             // +0x3C
    u32 e40;                             // +0x40
    u32 e44;                             // +0x44
    u32 e48;                             // +0x48
    u32 e4C;                             // +0x4C
    u32 e50;                             // +0x50
    u32 e54;                             // +0x54
    u32 e58;                             // +0x58
    u16 e5Cw;                            // +0x5C
    u8 e5E;                              // +0x5E
};

// ---------------------------------------------------------------------------
// Minimal polymorphic view of any guest object released through vtable slot 0
// (MSVC scalar deleting destructor).
// ---------------------------------------------------------------------------
#include "mkdx/Releasable.h" // canonical Releasable (union of the family views)

// ---------------------------------------------------------------------------
// xelib::clTaskBase - common prefix of every manager / task node.
// RTTI xelib::clTaskBase, vtable 0x00A101D0, 7 slots.
// Defined in clTaskBase.h; forward declared here because nearly every group
// derives from it.
// ---------------------------------------------------------------------------
struct clTaskBase;

// xelib::clTaskManager singleton ([0x00EC3740]), intrusive per-type lists.
struct clTaskManager;
extern clTaskManager *g_taskManager;          // 0x00EC3740

} // namespace mkdx
