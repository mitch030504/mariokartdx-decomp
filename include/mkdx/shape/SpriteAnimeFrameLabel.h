// ---------------------------------------------------------------------------
// SpriteAnimeFrameLabel.h - frame-label sequence controller.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layout from the type corpus (SpriteAnimeFrameControllerFrameLabel, vtable
// 0x00A14AD4, 12 slots, 0x3C bytes, base SpriteAnimeFrameController +
// ParameterAccessor subobject at +0x04). The frame data at +0x0C is an array
// of 12-byte records { type; value; length }.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/shape/SpriteAnimeFrameController.h"

namespace mkdx::shape {

// 12-byte frame record. `type` selects the branch of the Slot11 state machine;
// the code also reads the neighbouring records' `value` (+0x10 is the next
// record's value, -8 the previous record's).
struct FrameRecord {
    uint32_t type;   // +0x00
    float value;     // +0x04
    float length;    // +0x08
};

struct SpriteAnimeFrameControllerFrameLabel;

// View of the ParameterAccessor subobject at FrameLabel+0x04 (vtable
// 0x00A14B08): every member is the owner's field 4 bytes higher.
struct FrameLabelAccessor {
    uint8_t reserved_00[0xC];   // +0x00..0x0C
    float current_frame;       // +0x0C (= owner+0x10)
    uint8_t reserved_10[0x4];   // +0x10..0x14
    FrameRecord *frames_begin; // +0x14 (= owner+0x18)
    uint8_t reserved_18[0xC];   // +0x18..0x24
    uint32_t current_index;    // +0x24 (= owner+0x28)
    uint32_t next_index;       // +0x28 (= owner+0x2C)
    uint8_t reserved_2C[0x8];   // +0x2C..0x34
    uint16_t state_word;       // +0x34 (= owner+0x38, word 0x0105 written)

    // 0x0088E7B0 (accessor vtable slot 3): clamps the argument to
    // currentIndex+1, selects the frame record and stores its value; sets the
    // state word to 0x0105.
    uint32_t Slot3(int32_t index);
    // 0x0088E7E0: adjustor thunk (this - 4) to the owner's deleting destructor.
    SpriteAnimeFrameControllerFrameLabel *Delete(bool deleteThis);
};

struct SpriteAnimeFrameControllerFrameLabel : SpriteAnimeFrameController {
    void *parameter_accessor_vtable; // +0x04
    uint32_t reserved_08;            // +0x08
    FrameRecord *frame_data;         // +0x0C
    float current_frame;             // +0x10
    float frame_step;                // +0x14
    FrameRecord *frames_begin;       // +0x18
    FrameRecord *frames_end;         // +0x1C
    FrameRecord *frames_capacity;    // +0x20
    uint32_t max_frame_index;        // +0x24
    uint32_t current_index;          // +0x28
    uint32_t next_index;             // +0x2C
    int32_t repeat_count;            // +0x30
    int32_t end_index;               // +0x34 low word written as 0x0105
    uint8_t state;                   // +0x38
    uint8_t freeze;                  // +0x39
    uint8_t reserved_3A;             // +0x3A
    uint8_t reserved_3B;             // +0x3B

    // 0x0088E440: vector deleting destructor (delete flag at [ebp+8]).
    SpriteAnimeFrameControllerFrameLabel *Delete(bool deleteThis);

    void Slot3(float delta);      // 0x0088E4B0
    void *Slot4();                // 0x0088E4E0
    uint32_t Slot7();             // 0x0088E4F0
    uint32_t Slot8();             // 0x0088E510
    uint32_t Slot9();             // 0x0088E550
    uint32_t Slot10();            // 0x0088E590
    void Slot11(float delta);     // 0x0088E5B0 (state machine)
    // Shared tail of the state machine (guest labels 0x0088E69A/0x0088E60E).
    void finishTransition();
};

} // namespace mkdx::shape
