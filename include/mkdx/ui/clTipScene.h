// ---------------------------------------------------------------------------
// clTipScene.h - tips scene (vtable 0x00A09AAC)
//
// The singleton at [0x00EBBB78] and the flag bytes beside it (0x00EBBB7C word,
// 0x00EBBB7D byte) are addressed as raw globals: their owner is not
// established, only the addresses are.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

class clTipScene {
public:
    void UpdateWidgets();             // 0x00722650
    void TipSlot9();                  // 0x007238D0
    void *TipSlot6();                 // 0x007F8A30
    void Release(bool deleteThis);    // 0x007F8A40
    void TipSlot7();                  // 0x007F8AD0
    void TipSlot8();                  // 0x007F8AE0
    uint8_t TipSlot11();              // 0x007F8B00

    void *vtable;                     // +0x00
    uint8_t pad04[0x40];             // +0x04
    uint8_t field44;                  // +0x44
    uint8_t pad45[0xF];              // +0x45
    uint8_t field54;                  // +0x54
    uint8_t pad55[0xB];              // +0x55
    uint8_t field60;                  // +0x60
    uint8_t pad61[0x7F];             // +0x61
    void *fieldE0;                    // +0xE0  object with a vtable
    uint8_t padE4[0x74];             // +0xE4
    void *field158;                   // +0x158 object with a vtable
};

// 0x007224C0 / 0x00723820 - tips animation task helpers (out of chunk).
void TipsAnimationTask_init();
void ReleaseTipScene(void *scene);      // 0x007E8F40
void *TipsAnimationTask_instance();   // 0x00723820

} // namespace mkdx
