// ---------------------------------------------------------------------------
// SpriteAnimeFrameControllerNumeric.h - numeric frame controller.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layout from the type corpus (SpriteAnimeFrameControllerNumeric, vtable
// 0x00A14854, 12 slots, 0x1C bytes, base SpriteAnimeFrameController): the
// primary vtable forwards to an array of 8-byte frame entries, and the
// embedded ParameterAccessor at +0x04 (vtable 0x00A14888, 5 slots) reads the
// owner's fields through a shifted view.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/shape/SpriteAnimeFrameController.h"

namespace mkdx::shape {

// One 8-byte element of the frame array at Numeric+0x0C.
struct FrameEntry {
    SpriteAnimeFrameController *controller; // +0x00
    uint32_t field_04;                      // +0x04
};

struct SpriteAnimeFrameControllerNumeric;

// View of the ParameterAccessor subobject at Numeric+0x04: every member is the
// owner's field 4 bytes higher.
struct NumericParameterAccessor {
    uint8_t reserved_00[0x8];   // +0x00..0x08
    FrameEntry *frame_array;   // +0x08 (= Numeric+0x0C)
    uint8_t frame_count;       // +0x0C (= Numeric+0x10)
    uint8_t enabled;           // +0x0D (= Numeric+0x11)
    uint8_t reserved_0E[0x2];   // +0x0E
    int32_t parameter_value;   // +0x10 (= Numeric+0x14)
    uint8_t notify_last_frame; // +0x14 (= Numeric+0x18)

    // 0x0088BAA0: returns the accessor value.
    uint32_t getParameter();
    // 0x0088BAB0: distributes the decimal digits of `value` over the frame
    // entries (slot 2 of each) and records the digit count in enabled.
    uint32_t setParameter(int32_t value);
    // 0x0088BC60: adjustor thunk (this - 4) to the deleting destructor.
    SpriteAnimeFrameControllerNumeric *Delete(bool deleteThis);
};

struct SpriteAnimeFrameControllerNumeric : SpriteAnimeFrameController {
    void *parameter_accessor_vtable; // +0x04
    uint32_t reserved_08;            // +0x08
    FrameEntry *frame_array;         // +0x0C
    uint8_t frame_count;             // +0x10
    uint8_t enabled;                 // +0x11
    uint8_t reserved_12[0x2];         // +0x12..0x14
    int32_t parameter_value;         // +0x14
    uint8_t notify_last_frame;       // +0x18
    uint8_t reserved_19[0x3];         // +0x19..0x1C

    // 0x0088B850: vector deleting destructor (delete flag at [ebp+8]).
    SpriteAnimeFrameControllerNumeric *Delete(bool deleteThis);

    // 0x0088B990: returns (float)(enabled - 1). The catalog calls this
    // dtor_delete; the vtable slot is not established (it returns a float).
    float currentIndex();

    void Slot3(float value) override;   // 0x0088B900 forwards to every entry
    void *Slot4() override;           // 0x0088B940 forwards to entry 0
    void Slot5(float value) override;   // 0x0088B950 forwards to every entry
    float Slot6() override;            // 0x0088B9B0 forwards to entry 0
    uint32_t Slot7() override;          // 0x0088B9C0 forwards to entry 0
    uint32_t Slot8() override;          // 0x0088B9D0 AND of every entry
    uint32_t Slot9() override;          // 0x0088BA00 AND of every entry
    uint32_t Slot10() override;         // 0x0088BA30 AND of every entry
    void Slot11(float value) override;  // 0x0088BA60 forwards to every entry
};

} // namespace mkdx::shape
