#pragma once
// ---------------------------------------------------------------------------
// msg_batch19.h - msg shapes of the cont-msg11 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "stl_batch8.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00606F70 - step a six-state popup state machine (state at +0xAC, the
// dispatch owner at +0xA4).  The jump table is at 0x0060709C; each arm drives
// the dispatch object at [this+0xA4]+0x58 with magic keys and advances the
// state.  After the switch one of six message pointers is displayed through
// 0x00854E70(0x64, 0x64, 0x009B9A80, message[state]).  `this` arrives in ecx
// (moved to esi); ret 4, but the single stack argument is never read.
// ---------------------------------------------------------------------------
class MsgSubA4 {
public:
    char _Reserved0[0x58];
    RecordDispatch _Dispatch58;                 // +0x58
};
class StateObj606F {
public:
    char _Reserved0[0xA4];
    MsgSubA4 *_SubA4;                          // +0xA4
    std::uint32_t _StateAC;                    // +0xAC
};
extern char g_msg9B9A34[];                // 0x009B9A34
extern char g_msg9B9A40[];                // 0x009B9A40
extern char g_msg9B9A4C[];                // 0x009B9A4C
extern char g_msg9B9A58[];                // 0x009B9A58
extern char g_msg9B9A64[];                // 0x009B9A64
extern char g_msg9B9A74[];                // 0x009B9A74
extern char g_msg9B9A80[];                // 0x009B9A80
bool sub_606F40(void *self);                    // 0x00606F40
bool sub_4032B0(void *self, std::uint32_t tag);  // 0x004032B0
// 0x00854E70 - display a message; the first two arguments are 0x64 and the
// third is the format pointer.  Argument roles are LIKELY.
void draw_message_854E70(int x, int y, const void *format, const void *text);
void state_machine_606F70(StateObj606F *self);
    }
}
#pragma pack(pop)
