// clEffectAlphaRendering.cpp - fx batch B14-fx, group `clEffectAlphaRendering`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md: every function
// carries its guest VA; reconstructed bodies are original-shaped C++,
// the rest are documented stubs so the whole group stays accounted for.
#include "mkdx/fx/clEffectAlphaRendering.h"
#include "mkdx/fx/guest/clEffectAlphaRendering.h"
namespace mkdx::fx {
using namespace guest;
// ---------------------------------------------------------------------------
// 00418050 clEffectAlphaRendering__update   [summarized]
// difficulty hard; lifted body 701 lines; this=edi; 49 field
// offsets; 33 branches; 44 indirect dispatches.
// direct calls: material_is_cube_texture, KEEP_security_check_cookie
// guest globals: A17790,A17A70,A57ABC,EAD0B0,EAD0D2
// Lifted body: lift/00418050.c   facts: notes/facts/00418050.md
// ---------------------------------------------------------------------------
// 004155B0 - clEffectAlphaRendering constructor (vtable 0x0099D8A4).
// @lift 004155B0
// @this edx
// @class clEffectAlphaRendering
// @branches 0
// @indirect 0
void clEffectAlphaRendering__ctor(clEffectAlphaRendering *self)
{
    clEffectBase__ctor(self);
    self->current_technique_index = 0;  // +0x106EC
    self->technique_state_table[0] = nullptr;  // +0x10768
    self->technique_state_table[1] = nullptr;  // +0x1076C
    self->technique_state_table[2] = nullptr;  // +0x10770
    self->technique_state_table[3] = nullptr;  // +0x10774
    self->technique_state_table[4] = nullptr;  // +0x10778
    self->technique_state_table[5] = nullptr;  // +0x1077C
    self->technique_state_table[6] = nullptr;  // +0x10780
    self->technique_state_table[7] = nullptr;  // +0x10784
    self->technique_state_table[8] = nullptr;  // +0x10788
    self->technique_state_table[9] = nullptr;  // +0x1078C
    self->technique_state_table[10] = nullptr;  // +0x10790
    self->technique_state_table[11] = nullptr;  // +0x10794
    self->technique_state_table[12] = nullptr;  // +0x10798
    self->technique_state_table[13] = nullptr;  // +0x1079C
    self->technique_state_table[14] = nullptr;  // +0x107A0
    self->technique_state_table[15] = nullptr;  // +0x107A4
    self->technique_state_table[16] = nullptr;  // +0x107A8
    self->technique_state_table[17] = nullptr;  // +0x107AC
    self->technique_state_table[18] = nullptr;  // +0x107B0
    self->technique_state_table[19] = nullptr;  // +0x107B4
    self->technique_state_table[20] = nullptr;  // +0x107B8
    self->technique_state_table[21] = nullptr;  // +0x107BC
    self->byte_flag = 0;  // +0x107C0
    self->state_dword_107C4 = 0;  // +0x107C4
    self->state_dword_107C8 = 0;  // +0x107C8
    self->vtable = reinterpret_cast<void *>(kVtableClEffectAlphaRendering);  // +0x0
    self->state_float_107E4 = 0.0f;  // +0x107E4
    self->state_float_107E8 = 0.0f;  // +0x107E8
    self->state_float_107EC = 0.0f;  // +0x107EC
    self->state_float_107F0 = 0.0f;  // +0x107F0
    self->blend_state_index = 0;  // +0x1080C
    self->blend_state_fallback_a = 0;  // +0x10810
    self->state_float_107DC = 1.0f;  // +0x107DC
    self->blend_state_fallback_b = 0;  // +0x10814
    self->render_target = nullptr;  // +0x10620
    self->state_float_107E0 = 1.0f;  // +0x107E0
    self->state_dword_10624 = 0;  // +0x10624
    self->state_dword_10628 = 0;  // +0x10628
    self->state_dword_107CC = 0;  // +0x107CC
    self->state_dword_107D0 = 0;  // +0x107D0
    self->state_dword_107D4 = 0;  // +0x107D4
    self->state_dword_107D8 = 0;  // +0x107D8
    self->state_dword_10804 = 0;  // +0x10804
    self->state_dword_107F4 = 0;  // +0x107F4
    self->state_dword_107F8 = 0;  // +0x107F8
    self->texture_index_base = 0;  // +0x10800
    self->effect_state_applied = 0;  // +0x10808
    self->state_byte_107FC = 0;  // +0x107FC
}
}
