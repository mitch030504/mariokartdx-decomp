// ---------------------------------------------------------------------------
// clAbnmlRabbitEar.h - reconstructed glue sources, group "clAbnmlRabbitEar"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 8 functions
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

// Owner type in the validated type corpus: clAbnmlRabbitEar

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04
//   +0x08
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x1C
//   +0x20
//   +0x24
//   +0x28
//   +0x2C
//   +0x30  (m_reserved_30)
//   +0x34  (m_reserved_34)
//   +0x38  (m_reserved_38)
//   +0x3C  (m_effect_timer)
//   +0x40  (m_fired)
//   +0x44
//   +0x54
//   +0x58
//   +0x5C
//   +0x60
//   +0x64
//   +0x68
//   +0x6C
//   +0x70
//   +0x74
//   +0x78
//   +0x7C
//   +0x98
//   +0x9C
//   +0xAC
//   +0xB0
//   +0xB4
//   +0xB8
//   +0xBC
//   +0xC0
//   +0xC4
//   +0xC8
//   +0xCC
//   +0xD0
//   +0xD4
//   +0xD8
//   +0xDC
//   +0xE4
//   +0xE8
//   +0xEC
//   +0xF0
//   +0xF4
//   +0xF8
//   +0x108
//   +0x124
//   +0x128
//   +0x12C
//   +0x15C
//   +0x300
//   +0x314
//   +0x318
//   +0x348
//   +0x48C
//   +0x62C
//   +0x630
//   +0x810

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00000308; // 0x00000308
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A9F294; // 0x00A9F294
extern uint32_t g_00A9F298; // 0x00A9F298
extern uint32_t g_00A9F29C; // 0x00A9F29C
extern uint32_t g_00A9F2A0; // 0x00A9F2A0
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF480; // 0x00EAF480
extern uint32_t g_00EAFF4C; // 0x00EAFF4C
extern uint32_t g_00EAFF74; // 0x00EAFF74
extern uint32_t g_00EAFF78; // 0x00EAFF78
extern uint32_t g_00EC2A34; // 0x00EC2A34

// Reconstructed functions.
uint32_t sub_00647F50(uint32_t in_eax, uint32_t self, uint32_t d0);
uint32_t clAbnmlRabbitEar__dtor_009BE23C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clAbnmlRabbitEar__vslot2_009BE23C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clAbnmlRabbitEar__vslot3_009BE23C(uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t clAbnmlRabbitEar__vslot12_009BE23C(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t clAbnmlRabbitEar__update(uint32_t self, uint32_t a0, uint32_t a1);
uint32_t sub_00878190(uint32_t self, uint32_t in_ebx, uint32_t a10, uint32_t a5, uint32_t a6, uint32_t a27, uint32_t a28, uint32_t a29, uint32_t a32, uint32_t a59, uint32_t a60, uint32_t a61);
uint32_t clAbnmlRabbitEar__member_00878F21(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a5, uint32_t a51);

} // namespace glue
} // namespace mkdx
