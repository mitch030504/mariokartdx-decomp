#pragma once
// ---------------------------------------------------------------------------
// msg_batch82.h - msg shapes of the cont-msg17 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// 0073ECD0 - per-entry update loop (this in esi, no stack arguments).  When
// [this+0x2542] is set and the entry array at [this+0x2594] is non-null, each
// of the [this+0x2590] entries is visited: a non-null entry goes through the
// chain [entry] -> [..] -> vtable slots +0x5C (three calls with the texts
// 0x9F082C / 0x9F084C / 0x9F0850) and, when the first returns -1, is skipped.
// A +8 pointer's slot +0x34 returns a float that is compared with 0xA18650 and
// drives two +0x7C calls (values from the +0x5C results, flag 0/1).  A +0x25B0
// array (count, byte per index) and a byte at +0x18CB84 can skip an entry.
// Finally 0x00740860(this) runs.  The meaning of the object is not
// established.
// ---------------------------------------------------------------------------
class MsgInnerVtbl82;
class MsgInner82 {
public:
    MsgInnerVtbl82 *_Vtbl0;                                  // +0x00
};
class MsgInnerVtbl82 {
public:
    void *_Reserved0[0x17];                                  // slots 0..0x16
    std::uint32_t (*_Slot5C)(MsgInner82 *self, const char *text);      // +0x5C
    void *_Reserved60[7];                                   // +0x60..+0x7B
    void (*_Slot7C)(MsgInner82 *self, std::uint32_t value,
                    std::uint32_t flag);                    // +0x7C
};
class MsgFloaterVtbl82 {
public:
    void *_Reserved0[0xD];                                  // slots 0..0xC
    float (*_Slot34)(void *self);                            // +0x34
};
class MsgFloater82 {
public:
    MsgFloaterVtbl82 *_Vtbl0;                                // +0x00
};
class MsgEntry82 {
public:
    MsgInner82 *_Inner0;                                    // +0x00
    char _Reserved4[4];
    MsgFloater82 *_Floater8;                                 // +0x08
};
class MsgFlags82 {
public:
    std::uint32_t _Count0;                                  // +0x00
    std::uint8_t _Flags4[1];                                 // +0x04 (one byte per index)
};
class MsgObject82 {
public:
    char _Reserved0[0x2542];
    std::uint8_t _Byte2542;                                  // +0x2542
    char _Reserved2543[0x2590 - 0x2543];
    std::uint32_t _Count2590;                                // +0x2590
    MsgEntry82 **_Ptr2594;                                   // +0x2594
    char _Reserved2598[0x25AC - 0x2598];
    std::uint32_t _Field25AC;                                // +0x25AC
    MsgFlags82 _Array25B0;                                   // +0x25B0
    char _Reserved25B4[0x18CB84 - 0x25B4];
    std::uint8_t _Byte18CB84;                                // +0x18CB84
};
extern const char g_text9F082C[];                            // 0x009F082C
extern const char g_text9F084C[];                            // 0x009F084C
extern const char g_text9F0850[];                            // 0x009F0850
extern float g_floatA18650;                                  // 0x00A18650
// 0x00740860 - one stack argument (the object).
void helper_740860(MsgObject82 *self);
void update_0073ECD0(MsgObject82 *self);
    }
}
#pragma pack(pop)
