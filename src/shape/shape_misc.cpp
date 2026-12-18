// ---------------------------------------------------------------------------
// shape_misc.cpp - hand-written cold fragments of the shape family that do
// not fit one of the mechanical templates (see tools/gen_fragments.py for the
// 1,104 generated ones in shape.cpp).
//
// These are still fragments of larger functions: no prologue, entered with
// the parent's frame pointer in EBP. Each one is written out individually
// because its body touches a global or the x87 stack.
// ---------------------------------------------------------------------------
#include "mkdx/shape/shape_common.h"
namespace mkdx::shape {
// @lift 00938358
// @branches 0
// @indirect 0
// Fragment: swaps x87 ST0/ST1, then transfers to the code at 0x0093835A.
// The catalog marks 0093835A as an address-taken interior point, so this is a
// tail transfer into the rest of the parent, not a call to a function entry.
void frag_00938358(ParentFrame *)
{
    x87_swap_st0_st1();
    sub_0093835A();
}
// @lift 00942440
// @branches 1
// @indirect 0
// Fragment: if the global object at 0x00EBBF88 exists, shut it down through
// 0x0074DD20. The global's role is not established.
void frag_00942440(ParentFrame *)
{
    void *object = g_object_EBBF88;
    if (object != nullptr)
        sub_0074DD20(object);
}
// @lift 00942A90
// @branches 1
// @indirect 0
// Fragment: static teardown - if the object at 0x00EAF4EC was created, call
// 0x0083AF60 (its setter, catalog set_field_0x600) and clear the pointer.
void frag_00942A90(ParentFrame *)
{
    if (g_object_EAF4EC != nullptr) {
        set_field_0x600();
        g_object_EAF4EC = nullptr;
    }
}
// @lift 00942E80
// @branches 0
// @indirect 0
// Fragment: static initialisation of the allocator object at 0x00EC2460
// through its vtable initialiser 0x00893280.
void frag_00942E80(ParentFrame *)
{
    DefaultValueAllocator_vtable_init(g_defaultValueAllocator);
}
}
