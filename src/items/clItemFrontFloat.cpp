// ---------------------------------------------------------------------------
// clItemFrontFloat.cpp - clItemFrontFloat (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemFrontFloat.h"
namespace mkdx {
// @lift 006D7BC0
// @this ecx
// @class clItemFrontFloat
// @branches 0
// @indirect 0
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Installs the three front-float vtables and jumps into the clItemFront
// destructor body: this is the non-deleting destructor, not a constructor.
void clItemFrontFloatDestroy(clItemFrontFloat *self)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DEA74);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DEC28);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DEC40);
    clItemFrontDtor(self); // 0x006D6A30 (tail)
}
// @lift 006D7BE0
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemFrontFloat
// @branches 1
// @indirect 0
//
// Integrates the angle: angle = 2 * delta + float_value. When the result is
// below the float at 0x00A17850 (and not NaN - the x86 `jp` skips on
// unordered) it wraps by subtracting the double at 0x00A178F0, scales by the
// double at 0x00A17908, takes sin, and writes
// item +0xC4 = sin * field_1FC + field_1F8.
void clItemFrontFloatUpdateAngle(clItemFrontFloat *self, float delta)
{
    float angle = delta + delta;
    angle += self->float_value;
    self->float_value = angle;

    if (angle < g_itemFloat_A17850) {
        angle -= static_cast<float>(g_itemDouble_A178F0);
        self->float_value = angle;
        angle *= static_cast<float>(g_itemDouble_A17908);
        float sine = Sin(angle); // 0x008F1BFA
        self->item_vec_c4_x = sine * self->field_1FC + self->field_1F8;
    }
}
// @lift 006F1180
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemFrontFloat
// @branches 1
// @indirect 1
// @extra 0x0  (vtable store at [this] has no +0xNN expression)
//
// Deleting destructor: installs the vtables, runs the clItemFront teardown,
// then when the flag byte is set decrements the live block counter and frees
// `this`.
clItemFrontFloat *clItemFrontFloatRelease(clItemFrontFloat *self, bool deleting)
{
    self->vtable = reinterpret_cast<GuestVTable *>(0x009DEA74);
    self->vtable_secondary_1 = reinterpret_cast<void *>(0x009DEC28);
    self->vtable_secondary_2 = reinterpret_cast<void *>(0x009DEC40);
    clItemFrontDtor(self); // 0x006D6A30
    if (deleting & 1) {
        --g_liveBlockCount;
        g_operatorDelete(self); // [0x00943480]
    }
    return self;
}
}
