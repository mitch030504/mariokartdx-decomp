// ---------------------------------------------------------------------------
// asset_cont2.h - continuation of the `asset` group.
//
// asset.h (batch) already declares the boot-record views and the pac helpers.
// This continuation holds the small leaf functions reconstructed here; the
// big loaders are listed in REPORT.md as not reached.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/asset.h"

namespace mkdx {

// 0x007A0520 - kart-colour list lookup: key in EDI, index in ESI. With a zero
// key it returns index+0x16 (or 0 for index 0) without touching the table;
// otherwise it fills a 0x30-byte table through 0x00433F80 (asset file load),
// returns table entry (key + index*6) from the block at table+0x30, and
// releases the table with 0x008494D0.
void *KartColorListLookup(u32 key, u32 index);

// 0x0071F1B0 - builds four std::string keys from the literals at 0x009EE7F8
// (len 0x13), 0x009B0C88 (len 0xA), 0x009EE80C (len 0x16) and 0x009B0C88
// (len 0xA), forwards each pair to 0x00850B00 and tears them down. Object in
// ECX.
void AssetKeyPairInit(u32 self);

// Callees of the two functions above (no symbol-map entry; names from the
// call shape).
void AssetKeyInit(u32 self);                      // 0x0071F060
void AssetKeyFlush(u32 self);                     // 0x0071FCA0
void FileOpenPair(GuestString *a, GuestString *b);  // 0x00850B00

} // namespace mkdx
