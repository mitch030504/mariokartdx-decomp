// ---------------------------------------------------------------------------
// clCloneRuleAnimation.h - clone-rule screen animation.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// RTTI clCloneRuleAnimation, vtable 0x009F70FC, 5 slots, base
// clMenuAnimationBase. Layout from the type corpus (CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/ui/MenuAnimationBase.h"

namespace mkdx {
namespace ui {

// Texture resource owned by the animation (corpus vtable 0x009B90FC).
struct TextureResource {
    uint32_t *vtable;                 // +0x00
};

class clCloneRuleAnimation : public clMenuAnimationBase {
public:
    uint32_t DeletingDtor(uint32_t flags);   // 0x00782420
    void CheckRuleState();                  // 0x00782650 (slot not established)
    bool IsTextureReady();                  // 0x00782690 (vslot2)

    int32_t m_step_index;              // +0x8C  step index, starts at -2
    uint8_t m_use_alt_param;           // +0x90  selects param value 4 vs 5
    uint8_t _reserved_91[3];           // +0x91..0x94
    TextureResource *m_texture_resource; // +0x94  ref-counted texture resource
    void *m_texture_resource_ctrl;    // +0x98  its control block
};

extern int32_t g_liveBlockCount;       // 0x00EAF02C

// Step driver called once the state check accepts (defined in its own group).
void sub_00782500(clCloneRuleAnimation *self); // 0x00782500

} // namespace ui
} // namespace mkdx
