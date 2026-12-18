// vfx_cont_008A.cpp - B14-fx continuation, group `vfx`.
// Functions in the 008A range reconstructed from the lifted bodies
// (lift/<VA>.c) following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx_cont.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 008A75D0 vfx__helper_008A75D0   [reconstructed]
// Pure selector: maps the pair (EAX, ECX) to a small id, 0 when unmapped.
//   (5,6)->1  (5,2)->2  (1,6)->3  (2,2)->4  (1,4)->5  (10,4)->6
// Every test is an equality (jne/je), no ordering.
// @lift 008A75D0
// @branches 10
// @indirect 0
int32_t vfx__helper_008A75D0(uint32_t eax_sel, uint32_t ecx_sel)
{
    if (eax_sel == 5) {
        if (ecx_sel == 6)
            return 1;
        if (ecx_sel == 2)
            return 2;
        return 0;
    }
    if (eax_sel == 1) {
        if (ecx_sel == 6)
            return 3;
        if (ecx_sel == 4)
            return 5;
        return 0;
    }
    if (eax_sel == 2 && ecx_sel == eax_sel)
        return 4;
    if (eax_sel == 10 && ecx_sel == 4)
        return 6;
    return 0;
}
}
