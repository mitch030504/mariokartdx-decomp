// ---------------------------------------------------------------------------
// thunk.h - reconstructed runtime sources, group "thunk"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 14 functions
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

// Guest globals referenced by this group (image addresses).
extern uint32_t g_009433FC; // 0x009433FC
extern uint32_t g_00943400; // 0x00943400
extern uint32_t g_00943408; // 0x00943408
extern uint32_t g_0094340C; // 0x0094340C
extern uint32_t g_00943410; // 0x00943410
extern uint32_t g_00943414; // 0x00943414
extern uint32_t g_00943418; // 0x00943418
extern uint32_t g_00943424; // 0x00943424
extern uint32_t g_00943428; // 0x00943428
extern uint32_t g_0094342C; // 0x0094342C
extern uint32_t g_0094345C; // 0x0094345C
extern uint32_t g_00943534; // 0x00943534
extern uint32_t g_0098BCDC; // 0x0098BCDC
extern uint32_t g_00992658; // 0x00992658
extern uint32_t g_0099A790; // 0x0099A790
extern uint32_t g_00A17D20; // 0x00A17D20
extern uint32_t g_00A17D28; // 0x00A17D28

// Reconstructed functions.
uint32_t sub_004BFE10(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4);
uint32_t cos_table_refresh_00641570(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
inline constexpr auto &thunk_except_handler3_008F1A18 = _except_handler3; // 0x008F1A18 tail alias
inline constexpr auto &thunk_cifmod_008F1ACC = _CIfmod; // 0x008F1ACC tail alias
inline constexpr auto &thunk_cilog10_008F1BD0 = _CIlog10; // 0x008F1BD0 tail alias
inline constexpr auto &thunk_ciacos_008F1BD6 = _CIacos; // 0x008F1BD6 tail alias
inline constexpr auto &thunk_ciatan2_008F1BDC = _CIatan2; // 0x008F1BDC tail alias
inline constexpr auto &thunk_ciatan_008F1BE2 = _CIatan; // 0x008F1BE2 tail alias
inline constexpr auto &thunk_ciexp_008F1BE8 = _CIexp; // 0x008F1BE8 tail alias
inline constexpr auto &thunk_cisin_008F1BFA = _CIsin; // 0x008F1BFA tail alias
inline constexpr auto &thunk_cicos_008F1C00 = _CIcos; // 0x008F1C00 tail alias
inline constexpr auto &thunk_cisqrt_008F1C06 = _CIsqrt; // 0x008F1C06 tail alias
inline constexpr auto &thunk_rtdynamiccast_008F1CD2 = __RTDynamicCast; // 0x008F1CD2 tail alias
uint32_t thunk_variantclear_00942F80();

} // namespace runtime
} // namespace mkdx
