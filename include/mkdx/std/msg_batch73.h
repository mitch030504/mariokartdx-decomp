#pragma once
// ---------------------------------------------------------------------------
// msg_batch73.h - msg shapes of the cont-msg17 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// The globals and the scene/state classes are shared with the sibling
// 00756D00 and come from msg_batch62.h.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_batch62.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00759530 - per-frame update of a target record, a sibling of 00756D00 with
// the same globals.  It advances a 0x1E0-tick counter, drives the scene
// object behind [0xEAEE6C]+0x14 while the [0xEC3734] mode byte is '1' with
// bit 8 set, and formats the mode into a label.
// ---------------------------------------------------------------------------
class UpdateTarget73 {
public:
    char _Reserved00[0x2C];   // +0x00
    std::uint32_t _Counter2C; // +0x2C
    char _Reserved30[8];     // +0x30
    std::uint32_t _Field38;   // +0x38
    std::uint32_t _Field3C;   // +0x3C
};
void state_x_00759530(UpdateTarget73 *self);
    }
}
#pragma pack(pop)
