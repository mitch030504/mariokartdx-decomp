// ---------------------------------------------------------------------------
// msg_splash.cpp - reconstructed glue sources, group "msg_splash" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/msg_splash.h"
#include "mkdx/glue/fpu.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00741350 - msg_splash__helper_00741350
// symbol-map: likely
// Splash-message helper: seeds the +0x2580 state with rand and calls 0076D8B0; shared by
//   msg_splash_1/2 and clEventWaterOut.
// @lift 00741350
// @branches 3
// @indirect 1
// @calls 0076D8B0
uint32_t sub_00741350(uint32_t a2, uint32_t a0, uint32_t a1)
{
    int64_t _n = guest_undefined();
    int32_t _d = guest_undefined();
    double _fp0;
    uint32_t t11;
    uint32_t v_m8;
    uint32_t v_mC;
    uint32_t v_m10;
    (void)a2;
    rand();
    if ((int32_t)(_n % _d) <= 0x46) {
        if (field<uint32_t>(a0, 0x38) == 0) goto L_00741398;
        if (field<uint32_t>(field<uint32_t>(a0, 0x38), 0x2580) == 0) goto L_00741398;
        _fp0 = g_00992668;
        t11 = field<uint32_t>(field<uint32_t>(a0, 0x38), 0x2580);
        v_m8 = _fp0;
        v_mC = _fp0;
        v_m10 = _fp0;
        sub_0076D8B0(a1, t11, a1);
    }
    return guest_undefined();
    L_00741398:;
}
    }
}
