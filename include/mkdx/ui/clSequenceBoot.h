// ---------------------------------------------------------------------------
// clSequenceBoot.h - boot sequence (factory selector 0), vtable 0x009F4D9C
//
// RTTI clSequenceBoot, base clSequenceBase, 8 slots. Object size 0x34.
// Fields +0x28/+0x2C/+0x30 are the type corpus's next_sequence_id,
// boot_object and flags_30 (mkdx_cl_sequence_boot).
//
// Only the deleting destructor is reconstructed in this batch; the rest of the
// group is deferred (see REPORT.md).
// ---------------------------------------------------------------------------
#pragma once

#include "clSequenceBase.h"

namespace mkdx {

// clSequenceBoot is declared in clSequenceBase.h (a header cannot include its
// own includer); this file only adds the boot-sequence specifics below.

} // namespace mkdx

// ---------------------------------------------------------------------------
// The boot-scene state object written by 0x005F6220..0x005F8DB0.
//
// The receiver arrives in EAX and is a scene-sized object, not the 0x34-byte
// clSequenceBoot; its RTTI owner is not established in this chunk. Fields are
// named by offset only (shape from the lifted stores), so the names carry no
// claimed meaning beyond the observed writes.
// ---------------------------------------------------------------------------
struct BootSceneState {
    uint8_t pad00[0x136];              // +0x00
    uint16_t field136;                 // +0x136
    uint8_t field138;                  // +0x138
    uint8_t field139;                  // +0x139
    uint8_t field13A;                  // +0x13A
    uint8_t field13B;                  // +0x13B
    uint16_t field13C;                 // +0x13C
    uint8_t field13D;                  // +0x13D
    uint8_t pad13E[0x02];              // +0x13E
    uint32_t field140;                 // +0x140
    uint32_t field144;                 // +0x144
    uint8_t field148;                  // +0x148
    uint8_t pad149[0x03];              // +0x149
    uint32_t field14C;                 // +0x14C
    uint32_t field150;                 // +0x150
    float field154;                    // +0x154
    float field158;                    // +0x158
    uint8_t pad15C[0x07];              // +0x15C
    uint8_t field163;                  // +0x163
};

// Menu-scene object updated by 0x007FB0B0 (receiver in EAX; not the
// 0x34-byte clSequenceBoot). Shape only, fields named by offset.
struct BootMenuScene {
    uint8_t pad000[0x37C];           // +0x000
    void *field37C;                   // +0x37C
    uint8_t pad380[0x75];           // +0x380
    uint8_t field3F5;                 // +0x3F5
    uint8_t pad3F6[0x02];           // +0x3F6
    mkdx::Releasable object3F8;             // +0x3F8
    uint8_t pad3FC[0x1B0];          // +0x3FC
    mkdx::Releasable object5AC;             // +0x5AC
    uint8_t pad5B0[0x654];          // +0x5B0
    void *fieldC04;                   // +0xC04
    uint8_t padC08[0x8C];           // +0xC08
    mkdx::Releasable objectC94;             // +0xC94
};

void BootMenuHelper(BootMenuScene *scene); // 0x007FB0B0

extern float g_bootFloatA;             // 0x0099A710  float constant; role not established
extern float g_bootFloatB;             // 0x0099A714  float constant; role not established

void BootSceneApplyStateA(BootSceneState *state);              // 0x005F6220
void BootSceneApplyStateB(BootSceneState *state);              // 0x005F6270
void BootSceneApplyStateC(BootSceneState *state, uint8_t flag); // 0x005F62C0
void BootSceneApplyStateD(BootSceneState *state, uint8_t flag); // 0x005F6340
uint8_t BootSceneApplyStateE(BootSceneState *state);           // 0x005F6F10
uint8_t BootSceneApplyStateF(BootSceneState *state);           // 0x005F6F90
void BootSceneApplyStateG(BootSceneState *state);              // 0x005F8DB0
