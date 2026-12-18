// ---------------------------------------------------------------------------
// MenuAnimationBase.h - clMenuAnimationBase, the shared prefix of every menu
// animation object, plus the sprite parameter map it embeds.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layout from the type corpus (CONFIRMED entries in
// docs/validation/RE/types/full-1141/mkdx_types.h):
//   clMenuAnimationBase - RTTI clMenuAnimationBase, vtable 0x009DAB14,
//   5 slots, size 0x8C.
//   sprite_anime_parameter_map_local - 0x78-byte parameter map.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/ui/externals.h"
#include "mkdx/ui/model.h"

namespace mkdx {
namespace ui {

// MSVC std::map-owning sprite parameter map (corpus:
// sprite_anime_parameter_map_local, 0x78 bytes). Only the flag byte read by
// clBlockSelectAnimation is named here; the rest is the corpus layout.
struct SpriteAnimeParameterMapLocal {
    uint8_t _reserved_00[0x58];      // +0x00..0x58
    uint32_t *embedded_vtable;      // +0x58  map's own vtable subobject
    uint32_t embedded_map_less;     // +0x5C
    void *embedded_map_head;       // +0x60
    uint32_t embedded_map_size;    // +0x64
    uint8_t _reserved_68[4];         // +0x68..0x6C
    uint32_t state_6c;              // +0x6C
    uint32_t state_70;              // +0x70
    uint8_t flag_74;                // +0x74  set when a parameter changes
    uint8_t _reserved_75[3];         // +0x75..0x78
};

// Abstract menu-animation base (vtable slot 0 is a pure `ret` stub in the
// guest, so no allocation site exists).
class clMenuAnimationBase {
public:
    virtual ~clMenuAnimationBase();                  // slot 0

    uint32_t *vtable;                                // +0x00
    float m_time;                                    // +0x04  animation clock
    uint8_t m_advance_time;                           // +0x08  gate: add dt
    uint8_t _reserved_09[3];                          // +0x09..0x0C
    SpriteAnimeParameterMapLocal m_local_param_map;   // +0x0C  embedded map
    SpriteAnimeParameterMapLocal *m_param_map;        // +0x84  shared map
    void *m_param_map_ctrl;                          // +0x88  control block
};

// Shared-owner release helpers used by the animation destructors.
void ReleaseSharedPtr(void *sharedPtr);              // 0x0060D900
void ReleaseAnimationResource(void *resourcePtr);    // 0x00606C50
// Destroys the embedded parameter map at the given address.
void DestroyParameterMapLocal(SpriteAnimeParameterMapLocal *map); // 0x00402CD0

} // namespace ui
} // namespace mkdx
