// ---------------------------------------------------------------------------
// clBlockSelectAnimation.h - block-select menu animation.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// RTTI clBlockSelectAnimation, vtable 0x009F64E0, 5 slots, base
// clMenuAnimationBase. Layout from the type corpus (CONFIRMED).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/ui/MenuAnimationBase.h"

namespace mkdx {
namespace ui {

// One 0x14-byte record of the animation player's parameter array (+0x1C).
struct BlockAnimRecord {
    uint32_t field00;               // +0x00
    float field04;                  // +0x04
    float field08;                  // +0x08
    float field0C;                  // +0x0C
    float field10;                  // +0x10
};

// Animation player reached through m_param_map_b->[+0x08].
struct SpriteAnimePlayer {
    uint32_t *vtable;               // +0x00
    uint8_t _reserved04[0x18];       // +0x04..0x1C
    BlockAnimRecord *records;       // +0x1C  0x14-byte elements
    uint8_t _reserved20[0x50];       // +0x20..0x70
    void *field70;                  // +0x70  renderer / animation source
};

class clBlockSelectAnimation : public clMenuAnimationBase {
public:
    ~clBlockSelectAnimation();                       // 0x00776090
    uint32_t DeletingDtor(uint32_t flags);             // 0x00776060
    uint8_t ParamFlagAnd();                           // 0x00776670
    void Update();                                   // 0x00776690 (vslot2)

    int32_t m_state;                   // +0x8C  state-machine index
    int32_t m_unk_90;                  // +0x90  zeroed by ctor, never read
    uint8_t _reserved_94[4];            // +0x94..0x98
    int32_t m_block_count;             // +0x98  selectable blocks (max 999)
    int32_t m_block_index;             // +0x9C  highlighted block
    uint8_t m_ready_flag;              // +0xA0
    uint8_t m_input_event;             // +0xA1  confirm flag, cleared by Update
    uint8_t m_timer_c_done;            // +0xA2
    uint8_t m_timer_intro_done;        // +0xA3
    uint8_t m_timer_a_done;            // +0xA4
    uint8_t m_timer_b_done;            // +0xA5
    uint8_t _reserved_A6[2];            // +0xA6..0xA8
    SpriteAnimeParameterMapLocal *m_param_map_b;  // +0xA8  second sprite map
    void *m_param_map_b_ctrl;          // +0xAC  control block of +0xA8
    void *m_anim_resource;             // +0xB0  animation resource
    void *m_anim_resource_ctrl;        // +0xB4  control block of +0xB0
};

// Live-object counter and the CRT free used as the deleting-destructor
// deallocator (IAT slot 0x00943480 imports `free`).
extern int32_t g_liveBlockCount;        // 0x00EAF02C
// Jump table of state handlers, indexed by m_state (16 entries).
extern uint32_t g_stateHandlers[];      // 0x00A79918

} // namespace ui
} // namespace mkdx
