// ---------------------------------------------------------------------------
// SpriteAnimePlayer.h - the sprite-animation player hierarchy.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layouts come from the 1.18.16 type corpus (docs/validation/RE/types/
// full-1141/mkdx_types.h: SpriteAnimeDrawer, SpriteAnimePlayer,
// SpriteAnimePlayerText, SpriteAnimePlayerImage, ...); the member offsets are
// CONFIRMED there. Names are shortened but keep the corpus role.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx::shape {

// ---------------------------------------------------------------------------
// SpriteAnimeDrawer - root of the sprite-animation drawer family.
// vtable 0x00A143B8. Only the frame-producer link at +0x04 is proven; the
// rest of the 0x14-byte base is reserved.
// ---------------------------------------------------------------------------
class SpriteAnimeDrawer {
public:
    virtual ~SpriteAnimeDrawer();

    void *p_frame_producer;      // +0x04 non-owning SpriteAnimeFrameProducer
    uint8_t reserved_08[0xC];    // +0x08..0x14
};

// ---------------------------------------------------------------------------
// FrameProducer - secondary subobject at SpriteAnimePlayer+0x14
// (vtable 0x00A14848 in the player; 0x00A143AC for the standalone producer).
// ---------------------------------------------------------------------------
class FrameProducer {
public:
    virtual ~FrameProducer();

    // Adjustor thunk at 0x0088E0D0: owner is this - 0x14.
    void *Delete(bool deleteThis);
};

// ---------------------------------------------------------------------------
// SpriteAnimePlayer - abstract player (vtable 0x00A147BC, 34 slots; slots
// 32/33 are purecall). Base SpriteAnimeDrawer.
// ---------------------------------------------------------------------------
class SpriteAnimePlayer : public SpriteAnimeDrawer {
public:
    virtual ~SpriteAnimePlayer();                    // 0x0088A1D0

    void *vtable_frame_producer; // +0x14 second vtable (FrameProducer subobject)
    void *p_anim_source;         // +0x18 non-owning animation frame-source entry
    void *p_frame_producer_owner; // +0x1C dereferenced as [[+0x1C]]+0x8 / +0xC
    void *p_frame_array;         // +0x20 operator new(count*0x2C)
    void *p_current_frame;       // +0x24 zero-initialised only
    void *p_ref_data;            // +0x28 smart-pointer pair with +0x2C
    void *p_ref_ctrl;            // +0x2C
    void *p_shared_data;         // +0x30
    void *p_shared_ctrl;         // +0x34
    uint32_t frame_data_offset;  // +0x38
    float current_frame_time;    // +0x3C advanced and clamped by vslot9
    uint8_t frame_changed;       // +0x40 draw gate
    uint8_t prev_frame_changed;  // +0x41 previous-frame snapshot
    uint8_t reserved_42[0x2];    // +0x42..0x44
};

// ---------------------------------------------------------------------------
// ParameterAccessor - interface subobject embedded at player+0x44
// (base vtable 0x00A1440C; the player-derived classes install their own).
// ---------------------------------------------------------------------------
class ParameterAccessor {
public:
    virtual ~ParameterAccessor();

    uint8_t reserved_04[0x4];    // +0x04
    int32_t value;              // +0x08 the accessor's 32-bit value

    // 0x0088E000: stores the argument and reports success.
    uint32_t setValue(int32_t v);
    // Adjustor thunk at 0x0088E0C0: owner is this - 0x44.
    void *Delete(bool deleteThis);
};

} // namespace mkdx::shape
