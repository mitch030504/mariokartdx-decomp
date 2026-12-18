// ---------------------------------------------------------------------------
// clDataDistributeContoller.h - reconstructed glue sources, group "clDataDistributeContoller"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 17 functions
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

// Owner type in the validated type corpus: clDataDistributeContoller

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x01
//   +0x02
//   +0x03
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x15
//   +0x1C  (path_buffer)
//   +0x20
//   +0x2C
//   +0x30
//   +0x828
//   +0x840
//   +0x848
//   +0x850
//   +0x888
//   +0x88C
//   +0x890
//   +0x894
//   +0x898
//   +0x899
//   +0x89C
//   +0xD54
//   +0xEAEEE0
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943180; // 0x00943180
extern uint32_t g_009431C0; // 0x009431C0
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434F8; // 0x009434F8
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A7AF18; // 0x00A7AF18
extern uint32_t g_00EAEE58; // 0x00EAEE58
extern uint32_t g_00EAEED0; // 0x00EAEED0
extern uint32_t g_00EAEED4; // 0x00EAEED4
extern uint32_t g_00EAEED6; // 0x00EAEED6
extern uint32_t g_00EAEEE0; // 0x00EAEEE0
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC3730; // 0x00EC3730
extern uint32_t g_00EC373C; // 0x00EC373C
extern uint32_t g_00EC3740; // 0x00EC3740
extern uint32_t g_00EC3750; // 0x00EC3750

// Reconstructed functions.
uint32_t clDataDistributeContoller__vslot6_009ED7D8(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_006FB9F0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t clDataDistributeContoller__member_006FBA40(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t clDataDistributeContoller__member_006FBAF0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t alias_of_operator_new_006FBD10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t helper_clDataDistributeContoller_006FBE10(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t sub_006FBF00(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t helper_clDataDistributeContoller_006FBFE0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clDataDistributeContoller__dtor_009ED7D8(uint32_t self, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_006FC230(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1);
uint32_t sub_006FC380(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t clDataDistributeContoller__vslot2_009ED7D8(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t clDataDistributeContoller__member_006FC740(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t clDataDistributeContoller__member_0074AC60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0);
uint32_t clDataDistributeContoller__member_007C1D90(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_00804950(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t sub_00854F70(uint32_t in_eax, uint32_t self, uint32_t d0);

} // namespace glue
} // namespace mkdx
