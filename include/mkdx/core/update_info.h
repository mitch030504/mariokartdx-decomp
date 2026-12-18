// ---------------------------------------------------------------------------
// update_info.h - UpdateInfo draw-node list object (vtable 0x009B41E8).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class UpdateInfoObject {
public:
    void InitVtable();             // 0x004BF2D0 (object in ECX)
    void *Release(bool deleting);  // 0x004BF410 (object in ECX)
    void *vtable;                  // +0x00
    u8 nodes04[4];                 // +0x04  draw-node list head
};

// 0x004C1F70 - clVfx draw-node release (repo symbol map).
void ClVfxFreeDrawNodes(void *node);

} // namespace mkdx
