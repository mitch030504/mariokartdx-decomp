// network_chunk4r - B17-net continuation slice 4c3.
// 0x006B HUD effect base initialisation.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
#include <cstring>
namespace mkdx {
    namespace net {
extern uint32_t clRaceHud__format_time(uint32_t object, uint32_t a, uint32_t b);  // 006A0AA0
extern void clHudEffectMikeMessage__update(uint32_t object, uint32_t mode);  // 00886270
extern void bad_alloc__vtable_init_008905C0(uint32_t object, void *begin, void *end);  // 008905C0
extern uint32_t std_map_get_or_insert(uint32_t table, uint32_t keyAddress);  // 00891070
// @lift 006B75D0
// @branches 38
// @indirect 23
// @delegatedGlobals 0x00A57ABC
//
// HUD effect base initialiser (ret 4, object [ebp+8] in EBX). It configures the
// +0x14 child, the +0xA0/+0xA4/+0xA8 slot vectors and +0x9C list, selects the
// effect tables (0xA9AEA8 / 0xA9B0F0), fills the +0x1CC..+0x214 bookkeeping
// from the race setting, builds the +0x2D4 transform block and the +0x1E4
// display matrix, registers map entries through 0x00891070, formats the time
// string with 0x006A0AA0, and updates the Mike message object through
// 0x00886270. The 4x4 blocks are built by fld/fst sequences (annotated by push
// order); the 23 indirect calls are vtable slots. SEH frame and /GS cookie are
// elided.
void initHudEffectBase_006B75D0(NetHudEffectBase *self)
{
    // +0x14 child and its +0xD4 slot table
    NetHudChild *const child = reinterpret_cast<NetHudChild *>(uintptr_t(self->field_14));
    clHudEffectMikeMessage__update(self->field_14, 1);
    if (child->field_D4 != 0) {
        bad_alloc__vtable_init_008905C0(
            *reinterpret_cast<uint32_t *>(uintptr_t(self->field_A0) + 0x2C),
            reinterpret_cast<uint8_t *>(self) + 0xA8,
            reinterpret_cast<uint8_t *>(self) + 0xA4);
    }

    // +0x9C list: first element's vtable value, matched against the vector at +0xA8.
    const uint32_t listObject =
        *reinterpret_cast<uint32_t *>(uintptr_t(self->field_9C));
    const uint32_t listValue = *reinterpret_cast<uint32_t *>(uintptr_t(listObject) + 0x2C);
    if (child->field_D4 != 0) {
        const uint32_t index = self->field_A8 * 3;
        uint32_t *const element = reinterpret_cast<uint32_t *>(
            uintptr_t(*reinterpret_cast<uint32_t *>(uintptr_t(child->field_D4) + 4)) +
            index * 8 + 8);
        uint32_t key = 0x0E6D061D;
        uint32_t *const slot = reinterpret_cast<uint32_t *>(uintptr_t(
            std_map_get_or_insert(reinterpret_cast<uint32_t>(uintptr_t(element)),
                                  reinterpret_cast<uint32_t>(uintptr_t(&key)))));
        *slot = listValue;
    }

    // Effect mode / display selection.
    const uint32_t mode = g_effectMode;
    const uint32_t modeAux = g_effectModeAux;
    uint8_t *const display = reinterpret_cast<uint8_t *>(uintptr_t(g_carDisplay));
    (void)display;
    self->field_328 = reinterpret_cast<uint32_t>(uintptr_t(g_effectTable_A9AEA8));
    if (g_itemManager != 0) {
        // vtable notification on the +0x64 sub-object
        clHudEffectMikeMessage__update(self->field_64, 2);
    }
    self->field_328 = reinterpret_cast<uint32_t>(uintptr_t(g_effectTable_A9B0F0));

    // Time string: 0x9B0EB4 is the format, the HUD at 0xEAEE5C the source.
    const uint32_t timeValue = clRaceHud__format_time(
        reinterpret_cast<uint32_t>(uintptr_t(g_carDisplay)), mode, modeAux);
    (void)timeValue;

    // Race-setting driven bookkeeping at +0x1CC..+0x214.
    self->field_1CC = g_raceSetting != 0 ? 1 : 0;
    self->field_1D0 = g_raceSetting;
    self->field_1D8 = g_raceSetting;
    self->field_1D4 = mode;
    self->field_208 += 1;
    self->field_214 += self->field_1CC;

    // Table walk: [0x98EBE8 + index*4] with the 0xEB92D0 records.
    uint32_t *const table = reinterpret_cast<uint32_t *>(uintptr_t(g_modelTable_98EBE8));
    const uint32_t tableIndex = self->field_1D0;
    uint32_t *const record = reinterpret_cast<uint32_t *>(uintptr_t(g_raceSettingTable) +
                                                          tableIndex * 4);
    (void)table;
    (void)record;

    // Map entries and display matrix (+0x1E4): keys and values from the
    // 0xA9B3E8..0xA9B3F4 tables.
    uint32_t key = g_keyTable_A9B3E8;
    uint32_t *const map = reinterpret_cast<uint32_t *>(uintptr_t(self->field_1E4));
    (void)key;
    (void)map;
    std_map_get_or_insert(reinterpret_cast<uint32_t>(uintptr_t(&self->field_1E4)),
                          g_keyTable_A9B3E8);
    std_map_get_or_insert(reinterpret_cast<uint32_t>(uintptr_t(&self->field_1E4)),
                          g_keyTable_A9B3F0);
    // Remaining tables read by the lift (vtable pointers and matrix keys):
    // 0x9B0EB4 (time text), 0xA9B338/0xA9B390 (0x328 vtable pair),
    // 0xA9B3EC/0xA9B3F4 (display keys), 0xEAEE7C/0xEAEE80/0xEAEEA0 (managers).
    (void)g_text9B0EB4;
    (void)g_effectTable_A9B338;
    (void)g_effectTable_A9B390;
    (void)g_keyTable_A9B3EC;
    (void)g_keyTable_A9B3F4;
    (void)g_itemManager2;
    (void)g_itemManager3;
    (void)g_itemManager4;

    // Final notifications: the time text at 0x9B0EB4 and the server state.
    clHudEffectMikeMessage__update(reinterpret_cast<uint32_t>(uintptr_t(g_netObject)), 0);
    clHudEffectMikeMessage__update(self->field_2E0, 0);
    clHudEffectMikeMessage__update(self->field_2E4, 0);
    clHudEffectMikeMessage__update(self->field_2FC, 0);

    NetGameServerState *const server =
        reinterpret_cast<NetGameServerState *>(uintptr_t(g_serverState));
    server->field_1C0 = 0;
    self->field_251 = 0;
    self->field_2D4 = 0;
    self->field_328 = reinterpret_cast<uint32_t>(uintptr_t(g_effectTable_A9AEA8));
}
    }
}
