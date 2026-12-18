// ---------------------------------------------------------------------------
// clCloneAvatarResultScene.h - reconstructed runtime sources, group "clCloneAvatarResultScene"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 15 functions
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
extern uint32_t g_00943480; // 0x00943480
extern uint32_t g_00A57ABC; // 0x00A57ABC
extern uint32_t g_00EAEE58; // 0x00EAEE58
extern uint32_t g_00EAEE5C; // 0x00EAEE5C
extern uint32_t g_00EAEE70; // 0x00EAEE70
extern uint32_t g_00EAF02C; // 0x00EAF02C
extern uint32_t g_00EC29FC; // 0x00EC29FC
extern uint32_t g_00EC2A08; // 0x00EC2A08
extern uint32_t g_00EC2A0C; // 0x00EC2A0C
extern uint32_t g_00EC2A34; // 0x00EC2A34

// Reconstructed functions.
uint32_t sub_00781D30(uint32_t in_esi, uint32_t a0);
uint32_t sub_00782260(uint32_t self, uint32_t in_esi);
uint32_t clCloneAvatarResultScene__vslot6_00A059FC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t sub_007D9850(uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clCloneAvatarResultScene__dtor_00A059FC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0);
uint32_t sub_007D9A00(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t clCloneAvatarResultScene__vslot7_00A059FC(uint32_t self, uint32_t in_esi);
uint32_t clCloneAvatarResultScene__vslot8_00A059FC(uint32_t self, uint32_t in_esi, uint32_t in_edi);
uint32_t clCloneAvatarResultScene__vslot9_00A059FC(uint32_t self);
uint32_t clCloneAvatarResultScene__vslot11_00A059FC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi);
uint32_t clCloneAvatarResultScene__vslot18_00A059FC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0);
uint32_t clCloneAvatarResultScene__vslot22_00A059FC();
uint32_t clCloneAvatarResultScene__member_007D9ED0(uint32_t self, uint32_t in_esi);
uint32_t clCloneAvatarResultScene__member_007D9F10(uint32_t self, uint32_t in_esi);
uint32_t clCloneAvatarResultScene__member_007D9FC0(uint32_t self, uint32_t in_esi);

} // namespace ui
} // namespace mkdx
