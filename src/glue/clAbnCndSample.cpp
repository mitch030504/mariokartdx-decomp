// ---------------------------------------------------------------------------
// clAbnCndSample.cpp - reconstructed glue sources, group "clAbnCndSample" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnCndSample.h"
namespace mkdx {
    namespace glue {
// 0x00647310 - single_call_msg_2f_2f_00641fd0_00647310
// symbol-map: class clAbnCndSample, likely, stdcall, 8 args
// body shape: single call msg 2f 2f 00641fd0 to L_00641FD0 (msg_2f_2f_00641FD0) (no string,
//   import, vtable or doc signal)
// @lift 00647310
// @this ecx
// @branches 0
// @indirect 0
// @calls 00641FD0
uint32_t single_call_msg_2f_2f_00641fd0_00647310(uint32_t self, uint32_t a3, uint32_t a0, uint32_t a1)
{
    double _fp0;
    uint32_t v_mC;
    _fp0 = a0;
    v_mC = _fp0;
    return sub_00641FD0(self, self, a1, a3);
}
    }
}
