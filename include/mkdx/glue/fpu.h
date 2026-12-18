// ---------------------------------------------------------------------------
// fpu.h - reconstructed glue sources, group "fpu"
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

#include "mkdx/glue/externals.h"
#include "mkdx/glue/model.h"

namespace mkdx {
namespace glue {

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
//   +0x30
//   +0x34
//   +0x38
//   +0x3C
//   +0x40
//   +0x44
//   +0x48
//   +0x4C
//   +0x50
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
//   +0x80
//   +0x84
//   +0x88
//   +0x8C
//   +0x90
//   +0x94
//   +0x98
//   +0x9C
//   +0xA0
//   +0xA4
//   +0xC8
//   +0xCC
//   +0xD0
//   +0xD4
//   +0xD8
//   +0xDC
//   +0xE0
//   +0xE4
//   +0xE8
//   +0xEC
//   +0xF0
//   +0xF4
//   +0xF8
//   +0xFC
//   +0x100
//   +0x104
//   +0x108
//   +0x738
//   +0xEE8
//   +0xFFFFFFF0
//   +0xFFFFFFF4
//   +0xFFFFFFF8
//   +0xFFFFFFFC

// Guest globals referenced by this group (image addresses).
extern uint32_t g_009434D0; // 0x009434D0
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EABAA8; // 0x00EABAA8
extern uint32_t g_00EAF49C; // 0x00EAF49C
extern uint32_t g_00EAF4B0; // 0x00EAF4B0
extern uint32_t g_00EB5A7C; // 0x00EB5A7C
extern uint32_t g_00EB5A80; // 0x00EB5A80
extern uint32_t g_00EB5A84; // 0x00EB5A84
extern uint32_t g_00EB5A88; // 0x00EB5A88
extern uint32_t g_00EB5A8C; // 0x00EB5A8C
extern uint32_t g_00EB5A90; // 0x00EB5A90
extern uint32_t g_00EB5A94; // 0x00EB5A94
extern uint32_t g_00EB6800; // 0x00EB6800
extern uint32_t g_00EB6804; // 0x00EB6804
extern uint32_t g_00EB6808; // 0x00EB6808
extern uint32_t g_00EB680C; // 0x00EB680C
extern uint32_t g_00EB6810; // 0x00EB6810
extern uint32_t g_00EB6814; // 0x00EB6814
extern uint32_t g_00EBA34C; // 0x00EBA34C
extern uint32_t g_00EBA350; // 0x00EBA350
extern uint32_t g_00EBA354; // 0x00EBA354
extern uint32_t g_00EBA358; // 0x00EBA358
extern uint32_t g_00EBA35C; // 0x00EBA35C
extern uint32_t g_00EBC1A8; // 0x00EBC1A8
extern uint32_t g_00EBC1AC; // 0x00EBC1AC
extern uint32_t g_00EBC1B0; // 0x00EBC1B0
extern uint32_t g_00EBC1B4; // 0x00EBC1B4
extern uint32_t g_00EBC1B8; // 0x00EBC1B8
extern uint32_t g_00EBC1BC; // 0x00EBC1BC
extern uint32_t g_00EBC1C0; // 0x00EBC1C0
extern uint32_t g_00EBC1C4; // 0x00EBC1C4
extern uint32_t g_00EBC1C8; // 0x00EBC1C8
extern uint32_t g_00EBC1CC; // 0x00EBC1CC
extern uint32_t g_00EBC220; // 0x00EBC220
extern uint32_t g_00EBC224; // 0x00EBC224
extern uint32_t g_00EBC228; // 0x00EBC228
extern uint32_t g_00EBC22C; // 0x00EBC22C
extern uint32_t g_00EBC230; // 0x00EBC230
extern uint32_t g_00EBC234; // 0x00EBC234
extern uint32_t g_00EBC238; // 0x00EBC238
extern uint32_t g_00EBC23C; // 0x00EBC23C
extern uint32_t g_00EBC240; // 0x00EBC240
extern uint32_t g_00EBC244; // 0x00EBC244
extern uint32_t g_00EBC248; // 0x00EBC248
extern uint32_t g_00EBC24C; // 0x00EBC24C
extern uint32_t g_00EC19E4; // 0x00EC19E4
extern uint32_t g_00EC19E8; // 0x00EC19E8
extern uint32_t g_00EC19EC; // 0x00EC19EC
extern uint32_t g_00EC19F0; // 0x00EC19F0
extern uint32_t g_00EC19F4; // 0x00EC19F4
extern uint32_t g_00EC19F8; // 0x00EC19F8
extern uint32_t g_00EC19FC; // 0x00EC19FC

// Reconstructed functions.
uint32_t fpu_transform_geometry_00769E10(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1);
uint32_t fpu_leaf_0076D830(uint32_t in_eax, uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t fpu_transform_geometry_0076D8B0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t fpu_leaf_00800750(uint32_t in_eax, uint32_t self);
uint32_t fpu_leaf_008323A0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0);
uint32_t fpu_leaf_00862510(uint32_t in_eax);
uint32_t fpu_leaf_00881C90(uint32_t self, uint32_t a0, uint32_t a1);
uint32_t fpu_leaf_0089CE70(uint32_t in_eax);
uint32_t fpu_leaf_0091D100();
uint32_t fpu_leaf_00920000();
uint32_t fpu_leaf_00929400();
uint32_t fpu_leaf_0092FF4C();
uint32_t fpu_leaf_00930100();
uint32_t fpu_leaf_00940000();

} // namespace glue
} // namespace mkdx
