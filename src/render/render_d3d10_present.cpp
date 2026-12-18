// B12-render continuation 14: the D3D10 present path 0x008425A0.
//
// The guest body is a regular unrolled sequence over eighteen dword fields of
// the render-subsystem singleton (0x0083AFA0), +0x1A8..+0x1EC step 4.  Each
// field is read under the inlined guard, released through vtable slot 2
// (byte offset 8) when non-null, then zeroed under the guard again.  The
// source expresses the same regular pattern as a loop over the member
// addresses; the guest simply unrolled it.  No x87 instructions (PE count 0).
#include <cstdint>
#include "mkdx/render/D3d10Device.h"
namespace render {
// The guest calls vtable[byteOffset/4] with the object pushed as argument.
static void CallVtable(void* obj, unsigned byteOffset)
{
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void (*)(void*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + byteOffset))(obj);
}
// @lift 008425A0
// @this esi
// @class RenderSubsys
// @branches 90
// @indirect 90
// @cc cdecl, no arguments; no ret pop
//
// Name: symbol-map/remaining.tsv `d3d10_device_present` (confirmed band).
void D3d10DevicePresent()
{
    RenderSubsys* s = GetProcessSingleton(); // 0x8425A3
    uint32_t* fields[] = {                   // the eighteen released members
        &s->field_1A8, &s->field_1AC, &s->field_1B0, &s->field_1B4, &s->field_1B8,
        &s->field_1BC, &s->field_1C0, &s->field_1C4, &s->field_1C8, &s->field_1CC,
        &s->field_1D0, &s->field_1D4, &s->field_1D8, &s->field_1DC, &s->field_1E0,
        &s->field_1E4, &s->field_1E8, &s->field_1EC,
    };
    for (unsigned k = 0; k < 18; ++k) {       // guest: 0x8425C1 .. 0x842D0D unrolled
        if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);
        void* p = reinterpret_cast<void*>(static_cast<uintptr_t>(*fields[k]));
        if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
        if (p)
            CallVtable(p, 8);
        s = GetProcessSingleton();
        if (g_renderGuardActive) g_renderGuardFnA(&g_renderGuardObject);
        *fields[k] = 0;
        if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
    }
    // 0x842D17: the final guard runs after the callee-saved registers are popped.
    if (g_renderGuardActive) g_renderGuardFnB(&g_renderGuardObject);
}
}
