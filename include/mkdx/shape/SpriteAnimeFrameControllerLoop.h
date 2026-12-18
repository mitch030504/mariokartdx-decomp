// ---------------------------------------------------------------------------
// SpriteAnimeFrameControllerLoop.h - looping frame controller.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layout from the type corpus (SpriteAnimeFrameControllerLoop, vtable
// 0x00A145A0, 12 slots, 0x1C bytes, base SpriteAnimeFrameController).
// Method names are descriptive (LIKELY); the slot number from the catalog is
// kept in each comment.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/shape/SpriteAnimeFrameController.h"

namespace mkdx::shape {

struct SpriteAnimeFrameControllerLoop : SpriteAnimeFrameController {
    int32_t frame_count;         // +0x04 frame index/count
    float current_frame;         // +0x08
    float frame_speed;           // +0x0C
    float loop_start_frame;      // +0x10
    float loop_end_frame;        // +0x14
    uint8_t state;               // +0x18 state machine 0..6
    uint8_t loop_enabled;        // +0x19 gates the state advance
    uint8_t reserved_1A[0x2];    // +0x1A..0x1C

    // 0x0088FB50, vslot5: stores the argument as the current frame.
    void setCurrentFrame(float frame);
    // 0x0088FB80, vslot8: starts playback (state 1).
    uint32_t beginPlayback();
    // 0x0088FBA0, vslot9: ends playback (state 3).
    uint32_t endPlayback();
    // 0x0088FBC0, vslot10: resets playback (state 4, frame 0).
    uint32_t resetPlayback();
    // 0x0088FBD0, vslot7: polls the frame source and advances the state.
    uint32_t pollState();
    // 0x0088FC10, vslot11: integrates the frame delta (x87).
    void advanceFrame(float delta);
    // Shared wrap path of the state-1/state-2 branches.
    void wrapFrame(float cur);
};

} // namespace mkdx::shape
