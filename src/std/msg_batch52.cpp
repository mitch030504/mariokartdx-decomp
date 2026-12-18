// ---------------------------------------------------------------------------
// msg_batch52.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch52.h"
namespace mkdx {
    namespace stdx {
// @lift 007F9B30
// @this esi   (this arrives in ecx and is copied to esi)
// @class HonorObj
// @branches 4
// @indirect 2
void msg_honor_tex01_7F9B30(HonorObj *self)
{
    HonorRecordOwner *recordOwner = self->_Owner178;        // +0x178
    HonorOwner150 *owner = self->_Owner154;                  // +0x154
    std::uint32_t w0 = g_lookupEAEEB8->_Word0;               // 0x00EAEEB8
    std::uint32_t w4 = g_lookupEAEEB8->_Word4;
    std::uint32_t w10 = g_lookupEAEEB8->_Word10;
    // g_lookupEAEEB8->_Word8 and _WordC are loaded into stack slots that the
    // float constants below overwrite before any use (dead in the lift).

    ItemCategoryRecord rec;
    itemcategory_record_get_006F4410(owner, &rec, w0);      // 0x006F4410

    std::uint32_t index = rec._Field8;                       // L_007F9B8E
    if (w4 == 0 && (std::uint32_t)(rec._Field0 - 0x86) <= 0x82) // 007F9B73, 007F9B84
        index = rec._Field8 + 4;

    std::uint32_t record =
        reinterpret_cast<std::uint32_t>(recordOwner->_Base40) + index * 0x14; // +0x40

    HonorSub70 *sub = reinterpret_cast<OwnerPtr8_52 *>(owner->_Ptr8)->_Sub70; // +0x08, +0x70
    if (sub != nullptr) {
        std::uint32_t subIndex = sub->_Vtbl0->_Slot24(sub, g_text9F6484); // vtable +0x24
        HonorRecord52 *slot =
            reinterpret_cast<HonorRecord52 *>(reinterpret_cast<char *>(sub->_Ptr1C) +
                                              subIndex * 0x14); // +0x1C
        slot->_Word0 = record;
        slot->_Word4 = 0.0f;
        slot->_Word8 = 0.0f;
        slot->_WordC = 1.0f;
        slot->_Word10 = 1.0f;
    }

    HonorSink *sink = &owner->_Sink58;                       // +0x58
    std::uint32_t value = reinterpret_cast<std::uint32_t *>(
        reinterpret_cast<char *>(self) + 0x1F4)[self->_Value18C]; // +0x18C, indexed +0x1F4
    value += 4;
    sink->_Vtbl0->_Slot14(sink, 0xE501D072u, value);         // vtable +0x14

    std::uint32_t element = reinterpret_cast<std::uint32_t *>(
        reinterpret_cast<char *>(self) + 0xC0)[self->_Value18C]; // indexed +0xC0
    void *inner = *reinterpret_cast<void **>(reinterpret_cast<char *>(element) + 0x2C);
    void *tableBase = *reinterpret_cast<void **>(inner);     // [eax]
    std::uint32_t field4 = *reinterpret_cast<std::uint32_t *>(
        reinterpret_cast<char *>(tableBase) + 4);            // [eax+4]
    std::uint32_t field8 = *reinterpret_cast<std::uint32_t *>(
        reinterpret_cast<char *>(tableBase) + 8);            // [eax+8]
    void *entry = *reinterpret_cast<void **>(
        reinterpret_cast<char *>(tableBase) + w10 * 5 * 8 + 0x30); // [eax + ebx*5*8 + 0x30]
    char *dest = reinterpret_cast<char *>(entry) + (field8 + field4 * 10) * 4 + 0x0C; // 007F9C32-007F9C3C
    dest += reinterpret_cast<std::uintptr_t>(tableBase);     // 007F9C40: add esi, eax

    std::uint32_t map = *reinterpret_cast<std::uint32_t *>(
        reinterpret_cast<char *>(recordOwner) + 0xD4);     // [owner+8]+0xD4
    if (map != 0) {                                         // 007F9C4A: je
        std::uint32_t key = 0xE501D072u;                    // [ebp-4]
        void **slot = std_map_get_or_insert(
            reinterpret_cast<void *>(map + 0x20), &key);    // 0x00891070 (map in eax, key in edx)
        *slot = dest;                                      // 007F9C5E
    }
}
// @lift 007F9C70
// @this esi   (this arrives in ecx and is copied to esi)
// @class HonorObj
// @branches 4
// @indirect 2
// The extent is instruction-for-instruction identical to 007F9B30 except
// that the owner read is [this+0x158] instead of [this+0x154].
void msg_honor_tex02_7F9C70(HonorObj *self)
{
    HonorRecordOwner *recordOwner = self->_Owner178;        // +0x178
    HonorOwner150 *owner = self->_Owner158;                  // +0x158
    std::uint32_t w0 = g_lookupEAEEB8->_Word0;               // 0x00EAEEB8
    std::uint32_t w4 = g_lookupEAEEB8->_Word4;
    std::uint32_t w10 = g_lookupEAEEB8->_Word10;

    ItemCategoryRecord rec;
    itemcategory_record_get_006F4410(owner, &rec, w0);      // 0x006F4410

    std::uint32_t index = rec._Field8;
    if (w4 == 0 && (std::uint32_t)(rec._Field0 - 0x86) <= 0x82)
        index = rec._Field8 + 4;

    std::uint32_t record =
        reinterpret_cast<std::uint32_t>(recordOwner->_Base40) + index * 0x14; // +0x40

    HonorSub70 *sub = reinterpret_cast<OwnerPtr8_52 *>(owner->_Ptr8)->_Sub70; // +0x08, +0x70
    if (sub != nullptr) {
        std::uint32_t subIndex = sub->_Vtbl0->_Slot24(sub, g_text9F6484); // vtable +0x24
        HonorRecord52 *slot =
            reinterpret_cast<HonorRecord52 *>(reinterpret_cast<char *>(sub->_Ptr1C) +
                                              subIndex * 0x14); // +0x1C
        slot->_Word0 = record;
        slot->_Word4 = 0.0f;
        slot->_Word8 = 0.0f;
        slot->_WordC = 1.0f;
        slot->_Word10 = 1.0f;
    }

    HonorSink *sink = &owner->_Sink58;                       // +0x58
    std::uint32_t value = reinterpret_cast<std::uint32_t *>(
        reinterpret_cast<char *>(self) + 0x1F4)[self->_Value18C]; // +0x18C, indexed +0x1F4
    value += 4;
    sink->_Vtbl0->_Slot14(sink, 0xE501D072u, value);         // vtable +0x14

    std::uint32_t element = reinterpret_cast<std::uint32_t *>(
        reinterpret_cast<char *>(self) + 0xC0)[self->_Value18C]; // indexed +0xC0
    void *inner = *reinterpret_cast<void **>(reinterpret_cast<char *>(element) + 0x2C);
    void *tableBase = *reinterpret_cast<void **>(inner);     // [eax]
    std::uint32_t field4 = *reinterpret_cast<std::uint32_t *>(
        reinterpret_cast<char *>(tableBase) + 4);            // [eax+4]
    std::uint32_t field8 = *reinterpret_cast<std::uint32_t *>(
        reinterpret_cast<char *>(tableBase) + 8);            // [eax+8]
    void *entry = *reinterpret_cast<void **>(
        reinterpret_cast<char *>(tableBase) + w10 * 5 * 8 + 0x30); // [eax + ebx*5*8 + 0x30]
    char *dest = reinterpret_cast<char *>(entry) + (field8 + field4 * 10) * 4 + 0x0C;
    dest += reinterpret_cast<std::uintptr_t>(tableBase);     // 007F9D80: add esi, eax

    std::uint32_t map = *reinterpret_cast<std::uint32_t *>(
        reinterpret_cast<char *>(recordOwner) + 0xD4);     // [owner+8]+0xD4
    if (map != 0) {                                         // 007F9D8A: je
        std::uint32_t key = 0xE501D072u;
        void **slot = std_map_get_or_insert(
            reinterpret_cast<void *>(map + 0x20), &key);    // 0x00891070
        *slot = dest;
    }
}
    }
}
