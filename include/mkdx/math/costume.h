// ---------------------------------------------------------------------------
// costume.h - costume parameter table (group costume, 2 functions)
//
// The object has four vtable sub-objects (+0x00/+0x08/+0x10/+0x18), a ready
// byte at +0x20 and a 0x14-byte record table reached through +0x40 of two of
// the sub-objects. Names are descriptive: the corpus has no entry.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

class CostumeParamTable {
public:
    int32_t Lookup(int index) const;     // 0x006F3BA0
    int32_t LookupAt(int index) const;   // 0x006F3C10

    void *sub00;        // +0x00  vtable object (slot 1 queried)
    void *sub08;        // +0x08  vtable object (slot 1 queried; owns the table)
    void *sub10;        // +0x10  vtable object (slot 1 queried)
    void *sub18;        // +0x18  vtable object (slot 1 queried)
    uint8_t readyFlag;  // +0x20  all four queries must pass
};

} // namespace mkdx
