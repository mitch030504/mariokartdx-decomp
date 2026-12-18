// ---------------------------------------------------------------------------
// msg_batch35.cpp - continuation B04-std (cont-msg13), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch35.h"
namespace mkdx {
    namespace stdx {
// @lift 007F9670
// @this ecx
// @class HonorLoopObj
// @branches 2
// @indirect 3
void msg_player_bg_tex_7F9670(HonorLoopObj *self)
{
    PlayerBgOwner *owner = self->_Ptr15C;                     // +0x15C
    PlayerBgSub *sub = owner->_Ptr8;                           // +0x08
    msg_helper_885CC0(5);                                     // 0x00885CC0, ecx = 5
    HonorSink *sink = &owner->_Sink58;                         // +0x58
    sink->_Vtbl0->_Slot14(sink, 0x7D889651, 1);                // vtable +0x14

    std::uint32_t keys[4] = {0x8678B6CE, 0xECDAAF66, 0xDD32B5FB, 0x7B45BE4F};
    const char *formats[4] = {g_text9EF164, g_text9EF154,
                              g_text9EF144, g_text9EF134};
    std::uint32_t running = 0;                                 // [ebp-0x1C]
    std::uint32_t index = 0;                                   // [ebp-0x18] byte offset
    for (;;) {
        sink->_Vtbl0->_Slot14(sink, keys[index / 4], 0);       // vtable +0x14
        std::uint32_t record = (std::uint32_t)
            (self->_Ptr160->_Base40 + running);                 // +0x160 +0x40
        sub = owner->_Ptr8;                                   // re-read each iteration
        HonorSub70 *slotObj = sub->_Ptr70;                     // +0x70
        if (slotObj != 0) {
            std::uint32_t subIndex = slotObj->_Vtbl0->_Slot24(
                slotObj, formats[index / 4]);                  // vtable +0x24
            PlayerTexRecord *rec = (PlayerTexRecord *)
                ((char *)slotObj->_Ptr1C + subIndex * 0x14);   // +0x1C
            rec->_Word0 = record;
            rec->_Word4 = 0.0f;                                // fst 0.0
            rec->_Word8 = 0.0f;                                // fstp 0.0
            rec->_WordC = 1.0f;                                // fst 1.0
            rec->_Word10 = 1.0f;                               // fstp 1.0
        }
        index += 4;
        running += 0x14;
        if ((std::int32_t)running >= 0x50)
            break;
    }

    __security_check_cookie();                                // 0x008C68A1 (scaffolding)
}
    }
}
