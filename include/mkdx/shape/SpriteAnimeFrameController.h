// ---------------------------------------------------------------------------
// SpriteAnimeFrameController.h - base of the sprite frame controllers.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The base holds only the vtable pointer (4 bytes). Slots are named by their
// vtable index because the individual roles are not proven; the slot number
// is the one the catalog and the type corpus use (vtable+0x04 = slot 1).
// Signatures are the union of what the call sites in this batch require.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx::shape {

class SpriteAnimeFrameController {
public:
    virtual ~SpriteAnimeFrameController();   // slot 0
    virtual float Slot1();                   // +0x04
    virtual void Slot2(uint32_t arg);        // +0x08
    virtual void Slot3(float value);          // +0x0C
    virtual void *Slot4();                  // +0x10
    virtual void Slot5(float value);          // +0x14
    virtual float Slot6();                  // +0x18
    virtual uint32_t Slot7();                // +0x1C
    virtual uint32_t Slot8();                // +0x20
    virtual uint32_t Slot9();                // +0x24
    virtual uint32_t Slot10();               // +0x28
    virtual void Slot11(float value);        // +0x2C
};

} // namespace mkdx::shape
