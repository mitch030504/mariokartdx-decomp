#pragma once
// ---------------------------------------------------------------------------
// msg_batch27.h - msg shapes of the cont-msg13 continuation (B04-std).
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
// 007897B0 - SELECT5 arrow-table update.
//   [this+0x98] selects a dword table from 0xA78CF4; the table is walked
//   until the 0x16 terminator.  Per entry n (0-based):
//     text = snprintf("SELECT5_PANEL%02d", n + 1)      (0x009F960C)
//     0x007891A0(this, text, entry, this->+0x98 == 2)
//     text = snprintf("%s_SWTBL_ARROW_TABLE", text)     (0x009F9620)
//     hash = CRC32(text)                               (table 0x00A5C3B0)
//     virtual [this+0x84]+0x58, vtable +0x14 (hash, n >= 7 ? 7 : 5)
//   The names describe what the strings are; the roles of 007891A0's
//   arguments and of the 7/5 flag are LIKELY, not established.
// ---------------------------------------------------------------------------
class ArrowTableSink;
class ArrowTableOwner;
struct ArrowTableSinkVtbl {
    void (*_Reserved0[5])();                                    // +0x00..+0x10
    void (*_Dispatch14)(ArrowTableSink *self, std::uint32_t hash,
                        std::int32_t flag);                    // +0x14
};
class ArrowTableSink {
public:
    ArrowTableSinkVtbl *_Vtbl0;                                 // +0x00
};
class ArrowTableOwner {
public:
    char _Reserved0[0x58];
    ArrowTableSink *_Sink58;                                   // +0x58
};
class MsgArrowTableHost {
public:
    char _Reserved0[0x84];
    ArrowTableOwner *_Owner84;                                 // +0x84
    char _Reserved88[0x98 - 0x88];
    std::int32_t _Index98;                                     // +0x98
};
extern std::uint32_t *g_arrowTableA78CF4[];                    // 0x00A78CF4
extern std::uint32_t g_crc32TableA5C3B0[256];                  // 0x00A5C3B0
extern int (*g_snprintf9434C4)(char *, std::uint32_t,
                              const char *, ...);              // 0x009434C4
extern char g_fmt9F960C[];                                     // 0x009F960C
extern char g_fmt9F9620[];                                     // 0x009F9620
void msg_s_swtbl_difficulty_007891A0(MsgArrowTableHost *self, char *text,
                                   std::int32_t code,
                                   std::int32_t isIndexTwo);   // 0x007891A0
void __security_check_cookie();                                // 0x008C68A1
void msg_select5_arrow_table_007897B0(MsgArrowTableHost *self);
    }
}
#pragma pack(pop)
