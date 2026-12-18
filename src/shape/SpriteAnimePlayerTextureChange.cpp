// ---------------------------------------------------------------------------
// SpriteAnimePlayerTextureChange.cpp - player that swaps a texture per frame.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The constructor walks the frame-source descriptor of the owner passed in
// EDI, asks the texture source for the UV rect of every frame id it resolves
// and keeps the last successful rect. The x87 value threaded through that loop
// is always 0.0 (verified with tools/x87trace.py: the only pushes are the
// initial fldz and the fldz at the end of each iteration).
// ---------------------------------------------------------------------------
#include "mkdx/shape/SpriteAnimePlayerTextureChange.h"
namespace mkdx::shape {
// ===========================================================================
// Construction
// ===========================================================================
// @lift 0088FE50
// @this none  (this is [ebp+8]; args at [ebp+0xC]/[ebp+0x10]/[ebp+0x14]; hidden owner in EDI; ret 0x10)
// @class SpriteAnimePlayerTextureChange
// @branches 10
// @indirect 1
// @delegatedCalls 0x0088A0A0 (the base SpriteAnimePlayer constructor)
// The SEH frame is compiler-generated and omitted.
SpriteAnimePlayerTextureChange::SpriteAnimePlayerTextureChange(
    void *frameOwner, void *arg2, const char *textureName)
{
    // base SpriteAnimePlayer ctor 0x0088A0A0 (implicit; hidden edx argument)
    p_texture_source = arg2;
    // vtables 0x00A14B64 (+0x00) and 0x00A14BF0 (+0x14) are implicit.
    texture_name.size = 0;
    texture_name.capacity = 0xF;
    texture_name.buffer[0] = 0;

    uint32_t length = 0;
    while (textureName[length] != 0)              // the guest strlen loop
        ++length;
    std_string_assign(length, textureName);       // 0x00404BA0, ecx = &string

    uv_rect_u0 = 0.0f;                            // fldz stores
    uv_rect_v0 = 0.0f;
    vtable_change_texture_producer = reinterpret_cast<void *>(0x00A14BFC);
    p_texture = arg2;
    uv_rect_u1 = 1.0f;
    uv_rect_v1 = 1.0f;

    // Frame-source walk over the owner passed in EDI.
    FrameOwner *owner = static_cast<FrameOwner *>(frameOwner);
    TextureSource *source = static_cast<TextureSource *>(p_texture_source);
    uint32_t count = *reinterpret_cast<uint32_t *>(owner->descriptor + 0x14);
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t base = *reinterpret_cast<uint32_t *>(owner->pairs + i * 8);
        uint32_t n = *reinterpret_cast<uint32_t *>(owner->pairs + i * 8 + 4);
        for (uint32_t k = 0; k < n; ++k) {
            uint8_t *entry = owner->entries + (base + k) * 0x38;
            uint32_t type = *reinterpret_cast<uint32_t *>(entry);
            uint32_t id = 0;
            if (type - 2 <= 1 && owner->field_1C != 0) {
                float value = *reinterpret_cast<float *>(entry + 4);
                uint32_t multiplier =
                    *reinterpret_cast<uint32_t *>(owner->descriptor + 0x20);
                id = multiplier * static_cast<uint32_t>(value) + owner->field_1C;
            }
            UvRect rect;
            rect.field_00 = 0;
            // The x87 value stored into all four floats is always 0.0 here.
            rect.u0 = 0.0f;
            rect.v0 = 0.0f;
            rect.u1 = 0.0f;
            rect.v1 = 0.0f;
            if (id != 0) {
                if (source->Slot7(id, &rect) != 0) {
                    uv_rect_u0 = rect.u0;
                    uv_rect_v0 = rect.v0;
                    uv_rect_u1 = rect.u1;
                    uv_rect_v1 = rect.v1;
                }
            }
        }
    }
}
// ===========================================================================
// Destruction
// ===========================================================================
// @lift 0088FFF0
// @this esi   (this arrives in ECX; delete flag at [ebp+8]; ret 4)
// @class SpriteAnimePlayerTextureChange
// @branches 2
// @indirect 2
// @delegated 0x58,0x5C (string size and capacity inside texture_name at 0x48)
// @delegatedCalls 0x0088A1D0 (base SpriteAnimePlayer destructor)
SpriteAnimePlayerTextureChange *SpriteAnimePlayerTextureChange::Delete(bool deleteThis)
{
    vtable_change_texture_producer = reinterpret_cast<void *>(0x00A1498C);
    if (texture_name.capacity >= 0x10) {
        --g_liveBlockCount;
        g_freeFunction(texture_name.buffer);
    }
    texture_name.size = 0;
    texture_name.capacity = 0xF;
    texture_name.buffer[0] = 0;
    // base SpriteAnimePlayer destructor 0x0088A1D0 (implicit in C++)
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_freeFunction(this);
    }
    return this;
}
// ===========================================================================
// Slots
// ===========================================================================
// @lift 00890050
// @this ecx   (slot 32; one stack argument; ret 8)
// @class SpriteAnimePlayerTextureChange
// @branches 1
// @indirect 1
// @delegated 0x5C (string capacity inside texture_name at 0x48)
// @extra 0x48 (the string base is reached through lea)
void SpriteAnimePlayerTextureChange::Slot32(uint32_t unused)
{
    (void)unused;
    const char *name = texture_name.capacity >= 0x10
                           ? *reinterpret_cast<const char **>(&texture_name.buffer)
                           : texture_name.buffer;
    TextureSource *source = static_cast<TextureSource *>(p_texture_source);
    source->Slot9(name);
}
// @lift 00890070
// @this ecx   (slot 33; no stack argument read; ret 8)
// @class SpriteAnimePlayerTextureChange
// @branches 0
// @indirect 0
// @extra 0x64 (reached through lea)
void *SpriteAnimePlayerTextureChange::Slot33(uint32_t unused)
{
    (void)unused;
    return &vtable_change_texture_producer;
}
// @lift 00890080
// @this ecx   (adjustor thunk: this is the FrameProducer at player+0x14)
// @class SpriteAnimePlayerTextureChange
// @branches 0
// @indirect 0
// @delegatedCalls 0x0088FFF0 (tail jump to the deleting destructor)
SpriteAnimePlayerTextureChange *SpriteAnimePlayerTextureChange::DeleteFrameProducer(bool deleteThis)
{
    SpriteAnimePlayerTextureChange *owner =
        reinterpret_cast<SpriteAnimePlayerTextureChange *>(
            reinterpret_cast<uint8_t *>(this) - 0x14);
    return owner->Delete(deleteThis);
}
}
