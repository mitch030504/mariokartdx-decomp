// ---------------------------------------------------------------------------
// clNamCamSelectAnimation.h - animation sub-object embedded in
// clNamCamSelectScene at +0xEC (vtable 0x009FABDC, 5 slots; type corpus:
// ctor 0x007A86E0, dtor 0x007A8AD0, size floor 0xCC).
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

class clNamCamSelectAnimation {
public:
    void *Release(bool deleteThis);       // slot 0 (0x007A8AA0)
    void Teardown();                      // 0x007A9440
    void StartTextSequence();             // 0x007A8C50
    void ReleaseTextEntry();             // 0x007A9260
    bool Step();                         // 0x007A8FD0
    void AdvanceTextEntry();             // 0x007A9350
    void PushEntry(int selector);        // 0x007A8E70
    void DispatchEntry(s32 selector);    // 0x007A8CF0
    bool UpdateEntry();                  // 0x007A82E0

    f32 field_04;                         // +0x0004
    u8 field_08;                          // +0x0008
    GuestPtr field_84;                    // +0x0084
    u32 field_8c;                         // +0x008C
    u32 field_90;                         // +0x0090
    u32 field_94;                         // +0x0094
    u8 field_98;                          // +0x0098
    u8 field_99;                          // +0x0099
    GuestPtr field_64;                    // +0x0064 parameter-map pointer
    u32 field_d4;                         // +0x00D4
    u8 field_dc;                          // +0x00DC
    void SetupTextParams();               // 0x007A83B0
};

// 0x007A8AD0 - destructor body (in-batch, not reconstructed); takes the
// object as a stack argument.
void Sub_007A8AD0(clNamCamSelectAnimation *self); // 0x007A8AD0

} // namespace mkdx
