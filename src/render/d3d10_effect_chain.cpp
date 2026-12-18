// ---------------------------------------------------------------------------
// d3d10_effect_chain.cpp - the three release helpers.
// ---------------------------------------------------------------------------
#include "mkdx/render/d3d10_effect_chain.h"
namespace render {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
Registry16Way *g_registry16Way;               // 0x00EAF4B4
// 0x00836080 - releases the virtual members of a big render object.
void ReleaseVirtualMembers(void *object);     // 0x00836080
// 0x004B5F60 - releases a pointer vector.
void ReleasePointerVector(void *vector);      // 0x004B5F60
// 0x00847710 - drop the 16-way registry singleton.
// @lift 00847710
// @this none
// @branches 2
// @indirect 2   (two frees through the [0x943480] slot)
// @delegatedGlobals 0x943480
void ReleaseGlobalEffectChain()
{
    if (g_registry16Way == nullptr)
        return;
    if (g_registry16Way->cells != nullptr) {  // +0x04
        --g_liveBlockCount;
        g_free(g_registry16Way->cells);
        g_registry16Way->cells = nullptr;
    }
    --g_liveBlockCount;
    g_free(g_registry16Way);
    g_registry16Way = nullptr;                // 0x00EAF4B4
}
// 0x00847760 - destroy the effect-chain owner: release its member objects,
// release the vector at +0x4E54, then free the object itself. Returns it.
// Original ABI: argument on the stack (`ret 4`), object in EDI.
// @lift 00847760
// @this edi   (edi = [ebp+8])
// @class EffectChainOwner
// @branches 0
// @indirect 2   (two frees through the [0x943480] slot)
// @delegatedGlobals 0x943480,0xA57ABC
void *DestroyEffectChainOwner(void *owner)
{
    u8 *object = static_cast<u8 *>(owner);
    ReleaseVirtualMembers(object);           // 0x00836080
    void **vectorSlot = reinterpret_cast<void **>(object + 0x4E54);
    ReleasePointerVector(vectorSlot);        // 0x004B5F60
    void *held = *vectorSlot;
    s32 counter = mkdx::g_liveBlockCount;
    g_free(held);                            // [0x00943480]
    counter -= 2;
    *vectorSlot = nullptr;
    mkdx::g_liveBlockCount = counter;
    g_free(object);                          // [0x00943480]
    return owner;
}
// 0x008477E0 - destroy one effect-chain node: release its resource through
// the resource vtable, free the node, clear the slot, then free the slot
// itself. Original ABI: slot in EDI.
// @lift 008477E0
// @this edi
// @class EffectChainNode
// @branches 2
// @indirect 3   (resource vtable call and two frees)
// @extra 0x04 (node resource reached through esi, not through this)
// @delegatedGlobals 0x943480
void **DestroyEffectChainNode(void **slot)
{
    EffectChainNode *node = static_cast<EffectChainNode *>(*slot);
    if (node != nullptr) {
        if (node->resource != nullptr) {      // +0x04
            void **resourceVtable = *reinterpret_cast<void ***>(node->resource);
            reinterpret_cast<void (*)(void *)>(resourceVtable[2])(node->resource);
            node->resource = nullptr;
        }
        --g_liveBlockCount;
        g_free(node);
        *slot = nullptr;
    }
    --g_liveBlockCount;
    g_free(slot);
    return slot;
}
}
