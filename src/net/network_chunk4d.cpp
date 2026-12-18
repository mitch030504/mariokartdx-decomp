// network_chunk4d - B17-net continuation slice 4c2.
// 0x006A/0x006B/0x006C/0x006D sequence and slot objects.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4.h"
namespace mkdx {
    namespace net {
extern int32_t CHandle__vtable_init_004B75D0(uint32_t value, uint32_t messageId);
namespace {

// Index into the 0x38-stride slot record table: the chain is
// self->field_C4 -> +0x10 -> +0x5C -> index field, and the record pointer
// sits at +0x8 of the indexed entry.
NetSlotRecord *slotRecord(NetSlotStateObject *self, uint32_t fieldOffset)
{
    NetSlotA *a = self->field_C4;
    NetSlotB *b = reinterpret_cast<NetSlotB *>(uintptr_t(a->field_10));
    NetSlotC *c = reinterpret_cast<NetSlotC *>(uintptr_t(b->field_5C));
    const uint32_t index = *reinterpret_cast<uint32_t *>(uintptr_t(c) + fieldOffset);
    return *reinterpret_cast<NetSlotRecord **>(uintptr_t(a->field_00) + index * 0x38 + 8);
}

}  // namespace
// @lift 006A7BB0
// @this esi
// @class NetSlotStateObject
// @branches 9
// @indirect 3
// @delegated 0xC4 (reached inside slotRecord)
//
// Slot state setter. The state source is the dword at 0xEAEEA0; when the
// state changes, two slot records at the +0x2A0/+0x2B8 indices get their
// +0x40 byte set, the +0x114 interface is notified through vtable slot 5
// with two message ids, and +0x88 records the new state. The zero-state
// transition only clears the slot bytes.
void setSlotState_006A7BB0(NetSlotStateObject *self)
{
    const uint32_t newState = *reinterpret_cast<uint32_t *>(uintptr_t(g_slotTable));
    const uint32_t previous = self->field_88;
    if (previous == newState)
        return;

    if (previous != 0 && newState == 0) {
        slotRecord(self, 0x2A0)->field_40 = 0;
        slotRecord(self, 0x2B8)->field_40 = 0;
        self->field_88 = newState;
        return;
    }

    uint32_t messageId;
    if (newState == 0xB || newState == 0xC || newState == 0xD)
        messageId = 0x74E;
    else
        messageId = 0x74D;
    if (g_messageGate != 0)
        CHandle__vtable_init_004B75D0(g_messageGate, messageId);

    void (***vtable)(NetInterface *, uint32_t) =
        reinterpret_cast<void (***)(NetInterface *, uint32_t)>(self->field_114->vtable_00);
    if (newState == 0xD) {
        slotRecord(self, 0x2A0)->field_40 = 0;
        slotRecord(self, 0x2B8)->field_40 = 1;
        (*vtable)[5](self->field_114, 0xBE5B69F8);
        // second call: (0x333A1DC7, 1)
        (*vtable)[5](self->field_114, 0x333A1DC7);
    } else {
        slotRecord(self, 0x2A0)->field_40 = 1;
        slotRecord(self, 0x2B8)->field_40 = 0;
        (*vtable)[5](self->field_114, 0xBE5B69F8);
        // second call: (0x333A1DC7, 0)
        (*vtable)[5](self->field_114, 0x333A1DC7);
    }
    self->field_88 = newState;
}
extern int32_t std_map_get_or_insert(uint32_t map, uint32_t *key);
extern int32_t race_setting_record_init(void *record);
extern int32_t mem_copy_00674970(void *table, void *record, int32_t key);
extern int32_t msg_japanese_0076D340(void *record, void *destination);
// @lift 006A1B90
// @this edi
// @class NetRaceSettingObject
// @branches 13
// @indirect 4
// @extra 0xA2
// @delegatedGlobals 0x00A57ABC
//
// Applies a race setting index: notifies the +0x6C interface with
// 0xF3791609/index and 0xB865054F (4 when the effect mode is 1, the index
// otherwise), looks the index up in the 0x34-stride table at 0xEB92D0,
// registers the entry in the map at inner+0xD4 when present, and finally
// reports 0x29E239EC with a selector of 2 when the word run is longer than
// eight entries, else 1. Clears the 0x20-byte block at +0xA2 and sets the
// +0xA0/+0x10 ready bytes.
void applyRaceSetting_006A1B90(NetRaceSettingObject *self, int32_t index)
{
    if (index == -1)
        index = 0;
    self->field_8C = 1;
    NetInterface *iface = reinterpret_cast<NetInterface *>(&self->field_6C);
    reinterpret_cast<NetInterfaceSlot>(iface->vtable_00[5])(iface, 0xF3791609,
                                                            (uint32_t)index);
    if (g_effectMode == 1)
        reinterpret_cast<NetInterfaceSlot>(iface->vtable_00[5])(iface, 0xB865054F, 4);
    else
        reinterpret_cast<NetInterfaceSlot>(iface->vtable_00[5])(iface, 0xB865054F,
                                                                (uint32_t)index);

    NetRaceSettingInner *inner = reinterpret_cast<NetRaceSettingInner *>(uintptr_t(self->field_1C));
    NetRaceSettingRecord *record =
        reinterpret_cast<NetRaceSettingRecord *>(g_raceSettingTable + index * 0x34);
    uint32_t wordCount = 0;
    while (record->words[wordCount] != 0)
        ++wordCount;
    const uint32_t runLength = wordCount;  // lift: (end - (start + 2)) >> 1 = words - 1
    uint32_t selector = 2;
    if (runLength <= 5)
        selector = 0;
    if (runLength <= 7)
        selector = 1;

    if ((uint32_t)index != g_raceSetting) {
        *reinterpret_cast<uint32_t *>(self->field_A2) = 0;
        *reinterpret_cast<uint32_t *>(self->field_A2 + 4) = 0;
        *reinterpret_cast<uint32_t *>(self->field_A2 + 8) = 0;
        *reinterpret_cast<uint32_t *>(self->field_A2 + 0xC) = 0;
        *reinterpret_cast<uint32_t *>(self->field_A2 + 0x10) = 0;
        *reinterpret_cast<uint32_t *>(self->field_A2 + 0x14) = 0;
        *reinterpret_cast<uint32_t *>(self->field_A2 + 0x18) = 0;
        *reinterpret_cast<uint32_t *>(self->field_A2 + 0x1C) = 0;
        if (g_raceSettingIndex != 0) {
            int32_t key = index;
            if (index > (int32_t)g_raceSetting)
                key = index - 1;
            uint8_t settingRecord[0x40];
            race_setting_record_init(settingRecord);
            mem_copy_00674970(reinterpret_cast<void *>(uintptr_t(g_raceSettingIndex)), settingRecord, key);
            msg_japanese_0076D340(settingRecord, self->field_A2);
        }
        if (inner->field_D4 != 0) {
            uint32_t key = 0x29E239EC;
            uint32_t *slot = reinterpret_cast<uint32_t *>(std_map_get_or_insert(
                inner->field_D4 + 0x20, &key));
            *slot = (uint32_t)(uintptr_t)(g_raceSettingTable + index * 0x34);
        }
    } else {
        if (inner->field_D4 != 0) {
            uint32_t key = 0x29E239EC;
            uint32_t *slot = reinterpret_cast<uint32_t *>(std_map_get_or_insert(
                inner->field_D4 + 0x20, &key));
            *slot = (uint32_t)(uintptr_t)(g_raceSettingTable + index * 0x34);
        }
    }

    reinterpret_cast<NetInterfaceSlot>(iface->vtable_00[5])(iface, 0x29E239EC, selector);
    self->field_A0 = 1;
    self->field_10 = 1;
}
extern float *copy_30h_record(float *out);  // ecx = out, eax = in vector
extern int32_t sub_3_component_vector_subtract_00410140(float *out, float *a, float *b);
namespace {

template <typename Fn>
Fn vtableSlot(void **vtable, uint32_t byteOffset)
{
    return reinterpret_cast<Fn>(vtable[byteOffset / 4]);
}

}  // namespace
// @lift 006D8600
// @this esi
// @class NetTransformUpdateObject
// @branches 6
// @indirect 8
// @extra 0x0, 0xB8, 0x1E8, 0x1EC, 0x1F4
//
// Per-frame transform update. First the owner vtable slot 0x54 gates the
// update. With the state flag set, the argument vector is copied to +0x94 and
// the vtable slots 0xD4 (with the +0x94/+0xA0 blocks, +0xB8 and three zero
// floats) and 0xBC(2, 1, 1) run. Otherwise the argument vector is transformed
// by 0x00849C90, scaled by the 0xA17868 matrix scale, optionally rotated by
// the float returned from slot 0x118, composed with the second argument by
// 0x00410140 and written to +0x1D0..+0x1EC (and mirrored to +0x1C4..+0x1CC
// and +0x94..+0x9C). Slot 0x108 adds a float to +0x1E0, slot 0x104 supplies
// the float passed to slot 0xC8, and the function ends with slot 0xBC.
void updateTransformObject_006D8600(NetTransformUpdateObject *self, float *vectorA,
                                    float *vectorB)
{
    if (!vtableSlot<uint32_t (*)(void *)>(self->vtable_00, 0x54)(self))
        return;

    if (g_stateFlag != 0) {
        self->field_94 = vectorB[0];
        self->field_98 = vectorB[1];
        self->field_9C = vectorB[2];
        vtableSlot<void (*)(void *, float *, float *, float, float, float, float)>(
            self->vtable_00, 0xD4)(self, &self->field_94, &self->field_A0, self->field_B8, 0.0f,
                                  0.0f, 0.0f);
        vtableSlot<void (*)(void *, uint32_t, uint32_t, uint32_t)>(self->vtable_00, 0xBC)(
            self, 2, 1, 1);
        return;
    }

    float local[3] = {vectorA[0], vectorA[1], vectorA[2]};
    float transformed[3];
    copy_30h_record(transformed);  // stack arg &local, ecx = transformed
    const float scale = (float)g_matrixScale;
    self->field_A0 = transformed[0] * scale;
    self->field_A4 = transformed[1] * scale;
    self->field_A8 = transformed[2] * scale;

    if (self->field_F4 != 0 && self->field_F0 != 0) {
        const float rotation = vtableSlot<float (*)(void *)>(self->vtable_00, 0x118)(self);
        local[0] *= rotation;
        local[1] *= rotation;
        local[2] *= rotation;
    }

    float composed[4];
    sub_3_component_vector_subtract_00410140(composed, local, vectorB);

    self->field_1D0 = (uint32_t)(uintptr_t)vectorB[0];
    self->field_1D4 = (uint32_t)(uintptr_t)vectorB[1];
    self->field_1D8 = (uint32_t)(uintptr_t)vectorB[2];
    self->field_1DC = (uint32_t)(uintptr_t)composed[0];
    self->field_1E0 = (uint32_t)(uintptr_t)composed[1];
    self->field_1E4 = (uint32_t)(uintptr_t)composed[2];
    self->field_1EC = self->field_1F4;
    self->field_1E8 = 0.0f;
    self->field_1C4 = self->field_1D0;
    self->field_1C8 = self->field_1D4;
    self->field_1CC = self->field_1D8;
    self->field_94 = vectorB[0];
    self->field_98 = vectorB[1];
    self->field_9C = vectorB[2];

    if (self->field_68 != 0) {
        const float value = vtableSlot<float (*)(void *)>(self->vtable_00, 0x104)(self);
        vtableSlot<void (*)(void *, float)>(self->vtable_00, 0xC8)(self, value);
    }
    vtableSlot<void (*)(void *, uint32_t, uint32_t, uint32_t)>(self->vtable_00, 0xBC)(self, 2, 1,
                                                                                    1);
}
    }
}
