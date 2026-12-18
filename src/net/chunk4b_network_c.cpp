// chunk4b_network_c - B17-net continuation, second pass over chunk 4.
// Functions: 00719280, 0079B190, 007B1B00.
#include "mkdx/net/chunk4b_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file ------------------------------
uint32_t uses_network_0046C070(uint32_t handle);                     // 0x0046C070 (arg in ESI)
int32_t uses_network_006F8390(void *owner, SlotAddress *address, uint32_t count); // 0x006F8390
void pool_commit_range();                                           // 0x00885CC0
void network__helper_0079B870(ItemSelectPanel *self);               // 0x0079B870
void clHudEffectMikeMessage__update(uint32_t object, uint32_t value); // 0x00886270
void bad_alloc__vtable_init_008905C0(uint32_t slot, uint32_t *outA,
                                     uint32_t *outB);               // 0x008905C0
uint32_t *std_map_get_or_insert(uint32_t node, uint32_t *key);       // 0x00891070 (key in EDX)
void guest_memset(void *dst, int value, uint32_t size);              // 0x008C6F7E memset
// Event send through the vtable slot at +0x14 of an embedded sender.
static void notifyMenuEvent(MenuEventObject *event, uint32_t key,
                            uint32_t value)
{
    MenuEventVtable *vtable = *reinterpret_cast<MenuEventVtable **>(event);
    vtable->notify_14(event, key, value);
}
static void notifyMenuEvent(MenuEventObject *event, uint32_t key,
                            uint32_t value, uint32_t extra)
{
    MenuEventVtable *vtable = *reinterpret_cast<MenuEventVtable **>(event);
    vtable->notify_14(event, key, value, extra);
}
// @lift 00719280
// @this esi
// @class NetworkSlotArray
// @branches 22
// @indirect 6
// @delegatedGlobals 0x00A57ABC
//
// Slot-array maintenance under the +0xA10C mutex. Four 0x2014-stride records
// are walked: an active record whose count went negative has its owner handle
// validated and released, then the count is reset to 0x168. The +0x12164
// counter is decremented; when it goes negative an 8-byte datagram
// (0x12334B4D, 0x10, state byte, two object bytes) is sent through sendto to
// the owner's address block, the state byte chosen by a selector read from the
// datagram source object, and the counter is reloaded with 0x1680. The mutex
// is released on every path. `self` arrives in ECX.
void network__member_00719280(NetworkSlotArray *self)
{
    g_waitForSingleObject(reinterpret_cast<void *>(self->mutex_A10C),
                          0xFFFFFFFFu);
    uint8_t *entry = reinterpret_cast<uint8_t *>(self) + 0xA11C;
    int32_t remaining = 4;
    do {
        NetworkSlotRecord *slot = reinterpret_cast<NetworkSlotRecord *>(entry);
        if (slot->active_00 != 0) {
            if (--slot->count_0C < 0) {
                uint32_t *owner = reinterpret_cast<uint32_t *>(
                    (uintptr_t)slot->owner_08);
                SlotAddress address;
                address.id_00 = 0;
                address.kind_02 = 3;
                uint32_t handle = *owner;
                if ((int32_t)handle >= 0) {
                    if (uses_network_0046C070(handle) != 0) {
                        if (uses_network_006F8390(owner, &address, 3) < 0)
                            g_errno();
                    }
                }
                slot->count_0C = 0x168;
            }
        }
        entry += 0x2014;
    } while (--remaining != 0);
    if (--self->counter_12164 >= 0)
        goto release;
    {
        uint8_t datagram[8];
        *reinterpret_cast<uint32_t *>(datagram) = 0x12334B4Du;
        datagram[4] = 0x10;
        int32_t state = 6;
        uint32_t *source = reinterpret_cast<uint32_t *>(g_datagramSource);
        if (source == nullptr) {
            state = 6;
        } else if (*reinterpret_cast<uint8_t *>(
                       reinterpret_cast<uint8_t *>(g_testModeState) + 3) == 0) {
            state = 0;
        } else {
            uint16_t code = *reinterpret_cast<uint16_t *>(
                reinterpret_cast<uint8_t *>(*source) + 0x6A0);
            uint32_t selector = (uint32_t)(code - 0x31);
            if (selector > 8) {
                state = 6;
            } else {
                uint32_t target = g_syncStateJumpTable[selector];
                if (target == 0x00719332u)
                    state = 0;
                else if (target == 0x0071934Eu)
                    state = 2;
                else if (target == 0x00719355u)
                    state = 1;
                else if (target == 0x0071935Cu)
                    state = 3;
                else if (target == 0x00719363u)
                    state = 4;
                else
                    state = 6;
            }
        }
        datagram[5] = (uint8_t)state;
        datagram[6] = self->byte_0C;
        datagram[7] = self->byte_08;
        uint32_t *sendObject = reinterpret_cast<uint32_t *>(self->owner_12160);
        uint32_t socket = *sendObject;
        if ((int32_t)socket >= 0) {
            if (uses_network_0046C070(socket) != 0) {
                socket = *sendObject;
                if ((int32_t)socket >= 0) {
                    if (uses_network_0046C070(socket) != 0) {
                        int32_t sent = g_sendto(
                            reinterpret_cast<void *>(*sendObject), datagram, 8,
                            0, sendObject + 1, 0x10);
                        if (sent >= 0)
                            goto reload;
                        if (*g_errno() != 0xB)
                            g_errno();
                    }
                }
            }
        }
    reload:
        self->counter_12164 = 0x1680;
    }
release:
    g_releaseMutex(reinterpret_cast<void *>(self->mutex_A10C));
}
// @lift 0079B190
// @this edi
// @class ItemSelectPanel
// @branches 3
// @indirect 8
// @extra 0x110 (reached by lea only)
//
// Item-select menu activation. Publishes the panel's +0x11C value into the
// scene object at [0xEAEE6C]+0xD0 (+0x208) and marks it (+0x211), then pushes
// seven constant key/value pairs through the +0x58 event sender of the +0x84
// host and runs the key-binding helper 0x79B870 between them. Afterwards two
// map entries are inserted with the +0x2C value of the objects at +0x104 /
// +0x108, keyed 0x976457A7 and 0xE0636731. The incoming object arrives in EAX.
void network__member_0079B190(ItemSelectPanel *self)
{
    ItemSelectHost *host = reinterpret_cast<ItemSelectHost *>(self->field_84);
    MenuEventObject *event = &host->sender_58;
    MenuEventVtable *vtable = *reinterpret_cast<MenuEventVtable **>(event);
    uint32_t unusedSub = host->field_08;
    (void)unusedSub;
    pool_commit_range();
    uint8_t *scene = *reinterpret_cast<uint8_t **>(
        reinterpret_cast<uint8_t *>(g_sceneManager) + 0xD0);
    self->field_1A0 = (uint32_t)(uintptr_t)scene;
    *reinterpret_cast<uint32_t *>(scene + 0x208) = self->field_11C;
    scene[0x211] = 1;

    vtable->notify_14(event, 0x65AEE4C3u, 1);
    vtable->notify_14(event, 0xC6F8626Au, 1);
    vtable->notify_14(event, 0x111AE232u, 1);
    vtable->notify_14(event, 0xF19A49E8u, 0);
    vtable->notify_14(event, 0x86049B18u, 0);
    vtable->notify_14(event, 0x1DA1D777u, 0);
    network__helper_0079B870(self);
    vtable->notify_14(event, 0x162554D6u, 0);

    host = reinterpret_cast<ItemSelectHost *>(self->field_84);
    clHudEffectMikeMessage__update(host->field_08, 1);

    if (*reinterpret_cast<uint32_t *>(
            reinterpret_cast<uint8_t *>(host) + 0xD4) != 0)
        bad_alloc__vtable_init_008905C0(
            *reinterpret_cast<uint32_t *>(
                reinterpret_cast<uint8_t *>(self->field_10C) + 0x2C),
            &self->field_114, &self->field_110);

    uint32_t *mapRoot = *reinterpret_cast<uint32_t **>(self->field_104);
    uint32_t value = *reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(mapRoot) + 0x2C);
    uint8_t *hostField = *reinterpret_cast<uint8_t **>(self->field_84);
    uint32_t entry = *reinterpret_cast<uint32_t *>(hostField + 0xD4);
    if (entry != 0) {
        uint32_t index = self->field_114;
        uint32_t node = *reinterpret_cast<uint32_t *>(entry + 4) +
                        (index * 3) * 8 + 8;
        uint32_t key = 0x976457A7u;
        uint32_t *cell = std_map_get_or_insert(node, &key);
        *cell = value;
    }
    uint32_t *mapRoot2 = *reinterpret_cast<uint32_t **>(self->field_108);
    uint32_t value2 = *reinterpret_cast<uint32_t *>(
        reinterpret_cast<uint8_t *>(mapRoot2) + 0x2C);
    uint8_t *hostField2 = *reinterpret_cast<uint8_t **>(self->field_84);
    uint32_t entry2 = *reinterpret_cast<uint32_t *>(hostField2 + 0xD4);
    if (entry2 != 0) {
        uint32_t index2 = self->field_114;
        uint32_t node2 = *reinterpret_cast<uint32_t *>(entry2 + 4) +
                         (index2 * 3) * 8 + 8;
        uint32_t key2 = 0xE0636731u;
        uint32_t *cell2 = std_map_get_or_insert(node2, &key2);
        *cell2 = value2;
    }
}
// @lift 007B1B00
// @this edi
// @class MenuPanel
// @branches 15
// @indirect 8
// @delegatedGlobals 0x00A57ABC
//
// Menu panel event pump. Every virtual event send goes through the +0x64
// sender's slot 5. The +0x8C state selects one extra event, the +0x98 state
// drives a switch (jump table at 0x7B1C74, case order 0..4) that either fills
// a key value 1/3/5/7 or formats the state with sprintf into a 0x84-byte
// buffer, and a +0x9C countdown sends its remaining value. Finally, for +0x98
// in 2..4 and a valid +0x8C state, two more events are sent. The incoming EBX
// register is forwarded as the third argument of one event.
void network__member_007B1B00(MenuPanel *self, uint32_t ebxIn)
{
    MenuEventObject *event = &self->event_64;

    if (self->field_8C == 3)
        notifyMenuEvent(event, 0x1C73015Au, 0);

    notifyMenuEvent(event, 0x955925A0u, self->field_98 > 1 ? 0 : 1);
    notifyMenuEvent(event, 0xC9FF0926u, 1);

    if (self->field_9C > 0) {
        notifyMenuEvent(event, 0x54D0A2FFu, (uint32_t)(self->field_9C - 1),
                        ebxIn);
        int32_t value = 0;
        switch (self->field_98) {
        case 0: value = 1; break;
        case 1: value = 3; break;
        case 2: value = 5; break;
        case 3: value = 7; break;
        default: {
            char buffer[0x84];
            buffer[0] = 0;
            guest_memset(buffer + 1, 0, 0x7F);
            g_sprintf(buffer, reinterpret_cast<const char *>(0x009FA098u),
                      self->field_98);
            break;
        }
        }
        notifyMenuEvent(event, 0x665B73BAu, (uint32_t)value);
    }

    int32_t state = self->field_98;
    if (state >= 2 && state <= 4) {
        int32_t sub = self->field_8C;
        if (sub >= 0 && (sub <= 4 || (sub == 5 && state >= 4))) {
            notifyMenuEvent(event, 0xEA07FFD5u, (uint32_t)(state - 1));
            notifyMenuEvent(event, 0x0E024B86u, 1);
        }
    }
}
    }
}
