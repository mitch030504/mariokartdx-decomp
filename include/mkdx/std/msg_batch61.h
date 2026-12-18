#pragma once
// ---------------------------------------------------------------------------
// msg_batch61.h - msg slice of the cont-msg16 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// Only members the lifts reach are declared; // +0xNN is the guest byte offset.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#include "mkdx/std/msg_batch60.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 00607220 - driver step.  State 0 builds an entry: five slot calls on the
// dispatch target at [host+0x58], a value from [0x9434D0] reduced to its
// signed remainder mod 4, and one formatted record; the state becomes 1.
// State 1 clears itself back to 0 when a flag of [0xEAF498] is set.  The
// common tail indexes a two-word table by the state and draws a message.
// ---------------------------------------------------------------------------
class StateDriverAC {
public:
    char _Reserved00[0xA4];   // +0x00
    void *_FieldA4;          // +0xA4
    char _ReservedA8[4];     // +0xA8
    std::uint32_t _StateAC;  // +0xAC
};
class Eaf498Object {
public:
    char _Reserved00[0x48];  // +0x00
    std::uint32_t _Flags48;  // +0x48
};
class AvatarObject40 {
public:
    char _Reserved00[0x40];  // +0x00
    void *_Data40;           // +0x40
};
// Callees (symbol map names; roles are LIKELY unless the lift shows them).
void *asset_avatar_s_pac_00797900(void *owner, void **out);  // 0x00797900
void shared_ptr_decref(void *pair);                          // 0x00606C50
void print_4032E0(void *context, const void *format,
                  const void *record);                      // 0x004032E0
void draw_message_854E70(std::uint32_t a, std::uint32_t b,
                         const char *text, void *value);     // 0x00854E70
// Globals.
extern std::uint32_t (*g_fn9434D0)();                        // 0x009434D0
extern void *g_ptr9B9A34;                                    // 0x009B9A34
extern void *g_ptr9B9A74;                                    // 0x009B9A74
extern char g_str9B9A80[];                                   // 0x009B9A80
extern Eaf498Object *g_ptrEAF498;                            // 0x00EAF498
extern void *g_ptrEC3758;                                    // 0x00EC3758
void state_machine_step_00607220(StateDriverAC *self);
    }
}
#pragma pack(pop)
