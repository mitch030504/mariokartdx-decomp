// clEffectBase.cpp - fx batch B14-fx, group `clEffectBase`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md: every function
// carries its guest VA; reconstructed bodies are original-shaped C++,
// the rest are documented stubs so the whole group stays accounted for.
#include "mkdx/fx/clEffectBase.h"
#include "mkdx/fx/guest/clEffectBase.h"
namespace mkdx::fx {
using namespace guest;
// Release one entry through its vtable slot 2; the object is passed on the
// stack (the vtable pointer is reloaded into ecx, not the object).
static void releaseEffectEntry(void *object)
{
    void **vtable = *reinterpret_cast<void ***>(object);
    using ReleaseFn = void (*)(void *);
    reinterpret_cast<ReleaseFn>(vtable[2])(object);
}
// 0041DFC0 - clEffectBase cleanup: release the effect at +0x14, clear the
// first two flat-effect slots, release the flat layer (+0x218), then walk the
// 0x80 per-layer blocks releasing the table entry and the layer object of
// each block.
// @lift 0041DFC0
// @this edi   (edi = eax at entry: the effect base object)
// @class XelibClEffectBase
// @branches 5
// @indirect 4
// @extra 0xFFFFFFFC (first layer_effects slot of each block, reached as edi-4)
void clEffectBase__release_tables(XelibClEffectBase *self)
{
    if (self->field_014 != 0) {                  // +0x14
        releaseEffectEntry(reinterpret_cast<void *>(self->field_014));
        self->field_014 = 0;
    }
    self->flat_effects[0] = nullptr;             // +0x18
    self->flat_effects[1] = nullptr;             // +0x1C
    if (self->flat_layer != nullptr) {           // +0x218
        releaseEffectEntry(self->flat_layer);
        self->flat_layer = nullptr;
    }
    for (int i = 0; i < 0x80; ++i) {
        if (self->table_21C[i] != 0) {           // +0x21C + 4*i
            releaseEffectEntry(reinterpret_cast<void *>(self->table_21C[i]));
            self->table_21C[i] = 0;
        }
        self->layer_effects[i * 0x80] = nullptr;      // +0x41C + i*0x200
        self->layer_effects[i * 0x80 + 1] = nullptr;  // +0x420 + i*0x200
        if (self->layers[i] != nullptr) {        // +0x1041C + 4*i
            releaseEffectEntry(self->layers[i]);
            self->layers[i] = nullptr;
        }
    }
}
// 00838BB0 - install the clEffectBase vtable (vtable 0x00A10394). Original
// ABI: the object is in EAX.
// @lift 00838BB0
// @this eax
// @class XelibClEffectBase
// @branches 0
// @indirect 0
void clEffectBase__install_vtable(XelibClEffectBase *self)
{
    self->vtable = reinterpret_cast<void *>(kVtableClEffectBase);  // +0x00
}
}
