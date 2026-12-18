// ---------------------------------------------------------------------------
// SpriteDrawer.h - sprite batch drawer.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// RTTI SpriteDrawer, vtable 0x00A14B54, base Drawer. Layout from the type
// corpus (CONFIRMED mkdx_sprite_drawer).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/ui/externals.h"
#include "mkdx/ui/model.h"

namespace mkdx {
namespace ui {

// Sprite batch object owned by the drawer (dereferenced for the flush call).
struct SpritePack {
    uint32_t sprite_batch;         // +0x00
};

class SpriteDrawer {
public:
    SpriteDrawer();                            // 0x0088EDE0
    uint32_t Flush(uint32_t arg);               // 0x0088EB90
    uint32_t VectorDeletingDtor(uint32_t flags); // 0x0088ED70

    uint32_t *vtable;              // +0x00
    SpritePack *p_sprite_pack;     // +0x04
    uint32_t index_begin;          // +0x08
    uint32_t index_count;          // +0x0C
};

extern int32_t g_liveBlockCount;   // 0x00EAF02C

// Vector destroy-and-free helper shared by the container destructors.
void sub_008C69E3(void *begin, uint32_t elemSize, uint32_t count,
                  void (*dtor)(void *));       // 0x008C69E3
// Destroys one 0x10-byte sprite element (address taken at 0x0088ED83).
void sub_0088EDF0(void *element);              // 0x0088EDF0
// Flushes one instanced sprite chunk (receiver in ECX = the sprite pack).
uint32_t sub_008885D0(SpritePack *pack, uint32_t batch, uint32_t arg,
                      uint32_t begin, uint32_t count); // 0x008885D0

} // namespace ui
} // namespace mkdx
