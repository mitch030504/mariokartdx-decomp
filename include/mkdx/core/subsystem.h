// ---------------------------------------------------------------------------
// subsystem.h - boot-ready chain of engine subsystems.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class Subsystem {
public:
    virtual bool IsReady();             // vtable +0x04

    u8 pad00[0x40];
    u8 ready40;                         // +0x40
    u8 pad41[0x33];
    u8 ready74;                         // +0x74
};

// The chain holds arrays of subsystem pointers plus a few direct slots.
struct SubsystemSlot {
    Subsystem *first;                   // +0x00
};

class SubsystemChain {
public:
    bool SubsystemIsReady();            // 0x00775C60

    SubsystemSlot *slots0;              // +0x00
    SubsystemSlot *slots4;              // +0x04
    u8 pad08[0x3C];
    Subsystem *sub44;                   // +0x44
    u8 pad48[4];
    Subsystem *sub4C;                   // +0x4C
    u8 pad50[4];
    Subsystem *sub54;                   // +0x54
    u8 pad58[4];
    Subsystem *sub5C;                   // +0x5C
};

} // namespace mkdx
