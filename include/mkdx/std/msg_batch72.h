#pragma once
// ---------------------------------------------------------------------------
// msg_batch72.h - msg shapes of the cont-msg17 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_batch16.h"
#include "mkdx/std/msg_batch69.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007F2E60 - state step (this in ecx, no other arguments, no return value).
// [this+0x2A0] is a state word driving a jump table indexed by state + 1
// (5 entries; out of range returns):
//   state -1: dispatch [this+0x124] slot +0x18 with magic 0xBBCE88E1;
//             ==1 -> slot +0x14 (0xBBCE88E1, 2) and [this+0x25C] slot +0x14
//                    (0xA897EE98, 1), then 0x004B75D0([0xEC2A34], 0x1A)
//                    when [0xEC2A34] is set;
//             else -> 007AC850([this+0xC0]) decides: when it returns 0,
//                    slots (0xE1065DF8, 0) and (0xBBCE88E1, 3) run and the
//                    state becomes 0.
//   state 0:  007AC850 twice; the second result 0 clears [this+0x284] and
//             sets [this+0x289]; state becomes 1.
//   state 1:  when [this+0x284] > 0xA17738, slot +0x14 (0xBBCE88E1, 4)
//             runs and the state becomes 2.
//   state 2:  when 007AC850 returns 0, the state becomes 3.
//   state 3:  [this+0x294] = 3, state becomes -1.
// The role of the object and of the magic keys is not established.
// ---------------------------------------------------------------------------
class MsgDispatchVtbl72 {
public:
    void *_Reserved0[5];                                        // slots 0..4
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::uint32_t value);                       // +0x14
    int (*_Slot18)(void *self, std::uint32_t magic);             // +0x18
};
class MsgDispatchSubobject72 {
public:
    MsgDispatchVtbl72 *_Vtbl0;                                  // +0x00
};
class MsgChecker72 {
public:
    char _Reserved0[4];                                         // +0x00 (layout not established)
};
class MsgStateDriver72 {
public:
    char _Reserved0[0xC0];
    MsgChecker72 _TargetC0;                                     // +0x0C0
    char _ReservedC4[0x124 - 0xC4];
    MsgDispatchSubobject72 _Target124;                          // +0x124
    char _Reserved128[0x25C - 0x128];
    MsgDispatchSubobject72 _Target25C;                          // +0x25C
    char _Reserved260[0x284 - 0x260];
    float _Float284;                                            // +0x284
    std::uint8_t _Byte289;                                      // +0x289
    char _Reserved28A[0x294 - 0x28A];
    std::uint32_t _Value294;                                    // +0x294
    char _Reserved298[0x2A0 - 0x298];
    std::uint32_t _State2A0;                                    // +0x2A0
};
// 0x007AC850 - thiscall on the sub-object; returns a bool.
bool msg_state_is_2_or_4_007AC850(void *self);
// 0x004B75D0 - (object, code) on the stack, ecx and edx unused here.
void report_4B75D0(void *object, std::uint32_t code);
void state_step_007F2E60(MsgStateDriver72 *self);
    }
}
#pragma pack(pop)
