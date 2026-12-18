// ---------------------------------------------------------------------------
// memory_stream.h - reconstructed glue sources, group "memory_stream"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 9 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/glue/externals.h"
#include "mkdx/glue/model.h"

namespace mkdx {
namespace glue {

// Owner type in the validated type corpus: ml::memory_stream

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (buffer_begin)
//   +0x08  (buffer_end)
//   +0x0C  (buffer_capacity_end)
//   +0x14
//   +0xFFFFFFF0
//   +0xFFFFFFF4

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943314; // 0x00943314
extern uint32_t g_00943370; // 0x00943370
extern uint32_t g_00943378; // 0x00943378
extern uint32_t g_0094337C; // 0x0094337C
extern uint32_t g_0094347C; // 0x0094347C
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434F4; // 0x009434F4
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C

// Reconstructed functions.
uint32_t helper_memory_stream_0089A230(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6, uint32_t a3);
uint32_t memory_stream__dtor_00A17668(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_008B2820(uint32_t self, uint32_t in_esi);
uint32_t memory_stream__vslot2_00A17668(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t memory_stream__dtor_delete_00A17668(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t memory_stream__vslot4_00A17668(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t memory_stream__vslot3_00A17668(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t memory_stream__vslot6_00A17668(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t memory_stream__vslot5_00A17668(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);

} // namespace glue
} // namespace mkdx
