// ---------------------------------------------------------------------------
// SpriteAnimePlayerTextureChange.h - player that swaps a texture per frame.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layout from the type corpus (SpriteAnimePlayerTextureChange, vtable
// 0x00A14B64, 34 slots, 0x7C bytes, base SpriteAnimePlayer): a texture source,
// an MSVC string, and an embedded ChangeTextureProducer at +0x64 with the UV
// rect at +0x6C..+0x78.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/shape/SpriteAnimePlayer.h"
#include "mkdx/shape/shape_common.h"

namespace mkdx::shape {

struct SpriteAnimePlayerTextureChange : SpriteAnimePlayer {
    void *p_texture_source;              // +0x44
    String texture_name;                 // +0x48 MSVC std::string
    uint8_t reserved_60[0x4];             // +0x60..0x64
    void *vtable_change_texture_producer; // +0x64 vptr of the embedded producer
    void *p_texture;                     // +0x68 same as +0x44
    float uv_rect_u0;                    // +0x6C
    float uv_rect_v0;                    // +0x70
    float uv_rect_u1;                    // +0x74
    float uv_rect_v1;                    // +0x78

    // 0x0088FE50: constructor (this at [ebp+8], args at +0xC/+0x10/+0x14,
    // hidden owner in EDI; ret 0x10).
    SpriteAnimePlayerTextureChange(void *arg1, void *arg2, const char *textureName);
    // 0x0088FFF0: vector deleting destructor.
    SpriteAnimePlayerTextureChange *Delete(bool deleteThis);
    // 0x00890050: slot 32 - queries the texture source.
    void Slot32(uint32_t unused);
    // 0x00890070: slot 33 - returns the embedded producer address.
    void *Slot33(uint32_t unused);
    // 0x00890080: adjustor thunk (this - 0x14) to the deleting destructor.
    SpriteAnimePlayerTextureChange *DeleteFrameProducer(bool deleteThis);
};

// UV rect out-parameter used by the texture-source query (5 dwords).
struct UvRect {
    int32_t field_00; // +0x00
    float u0;         // +0x04
    float v0;         // +0x08
    float u1;         // +0x0C
    float v1;         // +0x10
};

// Minimal view of the texture-source object at +0x44: slots 7 and 9 of its
// vtable (0x1C and 0x24). Only the slots used by this unit are declared; the
// guest slot offset is in each comment.
class TextureSource {
public:
    virtual ~TextureSource();
    virtual uint32_t Slot7(uint32_t id, UvRect *rect);  // guest vtable +0x1C
    virtual uint32_t Slot8();                          // guest vtable +0x20
    virtual void Slot9(const char *name);               // guest vtable +0x24
};

// Frame-source owner passed in EDI to the constructor.
struct FrameOwner {
    uint8_t *descriptor;    // +0x00 { +0x14 count; +0x20 multiplier }
    uint8_t reserved_04[0x8]; // +0x04..0x0C
    uint8_t *pairs;        // +0x0C array of 8-byte { base, count }
    uint8_t *entries;      // +0x10 array of 0x38-byte entries
    uint32_t reserved_14;  // +0x14
    uint32_t reserved_18;  // +0x18
    uint32_t field_1C;     // +0x1C addend
};

// Assigns a string through the guest std::string helper.
void std_string_assign(uint32_t length, const char *text);  // 0x00404BA0

} // namespace mkdx::shape
