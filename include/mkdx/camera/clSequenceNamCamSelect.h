// ---------------------------------------------------------------------------
// clSequenceNamCamSelect.h - the NamCam select sequence (selection id 20).
//
// RTTI clSequenceNamCamSelect, vtable 0x009F5A6C (docs/plans/re/
// camera-namcam.md: ctor 0x007660C0, slots at 0x007660F0/0x00766170/
// 0x00766270). Only the scalar deleting destructor is reconstructed here.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

class clSequenceNamCamSelect {
public:
    void *Release(bool deleteThis);       // slot 0 (0x007662C0)
    int SelectNextSequence();             // 0x007BEA40
    void Destroy();                       // 0x007662F0 destructor body

    GuestPtr field_28;                    // +0x0028 heap buffer
    GuestPtr field_2c;                    // +0x002C owned sub-object
    GuestPtr field_30;                    // +0x0030 owned scene object
};

// 0x007662F0 - destructor body of the sequence (in-batch, not reconstructed).
void Sub_007662F0();                      // 0x007662F0

} // namespace mkdx
