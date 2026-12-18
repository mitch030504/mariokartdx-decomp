// ---------------------------------------------------------------------------
// Stripe.h - reconstructed runtime sources, group "Stripe"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 6 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/runtime/externals.h"
#include "mkdx/runtime/model.h"

namespace mkdx {
namespace runtime {

// Reconstructed functions.
uint32_t Stripe__vslot7_00A16804(uint32_t a0);
uint32_t Stripe__vslot8_00A16804(uint32_t a0);
uint32_t Stripe__vslot9_00A16804(uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t Stripe__vslot6_00A16804(uint32_t self, uint32_t in_edi);
uint32_t get_field_0089DCD0(uint32_t self);
uint32_t table_dispatch_0089DCE0(uint32_t a0, uint32_t a1, uint32_t a2);

} // namespace runtime
} // namespace mkdx
