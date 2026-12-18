#pragma once
// ---------------------------------------------------------------------------
// msg_batch38.h - msg shapes of the cont-msg14 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// The structures are declared packed so the declared layout matches the
// `// +0xNN` offsets.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "msg_batch21.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 007F32B0 - five-state machine on the dword at [this+0x2AC], indexed by
// state+1 through the PE table at 0x007F3418:
//   -1 -> state 0
//    0 -> init: [0xEC2A08]+0x165 = 1, [this+0x1E0] = 4, optional record print
//         from [this+0x1EC]->+0x40+0x14 through the context at this+0x160 with
//         format 0x009FA928, four dispatch keys on the sink at this+0x1B8
//         (0x4E81DD6D/0, 0x87058538/1, 0x55434B18/1, 0x1AF1BA9D/1),
//         [this+0x284] = 0.0f, [this+0x289] = 1, optional report
//         (0x004B75D0 with 7, ecx=0, edx=3), state 1
//    1 -> float compare [0x996E80] vs [this+0x284] with the x87 parity test;
//         when the compare says less-or-equal and [this+0x3C]->+0x6B is 0
//         the function returns, else [this+0x289] = 0, state 2,
//         [0xEC2A08]+0x165 = 0
//    2 -> 0x007AC620(&this[0x154]); state 3
//    3 -> 0x007AC670(&this[0x154]) (address in eax); non-zero returns,
//         else [this+0x294] = 7 and state -1
//   others -> return.
//   The parity test after fcomp is even (jnp not taken) exactly when the
//   compare is `greater` or unordered, i.e. when !([0x996E80] <= field).
// ---------------------------------------------------------------------------
// [this+0x3C]: only the byte at +0x6B is read.
class Sub3C38 {
public:
    char _Reserved0[0x6B];
    unsigned char _Byte6B;                     // +0x6B
};
// [this+0x1EC]: only the pointer at +0x40 is read.
class Sub1EC38 {
public:
    char _Reserved0[0x40];
    char *_Field40;                            // +0x40
};
struct DispatchVtbl38 {
    void (*_Reserved0[5])();                   // +0x00..+0x10
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::int32_t flag);        // +0x14
};
class DispatchObj38 {
public:
    DispatchVtbl38 *_Vtbl0;                    // +0x00
};
// [0xEC2A08]: the byte at +0x165 is written by the state machine.
class MsgGlobal08 {
public:
    char _Reserved0[0x165];
    unsigned char _Byte165;                    // +0x165
};
class MsgHost38 {
public:
    char _Reserved0[0x3C];
    Sub3C38 *_Field3C;                         // +0x3C
    char _Reserved40[0x154 - 0x40];
    char _Field154[0x0C];                      // +0x154  address only
    char _Context160[0x58];                    // +0x160  context of 0x004032E0
    DispatchObj38 _Dispatch1B8;                // +0x1B8
    char _Reserved1BC[0x1E0 - 0x1BC];
    std::uint32_t _Word1E0;                    // +0x1E0
    char _Reserved1E4[0x1EC - 0x1E4];
    Sub1EC38 *_Field1EC;                       // +0x1EC
    char _Reserved1F0[0x284 - 0x1F0];
    float _Float284;                           // +0x284
    char _Reserved288[1];
    unsigned char _Byte289;                    // +0x289
    char _Reserved28A[0x294 - 0x28A];
    std::uint32_t _Field294;                   // +0x294
    char _Reserved298[0x2AC - 0x298];
    std::uint32_t _State2AC;                   // +0x2AC
};
extern void *g_msgGlobal;                      // 0x00EC2A08 (same address as msg_batch25.h)
extern float g_float996E80;                    // 0x00996E80
void helper_7AC620(void *self);                 // 0x007AC620 (role not established)
unsigned char helper_7AC670(void *self);        // 0x007AC670 (role not established)
void msg_state_machine_7F32B0(MsgHost38 *self);
    }
}
#pragma pack(pop)
