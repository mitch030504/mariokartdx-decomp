// chunk4_network_d - B17-net continuation, chunk 4 (slot key setters and
// race-state routing).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file -------------------------------
uint32_t network_sync_state_query();                          // 0x0071D870
void clNBGPGNRequestRoom__vtable_init_00717CF0();              // 0x00717CF0
void clNBGPGNRequestRoom__vtable_init_00717D90();              // 0x00717D90
void race_sound_state_update(void *self);                      // 0x00800E60 (this chunk)
uint8_t network_get_conn_flag_0071D9E0(uint32_t index);        // 0x0071D9E0 (this chunk)
namespace {

// Pushes `key`/`value` through the setter at +0x14 of the object referenced by
// host+0x58; the receiver is host+0x58 itself, as in the lift.
void SetKey(void *host, uint32_t key, uint32_t value)
{
    uint8_t *slice = static_cast<uint8_t *>(host) + 0x58;
    void *inner = *reinterpret_cast<void **>(slice);
    void (*set)(void *, uint32_t, uint32_t) =
        *reinterpret_cast<void (**)(void *, uint32_t, uint32_t)>(
            static_cast<uint8_t *>(inner) + 0x14);
    set(slice, key, value);
}

}  // namespace
// @lift 0079B870
// @this esi
// @class ItemSelectAnimObject
// @branches 1
// @indirect 7
//
// When the object's virtual slot 2 reports true, pushes six constant key
// pairs through the +0x84 host's +0x58 setter: 407EB7FB/0, 37E0650B/2,
// AC452964/1, BC525DDD/0, CBCC8F2D/0, 5069C342/0.
void network__helper_0079B870(ItemSelectAnimObject *self)
{
    if (!reinterpret_cast<uint8_t (*)(ItemSelectAnimObject *)>(
            (*reinterpret_cast<void ***>(self))[2])(self))
        return;
    SetKey(self->field_84, 0x407EB7FB, 0);
    SetKey(self->field_84, 0x37E0650B, 2);
    SetKey(self->field_84, 0xAC452964, 1);
    SetKey(self->field_84, 0xBC525DDD, 0);
    SetKey(self->field_84, 0xCBCC8F2D, 0);
    SetKey(self->field_84, 0x5069C342, 0);
}
// @lift 007BE440
// @branches 11
// @indirect 0
//
// Race-mode router. While the sync state query reports at most 1 it returns
// 0x15 for states 3/4 (also clearing six status dwords and one more), 0x16
// for state 0 (restarting the race sound when the state differs from the
// audio manager), 0x1F for state 1 and -1 otherwise. Once the query reports
// more than 1, states 3/4 map the readiness bytes to 0x12/0x19 and every
// other state returns -1.
int32_t race_mode_router_007BE440()
{
    uint32_t state = g_netRaceState;
    if (static_cast<int32_t>(network_sync_state_query()) > 1) {
        if (state == 4 || state == 3) {
            if (g_netReadyA8 == 0)
                return 0x19;
            if (g_netReadyAA != 0)
                return 0x12;
            if (g_netReadyAB != 0)
                return 0x19;
            return 0x12;
        }
        return -1;
    }
    if (state == 4 || state == 3) {
        g_netStateB8 = 0xFFFFFFFFu;
        g_netStateBC = 0xFFFFFFFFu;
        g_netStateC0 = 0xFFFFFFFFu;
        g_netStateC4 = 0xFFFFFFFFu;
        g_netStateC8 = 0xFFFFFFFFu;
        g_netStateCC = 0xFFFFFFFFu;
        g_netStateFBC = 0;
        return 0x15;
    }
    if (state == 0) {
        if (reinterpret_cast<uint32_t>(g_audioManager) != state)
            race_sound_state_update(reinterpret_cast<void *>(state + 5));
        return 0x16;
    }
    if (state == 1)
        return 0x1F;
    return -1;
}
// @lift 00765980
// @this esi
// @class NetSyncSlot
// @branches 9
// @indirect 2
//
// Guarded assignment: when the sync object exists, the slot value at +0x28 is
// read under its +0x10 mutex; if it is non-negative and its flag getter
// matches `expected`, it is stored at target+0x54 and the function returns
// true. Otherwise - and when the sync is inactive - it returns false after
// notifying the request room through 0x00717CF0 (arg2 set) or 0x00717D90.
bool network_conn_guarded_assign_00765980(void *target, uint8_t expected,
                                          uint8_t arg2)
{
    if (g_netSyncFlag != 0 && g_netSyncObject != nullptr) {
        NetSyncSlot *slot =
            static_cast<NetSyncSlot *>(static_cast<NetSyncRoot *>(g_netSyncObject)->slot_04);
        g_waitForSingleObject(reinterpret_cast<void *>(slot->mutex_10), 0xFFFFFFFF);
        int32_t value = slot->field_28;
        g_releaseMutex(reinterpret_cast<void *>(slot->mutex_10));
        if (value >= 0) {
            if (network_get_conn_flag_0071D9E0(static_cast<uint32_t>(value)) == expected) {
                *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(target) + 0x54) = static_cast<uint32_t>(value);
                return true;
            }
        }
    }
    if (arg2 != 0) {
        if (g_netSyncFlag != 0 && g_netSyncObject != nullptr)
            clNBGPGNRequestRoom__vtable_init_00717CF0();
        return false;
    }
    if (g_netSyncFlag != 0 && g_netSyncObject != nullptr)
        clNBGPGNRequestRoom__vtable_init_00717D90();
    return false;
}
    }
}
