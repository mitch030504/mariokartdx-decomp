// B12-render continuation 3: render subsystem teardown.
#include <cstdint>
#include "mkdx/render/RenderList.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by earlier passes (MAPPING.tsv).
void DeinitRenderSubsystem(RenderSubsystem2* subsystem);
// Out-of-batch edges (tools/externals.tsv).
void DestroyArray(void* first, unsigned elemSize, u32 count, void (*dtor)(void*)); // 0x008C69E3
void ArrayElementDtor(void* element);                     // 0x00625D90
// @lift 004109E0
// @this esi
// @class render::RenderSubsystem2
// @delegatedGlobals 0xA57ABC, 0x8F610E, 0x625D90
// @branches 4
// @indirect 4   (the [0x943480] release thunk)
// @cc cdecl 1 (this at [ebp+8], ret 4)
//
// Destructor body: deinitializes the subsystem, then releases and clears the
// four three-pointer blocks at +0x388, +0x378, +0x368 and +0x240 (each with
// the live-block counter and the [0x943480] free thunk), and finally destroys
// the four embedded 0x90-byte sub-objects at +0. The /GS cookie and SEH frame
// (0xA57ABC, handler 0x8F610E) are compiler boilerplate and are elided.
void DestroyRenderSubsystem(RenderSubsystem2* self)
{
    DeinitRenderSubsystem(self);                          // 0x00410A10
    if (self->field388) {                                 // 0x00410A23
        --g_liveBlockCount;                               // 0x00410A27
        g_releaseBlock(self->field388);                   // 0x00410A2E
    }
    self->field388 = nullptr;                             // 0x00410A33
    self->field38C = nullptr;                             // 0x00410A39
    self->field390 = nullptr;                             // 0x00410A3F
    if (self->field378) {                                 // 0x00410A4B
        --g_liveBlockCount;                               // 0x00410A4F
        g_releaseBlock(self->field378);                   // 0x00410A56
    }
    self->field378 = nullptr;                             // 0x00410A5B
    self->field37C = nullptr;                             // 0x00410A61
    self->field380 = nullptr;                             // 0x00410A67
    if (self->field368) {                                 // 0x00410A73
        --g_liveBlockCount;                               // 0x00410A77
        g_releaseBlock(self->field368);                   // 0x00410A7E
    }
    self->field368 = nullptr;                             // 0x00410A83
    self->field36C = nullptr;                             // 0x00410A89
    self->field370 = nullptr;                             // 0x00410A8F
    if (self->field240) {                                 // 0x00410A9B
        --g_liveBlockCount;                               // 0x00410A9F
        g_releaseBlock(self->field240);                   // 0x00410AA6
    }
    self->field240 = nullptr;                             // 0x00410AB8
    self->field244 = nullptr;                             // 0x00410ABE
    self->field248 = nullptr;                             // 0x00410AC4
    DestroyArray(self, 0x90, 4, ArrayElementDtor);        // 0x00410AD1
}
}
