#pragma once
// Guest globals read by 004F3570. Names are LIKELY role names; the address is
// the hard fact. 0xA177D8 (0.5), 0xA17908 (pi/180) and 0xA17688 (2^32) are
// already established by other documents (docs/validation/RE/...), the rest
// are named from their use in this kernel only.
#include <stdint.h>
namespace render {
struct StandardHash;
extern float  g_floatConstant99A770; // 0x0099A770 scalar curve argument
extern float  g_uintToFloatBias;      // 0x00A17688 4294967296.0f, x87 uint fix-up
extern double g_anglePeriodA176A0;    // 0x00A176A0 angle wrap constant
extern double g_frameDeltaA176D0;     // 0x00A176D0 frame delta (also read by 0x00628EC0)
extern double g_halfA177D8;           // 0x00A177D8 0.5
extern double g_constA178F8;          // 0x00A178F8 scale in the 1/(x*k) reciprocal
extern double g_degToRad;             // 0x00A17908 pi/180
extern double g_curveConstA17A78;     // 0x00A17A78 shared VFX curve constant (also in 005E6120)
extern double g_angleLimitA17AC0;     // 0x00A17AC0 angle clamp limit
extern double g_constA17D68;          // 0x00A17D68
extern double g_constA18270;          // 0x00A18270
extern StandardHash* g_standardHash;  // 0x00EC2B34 bm3::StandardHash (vtable slot 5 called)
}
