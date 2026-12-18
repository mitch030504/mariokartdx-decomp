// ---------------------------------------------------------------------------
// SpriteLayer.h - sprite layer node.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// RTTI bm3::obj::layer::SpriteLayer, vtable 0x00A16894, base
// bm3::obj::control::Base<...>, with a NodeUpdaterInterface subobject at
// +0xF8 (corpus CONFIRMED). Only the fields touched by this group are named.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/ui/externals.h"
#include "mkdx/ui/model.h"

namespace mkdx {
namespace ui {

// Pure interface embedded at +0xF8 (RTTI vtable 0x00A164F8 at +0x00 of it).
struct NodeUpdaterInterface {
    uint32_t *vtable;              // +0x00
};

class SpriteLayer {
public:
    NodeUpdaterInterface *GetNodeUpdaterInterface(); // 0x0089DD30
    uint32_t DeletingDtor(uint32_t flags);            // 0x0089FE10

    uint32_t *vtable;              // +0x00
    void *field04;                 // +0x04  updater source released in the dtor
    uint32_t field08;              // +0x08  cleared with field04
    uint8_t _reserved0C[0xEC];      // +0x0C..0xF8
    NodeUpdaterInterface node_updater; // +0xF8
};

extern int32_t g_liveBlockCount;   // 0x00EAF02C

void sub_008A3140(void *object);    // 0x008A3140
// Destructor reached by the thunk at 0x008A3DE0.
uint32_t sub_0089FE10(SpriteLayer *self, uint32_t flags); // 0x0089FE10

} // namespace ui
} // namespace mkdx
