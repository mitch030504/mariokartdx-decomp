// ---------------------------------------------------------------------------
// common.h - shared guest vocabulary for the B15-input reconstruction
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The guest is 32-bit, so guest pointers are modelled as 32-bit values and a
// reconstructed function may still use a real pointer for a guest address.
// Every layout comment (+0xNN) is a byte offset in the guest object.
// ---------------------------------------------------------------------------
#pragma once

#include <cstddef>
#include <cstdint>

namespace mkdx {

// Calling-convention marker: the guest is Win32, the compile check is not.
#if defined(_WIN32)
#define MKDX_STDCALL __stdcall
#else
#define MKDX_STDCALL
#endif

using guest_ptr = uint32_t;

// Number of live heap blocks (0x00EAF02C). Every guest allocation increments
// it, every release decrements it; the scalar deleting destructors test it.
extern int32_t g_liveBlockCount; // 0x00EAF02C

// Guest allocator pair. 0x00830CA0 is the operator new used by the input
// classes; the matching free goes through the import slot at 0x00943480.
void *GuestNew(uint32_t size);       // 0x00830CA0
void GuestFree(void *block);         // [0x00943480]
void JvsSecurityCheck();            // 0x008C68A1 (MSVC stack-cookie check)

// ---------------------------------------------------------------------------
// xelib runtime types used by the input managers
// ---------------------------------------------------------------------------

// xelib::clTaskBase - intrusive task-list node.
// RTTI xelib::clTaskBase, vtable 0x00A101D0, 7 slots, size 0x1C.
struct xelib_clTaskBase {
    guest_ptr vtable;              // +0x00
    int32_t task_type;             // +0x04
    int32_t task_state;            // +0x08
    guest_ptr task_prev;           // +0x0C
    guest_ptr task_next;           // +0x10
    int32_t task_flags;            // +0x14
    uint16_t task_state_flags;     // +0x18
    uint8_t _reserved_001A[0x2];    // +0x1A..0x1C
};

// 12-byte per-type list entry of xelib::clTaskManager.
struct xelib_clTaskManagerEntry {
    guest_ptr head;                // +0x00
    guest_ptr tail;                // +0x04
    uint8_t flag;                  // +0x08
    uint8_t pad_09[0x3];            // +0x09..0x0C
};

struct xelib_clTaskManager {
    guest_ptr vtable;                        // +0x00
    int32_t type_count;                      // +0x04
    xelib_clTaskManagerEntry *lists;          // +0x08
    int32_t field_0C;                         // +0x0C
    int32_t field_10;                         // +0x10
    xelib_clTaskManagerEntry *lists_14;       // +0x14
    xelib_clTaskManagerEntry *lists_18;       // +0x18
    int32_t field_1C;                         // +0x1C
};

#ifndef MKDX_G_TASKMANAGER_DECLARED
#define MKDX_G_TASKMANAGER_DECLARED
extern xelib_clTaskManager *g_taskManager; // 0x00EC3740
#endif

// MSVC std::string (0x18 bytes: 16-byte buffer, size, capacity) as it appears
// in the guest objects of this family.
struct sso_string_18 {
    union {
        char sso[16];
        char *heap;
    } storage;                     // +0x00
    uint32_t size;                 // +0x10
    uint32_t capacity;             // +0x14

    bool empty() const { return size == 0; }
    bool onHeap() const { return capacity >= 0x10; }
    const char *c_str() const { return onHeap() ? storage.heap : storage.sso; }
};

// Minimal polymorphic view of a guest object that is released through its
// virtual deleting destructor (vtable slot 0, argument 1).
#include "mkdx/Releasable.h" // canonical Releasable (union of the family views)

} // namespace mkdx
