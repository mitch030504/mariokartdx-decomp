#pragma once
// ---------------------------------------------------------------------------
// msg_batch69.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 006070C0 - driver step over a state word at +0xAC (switch, 4 cases):
//   0 -> reset the accumulator and a slot, go to 1
//   1 -> go to 2 when the getter at 0x00606F40 says so
//   2 -> accumulate the delta, and once the slot value passes the limit run
//        two more slot calls; otherwise fall back like case 1
//   3 -> back to 0
// The tail indexes a 4-word table by the state and draws a message.
// ---------------------------------------------------------------------------
class SlotTargetAC {
public:
    char _Reserved00[0x14];  // +0x00
    void (*_Slot14)(void *self, std::uint32_t magic,
                    std::uint32_t value);                // +0x14
    std::int32_t (*_Slot18)(void *self);                    // +0x18
};
class HostA4Obj {
public:
    char _Reserved00[0x58];  // +0x00
    SlotTargetAC *_Target58; // +0x58
};
class HostAC {
public:
    char _Reserved00[0xA4];  // +0x00
    void *_FieldA4;          // +0xA4
    char _ReservedA8[4];    // +0xA8
    std::uint32_t _StateAC;  // +0xAC
    float _FloatB0;          // +0xB0
};
// Callees (symbol map names; roles are LIKELY unless the lift shows them).
// The guest reaches 0x00606F40 with whatever ecx holds at the call site (no
// stack arguments), so no argument is invented here.
std::uint8_t get_field_0x48_00606F40();                    // 0x00606F40
std::int32_t __ftol2(double value);                         // 0x008F1A20
void draw_message_854E70(std::uint32_t a, std::uint32_t b,
                         const char *text, void *value);     // 0x00854E70
// Globals.
extern void *g_ptr9B9A34;                                    // 0x009B9A34
extern void *g_ptr9B9A88;                                    // 0x009B9A88
extern void *g_ptr9B9A64;                                    // 0x009B9A64
extern void *g_ptr9B9A74;                                    // 0x009B9A74
extern char g_str9B9A80[];                                   // 0x009B9A80
extern double g_dA17738;                                    // 0x00A17738
void driver_step_006070C0(HostAC *self, float delta);
    }
}
#pragma pack(pop)
