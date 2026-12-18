// ---------------------------------------------------------------------------
// clScene.h - reconstructed runtime sources, group "clScene"
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Count  : 2 functions
//
// Every declaration carries the guest VA in its comment; the corresponding
// lifted body is kept under lift/<VA>.c of the batch directory. This is a
// source reconstruction, not a drop-in replacement.
// ---------------------------------------------------------------------------
#pragma once
#include "ui_common.h"
namespace mkdx {
class clScene;
// clSceneManager is declared canonically in ui_common.h.
// The scene object at [g_sceneManager+0x14].
class clScene {
public:
    void ApplyTransitionFlag();        // 0x007FC470

    uint8_t pad_00[0x450];
    void *handle_450;                 // +0x450
    uint8_t pad_454[0x47C - 0x454];
    f32 field_47C;                    // +0x47C
    uint16_t field_480;               // +0x480
    uint8_t field_481;                // +0x481
    uint8_t field_482;                // +0x482
    uint8_t field_483;                // +0x483
    uint8_t pad_484[0xEBC - 0x484];
    uint8_t flag_EBC;                 // +0xEBC
    uint8_t flag_EBD;                 // +0xEBD
    uint8_t pad_EBE[2];
    uint8_t flag_EC0;                 // +0xEC0
    uint8_t pad_EC1[0x1088 - 0xEC1];
    int32_t field_1088;               // +0x1088
    int32_t field_1090;               // +0x1090
    int32_t field_1098;               // +0x1098
    int32_t state_10A0;               // +0x10A0
};
// The task that drives the scene state machine (fields used here only).
class clSceneTask {
public:
    uint8_t pad_00[0x2C];
    int32_t field_2C;                 // +0x2C
    uint8_t pad_30[4];
    int32_t field_34;                 // +0x34
    uint8_t pad_38[4];
    int32_t field_3C;                 // +0x3C
    uint8_t pad_40[0x84];
    int32_t field_C4;                 // +0xC4
};
// Event object passed to the network-slot gate.
class clSceneEvent {
public:
    struct Slot {
        int32_t field_0;              // +0x00
        uint8_t pad_4[4];
        int32_t field_8;              // +0x08
    };
    uint8_t pad_00[0x40];
    uint8_t result_40;                // +0x40
    uint8_t pad_41[1];
    uint8_t flag_42;                  // +0x42
    uint8_t pad_43[5];
    Slot slots[4];                    // +0x48, stride 0x14
};
    namespace ui {
// Guest globals referenced by this group (image addresses).
extern uint32_t g_00A17738; // 0x00A17738
extern uint32_t g_00A177D8; // 0x00A177D8
// Reconstructed functions.
uint32_t clScene__elapsed_frames(...);  // argument list not established: flattened guest ABI
uint32_t clScene__flag_pair_clear_007FB880(uint32_t in_eax, uint32_t self);
// Reconstructed functions.
uint32_t clScene__elapsed_frames(...);  // argument list not established: flattened guest ABI
    }
}
#include "mkdx/ui/externals.h"
#include "mkdx/ui/model.h"
