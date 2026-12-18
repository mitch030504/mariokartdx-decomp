// ---------------------------------------------------------------------------
// mutex.h - reconstructed glue sources, group "mutex"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 18 functions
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

// Owner type in the validated type corpus: xelib::ThreadImpl::mutex

// Base-relative field offsets touched by this group (guest byte offsets,
// from the lifted bodies).
//   +0x04  (handle)
//   +0x08
//   +0x0A
//   +0x0C
//   +0x10
//   +0x14
//   +0x18
//   +0x19
//   +0x1C
//   +0x20
//   +0x24
//   +0x28
//   +0x2C
//   +0x30
//   +0x35
//   +0x50
//   +0x54
//   +0x140
//   +0x144
//   +0x80FC
//   +0xA108
//   +0xA10C
//   +0x12160
//   +0xFFFFDFF0
//   +0xFFFFDFF8
//   +0xFFFFDFFC
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_00943180; // 0x00943180
extern uint32_t g_00943184; // 0x00943184
extern uint32_t g_009431A4; // 0x009431A4
extern uint32_t g_009431C0; // 0x009431C0
extern uint32_t g_009431C4; // 0x009431C4
extern uint32_t g_009431DC; // 0x009431DC
extern uint32_t g_00943350; // 0x00943350
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_009434B8; // 0x009434B8
extern uint32_t g_009436F8; // 0x009436F8
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EAF504; // 0x00EAF504
extern uint32_t g_00EC2210; // 0x00EC2210
extern uint32_t g_00EC2214; // 0x00EC2214

// Reconstructed functions.
uint32_t mutex_transaction_007180D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1);
uint32_t sub_007189C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t mutex__member_00718B00(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t mutex__member_00719020(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3);
uint32_t mutex_handle_release_00805CE0(uint32_t in_esi);
uint32_t mutex_init_00849FB0(uint32_t in_esi, uint32_t a1, uint32_t a0);
uint32_t sub_0084A1C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a12, uint32_t a8);
uint32_t sub_0084A630(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0);
uint32_t sub_0084AAE0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1);
uint32_t sub_0084AC30(uint32_t in_eax, uint32_t self);
uint32_t sub_0084AC80(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_0084BCC0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_0084BD30(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_0084BD70(uint32_t self);
uint32_t sub_00852DC0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2);
uint32_t sub_00852E70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0);
uint32_t sub_008B2E9C();
uint32_t sub_00942D30();

} // namespace glue
} // namespace mkdx
