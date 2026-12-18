// ---------------------------------------------------------------------------
// return.cpp - reconstructed glue sources, group "return" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/return.h"
namespace mkdx {
    namespace glue {
// 0x008B353D - return_zero_008B353D
// symbol-map: confirmed
// returns 0
// @lift 008B353D
// @branches 0
// @indirect 0
uint32_t return_zero_008B353D()
{
    goto L_008B3596;
    L_008B3596:;
    return 0;
}
    }
}
