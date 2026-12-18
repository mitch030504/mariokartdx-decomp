// ---------------------------------------------------------------------------
// clAbnmlMagicBall.h - reconstructed glue sources, group "clAbnmlMagicBall"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 16 functions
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

// Owner type in the validated type corpus: clAbnmlMagicBall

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
//   +0x26
//   +0x27
//   +0x28
//   +0x2C
//   +0x30  (m_flags_30)
//   +0x34  (m_flags_34)
//   +0x38  (m_flags_38)
//   +0x3C  (m_vec_3c)
//   +0x40
//   +0x44
//   +0x48  (m_scale_48)
//   +0x4C  (m_scale_4c)
//   +0x50  (m_handle_50)
//   +0x54  (m_state_flags_54)
//   +0x58  (m_vec_58)
//   +0x5C
//   +0x60
//   +0x64  (m_vec_64)
//   +0x68
//   +0x6C
//   +0x70  (m_block_70)
//   +0x74
//   +0x78
//   +0x7C
//   +0x80
//   +0x84  (m_block_84)
//   +0x88
//   +0x8C
//   +0x90
//   +0x94
//   +0x98  (m_block_98)
//   +0x9C
//   +0xA0
//   +0xA4
//   +0xA8
//   +0xAC  (m_block_ac)
//   +0xB0
//   +0xB4
//   +0xB8
//   +0xBC
//   +0xC0  (m_vec_c0)
//   +0xC4
//   +0xC8  (m_vec_c8)
//   +0xCC
//   +0xD0
//   +0xD4  (m_vec_d4)
//   +0xD8
//   +0xD9
//   +0xDC
//   +0xE0  (m_ratio_num_e0)
//   +0xE4  (m_ratio_den_e4)
//   +0xE8  (m_value_e8)
//   +0xEC  (m_vec_ec)
//   +0xF0
//   +0xF4
//   +0xF8  (m_vec_f8)
//   +0xFC
//   +0x100
//   +0x104  (m_effect_param)
//   +0x108  (m_block_108)
//   +0x10C
//   +0x110
//   +0x114
//   +0x118
//   +0x11C  (m_block_11c)
//   +0x120
//   +0x124
//   +0x128
//   +0x12C
//   +0x130  (m_block_130)
//   +0x134
//   +0x138
//   +0x13C
//   +0x140
//   +0x144  (m_scale_144)
//   +0x148  (m_vec_148)
//   +0x14C
//   +0x150
//   +0x154  (m_timer_154)
//   +0x20C
//   +0x21B
//   +0x220
//   +0x228
//   +0x22C
//   +0x230
//   +0x234
//   +0x2AC
//   +0x348
//   +0x36C
//   +0x370
//   +0x374
//   +0x378
//   +0x37C
//   +0x380
//   +0x498
//   +0x49C
//   +0x4A0
//   +0x4A4
//   +0x4A8
//   +0x4AC
//   +0x4B0
//   +0x4B4
//   +0x4B8
//   +0x4BC
//   +0x4C0
//   +0x4C4
//   +0x4C8
//   +0x4CC
//   +0x4D0
//   +0x4D4
//   +0x5A8
//   +0x804
//   +0x808
//   +0x810
//   +0x814
//   +0x844
//   +0x860
//   +0x864
//   +0x868
//   +0x86C
//   +0x870
//   +0x874
//   +0x878
//   +0x8A4
//   +0x8E8
//   +0x8F0
//   +0x910
//   +0x914
//   +0x918
//   +0xAC4
//   +0xC04
//   +0xC3C
//   +0xC78
//   +0x4498
//   +0xFFFFFE64
//   +0xFFFFFE68
//   +0xFFFFFE6C
//   +0xFFFFFE70
//   +0xFFFFFE74
//   +0xFFFFFE78
//   +0xFFFFFE7C
//   +0xFFFFFE80
//   +0xFFFFFE84
//   +0xFFFFFE88
//   +0xFFFFFF9C
//   +0xFFFFFFA0
//   +0xFFFFFFA4
//   +0xFFFFFFA8
//   +0xFFFFFFAC
//   +0xFFFFFFB0
//   +0xFFFFFFB4
//   +0xFFFFFFB8
//   +0xFFFFFFBC
//   +0xFFFFFFC0
//   +0xFFFFFFC4
//   +0xFFFFFFC8
//   +0xFFFFFFCC
//   +0xFFFFFFD0
//   +0xFFFFFFD4
//   +0xFFFFFFD8
//   +0xFFFFFFE0
//   +0xFFFFFFE4
//   +0xFFFFFFE8
//   +0xFFFFFFEC
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943374; // 0x00943374
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434CC; // 0x009434CC
extern uint32_t g_00943658; // 0x00943658
extern uint32_t g_0094365C; // 0x0094365C
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00A5C384; // 0x00A5C384
extern uint32_t g_00A90ACC; // 0x00A90ACC
extern uint32_t g_00A90ADC; // 0x00A90ADC
extern uint32_t g_00A90AE0; // 0x00A90AE0
extern uint32_t g_00A90AE4; // 0x00A90AE4
extern uint32_t g_00EAD0B0; // 0x00EAD0B0
extern uint32_t g_00EAED9C; // 0x00EAED9C
extern uint32_t g_00EAEE68; // 0x00EAEE68
extern uint32_t g_00EAEE80; // 0x00EAEE80
extern uint32_t g_00EAEE90; // 0x00EAEE90
extern uint32_t g_00EAF000; // 0x00EAF000
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAFDDC; // 0x00EAFDDC
extern uint32_t g_00EAFDE0; // 0x00EAFDE0
extern uint32_t g_00EAFDE4; // 0x00EAFDE4

// Reconstructed functions.
uint32_t sub_00644280(uint32_t in_eax, uint32_t self, uint32_t d0);
uint32_t clAbnmlMagicBall__dtor_009BE014(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_00644470(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1);
uint32_t clAbnmlMagicBall__vslot2_009BE014(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clAbnmlMagicBall__effect_update(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clAbnmlMagicBall__vslot3_009BE014(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t clAbnmlMagicBall__vslot12_009BE014(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1);
uint32_t helper_clAbnmlMagicBall_00645FB0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t helper_clAbnmlMagicBall_00646890(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t clAbnmlMagicBall__vslot10_009BE014(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t clAbnmlMagicBall__vslot11_009BE014(uint32_t self, uint32_t a0);
uint32_t clAbnmlMagicBall__dtor_delete_009BE014(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a1);
uint32_t helper_clAbnmlMagicBall_00646A90(uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_00677420(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t clAbnmlMagicBall__member_006B21F0(uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t clAbnmlMagicBall__state_update(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);

} // namespace glue
} // namespace mkdx
