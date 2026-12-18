// ---------------------------------------------------------------------------
// msg_batch40.cpp - continuation B04-std (cont-msg14), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch40.h"
namespace mkdx {
    namespace stdx {
// @lift 00686600
// @this none
// @branches 3
// @indirect 0
void tire_fx_fl_00686600(TireFxHost40 *self)
{
    char *block = (char *)operator_new(0x3C);                // 0x00830CA0
    self->_Block890 = block;                                // 00686659

    std::uint32_t count = self->_Count230;                   // +0x230
    std::uint32_t firstSel;
    std::uint32_t secondSel;
    if (--count == 0) {                                     // 0068665F
        firstSel = 0x5Cu;
        secondSel = 0x5Du;
    } else if (--count == 0) {                              // 00686662
        firstSel = 0x5Eu;
        secondSel = 0x5Fu;
    } else {
        firstSel = 0x5Au;
        secondSel = 0x5Bu;
    }

    // eax = firstSel, edi = block (register-only arguments of 0x00686180).
    helper_686180(self, g_text9BB520, 1.0f, firstSel, block); // 0x00686180

    const float scales[4] = { g_float98BE14, g_float98BE14, 1.0f, 1.0f };
    const char *const texts[4] = { g_text9CD464, g_text9CD470,
                                  g_text9CD47C, g_text9CD488 };
    for (int n = 0; n < 4; ++n) {
        char *dest = (char *)self->_Block890 + n * 0xC + 0xC; // edi
        // eax = secondSel, edi = dest.
        helper_686180(self, texts[n], scales[n], secondSel, dest); // 0x00686180
    }

    security_check_cookie();                                // 0x008C68A1
}
    }
}
