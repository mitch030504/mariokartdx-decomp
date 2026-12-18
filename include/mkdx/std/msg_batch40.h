#pragma once
// ---------------------------------------------------------------------------
// msg_batch40.h - msg shapes of the cont-msg14 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00686600 - tire-effect setup for the front-left wheel (ret 4).
//   block = operator_new(0x3C); [self+0x890] = block;
//   count = [self+0x230] - 1:
//     count == 0 -> selectors (0x5C, 0x5D)
//     count == 1 -> (0x5E, 0x5F)
//     else       -> (0x5A, 0x5B)
//   helper_686180(self, 0x009BB520, 1.0f)   (eax = first selector, edi = block)
//   for n in 0..3:
//     helper_686180(self, text[n], scale[n]) (eax = second selector,
//                                            edi = block + n*0xC + 0xC)
//   text  = {0x009CD464, 0x009CD470, 0x009CD47C, 0x009CD488}
//   scale = {[0x0098BE14], [0x0098BE14], 1.0f, 1.0f}
//   The register-only arguments of 0x00686180 (eax selector, edi destination)
//   are documented here because the C++ call cannot carry them.
// ---------------------------------------------------------------------------
class TireFxHost40 {
public:
    char _Reserved0[0x230];
    std::uint32_t _Count230;                                   // +0x230
    char _Reserved234[0x890 - 0x234];
    void *_Block890;                                           // +0x890
};
extern float g_float98BE14;                                     // 0x0098BE14
extern char g_text9BB520[];                                     // 0x009BB520
extern char g_text9CD464[];                                     // 0x009CD464
extern char g_text9CD470[];                                     // 0x009CD470
extern char g_text9CD47C[];                                     // 0x009CD47C
extern char g_text9CD488[];                                     // 0x009CD488
void helper_686180(void *self, const char *text, float value,
                   std::uint32_t selector, char *dest);         // 0x00686180 (role not established; stack args self/text/value, selector in eax, dest in edi)
void security_check_cookie();                                   // 0x008C68A1
void tire_fx_fl_00686600(TireFxHost40 *self);
    }
}
#pragma pack(pop)
