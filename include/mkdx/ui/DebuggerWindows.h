// ---------------------------------------------------------------------------
// DebuggerWindows.h - reconstructed runtime sources, group "DebuggerWindows"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 4 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/ui/externals.h"
#include "mkdx/ui/model.h"

namespace mkdx {
namespace ui {

// Guest globals referenced by this group (image addresses).
extern uint32_t g_009430D8; // 0x009430D8
extern uint32_t g_009430DC; // 0x009430DC
extern uint32_t g_00943144; // 0x00943144
extern uint32_t g_00EC5104; // 0x00EC5104
extern uint32_t g_00EC5108; // 0x00EC5108
extern uint32_t g_00EC51DC; // 0x00EC51DC

// Reconstructed functions.
uint32_t sub_00866DF0();
inline constexpr auto &DebuggerWindows__vslot5_00A13ADC = IsDebuggerPresent; // 0x008734A0 tail alias
inline constexpr auto &DebuggerWindows__vslot7_00A13ADC = OutputDebugStringA; // 0x008734B0 tail alias
inline constexpr auto &DebuggerWindows__vslot6_00A13ADC = OutputDebugStringW; // 0x008734D0 tail alias

} // namespace ui
} // namespace mkdx
