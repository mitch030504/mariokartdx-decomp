// ---------------------------------------------------------------------------
// d3d10_effect_chain.h - teardown helpers of the D3D10 effect chain.
//
// The three bodies are releases, not a class surface:
//   0x00847710  free [0xEAF4B4] (g_registry_16way) and its +4 member
//   0x00847760  destroy the 0x4E54+-sized owner object (ret 4)
//   0x008477E0  destroy a heap node and the slot that holds it
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

// The 16-way registry object at [0x00EAF4B4] (symbols-structures.md §registry).
struct Registry16Way {
    u8 pad00[0x4];                            // +0x00
    void *cells;                              // +0x04
};

// The heap node released by 0x008477E0: {object, resource}.
struct EffectChainNode {
    void *object;                             // +0x00
    void *resource;                           // +0x04
};

extern Registry16Way *g_registry16Way;        // 0x00EAF4B4

void ReleaseGlobalEffectChain();              // 0x00847710
void *DestroyEffectChainOwner(void *owner);    // 0x00847760 (ret 4)
void **DestroyEffectChainNode(void **slot);    // 0x008477E0

} // namespace render
