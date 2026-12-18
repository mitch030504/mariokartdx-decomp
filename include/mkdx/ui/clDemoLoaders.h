// ---------------------------------------------------------------------------
// clDemoLoaders.h - attract game/play demo loaders
// (base RTTI clBaseDemoLoader, vtable 0x009BC42C).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Shared prefix proven by the lifts: +0x04 state dword, +0x08 scene pointer.
// The concrete loaders install their own vtables (0x009BC35C game,
// 0x009BC3E4 play) and reuse the base vtable 0x009BC42C in their destructors.
// ---------------------------------------------------------------------------
#pragma once

#include "clBaseDemoLoader.h"

namespace mkdx {

extern void *g_demoSceneRoot;          // 0x00EC29CC  "game state" singleton
extern void *g_demoLoaderObjectA;       // 0x00EAF4CC
extern void *g_demoLoaderObjectB;       // 0x00EAF4D0
extern int32_t g_menuExitCounter;      // 0x00EB8FE0
extern uint32_t g_spriteInitFlag;       // 0x00EC3858
extern void *g_spriteInitOwner;         // 0x00EC3860
extern void *g_demoLoaderOwner;         // 0x00EAEEB4
extern void *g_testModeMenuOwner;       // 0x00EAD0C8
extern void *g_loaderOwnerA;            // 0x00EAEEB0
extern void *g_playLoaderOwner;         // 0x00EAEEB4
extern void *g_loaderOwnerB;            // 0x00EAEE9C
extern void *g_demoSlotTable[];         // 0x00A91AFC  state -> handler
extern void *g_loaderOwnerC;            // 0x00EAEE68
extern void *g_loaderOwnerD;            // 0x00EAEE84
extern void *g_demoArrayOwner;          // 0x00EAD0C0

// The scene object held at loader+0x08 (shape only; the type is not
// established by RTTI in this chunk).
struct DemoLoaderScene {
    int32_t field00;                   // +0x00
    uint8_t pad04[0x18];              // +0x04
    void *field1C;                    // +0x1C
    int32_t field20;                  // +0x20
    int32_t field24;                  // +0x24
    uint8_t pad28[0x18];              // +0x28
    int32_t field40;                  // +0x40
    int32_t field44;                  // +0x44
};

class clAttractGameDemoLoader : public clBaseDemoLoader {
public:
    virtual ~clAttractGameDemoLoader();  // slot 0 (guest deleting dtor 0x00619DD0)
    clAttractGameDemoLoader *Release(bool deleteThis); // 0x00619DD0
    void Activate();                   // 0x00619E80
    bool Slot2();                      // 0x00619EB0
    bool Slot4();                      // 0x00619F80
    void Slot9();                      // 0x0061A100
    bool Slot3();                      // 0x00619EF0
    bool Slot14(float value);          // 0x0061A1B0
    bool Slot11(uint32_t arg);          // 0x0061A150
    bool Slot12(float value);          // 0x0061A160
    bool IsState3();                   // 0x0061A610
    bool IsState5();                   // 0x0061A620
};

class clAttractPlayDemoLoader : public clBaseDemoLoader {
public:
    virtual ~clAttractPlayDemoLoader();  // slot 0 (guest deleting dtor 0x0061A240)
    clAttractPlayDemoLoader *Release(bool deleteThis); // 0x0061A240
    int32_t Slot7();                   // 0x0061A230
    bool Slot2();                      // 0x0061A360
    bool Slot3();                      // 0x0061A380
    bool Slot12(uint32_t arg);         // 0x0061A540
    bool Slot14(uint32_t arg);         // 0x0061A580
    void InitOwners();                 // 0x0061A4A0
    void Slot4();                      // 0x0061A2D0
    bool Slot4Start();                 // 0x0061A3F0
    void Helper61B5A0();               // 0x0061B5A0
    void Helper690830();               // 0x00690830

    uint8_t pad0C[0xC20];           // +0x0C
    int32_t fieldC2C;                  // +0xC2C
};

// 0x006908E0 - clears `value` from two parallel arrays at +0x00 and +0x614
// (0x185 entries each).
void ClearDemoArray(void *array, uint32_t value);

// 0x006055F0 - creates the demo scene root [0xEC29CC] on first use (0x48-byte
// block through 0x0060CA10). SEH frame in the guest; modelled without it.
void InitDemoSceneRoot();
void *ConstructDemoSceneRoot(void *block);  // 0x0060CA10

} // namespace mkdx
