// ---------------------------------------------------------------------------
// alias_of_clTrophyAnimationTask.cpp - reconstructed runtime sources, group "alias_of_clTrophyAnimationTask" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/alias_of_clTrophyAnimationTask.h"
namespace mkdx {
    namespace ui {
// 0x0085A360 - alias_of_clTrophyAnimationTask__helper_0085A390_0085A360
// @lift 0085A360
// @this ecx
// @branches 0
// @indirect 0
// @calls 0085A390
uint32_t sub_0085A360(uint32_t in_eax, uint32_t self, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    double _fp0 = guest_undefined();
    double _fp1;
    double _fp2;
    double _fp3;
    uint32_t v_mC;
    uint32_t v_m10;
    uint32_t v_m14;
    uint32_t v_m18;
    (void)in_edi;
    (void)a3;
    (void)a0;
    v_mC = _fp0;
    _fp1 = field<uint32_t>(in_eax, 0x8);
    v_m10 = _fp1;
    _fp2 = field<uint32_t>(in_eax, 0x4);
    v_m14 = _fp2;
    _fp3 = gmem<uint32_t>(in_eax);
    v_m18 = _fp3;
    sub_0085A390(self);
    return self;
}
    }
}
