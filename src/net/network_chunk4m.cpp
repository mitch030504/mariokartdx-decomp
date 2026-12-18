// network_chunk4m - B17-net continuation slice 4c3.
// 0x006C scene-root initialiser.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
namespace mkdx {
    namespace net {
extern void clHudEffectMikeMessage__update(uint32_t object, uint32_t mode);  // 00886270
extern void bad_alloc__vtable_init_008905C0(uint32_t object, void *begin, void *end);  // 008905C0
extern uint32_t std_map_get_or_insert(uint32_t table, uint32_t keyAddress);  // 00891070
extern void anim_tick_to_frame_00786D80(void *object);  // 00786D80
extern void asset_rankdummydata_bin_006C7270(uint32_t object);  // 006C7270
extern void asset_itemcategoryparameter_bin_006C7AC0(uint32_t object);  // 006C7AC0
// @lift 006C6720
// @this esi
// @class NetSceneRoot
// @branches 9
// @indirect 8
// @extra 0x19C, 0x604, 0x60C, 0x614, 0x61C
//
// Scene-root initialiser (object arrives in ESI, no stack args). Clears the
// 0x22C..0x256 bookkeeping fields, initialises ten 0x30-stride entries from
// +0x25C, releases two child objects (+0x14/+0x94, mode 2), synchronises four
// container pairs (erase through 0x008905C0 when the owner's +0xD4 is set,
// read the vtable value at +0x2C and re-insert it via 0x00891070), initialises
// the list at +0x19C, then notifies seven sub-objects through vtable slot 5
// (+0x14). The eight indirect calls are those vtable slots.
void initSceneRoot_006C6720(NetSceneRoot *self)
{
    const auto callSlot5 = [](void *object, uint32_t key, uint32_t value) {
        void **const vtable = *reinterpret_cast<void ***>(object);
        typedef void (*SlotFn)(void *, uint32_t, uint32_t);
        reinterpret_cast<SlotFn>(vtable[5])(object, key, value);
    };
    // owner has the 0xD4 pointer; container's first dword is its vtable and
    // the key value is the dword at self+keyOffset.
    const auto syncContainer = [](uint32_t ownerPointer, uint32_t containerPointer,
                                  uint32_t *key) {
        uint8_t *const owner = reinterpret_cast<uint8_t *>(uintptr_t(ownerPointer));
        uint32_t *const container = reinterpret_cast<uint32_t *>(uintptr_t(containerPointer));
        if (*reinterpret_cast<uint32_t *>(owner + 0xD4) != 0) {
            bad_alloc__vtable_init_008905C0(container[0x2C / 4], key, key + 1);
        }
        void **const vtable = *reinterpret_cast<void ***>(container);
        typedef uint32_t (*ValueFn)(void *);
        const uint32_t value = reinterpret_cast<ValueFn>(vtable[0xB])(container);
        if (*reinterpret_cast<uint32_t *>(owner + 0xD4) != 0) {
            uint32_t *const target = reinterpret_cast<uint32_t *>(
                uintptr_t(*reinterpret_cast<uint32_t *>(owner + 0xD4)));
            const uint32_t index = *key * 3;
            uint32_t *const element = reinterpret_cast<uint32_t *>(
                uintptr_t(target[1]) + index * 8 + 8);
            uint32_t keyValue = 0x0E6D061D;
            uint32_t *const slot = reinterpret_cast<uint32_t *>(uintptr_t(
                std_map_get_or_insert(reinterpret_cast<uint32_t>(uintptr_t(element)),
                                reinterpret_cast<uint32_t>(uintptr_t(&keyValue)))));
            *slot = value;
        }
    };

    self->field_242 = 0;
    self->field_24A = 0;
    self->field_250 = 0;
    self->field_22C = 0;
    self->field_23D = 0;
    self->field_241 = 0;
    self->field_246 = 0;
    self->field_248 = 0;
    self->field_24C = 0xFFFFFFFFu;
    self->field_254 = 0;
    self->field_256 = 0;

    // Ten 0x30-byte entries; EAX walks from +0x26E and stores relative to it.
    uint8_t *entry = reinterpret_cast<uint8_t *>(self) + 0x26E;
    for (int i = 0; i < 0xA; ++i, entry += 0x30) {
        *reinterpret_cast<uint8_t *>(entry - 0x12) = 0;
        *reinterpret_cast<uint32_t *>(entry - 1) = 0;
        *reinterpret_cast<uint8_t *>(entry + 3) = 0;
        *reinterpret_cast<uint32_t *>(entry + 4) = 0;
        *reinterpret_cast<uint16_t *>(entry + 8) = 0;
        *reinterpret_cast<uint8_t *>(entry + 0xA) = 0;
        *reinterpret_cast<uint16_t *>(entry + 0xC) = 0;
        *reinterpret_cast<uint32_t *>(entry + 0xE) = 0xFFFFFFFFu;
        *reinterpret_cast<uint32_t *>(entry + 0x12) = 0;
        *reinterpret_cast<uint16_t *>(entry + 0x16) = 0;
        *reinterpret_cast<uint8_t *>(entry + 0x18) = 0;
    }

    clHudEffectMikeMessage__update(self->field_14, 2);
    clHudEffectMikeMessage__update(self->field_94, 2);

    syncContainer(self->field_14, self->field_5F0, &self->field_600);
    syncContainer(self->field_14, self->field_5F8, &self->field_600);
    syncContainer(self->field_14, self->field_5F4, &self->field_610);
    syncContainer(self->field_14, self->field_5FC, &self->field_610);
    syncContainer(self->field_94, self->field_5F0, &self->field_608);
    syncContainer(self->field_94, self->field_5F8, &self->field_608);
    syncContainer(self->field_94, self->field_5F4, &self->field_618);
    syncContainer(self->field_94, self->field_5FC, &self->field_618);

    anim_tick_to_frame_00786D80(reinterpret_cast<uint8_t *>(self) + 0x19C);

    callSlot5(&self->field_170, 0x16EF4ED9, 7);
    {
        static const uint32_t keys[5] = {0x6C94B766, 0x0D29E4BD, 0x4CA11F69,
                                         0xE8F0AF03, 0x49ED1012};
        static const uint32_t values[5] = {7, 1, 5, 1, 6};
        uint8_t *const owner = reinterpret_cast<uint8_t *>(uintptr_t(self->field_104));
        for (int i = 0; i < 5; ++i)
            callSlot5(owner + 0x58, keys[i], values[i]);
    }

    asset_rankdummydata_bin_006C7270(reinterpret_cast<uint32_t>(uintptr_t(self)));
    asset_itemcategoryparameter_bin_006C7AC0(reinterpret_cast<uint32_t>(uintptr_t(self)));
    callSlot5(&self->field_64, 0xF456A6BD, 1);
}
    }
}
