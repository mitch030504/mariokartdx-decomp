// ---------------------------------------------------------------------------
// log.cpp - the log subsystem teardown (group log, 1 function: 00770970)
//
// The lift shows a long "release every global singleton" pass. Globals whose
// role is not proven are named g_obj<ADDR>; the note next to each says how it
// is released. Known names (g_sceneManager, g_taskManager, g_stateGate,
// g_netSyncObject) follow the pilot and docs/plans/re/classes-managers.md.
// ---------------------------------------------------------------------------
#include "LogBasic.h"
#include "runtime_support.h"
namespace mkdx {
    namespace xelib {
// --- globals released by this function (role not established unless noted) ---
extern void *g_objEAEE7C;     // 0x00EAEE7C
extern void *g_objEC3834;     // 0x00EC3834
extern void *g_objEC3758;     // 0x00EC3758
extern void *g_objEAEEA4;     // 0x00EAEEA4
extern void *g_objEC372C;     // 0x00EC372C
extern void *g_objEC29F4;     // 0x00EC29F4
extern void *g_objEAEE68;     // 0x00EAEE68
extern void *g_objEAEE9C;     // 0x00EAEE9C
extern void *g_objEC29D0;     // 0x00EC29D0
extern void *g_objEC2A08;     // 0x00EC2A08
extern void *g_objEC3728;     // 0x00EC3728
extern void *g_objEC3738;     // 0x00EC3738
extern void *g_objEC3734;     // 0x00EC3734
extern void *g_objEC2A04;     // 0x00EC2A04
extern void *g_objAAAC3C;     // 0x00AAAC3C
extern void *g_objEC3730;     // 0x00EC3730
extern void *g_objEC2A14;     // 0x00EC2A14
extern void *g_objEC2A20;     // 0x00EC2A20
extern void *g_objEC2A24;     // 0x00EC2A24
extern void *g_objEC2A28;     // 0x00EC2A28
extern void *g_objAAAC64;     // 0x00AAAC64
extern void *g_objEC2A0C;     // 0x00EC2A0C
extern void *g_objEC2A1C;     // 0x00EC2A1C
extern void *g_objEC2A18;     // 0x00EC2A18
extern void *g_objEC2A00;     // 0x00EC2A00
extern void *g_objEC2A34;     // 0x00EC2A34
extern void *g_objEC375C;     // 0x00EC375C
extern void *g_objEAF49C;     // 0x00EAF49C
extern void *g_objEC29D4;     // 0x00EC29D4
extern void *g_stateGate;     // 0x00EC374C  (pilot)
extern void *g_netSyncObject; // 0x00EC3750  (pilot)
extern void *g_taskManager;   // 0x00EC3740  (pilot)
extern void *g_sceneManager;  // 0x00EAEE6C  (pilot)
extern void *g_objEC29F0;     // 0x00EC29F0
extern void *g_objEC29EC;     // 0x00EC29EC
extern void *g_objEAEF44;     // 0x00EAEF44
extern void *g_objEC29C8;     // 0x00EC29C8
extern void *g_objEC2A10;     // 0x00EC2A10
// --- helpers called by name (VA; bodies outside this batch) ---
void fn_00434240(void *);   // 0x00434240
void fn_00463CE0(void *);   // 0x00463CE0
void fn_0046A560(void *);   // 0x0046A560
void fn_0046C600(void *);   // 0x0046C600
void fn_0047E730(void *);   // 0x0047E730
void fn_004B7360(void *);   // 0x004B7360
void fn_00672F50(void *);   // 0x00672F50
void fn_00690C70(void);     // 0x00690C70
void fn_0071E1C0(void *);   // 0x0071E1C0
void fn_00771FF0(void *);   // 0x00771FF0
void fn_00772070(void *);   // 0x00772070
void fn_00772150(void *);   // 0x00772150
void fn_007721F0(void *);   // 0x007721F0
void fn_00772240(void *);   // 0x00772240
void fn_007728D0(void *);   // 0x007728D0
void fn_00798B50(void *);   // 0x00798B50
void fn_00847280(void *);   // 0x00847280
void fn_0084A1C0(void *);   // 0x0084A1C0
void fn_00857030(void *);   // 0x00857030
void fn_00404FD0(void);     // 0x00404FD0  render subsystem shutdown
void DestroyObjectList(void *list); // 0x00854B40 (LogBasic.cpp)
void fn_008672F0(void *);   // 0x008672F0
void fn_00873650(void *);   // 0x00873650
void fn_00867330(void *);   // 0x00867330
void fn_008673B0(void *);   // 0x008673B0
// ===========================================================================
// 0x00770970 - release every remaining global singleton.
// @lift 00770970
// @this none
// @branches 42
// @indirect 27
// ===========================================================================
void LogChildInit()
{
    if (g_objEAEE7C != nullptr) {                  // 0x00EAEE7C
        VCallDelete(g_objEAEE7C, 0);
        g_objEAEE7C = nullptr;
    }

    if (g_objEC3834 != nullptr &&               // 0x00EC3834
        *reinterpret_cast<void **>(static_cast<uint8_t *>(g_objEC3834) + 4) != nullptr) {
        void *inner = *reinterpret_cast<void **>(static_cast<uint8_t *>(g_objEC3834) + 4);
        VCallDelete(inner, 1);            // vtable slot 1
        *reinterpret_cast<void **>(static_cast<uint8_t *>(g_objEC3834) + 4) = nullptr;
    }

    if (g_objEC3758 != nullptr) {                  // 0x00EC3758
        *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(g_objEC3758) + 0x308) = 1;
        for (int i = 0; i < 2; ++i)                 // two 0x180-stride subobjects
            fn_00798B50(static_cast<uint8_t *>(g_objEC3758) + 4 + i * 0x180);
    }

    if (g_objEAEEA4 != nullptr) {                  // 0x00EAEEA4
        fn_00672F50(g_objEAEEA4);
        --g_liveBlockCount;                        // 0x00EAF02C
        GameFreeNoCount(g_objEAEEA4);
        g_objEAEEA4 = nullptr;
    }

    if (g_objEC372C != nullptr &&               // 0x00EC372C
        *reinterpret_cast<void **>(g_objEC372C) != nullptr) {
        void *inner = *reinterpret_cast<void **>(g_objEC372C);
        VCall(inner, 2);               // vtable slot 2
        inner = *reinterpret_cast<void **>(g_objEC372C);
        if (inner != nullptr)
            VCallDelete(inner, 0);        // deleting dtor
        *reinterpret_cast<void **>(g_objEC372C) = nullptr;
    }

    if (g_objEC29F4 != nullptr)
        VCall(*reinterpret_cast<void **>(g_objEC29F4), 1); // slot 1 of inner

    if (g_objEAEE68 != nullptr) {                  // 0x00EAEE68
        fn_00690C70();
        if (g_objEAEE68 != nullptr) fn_007728D0(g_objEAEE68);
        g_objEAEE68 = nullptr;
    }

    if (g_objEAEE9C != nullptr) {                  // 0x00EAEE9C
        VCallDelete(*reinterpret_cast<void **>(g_objEAEE9C), 0);
        g_objEAEE9C = nullptr;
    }

    if (g_objEC29D0 != nullptr) {                  // 0x00EC29D0
        void *inner = *reinterpret_cast<void **>(g_objEC29D0);
        if (inner != nullptr) {
            fn_00434240(inner);                // 0x00434240
            GameFree(inner);
            *reinterpret_cast<void **>(g_objEC29D0) = nullptr;
        }
        GameFree(g_objEC29D0);
        g_objEC29D0 = nullptr;
    }

    if (g_objEC2A08 != nullptr) {                  // 0x00EC2A08
        VCallDelete(*reinterpret_cast<void **>(g_objEC2A08), 0);
        g_objEC2A08 = nullptr;
    }

    if (g_objEC3728 != nullptr) {                  // 0x00EC3728
        fn_007721F0(g_objEC3728);
        g_objEC3728 = nullptr;
    }

    if (g_objEC3738 != nullptr) {                  // 0x00EC3738
        ReleaseMutexViaSlot(g_objEC3738);          // [0x00943730]
        GameFree(g_objEC3738);
        g_objEC3738 = nullptr;
    }

    if (g_objEC3734 != nullptr) {                  // 0x00EC3734
        VCallDelete(*reinterpret_cast<void **>(g_objEC3734), 0);
        g_objEC3734 = nullptr;
    }

    if (g_objEC2A04 != nullptr) {                  // 0x00EC2A04
        fn_00772150(g_objEC2A04);
        g_objEC2A04 = nullptr;
    }

    if (g_objAAAC3C != nullptr) {                  // 0x00AAAC3C
        fn_00772240(g_objAAAC3C);
        g_objAAAC3C = nullptr;
    }

    if (g_objEC3730 != nullptr) {                  // 0x00EC3730
        VCallDelete(*reinterpret_cast<void **>(g_objEC3730), 0);
        g_objEC3730 = nullptr;
    }

    if (g_objEC2A14 != nullptr) {                  // 0x00EC2A14
        fn_0046C600(g_objEC2A14);
        GameFree(g_objEC2A14);
        g_objEC2A14 = nullptr;
    }

    if (g_objEC2A20 != nullptr) {                  // 0x00EC2A20
        void *inner = *reinterpret_cast<void **>(g_objEC2A20);
        if (inner != nullptr) {
            GameFree(inner);
            *reinterpret_cast<void **>(g_objEC2A20) = nullptr;
        }
        GameFree(g_objEC2A20);
        g_objEC2A20 = nullptr;
    }

    if (g_objEC2A24 != nullptr) {                  // 0x00EC2A24
        void *inner = *reinterpret_cast<void **>(g_objEC2A24);
        if (inner != nullptr) {
            fn_0071E1C0(inner);
            GameFree(inner);
        }
        GameFree(g_objEC2A24);
        g_objEC2A24 = nullptr;
    }

    if (g_objEC2A28 != nullptr) {                  // 0x00EC2A28
        VCallDelete(*reinterpret_cast<void **>(g_objEC2A28), 0);
        g_objEC2A28 = nullptr;
    }

    if (g_netSyncObject != nullptr) {              // 0x00EC3750
        VCallDelete(*reinterpret_cast<void **>(g_netSyncObject), 0);
        g_netSyncObject = nullptr;
    }

    if (g_objAAAC64 != nullptr) {                  // 0x00AAAC64
        fn_0046A560(g_objAAAC64);
        g_objAAAC64 = nullptr;
    }

    if (g_objEC2A0C != nullptr) {                  // 0x00EC2A0C
        fn_00463CE0(g_objEC2A0C);
        GameFree(g_objEC2A0C);
        g_objEC2A0C = nullptr;
    }

    if (g_objEC2A1C != nullptr) {                  // 0x00EC2A1C
        fn_00772070(g_objEC2A1C);
        g_objEC2A1C = nullptr;
    }

    if (g_objEC2A18 != nullptr) {                  // 0x00EC2A18
        fn_0047E730(g_objEC2A18);
        GameFree(g_objEC2A18);
        g_objEC2A18 = nullptr;
    }

    if (g_objEC2A00 != nullptr) {                  // 0x00EC2A00
        if (*reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(g_objEC29C8) + 3) != 0)
            Fn9436D4();                           // 0x009436D4
        GameFree(g_objEC2A00);
        g_objEC2A00 = nullptr;
    }

    fn_00404FD0();                                // render subsystem shutdown
    if (g_objEC2A34 != nullptr) fn_004B7360(g_objEC2A34);
    if (g_objEC375C != nullptr) fn_00857030(g_objEC375C);
    if (g_objEAF49C != nullptr) fn_00847280(g_objEAF49C);
    if (g_stateGate != nullptr) {                 // 0x00EC374C
        void *obj = *reinterpret_cast<void **>(g_stateGate);
        if (obj != nullptr) VCall(obj, 7);   // slot at +0x1C
    }
    if (g_objEC29D4 != nullptr)
        fn_0084A1C0(*reinterpret_cast<void **>(g_objEC29D4));
    if (g_taskManager != nullptr)
        DestroyObjectList(g_taskManager);         // 0x00854B40
    if (g_objEC29F0 != nullptr) {
        VCallDelete(*reinterpret_cast<void **>(g_objEC29F0), 0);
        g_objEC29F0 = nullptr;
    }
    if (g_objEC29EC != nullptr) {
        fn_00771FF0(g_objEC29EC);
        g_objEC29EC = nullptr;
    }
    if (g_objEAEF44 != nullptr) {
        VCallDelete(*reinterpret_cast<void **>(g_objEAEF44), 1);
        g_objEAEF44 = nullptr;
    }
}
    }
}
