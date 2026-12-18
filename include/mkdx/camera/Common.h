// ---------------------------------------------------------------------------
// Common.h - shared guest vocabulary for the camera family (B13-camera).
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
typedef uint64_t u64;
typedef int64_t s64;
typedef float f32;
typedef double f64;
typedef uint32_t GuestPtr;   // a guest VA

namespace mkdx {

// ---------------------------------------------------------------------------
// Guest globals shared across the camera groups.
// ---------------------------------------------------------------------------

// The process-wide allocator counter: every guest heap block is counted here
// (incremented on allocation, decremented before the block is freed).
extern s32 g_liveBlockCount;                 // 0x00EAF02C

// CRT free slot (function pointer): the release half used by container code.
extern void (*g_free)(void *p);               // 0x00943480
// CRT malloc slot (function pointer): the allocation half.
extern void *(*g_malloc)(std::size_t n);      // 0x00943374

// Kernel32 critical-section imports used by the QR manager's lock at +0x404C.
extern void (*g_enterCriticalSection)(void *section);  // 0x00943170
extern void (*g_leaveCriticalSection)(void *section);  // 0x0094316C
extern void (*g_initCriticalSection)(void *section);   // 0x00943178
extern void (*g_deleteCriticalSection)(void *section); // 0x00943174

// Release slot for heap buffers owned by the QR manager (0x00943528).
extern void (*g_freeBuffer)(void *buffer);    // 0x00943528

// QR handle release slots used by the QR manager destructor (roles LIKELY:
// the two calls take the handle at +0x04, one with an extra -1 argument).
extern void (*g_releaseQrHandleA)(int, void *handle);  // 0x009431C0
extern void (*g_releaseQrHandleB)(void *handle);       // 0x009431A4

// The HUD manager singleton read by the namcam frame code.
extern GuestPtr g_hudManager;               // 0x00EAEE80

// The scene manager singleton (camera/scene state).
extern GuestPtr g_sceneManager;             // 0x00EAEE6C

// Camera-family singletons reached by the continuation pass. Roles are from
// the observed use only; none is proven by RTTI.
extern GuestPtr g_cameraManager;            // 0x00EC29EC MF camera manager (streaming flag at +4, stream at +0)
extern GuestPtr g_appCameraManager;         // 0x00EC2A08 application camera manager
extern GuestPtr g_renderDevice;             // 0x00EABAA8 D3D10 device singleton
extern GuestPtr g_screenDevice;             // 0x00EC29C4 screen-side object (input layout at +0x44)
extern GuestPtr g_soundOwner;               // 0x00EC2A34 object passed to PlaySoundById
extern GuestPtr g_progressSave;             // 0x00EAEE5C save/progress singleton (bytes +0x26F0, dword +0x2750)
extern GuestPtr g_viewManager;              // 0x00EAF4B0 per-view node manager (current node at +0xEE8)
extern GuestPtr g_namCamDataManager;        // 0x00EC3730 NamCam texture data manager singleton
extern GuestPtr g_okaoManager;              // 0x00EC29F0 OKAO face-detect manager (mutex +0xCFC, result flag +0xD15)
extern u32 (*g_waitForSingleObject)(void *handle, u32 ms); // 0x009431C0
extern void (*g_sleep)(u32 ms);                            // 0x009431C4
extern s32 (*g_releaseMutex)(void *handle);               // 0x00943180

// ---------------------------------------------------------------------------
// CRT / runtime helpers the guest calls directly.
// ---------------------------------------------------------------------------
void *OperatorNew(std::size_t size);          // 0x00830CA0 (throwing new wrapper)
void Memset(void *dst, int value, std::size_t n); // 0x008C6F7E

// KERNEL32 performance-counter imports (IAT slots, C12 imports.tsv).
extern s32 (*g_queryPerformanceCounter)(s64 *count);    // 0x00943190
extern s32 (*g_queryPerformanceFrequency)(s64 *freq);   // 0x0094318C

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

// Guest math types shared by the camera code.
struct Vec2 {
    f32 x;                                   // +0x00
    f32 y;                                   // +0x04
};
struct Vec3 {
    f32 x, y, z;                             // +0x00,+0x04,+0x08
};
struct Mat4 {
    f32 m[16];                               // 4x4, +0x00..+0x3C
};

// 0x00859F40 - copy a 4-dword vector and normalise it (zero when degenerate).
void *NormalizeVec4(const f32 *in, f32 *out);

} // namespace mkdx
