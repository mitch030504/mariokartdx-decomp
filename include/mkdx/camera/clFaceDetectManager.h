// ---------------------------------------------------------------------------
// clFaceDetectManager.h - the face-detection manager (group `camera`,
// 0x0042D580..). Only its scalar deleting destructor is reconstructed here.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

class clFaceDetectManager {
public:
    void *Release(bool deleteThis);       // slot 0 (0x0042D580)
    void Destroy();                       // 0x0042D6B0 (destructor body)
    bool Create();                        // 0x0042E740

    GuestPtr field_0c;                    // +0x000C
    GuestPtr field_10;                    // +0x0010
    GuestPtr field_cf4;                   // +0x0CF4
    GuestPtr field_cf8;                   // +0x0CF8
    GuestPtr field_cfc;                   // +0x0CFC
    u16 field_d14;                        // +0x0D14
    GuestPtr field_d38;                   // +0x0D38
    u32 field_cc4;                        // +0x0CC4
    u32 field_cc8;                        // +0x0CC8
};

// 0x0042D6B0 - the manager body/ctor (in-batch, not reconstructed).
void Sub_0042D6B0();

} // namespace mkdx
