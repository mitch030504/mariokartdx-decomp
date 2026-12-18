// ---------------------------------------------------------------------------
// Common.h - process-wide globals shared by the shape subsystem
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Addresses are guest VAs. Every declaration carries the address in its
// trailing comment so tools/selfcheck.py can map name -> guest address.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// Live heap-block counter maintained by the CRT allocation wrappers: every
// scalar deleting destructor that frees its object decrements it first
// (e.g. 0x00882ED6, 0x00855D96, 0x0075502A in the pilot).
extern int32_t g_liveBlockCount;                 // 0x00EAF02C

// The process free routine installed at runtime and called indirectly by
// every scalar deleting destructor (`call dword ptr [0x943480]`).
extern void (*g_memoryFree)(void *block);         // 0x00943480

} // namespace mkdx
