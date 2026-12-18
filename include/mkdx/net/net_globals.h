#pragma once
// net_globals - canonical declarations of the guest globals and import
// pointers touched by the B17-net reconstruction. One declaration per
// address so headers can be included together.
#include <stdint.h>
#include <wchar.h>
namespace mkdx {
    namespace net {
class clTestModeMenuNetwork;
class clNBGPGNRequestRoom;
class clNBGPAttractSync;
// --- import pointers (IAT slots) -------------------------------------------
extern void (*g_free)(void *p);                            // 0x00943480 MSVCR100!free
extern int (*g_closesocket)(int fd);                       // 0x009436F8 WS2_32!closesocket
extern int (*g_waccess_s)(const wchar_t *path, int mode);  // 0x009433D0 MSVCR100!_waccess_s
// --- guest data ------------------------------------------------------------
extern int32_t g_liveBlockCount;              // 0x00EAF02C live guest block counter
extern uint8_t g_netSyncFlag;                 // 0x00EAEED4 network-sync active byte
extern void *g_netSyncObject;                 // 0x00EC3750 network-sync object pointer
extern uint8_t g_netSyncByte;                 // 0x00EAEED6 byte written by 0x0071D57F
extern uint8_t g_syncSlotTable[4];            // 0x00EAEEE0 per-slot match flags (0x0071D589)
extern void *g_testModeNetwork;               // 0x00A7AF18 clTestModeMenuNetwork singleton
extern uint32_t g_testModeNetworkState;       // 0x00A7AF24 its state word
extern void *g_netSyncOwner;                  // 0x00EC373C object passed to the sync frame
extern uint32_t g_netTime;                    // 0x00EAEF18 network time published by 0x0071B9E6
extern uint8_t g_netSyncActive;               // 0x00EAEF1C set to 1 by 0x0071B9EC
extern uint8_t g_netSyncByte2;                // 0x00EAEED7 cleared by 0x0071B9D1
extern void *g_testModeSlot;                 // 0x00A7AF20 passed to the clNetwork ctor
extern void *g_netExtra;                     // 0x00EAEEE4 passed to the clNetwork ctor
extern void *g_raceState;                    // 0x00EC2A3C race-state singleton
extern void *g_slotPool;                     // 0x00EAEED0 lazily built 0x40-byte slot pool
extern uint32_t (*g_waitForSingleObject)(void *handle, uint32_t ms);  // 0x009431C0 KERNEL32!WaitForSingleObject
extern uint32_t (*g_releaseMutex)(void *mutex);  // 0x00943180 KERNEL32!ReleaseMutex
extern const wchar_t g_downloadZipPath[];     // 0x009B2EF0 L"G:/Contents/download.zip"
// --- shared POD layouts ----------------------------------------------------
// MSVC std::string (SSO): 0x10-byte buffer, size, capacity. `buffer` holds the
// heap pointer when capacity >= 0x10.
struct StringBlock {
    char buffer[0x10];
    uint32_t size;
    uint32_t capacity;
};
// Three-pointer dynamic array (begin/end/capacity), as used by the 0x14-byte
// record helpers 0x0047BA50..0x0047C710.
struct VectorBlock {
    void *begin;
    void *end;
    void *capacity;
};
// One 0x14-byte record of the generic vector helpers.
struct Record20 {
    uint32_t words[5];
};
struct Record20Vector {
    Record20 *begin;
    Record20 *end;
    Record20 *capacity;
};
extern uint32_t g_resourceByteCount;          // 0x00EC38A8 bytes held by the resource pool
extern void *g_resourceAllocator;             // 0x00EC337C allocator used by the pool
extern void *g_resourceAllocator2;            // 0x00EC29D4 allocator used on release
// --- clNBGPGNRequestRoom slot timers (0x006FA060) --------------------------
// The three floating constants are read from the guest image; their values
// were not read in this batch.
extern const double g_slotTimerStep;   // 0x00A177E0 added to a slot timer
extern const double g_slotTimerLimit;  // 0x00A17E78 clamp threshold
extern const float g_slotTimerClamp;   // 0x00A17E88 stored past the threshold
extern const double g_slotTimerDecay;  // 0x00A176D0 subtracted from a slot timer
extern uint32_t g_crtInitFlag;         // 0x00EC3858 one-shot init flag (bit 0)
extern uint32_t g_crtInitValue;        // 0x00EC3860 value reset by that init
extern void *g_xnManager;              // 0x00EAD0B8 Xenon container manager used by 0x00412FA0
extern void *g_xnRenderManager;         // 0x00EAD0B0 render manager used by 0x004133D0
extern uint32_t g_vtable_A142B4[];      // 0x00A142B4 vtable installed on the 0x4C block by 0x00876020
extern uint32_t g_vtable_A14294[];      // 0x00A14294 vtable installed on the 0x2C block by 0x00876020
extern uint32_t g_vtable_A142BC[];      // 0x00A142BC clXnContBase vtable installed by 0x008757F0
extern uint32_t g_vtable_A14258[];      // 0x00A14258 matrix descriptor passed to 0x008386E0
extern const double g_xnConstant_A176E0;  // 0x00A176E0 double constant; role and value not read in this batch
// --- constants read by 0x00739000 (random range) ---------------------------
// The values were not read in this batch; roles are inferred from the x87 use.
extern const double g_randomScaleHigh;   // 0x00A17830
extern const double g_randomScaleLow;    // 0x00A176A0
extern const double g_randomUnsignedFix; // 0x00A17838 added when the word is negative (2^32 by role)
    }
}
