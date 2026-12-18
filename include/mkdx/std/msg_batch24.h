#pragma once
// ---------------------------------------------------------------------------
// msg_batch24.h - msg shapes of the cont-msg12 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "msg_batch22.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007A8180 - frame update.  `this` arrives in esi and stays there.  A record
// is taken from [this+0x94]->+0x40 at index [0xA7AF18] (-1 becomes 0, five
// dwords per record); when the item at [[this+0x14]+0x70] exists, a virtual
// call on it (+0x24, format 0x009F6504) returns an index and the record
// {record, 0.0f, 0.0f, 1.0f, 1.0f} is written there.  When [this+0xDC] is 0
// a dispatch (0xBC42075F, 3) runs if [this+0xD4] <= 3, [0x00886730] is called
// with format 0x009FABA4 when [this+0xD8] is set, and [this+0xDE] is set when
// [this+0xD4] > 3.  Finally the optional 0x004B75D0 report (code 0x6BC) runs.
// ---------------------------------------------------------------------------
class PopupFrameObj {
public:
    char _Reserved0[0x14];
    PopupHostInner *_Inner14;                                  // +0x14
    char _Reserved18[0x64 - 0x18];
    RecordDispatch _Dispatch64;                                // +0x64
    char _Reserved68[0x94 - 0x68];
    PopupRecordTable *_Table94;                                // +0x94
    char _Reserved98[0xD4 - 0x98];
    std::int32_t _StateD4;                                     // +0xD4
    std::int32_t _FlagD8;                                      // +0xD8
    unsigned char _FlagDC;                                     // +0xDC
    unsigned char _FlagDE;                                     // +0xDE
};
extern std::int32_t g_atA7AF18;                                // 0x00A7AF18
extern char g_text9F6504[];                                    // 0x009F6504
extern char g_text9FABA4[];                                    // 0x009FABA4
void format_886730(void *context, const void *format);          // 0x00886730
void report_4B75D0(void *object, int code, int arg2, int arg3); // 0x004B75D0
void frame_update_7A8180(PopupFrameObj *self);
    }
}
#pragma pack(pop)
