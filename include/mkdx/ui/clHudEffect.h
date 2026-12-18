// ---------------------------------------------------------------------------
// clHudEffect.h - HUD effect classes reconstructed in chunk 3.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

// RTTI clHudEffectObsessMessage, vtable 0x009DA0A4.
class clHudEffectObsessMessage {
public:
    virtual ~clHudEffectObsessMessage();  // slot 0
    virtual void Slot1();                // slot 1
    virtual void Slot2();                // slot 2 (0x006A2110)
    virtual void Slot3();

    uint8_t field08;                     // +0x08
    uint8_t pad09[0x07];                  // +0x09
    uint8_t field10;                     // +0x10
    uint8_t pad11[0x0B];                  // +0x11
    void *field1C;                       // +0x1C  object released by Slot2
};

// RTTI clHudEffectMikeMessage, vtable 0x009DA07C.
class clHudEffectMikeMessage {
public:
    virtual ~clHudEffectMikeMessage(); // 0x006A1A10
    clHudEffectMikeMessage *Release(bool deleteThis); // 0x006A19E0 (slot 0)
    bool Slot3();                      // 0x006A1B70

    uint8_t pad04[0x84];             // +0x04
    uint8_t field88;                   // +0x88
    uint8_t pad89[0x07];             // +0x89
    void *field90;                     // +0x90
};

// 0x00885CC0 - pool_commit_range (symbol map); object in ESI, count in ECX
// (custom ABI).
void PoolCommitRange(void *pool, int count);

} // namespace mkdx
