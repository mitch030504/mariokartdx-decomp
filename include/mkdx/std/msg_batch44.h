#pragma once
// ---------------------------------------------------------------------------
// msg_batch44.h - msg shapes of the cont-msg15 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_batch20.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00676250 - build a short text at this+0x1C0.  this arrives in ecx (thiscall,
// no stack arguments) and the buffer pointer is returned in eax.
//   if ([0xEB8F88] == 1 && [0xEB8FD8] == 0) {
//     id = [this]; n = 0x00676220(); code = table[id];
//     list = code == 0xE ? {0xD, code} : code == 0x1A ? {code, 0x1B, 0x1C} : none;
//     match = last index of id in list + 1 (1 when absent);
//     sprintf(this+0x1C0, format98, n + 1, code, match);
//   } else sprintf(this+0x1C0, format8C);
// The format strings sit next to g_format9BEE84 (0x009BEE84); their contents
// are not established (the MAPPING name hints at a "%02x %02x %02x" shape).
// ---------------------------------------------------------------------------
class MsgIdFormatter {
public:
    std::uint32_t _Id0;                       // +0x00
    char _Reserved04[0x1C0 - 0x04];
    char _Text1C0[0x100];                      // +0x1C0 (text buffer; size not established)
};
extern std::uint32_t g_table996908[];          // 0x00996908
extern std::uint32_t g_wordEB8F88;             // 0x00EB8F88 (compared with 1)
extern std::uint8_t g_byteEB8FD8;              // 0x00EB8FD8 (compared with 0)
extern const char g_format9BEE8C[];            // 0x009BEE8C
extern const char g_format9BEE98[];            // 0x009BEE98
// 0x00676220 - no arguments in the lift's call; ecx = this at the call site.
std::uint32_t helper_clResultAreaAndBlockAnimation_00676220();
void __security_check_cookie();               // 0x008C68A1 (scaffolding)
char *format_message_id_00676250(MsgIdFormatter *self);
    }
}
#pragma pack(pop)
