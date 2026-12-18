// ---------------------------------------------------------------------------
// clItemKouraKuppa.cpp - clItemKouraKuppa (B22-items)
// Target: MK_AGP3_FINAL.exe v1.18.16
// ---------------------------------------------------------------------------
#include "mkdx/items/clItemKouraKuppa.h"
namespace mkdx {
// @lift 006E7C30
// @this esi  (this is [ebp+8], loaded into ESI by the prologue)
// @class clItemKouraKuppa
// @branches 0
// @indirect 0
// @extra 0x0, 0x1D4  (0x0: vtable store has no +0xNN expression; 0x1D4:
//        reached only by `lea` as the std::string this pointer)
//
// Constructor body with an SEH frame (not reproduced): shell construction
// with variant 0x55, the three vtables, variant id 5, effect id 0xC1 and the
// "center" name.
clItemKouraKuppa *clItemKouraKuppa::Init(int arg)
{
    clItemKouraCtor(this, 0x55, arg); // 0x006E49D0, EAX = variant
    vtable = reinterpret_cast<GuestVTable *>(0x009E70F4);
    vtable_secondary_1 = reinterpret_cast<void *>(0x009E72A8);
    vtable_secondary_2 = reinterpret_cast<void *>(0x009E72C0);
    variant_id = 5; // +0x1F4
    effect_id = 0xC1; // +0x1D0
    StringAssign(reinterpret_cast<char *>(this) + 0x1D4, "center", 6); // 0x009BD4B8
    return this;
}
// @lift 006E7D10
// @this esi  (this arrives in ECX, moved to ESI by the prologue)
// @class clItemKouraKuppa
// @branches 0
// @indirect 1
// @extra 0x148  (reached only by `lea ecx, [esi+0x148]` as a this pointer)
//
// Runs the front helper, dispatches the variant id (+0x1F4) through virtual
// +0x124, initialises the CHandle at +0x148 with (0xB6, -1) and stores the
// returned handle at +0x1F0.
void clItemKouraKuppa::SlotUpdate()
{
    clItemFrontHelper_6D6F10(this); // 0x006D6F10
    CallVirtual(this, 0x124, variant_id);
    timer_marker = reinterpret_cast<int32_t>(CHandleInit(
        reinterpret_cast<char *>(this) + 0x148, 0xB6, -1));
}
// @lift 006E7D50
// @this ecx
// @class clItemKouraKuppa
// @branches 2
// @indirect 0
// @extra 0xE0  (inside clItemBase::item_flags_df, which the corpus declares as one 32-bit field at +0xDF)
//
// Hit handler (ret 8): when the byte at +0xE0 is clear and the second argument
// equals the owner (+0x68), initialises the CHandle at +0x148 with
// (0x3E9, -1) and returns.
void clItemKouraKuppa::Hit(void *other, void *ownerArg)
{
    (void)other;
    if (field_E0 != 0) // +0xE0, inside item_flags_df
        return;
    if (ownerArg == owner)
        return;
    CHandleInit(reinterpret_cast<char *>(this) + 0x148, 0x3E9, -1);
}
}
