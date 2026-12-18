// ---------------------------------------------------------------------------
// clDrawLayerInterface.h - draw-layer interface object (group
// clDrawLayerInterface).
//
// RTTI  : clDrawLayerInterface, vtable 0x0099C994.
// Layout: from the lift of the ctor 0x00405A20 and the bitset reset 0x004BA630.
// The object owns a dynamic bitset (+0x08) and a shared_ptr (+0x1C) to a small
// listener whose vtable is 0x0099C99C.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace xelib {

// A dynamic bitset: words of 32 bits; +0 begin, +4 bits-per-word, +8 words.
class DynamicBitset {
public:
    void Reset(u32 wordCount);                 // 0x004BA630
    void SetBit(u32 index);                     // inlined in 0x00405A20

    u32 *words;                                // +0x00
    u32 bitsPerWord;                           // +0x04 (0x20)
    u32 wordCount;                             // +0x08
};

// std::shared_ptr-like pair (object + control block).
struct SharedPtrPair {
    void *object;                              // +0x00
    void *control;                             // +0x04
};

// The 8-byte listener allocated by the ctor: {vtable, owner}.
class clDrawLayerListener {
public:
    virtual ~clDrawLayerListener();            // slot 0
    void *owner;                               // +0x04
};

class clDrawLayerInterface {
public:
    clDrawLayerInterface();                    // 0x00405A20 (this on the stack)
    ~clDrawLayerInterface();                   // 0x004BA630 path + shared_ptr release

    void *vtable;                              // +0x00  (0x0099C994)
    u32 field04;                               // +0x04
    DynamicBitset bitset;                      // +0x08
    s32 field14;                               // +0x14  (ctor writes -1)
    u8 flag18;                                 // +0x18
    u8 pad19[3];                               // +0x19
    SharedPtrPair listener;                    // +0x1C
};

} // namespace xelib
