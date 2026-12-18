#pragma once
// ---------------------------------------------------------------------------
// msg_batch25.h - msg shapes of the cont-msg12 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "msg_batch22.h"
#include "msg_batch23.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 006C9C10 - popup panel state update.  `this` arrives in esi and stays there.
// A running value ([0xEAEE5C]->+0xE8) is reduced by the entries of the table
// at 0x00A8F024 (index stored in [this+0x98]) until an entry is -1 or larger
// than the remainder (at most six entries).  Index 0 sets [this+0x94] = 10
// and returns.  Otherwise the 0x14-byte record at (index-1) of
// [[this+0x8C]+0x40] is filled as {record, 0.0f, 0.0f, 1.0f, 1.0f} through the
// item at [[this+0x14]+0x70] (virtual call +0x24, format 0x009DC09C), the
// state at [this+0x94] becomes 6 when both [this+0x98] and [0xEB8FB4] are 5
// (2 otherwise), and [0xEC2A08] gets +0x16C = 1 and +0x165 = 0.
// ---------------------------------------------------------------------------
class MsgBootObj {
public:
    char _Reserved0[0x38];
    MsgStackString _Text38;                                   // +0x38 (string)
    char _Reserved50[0x8C - 0x50];
    std::int32_t _Value8C;                                     // +0x8C
    char _Reserved90[0xE8 - 0x90];
    std::int32_t _ValueE8;                                     // +0xE8
    char _ReservedEC[0x26F4 - 0xEC];
    unsigned char _Byte26F4;                                   // +0x26F4
};
class MsgGlobalObj {
public:
    char _Reserved0[0x165];
    unsigned char _Byte165;                                   // +0x165
    char _Reserved166[0x16C - 0x166];
    std::uint32_t _Word16C;                                    // +0x16C
};
class MsgPanelObj {
public:
    char _Reserved0[0x14];
    PopupHostInner *_Inner14;                                 // +0x14
    char _Reserved18[0x8C - 0x18];
    PopupRecordTable *_Table8C;                               // +0x8C
    char _Reserved90[0x94 - 0x90];
    std::uint32_t _State94;                                   // +0x94
    std::uint32_t _State98;                                   // +0x98
};
extern MsgBootObj *g_bootEAEE5C;                              // 0x00EAEE5C
extern std::int32_t g_tableA8F024[];                           // 0x00A8F024
extern std::int32_t g_atEB8FB4;                                // 0x00EB8FB4
extern void *g_msgGlobal;                                     // 0x00EC2A08
extern char g_text9DC09C[];                                    // 0x009DC09C
void panel_state_update_6C9C10(MsgPanelObj *self);
    }
}
#pragma pack(pop)
