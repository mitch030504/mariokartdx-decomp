// ---------------------------------------------------------------------------
// resource_cont2.h - continuation of the `resource` group: the asset record
// loader 0x00433E10.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/resource.h"
#include "mkdx/core/asset.h"    // ItemCategoryRecord

namespace mkdx {

// 0x00433E10 - opens the asset named `name`, loads it into the container at
// record+0x48 and, when the load succeeded and +0x44 is set, copies the loaded
// header (six dwords) to +0x2C..+0x40 and shrinks +0x48 by 0x18. Returns true
// only when the header was copied. The symbol map calls it
// `asset_map_lookup_or_open`; the asset.h forward declaration keeps that name.
// Real convention: `name` in ECX, `record` in ESI, result in AL.
bool LoadItemCategoryRecord(const char *name, ItemCategoryRecord *record);

// 0x004601E0 - container load (self in ECX, registry singleton in EDX, the
// path string passed by value on the stack). Returns the low byte of EAX.
u8 RecordContainerLoad(void *self, void *edxArg, GuestString *path);

} // namespace mkdx
