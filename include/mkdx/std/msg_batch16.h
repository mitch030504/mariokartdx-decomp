#pragma once
// ---------------------------------------------------------------------------
// msg_batch16.h - msg shapes of the cont-msg11 continuation (B04-std).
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
// 007769E0 - record dispatch update.  The dispatch object at [this+0xA8]+0x58
// gets vtable slot +0x14 called with (0xA37071E2, 6), then a 0x14-byte record
// {dword, 0.0f, 0.0f, 1.0f, 1.0f} is written through the record sub-object at
// [[this+0xA8]+8]+0x70 (vtable slot +0x24 with format 0x009F64C0, records at
// +0x1C).  The dword is [this+0xB0]->+0x40 + ([this+0x98]*5 - 10)*4.  Then the
// same slot is called with (0x2EBF051B, 1), an optional report goes through
// 0x004B75D0 when the global at 0x00EC2A34 is set, and [this+0x8C] becomes 6.
// ---------------------------------------------------------------------------
class MsgDispatchOwner {
public:
    char _Reserved0[8];
    RecordOwner *_Ptr8;                          // +0x08
    char _ReservedC[0x58 - 0x0C];
    RecordDispatch _Dispatch58;                  // +0x58
};
class MsgTableB0 {
public:
    char _Reserved0[0x40];
    std::uint32_t *_Base40;                       // +0x40
};
class MsgStateA8 {
public:
    char _Reserved0[0x8C];
    std::uint32_t _State8C;                       // +0x8C
    char _Reserved90[0x98 - 0x90];
    std::uint32_t _Index98;                       // +0x98
    char _Reserved9C[0xA8 - 0x9C];
    MsgDispatchOwner *_A8;                       // +0xA8
    char _ReservedAC[0xB0 - 0xAC];
    MsgTableB0 *_B0;                             // +0xB0
};
extern void *g_ptrEC2A34;                        // 0x00EC2A34
extern const char g_recordFormatD[];              // 0x009F64C0
// 0x004B75D0 - report helper reached only when 0x00EC2A34 is set.  The two
// stack arguments are the global and 0x623; ecx = 0 and edx = 5 are also set
// but their roles are not established.
void report_4B75D0(void *object, int code);
void msg_record_dispatch_7769E0(MsgStateA8 *self);
    }
}
#pragma pack(pop)
