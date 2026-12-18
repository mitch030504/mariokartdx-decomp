#pragma once
// ---------------------------------------------------------------------------
// msg_batch84.h - msg shapes of the cont-msg17 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_batch21.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00790190 - menu/round-select step returning a bool (this in esi, no stack
// arguments).  It switches on [0xEAEE6C]+0x10 - 2 (values 0..3):
//   0: when [0xEAEE58] is set, its +0x3C state selects either a magic check
//      at 0x4032B0 (0x17 -> return the inverse result) or the 0x18 block that
//      drives the +0x64 dispatcher and prints two labels;
//   1: returns true;
//   2: dispatches magic 0xF021BD06 at +0x28 and returns true iff the result
//      is 2 or 4;
//   3: returns false.
// The meaning of the states is not established.
// ---------------------------------------------------------------------------
class Eaee6cObject84 {
public:
    char _Reserved0[0x10];
    std::uint32_t _State10;                                  // +0x10
};
class Eaee58Object84 {
public:
    char _Reserved0[0x3C];
    std::uint32_t _Field3C;                                   // +0x3C
};
class MsgDispatchVtbl84 {
public:
    void *_Reserved0[5];                                     // slots 0..4
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::uint32_t value);                    // +0x14
    void *_Reserved18[4];                                   // +0x18..+0x27
    std::uint32_t (*_Slot28)(void *self, std::uint32_t magic); // +0x28
};
class MsgDispatch84 {
public:
    MsgDispatchVtbl84 *_Vtbl0;                               // +0x00
};
class MsgMenuObject84 {
public:
    char _Reserved0[0xC];
    void *_Field0C;                                          // +0x0C
    char _Reserved10[0x64 - 0x10];
    MsgDispatch84 _Dispatch64;                               // +0x64
    char _Reserved68[0x90 - 0x68];
    std::uint32_t _Field90;                                  // +0x90
    std::uint32_t _Field94;                                  // +0x94
    std::uint32_t _Field98;                                  // +0x98
    char _Reserved9C[0xA4 - 0x9C];
    std::uint8_t _ByteA4;                                    // +0xA4
};
// 0x004032B0 - magic check on the object (this in ecx, magic on the stack).
std::uint32_t sub_4032B0(void *self, std::uint32_t magic);
// 0x00790BA0 - field accessor: stack arguments (self, index), the object's
// +0x94 in ecx and +0x90 in eax; returns a record pointer.
std::uint32_t *get_field_0x40_00790BA0(void *self, std::uint32_t index,
                                       void *regEcx, std::uint32_t regEax);
// Declared here instead of including msg_batch50.h / msg_misc9.h, whose
// include chains conflict with each other in one translation unit.
extern void *g_ptrEAEE6C;                                    // 0x00EAEE6C
extern void *g_ptrEAEE58;                                    // 0x00EAEE58
extern const char g_str9F9EC0[];                             // 0x009F9EC0
extern const char g_str9F9E90[];                             // 0x009F9E90
bool round_select_step_00790190(MsgMenuObject84 *self);
    }
}
#pragma pack(pop)
