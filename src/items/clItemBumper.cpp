// ---------------------------------------------------------------------------
// clItemBumper.cpp - clItemBumper (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemBumper.h"
namespace mkdx {
// @lift 006DD3F0
// @this -  (no object argument)
// @class -
// @branches 0
// @indirect 0
//
// One guest call: push 0xF and call 0x006D9020 (clItemPut state dispatcher,
// group clItemPut). The callee's `ret 4` pops the argument, so this is a plain
// forward with the result left in EAX.
void DispatchPutStateF()
{
    ItemPutStateDispatch(0xF);
}
// @lift 006E4580
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemBumper
// @branches 0
// @indirect 1
// @extra 0x148  (reached only by `lea ecx, [esi+0x148]` as a this pointer)
//
// Sets up the bumper's effect: the float at 0x00992668 is handed to the
// banana-train effect state update together with (effect_instance, 4, 0);
// then the sub-object at +0x148 is initialised as a CHandle with (0x187, -1);
// then the item state dispatcher at +0xBC runs with (3, 1, 1).
// The two incoming stack arguments are never read (ret 8).
void clItemBumper::Dispatch(int arg0, int arg1)
{
    (void)arg0;
    (void)arg1;
    BananaTrainEffectState(effect_instance, 4, 0, g_itemEffectScale);

    CHandleInit(reinterpret_cast<void *>(reinterpret_cast<char *>(this) + 0x148),
                0x187, -1);

    CallVirtual(this, 0xBC, 3, 1, 1); // clItemBase vtable +0xBC (slot 47)
}
}
