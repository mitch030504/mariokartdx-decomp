#pragma once
// Render-list node construction and subsystem teardown (B12-render continuation).
#include <stdint.h>
namespace render {
// The output node written by BuildIndexedRenderNode (0x005D2AC0, EAX).
struct RenderListNode {
    uint8_t  pad00[0x04]; // +0x00
    uint32_t field4;     // +0x04 from pool+0x04
    uint32_t field8;     // +0x08 from source+0x10
    uint32_t fieldC;     // +0x0C from source+0x0C
    uint32_t index;      // +0x10 computed (or the consumed source+0x04)
    uint32_t prim;       // +0x14 always 2
    uint32_t field18;    // +0x18 always 4
    uint32_t count;      // +0x1C
    uint32_t field20;    // +0x20 from pool+0x0C
    float    field24;    // +0x24 always 0.0f
};
// The ECX argument of BuildIndexedRenderNode.
struct IndexSource {
    uint32_t field4;  // +0x04
    uint32_t fieldC;  // +0x0C
    uint32_t pad10;   // +0x08..+0x0C
    uint32_t field10; // +0x10
};
// The [ebp+0x14] argument of BuildIndexedRenderNode.
struct IndexPool {
    uint32_t field4; // +0x04
    uint32_t fieldC; // +0x0C
};
// The render-manager object torn down by DeinitRenderSubsystem (0x00410950)
// and freed by DestroyRenderSubsystem (0x004109E0).
struct RenderSubsystem2 {
    uint8_t  pad00[0x240]; // +0x00 (four embedded 0x90-byte sub-objects)
    void*    field240;   // +0x240
    void*    field244;   // +0x244
    void*    field248;   // +0x248
    uint8_t  pad24C[0x04]; // +0x24C
    void*    slots[4];   // +0x250 four release slots
    uint8_t  pad260[0x108]; // +0x260
    void*    field368;   // +0x368
    void*    field36C;   // +0x36C
    void*    field370;   // +0x370
    uint8_t  pad374[0x04]; // +0x374
    void*    field378;   // +0x378
    void*    field37C;   // +0x37C
    void*    field380;   // +0x380
    uint8_t  pad384[0x04]; // +0x384
    void*    field388;   // +0x388
    void*    field38C;   // +0x38C
    void*    field390;   // +0x390
    uint8_t  pad394[0x04]; // +0x394
    void*    field398;   // +0x398
    void*    field3A0;   // +0x3A0
};
// The pool object committed by PoolCommitRange (0x00885CC0, ESI).
struct RenderPool {
    void*    field0;   // +0x00 entry array base
    uint8_t  pad04[0x0C]; // +0x04
    void*    field10;  // +0x10 owner
    uint8_t  pad14[0x10C]; // +0x14
    uint32_t field120; // +0x120 state set to 5
    uint32_t pad124;  // +0x124
    uint32_t field128; // +0x128 committed index
};
// Guest live-block counter decremented when 0x00410950 frees the +0x3A0 block.
extern uint32_t g_liveBlockCount;             // 0x00EAF02C
// Free function installed at 0x00943480 (import thunk in the data section).
extern void (*g_releaseBlock)(void* block);   // 0x00943480
}
