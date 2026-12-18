// chunk4_network_a - B17-net continuation, chunk 4 (first source batch).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file -------------------------------
void clTaskBase__member_0071B230();                    // 0x0071B230 task helper
void asset_netconfig_csv_0071B300();                   // 0x0071B300 NetConfig.csv loader
void asset_boot_limit_bin_004681D0(void *owner, uint32_t one,
                                  uint32_t one2);      // 0x004681D0 boot-step decompressor
void network__vslot_update(uint32_t code, void *object);  // 0x0078EC70 slot update
void CHandle__vtable_init_004B75D0(void *owner, uint32_t value, uint32_t regEcx,
                                  uint32_t regEdx);   // 0x004B75D0
void helper_clItemSelectItemAnimation_0079B400(void *self, uint32_t one,
                                               uint32_t regEdi);  // 0x0079B400
void helper_clItemSelectItemAnimation_0079B660(void *self);       // 0x0079B660
// @lift 0071D9E0
// @this esi
// @class NetSyncSlot
// @branches 2
// @indirect 2
// @extra 0x3C
//
// Reads one per-slot flag byte at +0x3C under the slot mutex. Returns 0 when
// the network sync is inactive or has no object; the mutex is always released.
uint8_t network_get_conn_flag_0071D9E0(uint32_t index)
{
    if (g_netSyncFlag == 0)
        return 0;
    NetSyncRoot *root = static_cast<NetSyncRoot *>(g_netSyncObject);
    if (root == nullptr)
        return 0;
    NetSyncSlot *slot = static_cast<NetSyncSlot *>(root->slot_04);
    g_waitForSingleObject(reinterpret_cast<void *>(slot->mutex_10), 0xFFFFFFFF);
    uint8_t flag = slot->flags_3C[index];
    g_releaseMutex(reinterpret_cast<void *>(slot->mutex_10));
    return flag;
}
// @lift 0071BAB0
// @branches 5
// @indirect 0
//
// One-shot network boot: marks the init flag, runs the task helper, then -
// only when the sync flag is set - loads the config once and triggers the
// boot-limit asset load when the boot root is ready and the sync controller
// exists. Returns false only when the sync flag stayed clear.
bool network_config_init_0071BAB0()
{
    g_netInitFlag = 1;
    clTaskBase__member_0071B230();
    if (g_netSyncFlag == 0)
        return false;
    if (g_netConfigState == 0)
        asset_netconfig_csv_0071B300();
    NetBootRoot *root = static_cast<NetBootRoot *>(g_netBootRoot);
    if (root != nullptr && root->byte_CDC != 0 && g_netSyncController != nullptr)
        asset_boot_limit_bin_004681D0(g_netSyncController, 1, 1);
    return true;
}
// @lift 00719210
// @this edi
// @class NetSocketAddrView
// @branches 1
// @indirect 2
// @extra 0x0
//
// Builds a socket record in the object received in EAX: handle -1, family 2,
// the network-order port, and the resolved host address (0 when no host
// string was given). Then opens the socket with the caller's option byte and
// returns the object. `port` travels in ECX, `host` in ESI, the option byte on
// the stack (ret 4).
void *NetSocketRefInit(void *self, uint16_t port, const char *host,
                       uint8_t useOption20)
{
    NetSocketAddrView *view = static_cast<NetSocketAddrView *>(self);
    view->handle_00 = -1;
    view->family_04 = 2;
    view->port_06 = g_htons(port);
    if (host != nullptr)
        view->addr_08 = g_inet_addr(host);
    else
        view->addr_08 = 0;
    view->field_0C = 0;
    view->field_10 = 0;
    static_cast<NetSocketRef *>(self)->Open(useOption20);
    return self;
}
// @lift 007909B0
// @this edi
// @class Chunk4MenuPanel
// @branches 1
// @indirect 2
//
// Menu panel activation: notifies the menu system, pushes two constant keys
// through the +0x64 key handler (receiver is the +0x64 slice itself), then -
// when the menu tick owner exists - forwards it with the audio manager's +0x90
// dword to the CHandle helper and marks the panel done at +0xA2.
void network__member_007909B0(Chunk4MenuPanel *panel)
{
    network__vslot_update(1, panel);
    KeyHandler *handler = panel->field_64;
    reinterpret_cast<void (*)(void *, uint32_t, uint32_t)>(
        handler->handler_14)(&panel->field_64, 0xFF7F6F76, 0);
    handler = panel->field_64;
    reinterpret_cast<void (*)(void *, uint32_t, uint32_t)>(
        handler->handler_14)(&panel->field_64, 0x752E7037, 0);
    void *owner = g_menuTickOwner;
    if (owner != nullptr) {
        AudioManagerView *audio = static_cast<AudioManagerView *>(g_audioManager);
        CHandle__vtable_init_004B75D0(owner, audio->field_90, 0, 0);
    }
    panel->byte_A2 = 1;
}
// @lift 0079C730
// @this esi
// @class Chunk4MenuPanel
// @branches 3
// @indirect 1
//
// When the object's virtual slot 2 reports true and the flag table entry
// [field_1A0 + field_11C + 0x215] is set, finishes the item-select animation
// (two helpers), marks +0x19C and notifies the menu tick owner. `regEdi` is
// the incoming EDI register value, consumed by the first helper before EDI is
// cleared.
void network__member_0079C730(Chunk4MenuPanel *panel, uint32_t regEdi)
{
    void **vtable = *reinterpret_cast<void ***>(panel);
    if (!reinterpret_cast<uint8_t (*)(void *)>(vtable[2])(panel))
        return;
    uint8_t *flags = reinterpret_cast<uint8_t *>(panel->field_1A0);
    if (flags[panel->field_11C + 0x215] == 0)
        return;
    helper_clItemSelectItemAnimation_0079B400(panel, 1, regEdi);
    helper_clItemSelectItemAnimation_0079B660(panel);
    void *owner = g_menuTickOwner;
    panel->byte_19C = 1;
    if (owner != nullptr) {
        AudioManagerView *audio = static_cast<AudioManagerView *>(g_audioManager);
        CHandle__vtable_init_004B75D0(owner, audio->field_90, 0, 0);
    }
}
    }
}
