// ---------------------------------------------------------------------------
// clGameInputBase.h - base of every game input source
//
// RTTI clGameInputBase, vtable 0x009BC49C, 6 slots.
// The full-1141 type corpus records only the base fields (+0x04/+0x08); the
// derived classes add their own state (clGameInput at +0x0C, clGameDriveInput
// at +0x20, clNetGameInput at +0x0C).
// ---------------------------------------------------------------------------
#pragma once

namespace mkdx {

class clGameInputBase {
public:
    virtual ~clGameInputBase();   // slot 0 (not reconstructed here)
    virtual float ZeroValue();    // 0x00855D70 (slot position not established)

    float axis_04;                // +0x04
    float axis_08;                // +0x08
};

} // namespace mkdx
