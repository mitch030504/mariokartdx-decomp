// ---------------------------------------------------------------------------
// SpriteAnimeParameter.h
// Target: MK_AGP3_FINAL.exe v1.18.16. Method: pilot/METHOD.md.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// RTTI class SpriteAnimeParameter, vtable 0x00A14474 (19 slots, 4 bytes each,
// docs/plans/re/rtti-map.json). The class has no data members proven by the
// lifts of this batch: every access goes through the vptr at +0x00.
//
// Slots are named by index only. The two packing functions call four
// consecutive slots each and combine the results into one 32-bit value; the
// individual slot roles are not established.
class SpriteAnimeParameter {
public:
    virtual ~SpriteAnimeParameter();                     // vtable 0x00A14474
    SpriteAnimeParameter *Release(bool deleteThis);       // 0x008834A0

    virtual int32_t Slot8();                             // vtable +0x20
    virtual int32_t Slot9();                             // vtable +0x24
    virtual int32_t Slot10();                            // vtable +0x28
    virtual int32_t Slot11();                            // vtable +0x2C
    virtual int32_t Slot13();                            // vtable +0x34
    virtual int32_t Slot14();                            // vtable +0x38
    virtual int32_t Slot15();                            // vtable +0x3C
    virtual int32_t Slot16();                            // vtable +0x40

    uint32_t PackSlots8To11();                            // 0x008833C0
    uint32_t PackSlots13To16();                           // 0x00883430
};

extern void *g_vtable_SpriteAnimeParameter;               // 0x00A14474

} // namespace mkdx
