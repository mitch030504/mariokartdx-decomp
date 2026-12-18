// ---------------------------------------------------------------------------
// vswprintf.cpp - reconstructed glue sources, group "vswprintf" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/vswprintf.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0081EA60 - vswprintf_c_l_wrapper_0081EA60
// symbol-map: confirmed
// Wide-format wrapper around _vswprintf_c_l.
// @lift 0081EA60
// @branches 0
// @indirect 1
uint32_t vswprintf_c_l_wrapper_0081EA60(uint32_t d0, uint32_t a3, uint32_t a0, uint32_t a1)
{
    (void)d0;
    (void)a3;
    (void)a0;
    return _vswprintf_c_l(a1);
}
    }
}
