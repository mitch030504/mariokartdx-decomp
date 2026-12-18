// B12-render continuation, render group: indexed render-list node + teardown.
#include <cstdint>
#include "mkdx/render/RenderList.h"
namespace render {
// Out-of-batch edges (tools/externals.tsv).
void UpdateSubsystemSlot(void* subsystem, int index, float value); // 0x00410E40
void CommitRangeCallback(RenderPool* pool, void* callback);       // 0x00885FA0
// @lift 00410950
// @this ebx
// @class render::RenderSubsystem2
// @extra 0x250..0x25C
// @branches 5
// @indirect 3   (two vtable slots + the [0x943480] free thunk)
// @cc cdecl 1 (subsystem at [ebp+8], ret 4)
//
// Deinitialise a render manager: free the +0x3A0 block through the import thunk
// and drop the live-block counter, release the +0x398 object, release the four
// +0x250 slots, then update slots 0..7 with a zero value.
void DeinitRenderSubsystem(RenderSubsystem2* self)
{
    if (self->field3A0) {                                // 0x00410957
        --g_liveBlockCount;                              // 0x00410964
        g_releaseBlock(self->field3A0);                   // 0x0041096B
        self->field3A0 = 0;                              // 0x00410974
    }
    if (self->field398) {                                // 0x00410980
        void* object = self->field398;
        void** vt = *reinterpret_cast<void***>(object);
        reinterpret_cast<void (*)(void*)>(vt[2])(object); // [ecx+8]
        self->field398 = 0;                              // 0x0041098C
    }
    for (int i = 0; i < 4; ++i) {                         // 0x00410999
        void* object = self->slots[i];                    // +0x250
        if (object) {
            void** vt = *reinterpret_cast<void***>(object);
            reinterpret_cast<void (*)(void*)>(vt[2])(object); // 0x004109AC
            self->slots[i] = 0;                          // 0x004109AE
        }
    }
    for (int i = 0; i < 8; ++i)                           // 0x004109CF..D3
        UpdateSubsystemSlot(self, i, 0.0f);              // 0x004109CA
}
// @lift 005D2AC0
// @this eax
// @class render::RenderListNode
// @branches 4
// @indirect 0
// @cc custom 4 (out EAX, source ECX, baseIndex [ebp+8], count [ebp+0xC],
//               slot [ebp+0x10], pool [ebp+0x14])
//
// Build one indexed render-list node: copy the pool and source handles, pick the
// index (a consumed source+0x04 wins, else the computed base), set the fixed
// primitive fields, then publish the node in the slot's +0x148 array.
void BuildIndexedRenderNode(RenderListNode* out, IndexSource* source,
                            uint32_t baseIndex, uint32_t count,
                            uint8_t* slot, IndexPool* pool)
{
    out->field4 = pool->field4;                          // 0x005D2ACA
    out->field8 = source->field10;                       // 0x005D2AD4
    out->fieldC = source->fieldC;                        // 0x005D2ADA
    out->field18 = 4;                                   // 0x005D2ADD
    out->count = count;                                 // 0x005D2AE4
    uint32_t index = source->field4;                      // 0x005D2AE7
    if (index) {                                        // 0x005D2AF0
        source->field4 = 0;                             // 0x005D2AF2
    } else {
        uint32_t offset = baseIndex * 2;                 // 0x005D2AFB
        if (static_cast<int32_t>(baseIndex) >= 3) {       // 0x005D2AFE
            uint32_t span = baseIndex * 3;                // 0x005D2B03
            offset += span * 8 - 0x18;                    // 0x005D2B06
            if (static_cast<int32_t>(count) > 1) {        // 0x005D2B0A
                uint32_t tail = count * 3 * 8;            // 0x005D2B0F..16
                offset += 0x18 - tail;                    // 0x005D2B18/1D/1F
            }
        }
        index = offset + count * 2 + 2;                   // 0x005D2B21
    }
    out->index = index;                                 // 0x005D2B2A
    out->field24 = 0.0f;                                 // 0x005D2B2D
    out->prim = 2;                                      // 0x005D2B33
    out->field20 = pool->fieldC;                         // 0x005D2B3A
    // Publish: slot->field148 is a growable array { data+4, used+8 }.
    uint32_t* array = *reinterpret_cast<uint32_t**>(slot + 0x148); // 0x005D2B3D
    if (array[1]) {                                     // 0x005D2B46
        uint32_t used = array[2];                         // 0x005D2B4A
        reinterpret_cast<uint32_t*>(array[1])[used] = reinterpret_cast<uint32_t>(out);
        ++array[2];                                     // 0x005D2B50
    }
}
// @lift 00885CC0
// @this esi
// @class render::RenderPool
// @extra 0x0 (the entry array base is read without a displacement)
// @branches 5
// @indirect 0
// @cc thiscall 1 (index in ECX)
//
// Commit a range of pool entries: reject an index at or past the owner's
// +0x2C limit, remember it, then walk the owner's +0x28 entries. For each
// entry whose object has +0x40 set and whose bit in the +0x64 bitmap is clear,
// invoke the commit callback 0x00885FA0 with 0x00885C90 (the element index
// stays in EAX). Finally set the +0x120 state to 5 and report success.
bool PoolCommitRange(RenderPool* self, uint32_t index)
{
    void* owner = self->field10;                          // 0x00885CC3 +0x10
    uint8_t* limit = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(owner) + 0x2C);
    if (index >= *reinterpret_cast<uint32_t*>(limit + 0x2C)) // 0x00885CCC/CF
        return false;                                    // 0x00885CD1
    self->field128 = index;                              // 0x00885CD7 +0x128
    uint32_t count = *reinterpret_cast<uint32_t*>(
        *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(owner) + 0x2C) + 0x28); // 0x00885CDD
    if (count == 0)                                      // 0x00885CE6
        goto done;
    for (uint32_t i = 0; i < count; ++i) {                // 0x00885CF0..55
        uint8_t* mgr = static_cast<uint8_t*>(self->field10); // 0x00885CF0
        uint32_t* table = *reinterpret_cast<uint32_t**>(mgr + 0x5C); // 0x00885CF3
        uint32_t elem = table[i * 0x18 / 4];              // 0x00885CF9 (stride 0x18)
        uint32_t record = elem * 7;                        // 0x00885CFC/03
        uint8_t* entry = *reinterpret_cast<uint8_t**>(
            static_cast<uint8_t*>(self->field0) + record * 8 + 8); // 0x00885D0A
        if (entry[0x40] == 0)                              // 0x00885D0E
            continue;
        uint32_t scaled = *reinterpret_cast<uint32_t*>(mgr + 0x60) * self->field128; // 0x00885D17
        scaled += i >> 5;                                 // 0x00885D20/23
        uint32_t* bits = *reinterpret_cast<uint32_t**>(mgr + 0x64); // 0x00885D25
        uint32_t mask = 1u << (i & 0x1F);                  // 0x00885D2A..32
        if (bits[scaled] & mask)                           // 0x00885D34
            continue;
        CommitRangeCallback(self, reinterpret_cast<void*>(0x00885C90)); // 0x00885D42
    }
done:
    self->field120 = 5;                                  // 0x00885D58
    return true;                                         // 0x00885D62
}
}
