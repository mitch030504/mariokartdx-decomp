// ---------------------------------------------------------------------------
// clGameInput.h - game-side input object
//
// RTTI clGameInput, vtable 0x009DC0D0, 8 slots, base clGameInputBase.
// Layout is the full-1141 corpus entry mkdx_cl_game_input: base (+0x00),
// object_0C, three floats, flag_1C. The 0x48-byte sub-object at +0x0C is the
// per-player input state built by 0x006C9F20.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

#include "mkdx/game/input/clGameInputBase.h"
#include "mkdx/game/input/common.h"

namespace mkdx {

// Float constants used by the drive helpers.
extern const float g_inputDefault;     // [0x0098BCD8] default drive value
extern const double g_axisScale;       // [0x00A177D8] axis scale

// 0x48-byte input state block allocated by the clGameInput constructor
// (push 0x48 -> operator new). Field roles are LIKELY; offsets are exact.
struct InputState {
    InputState();                 // 0x006C9F20

    float axis_00[4];             // +0x00
    float axis_10[4];             // +0x10
    uint8_t flags_20[4];          // +0x20
    float field_24;               // +0x24
    float field_28;               // +0x28
    uint8_t field_2C;             // +0x2C
    uint8_t pad_2D[0x3];           // +0x2D..0x30
    int32_t field_30;             // +0x30
    int32_t field_34;             // +0x34
    int32_t field_38;             // +0x38
    int32_t field_3C;             // +0x3C
    int32_t field_40;             // +0x40
    int32_t field_44;             // +0x44
};

class clGameInput : public clGameInputBase {
public:
    clGameInput();                              // 0x006CA210 (object in ESI)
    clGameInput *Release(bool deleteThis);      // 0x006CA260 (vtable slot 0, ret 4)
    void Destroy();                             // 0x006CA2C0 (non-deleting dtor body)

    // 0x006CA300 - main per-frame input update (vtable slot 7 candidate).
    virtual void UpdateDrive(float value);

    float GetField18();                         // 0x006CADA0
    bool LockTest1();                           // 0x006CADB0
    bool LockTest2();                           // 0x006CAE10
    bool LockTest3();                           // 0x006CAE70
    bool CheckInput();                          // 0x006CAFE0
    virtual bool Slot4();                       // vtable slot 4 (called by CheckInput)
    bool ExtraLockTest();                       // 0x006CAF10
    bool IsInputLocked();                       // 0x006CAF80

    InputState *object_0C;       // +0x0C
    float field_10;              // +0x10
    float field_14;              // +0x14
    float field_18;              // +0x18
    uint8_t flag_1C;             // +0x1C
    uint8_t _reserved_001D[0x3];  // +0x1D..0x20
};

// 0x00649F90 - helper called by UpdateDrive (outside this batch).
void InputHelper_00649F90(clGameInput *self);

} // namespace mkdx
