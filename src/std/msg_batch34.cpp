// ---------------------------------------------------------------------------
// msg_batch34.cpp - continuation B04-std (cont-msg13), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch34.h"
namespace mkdx {
    namespace stdx {
// @lift 007F9A40
// @this esi
// @class HonorObj
// @branches 3
// @indirect 2
void msg_honor_tex_7F9A40(HonorObj *self)
{
    HonorSub70 *sub = (HonorSub70 *)self->_Owner150->_Ptr8;   // +0x150, +0x08
    HonorRecordOwner *recordOwner = self->_Owner178;          // +0x178

    struct LookupResult {
        std::int32_t _Word0;                                  // [ebp-0x18]
        std::int32_t _Word4;                                  // [ebp-0x14]
        std::int32_t _Word8;                                  // [ebp-0x10]
        std::int32_t _WordC;                                  // [ebp-0xC]
        std::int32_t _Word10;                                 // [ebp-0x08]
    } result;

    itemcategory_record_get_006F4410(sub, &result,
                                     g_lookupEAEEB8->_Word0);  // 0x006F4410, 0x00EAEEB8

    std::uint32_t index;
    if (sub != 0)
        index = (std::uint32_t)result._Word8;
    else if ((std::uint32_t)(result._Word0 - 0x86) > 0x82)
        index = (std::uint32_t)result._Word8;
    else
        index = (std::uint32_t)result._Word8 + 4;

    struct Record14 {
        std::uint32_t _Word0;                                 // +0x00
        float _Word4;                                         // +0x04
        float _Word8;                                         // +0x08
        float _WordC;                                         // +0x0C
        float _Word10;                                        // +0x10
    };
    std::uint32_t record = (std::uint32_t)(recordOwner->_Base40 + index * 0x14); // +0x40

    if (sub != 0) {
        std::uint32_t subIndex = sub->_Vtbl0->_Slot24(
            sub, g_format9DA2A8);                             // vtable +0x24, 0x009DA2A8
        Record14 *slot = (Record14 *)((char *)sub->_Ptr1C + subIndex * 0x14); // +0x1C
        slot->_Word0 = record;
        slot->_Word4 = 0.0f;                                   // fst 0.0
        slot->_Word8 = 0.0f;                                   // fstp 0.0
        slot->_WordC = 1.0f;                                   // fst 1.0
        slot->_Word10 = 1.0f;                                  // fstp 1.0
    }

    HonorSink *sink = &self->_Owner150->_Sink58;               // +0x150 +0x58
    std::uint32_t scaled = self->_Value18C + (std::uint32_t)self->_Index188 * 4; // +0x18C, +0x188
    std::uint32_t value = *(std::uint32_t *)
        ((char *)self + scaled * 4 + 0x194);                   // +0x194 (indexed)
    value += g_lookupEAEEB8->_Word10;                          // 0x00EAEEB8 +0x10
    sink->_Vtbl0->_Slot14(sink, 0x49159405, value);            // vtable +0x14
}
    }
}
