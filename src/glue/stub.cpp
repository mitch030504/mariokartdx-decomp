// ---------------------------------------------------------------------------
// stub.cpp - reconstructed glue sources, group "stub" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/stub.h"
namespace mkdx {
    namespace glue {
// 0x0076F9F0 - stub_return_true_0076F9F0
// symbol-map: confirmed
// Always returns true, discarding six stack arguments.
// @lift 0076F9F0
// @branches 0
// @indirect 0
uint32_t stub_return_true_0076F9F0(uint32_t in_eax)
{
    return in_eax & 0xFFFFFF00 | 1;
}
    }
}
