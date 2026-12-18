#pragma once
// ---------------------------------------------------------------------------
// msg_batch35.h - msg shapes of the cont-msg13 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "msg_batch34.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007F9670 - player background texture update (`this` in ecx, no stack
// arguments).
//   - [this+0x15C] is an owner whose +0x58 dispatch object gets key
//     0x7D889651 flag 1; a helper 0x00885CC0 is called first with ecx = 5;
//   - a 4-iteration loop over two parallel tables (magic keys
//     0x8678B6CE/0xECDAAF66/0xDD32B5FB/0x7B45BE4F and the formats
//     PLAYER1..4_BG_TEX at 0x009EF164/154/144/134) dispatches each key with
//     flag 0, then, when [owner+8]->+0x70 exists, its vtable +0x24(format)
//     returns a sub-index and the 0x14-byte record
//     [[+8]->+0x70 +0x1C] + sub-index*0x14 is filled with
//     {[this+0x160]->+0x40 + running, 0.0f, 0.0f, 1.0f, 1.0f} where running
//     advances by 0x14 per iteration.
// The helper 0x00885CC0 has no established role.
// ---------------------------------------------------------------------------
class PlayerBgSub;
class PlayerBgSub {
public:
    char _Reserved0[0x70];
    HonorSub70 *_Ptr70;                                       // +0x70
};
class PlayerBgOwner {
public:
    char _Reserved0[8];
    PlayerBgSub *_Ptr8;                                       // +0x08
    char _ReservedC[0x58 - 0xC];
    HonorSink _Sink58;                                        // +0x58
};
class PlayerBgTable {
public:
    char _Reserved0[0x40];
    char *_Base40;                                            // +0x40
};
class HonorLoopObj {
public:
    char _Reserved0[0x15C];
    PlayerBgOwner *_Ptr15C;                                   // +0x15C
    PlayerBgTable *_Ptr160;                                   // +0x160
};
class PlayerTexRecord {
public:
    std::uint32_t _Word0;                                     // +0x00
    float _Word4;                                             // +0x04
    float _Word8;                                             // +0x08
    float _WordC;                                             // +0x0C
    float _Word10;                                            // +0x10
};
extern char g_text9EF164[];                                    // 0x009EF164
extern char g_text9EF154[];                                    // 0x009EF154
extern char g_text9EF144[];                                    // 0x009EF144
extern char g_text9EF134[];                                    // 0x009EF134
// 0x00885CC0 - helper with no established role (called with ecx = 5).
void msg_helper_885CC0(std::uint32_t arg);                     // 0x00885CC0
void __security_check_cookie();                                // 0x008C68A1
void msg_player_bg_tex_7F9670(HonorLoopObj *self);
    }
}
#pragma pack(pop)
