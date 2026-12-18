// network_chunk4p - B17-net continuation slice 4c3.
// 0x006A pie-kart item act state machine.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
namespace mkdx {
    namespace net {
extern uint32_t clCarActItemPieKart__helper_006425B0();  // 006425B0
extern uint32_t helper_clItemObsess_0064B720(uint32_t object);  // 0064B720
extern void network__helper_006A2130(void *object);  // 006A2130
extern uint32_t race__member_006A27B0();  // 006A27B0
extern void network__helper_006A2E20(uint32_t value);  // 006A2E20
// @lift 006A2970
// @this edi
// @class NetPieKartAct
// @branches 64
// @indirect 12
//
// Pie-kart item act update (no stack args, object in EDI). Reads the item from
// the obsess manager, classifies its +0x34->0x44 kind (0x2B/0x30/0x31, else
// 0x006425B0), compares the kind table entries g_itemKindTable for the state
// at +0x3C4, and drives the state machine between the notification object at
// +0x16C/+0x1D8 and the room/hud globals. The twelve indirect calls are the
// vtable slots (0x30 and 0x14) reached through those objects and the
// 0x006A2E08 jump table.
void updatePieKartAct_006A2970(NetPieKartAct *self)
{
    const auto callSlot = [](uint32_t object, int slot) -> uint32_t {
        void *const instance = reinterpret_cast<void *>(uintptr_t(object));
        typedef uint32_t (*SlotFn)(void *);
        return reinterpret_cast<SlotFn>((*reinterpret_cast<void ***>(instance))[slot])(
            instance);
    };
    const auto callSlotArg = [](uint32_t object, int slot, uint32_t arg) -> uint32_t {
        void *const instance = reinterpret_cast<void *>(uintptr_t(object));
        typedef uint32_t (*SlotFn)(void *, uint32_t);
        return reinterpret_cast<SlotFn>((*reinterpret_cast<void ***>(instance))[slot])(
            instance, arg);
    };
    const auto notify = [self](uint32_t value) {
        // vtable slot 0x14 on the object at self+0x1D8, called with a constant
        // key and the value.
        uint32_t *const object = reinterpret_cast<uint32_t *>(uintptr_t(self->field_1D8));
        typedef void (*NotifyFn)(void *, uint32_t, uint32_t);
        reinterpret_cast<NotifyFn>((*reinterpret_cast<void ***>(object))[5])(object,
                                                                            0x6DA2C98F,
                                                                            value);
    };

    const uint32_t manager = callSlot(g_itemManager, 8);
    NetItemObsess *const item = reinterpret_cast<NetItemObsess *>(
        uintptr_t(helper_clItemObsess_0064B720(
            *reinterpret_cast<uint32_t *>(uintptr_t(manager) + 0x85C))));

    int32_t kind = 5;
    if (item != nullptr) {
        NetItemSub *const sub = reinterpret_cast<NetItemSub *>(uintptr_t(item->field_34));
        if (sub != nullptr && callSlotArg(g_itemState, 0xC, sub->field_50) != 0) {
            NetItemSub *const sub2 =
                reinterpret_cast<NetItemSub *>(uintptr_t(item->field_34));
            if (sub2 != nullptr) {
                kind = -1;
                if (callSlotArg(g_itemState, 0xC, sub2->field_50) != 0) {
                    const uint32_t act = item->field_34;
                    if (*reinterpret_cast<uint32_t *>(uintptr_t(act) + 0x44) == 0x2B)
                        kind = 0;
                    else if (*reinterpret_cast<uint32_t *>(uintptr_t(act) + 0x44) == 0x30)
                        kind = 1;
                    else if (clCarActItemPieKart__helper_006425B0() == 0x31)
                        kind = 2;
                }
            }
        }
    }

    // Kind table comparisons drive +0x3C4.
    int32_t state = (int32_t)self->field_3C4;
    const int32_t kindRank = kind < 0 ? -1 : (int32_t)g_itemKindTable[kind];
    const int32_t stateRank = state < 0 ? -1 : (int32_t)g_itemKindTable[state];

    if (stateRank > kindRank) {
        // 006A2B22: a higher-ranked kind is already active.
        if (self->field_A4 != 0) {
            if (self->field_A4 != 5 && self->field_A4 != 6)
                network__helper_006A2130(reinterpret_cast<uint8_t *>(self) + 0x18);
        }
    } else if (item != nullptr) {
        // 006A2A53: probe the current act and compare with the stored kind.
        const uint32_t probe = callSlotArg(g_itemState, 0xC, item->field_34);
        const uint32_t act = probe != 0 ? item->field_34 : 0;
        const uint32_t actKind = *reinterpret_cast<uint32_t *>(uintptr_t(act) + 0x44);
        if (actKind != self->field_04) {
            self->field_04 = *reinterpret_cast<uint32_t *>(
                uintptr_t(clCarActItemPieKart__helper_006425B0()) + 0x44);
            if (self->field_04 == 0x2B) {
                network__helper_006A2E20(0);
                self->field_3C4 = 0;
                self->field_01 = 1;
            } else if (self->field_04 == 0x30) {
                network__helper_006A2E20(1);
                self->field_3C4 = 1;
                self->field_01 = 1;
            } else if (self->field_04 == 0x31) {
                network__helper_006A2E20(2);
                self->field_3C4 = 2;
            }
            self->field_01 = 1;
        } else if (self->field_A4 == 0) {
            state = (int32_t)self->field_3C4;
            if (state == 0 || state == 1 || state == 2)
                self->field_3C4 = 0xFFFFFFFFu;
        }
    } else {
        // 006A2B4F: no item.
        if (self->field_01 != 0) {
            const uint32_t actKind = self->field_04;
            if (actKind == 0x2B) {
                if (self->field_A4 < (uint32_t)kind && self->field_A4 > 1)
                    self->field_A4 = (uint32_t)kind;
                state = (int32_t)self->field_3C4;
                if (state == 0)
                    self->field_3C4 = 0xFFFFFFFFu;
            } else if (actKind == 0x30) {
                if (self->field_A4 < (uint32_t)kind && self->field_A4 > 1)
                    self->field_A4 = (uint32_t)kind;
                state = (int32_t)self->field_3C4;
                if (state == 1)
                    self->field_3C4 = 0xFFFFFFFFu;
            } else if (actKind == 0x31) {
                if (self->field_A4 < (uint32_t)kind && self->field_A4 > 1)
                    self->field_A4 = (uint32_t)kind;
                state = (int32_t)self->field_3C4;
                if (state == 2)
                    self->field_3C4 = 0xFFFFFFFFu;
            }
        }
    }

    // 006A2BF5: room object gate.
    uint32_t room = g_roomObject;
    if (room != 0 && *reinterpret_cast<uint32_t *>(uintptr_t(room) + 0x14E4) != 0xFFFFFFFFu) {
        state = (int32_t)self->field_3C4;
        if (state < 0 || (int32_t)g_itemKindTable[state] <= 0) {
            const uint32_t raceValue = race__member_006A27B0();
            if (self->field_0C == raceValue && self->field_08 != 0) {
                // keep the current act
            } else {
                network__helper_006A2E20(3);
                self->field_08 = 1;
                self->field_3C4 = 3;
            }
        }
    } else if (self->field_08 != 0) {
        self->field_0C = 0xFFFFFFFFu;
        self->field_08 = 0;
        self->field_134 = 5;
    }

    // 006A2C5D: second-half state dispatch (jump table 0x006A2E08, six cases).
    state = (int32_t)self->field_3C4;
    if (state < 0 || (int32_t)g_itemKindTable[state] <= 2) {
        const uint32_t hud = g_hudObject;
        const uint32_t mode =
            (hud != 0 ? *reinterpret_cast<uint32_t *>(uintptr_t(hud) + 0x1C4) : 0xFFFFFFFFu) +
            1;
        switch (mode) {
        case 0:
            if (self->field_1F8 != 0)
                callSlot(self->field_16C, 5);
            break;
        case 1:
            if (self->field_1F8 != 1)
                notify(1);
            self->field_1F8 = 1;
            self->field_3C4 = 4;
            break;
        case 2:
            if (self->field_1F8 != 1)
                notify(1);
            self->field_1F8 = 1;
            break;
        case 3:
            if (self->field_1F8 != 3)
                notify(3);
            self->field_1F8 = 3;
            break;
        case 4:
            if (self->field_1F8 != 4)
                notify(4);
            self->field_1F8 = 4;
            break;
        case 5:
            if (self->field_1F8 != 5)
                notify(5);
            self->field_1F8 = 5;
            self->field_3C4 = (uint32_t)kind;
            break;
        default:
            break;
        }
    }

    // 006A2DBF: hud object clamp.
    const uint32_t hud = g_hudObject;
    if (hud != 0) {
        const uint32_t value = *reinterpret_cast<uint32_t *>(uintptr_t(hud) + 0x1C4);
        if ((int32_t)value >= 0 && (int32_t)value <= 3 && self->field_3C4 != 4) {
            notify(5);
            self->field_1F8 = 5;
        }
    }
}
    }
}
