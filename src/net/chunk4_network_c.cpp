// chunk4_network_c - B17-net continuation, chunk 4 (state gates).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file -------------------------------
uint8_t net_state_active_3_8(void *state);                     // 0x004015C0
uint8_t allnet_auth__status_predicate_00401360(void *state);   // 0x00401360
uint8_t lan_slot_active_predicate(void *manager);              // 0x0071D700
uint32_t network_sync_state_query();                           // 0x0071D870
uint8_t clItemSelectScene__member_008001F0(void *self);        // 0x008001F0
uint32_t network_state_query_0071D190();                      // 0x0071D190 (this chunk)
// @lift 007EA020
// @branches 8
// @indirect 0
//
// Scans the four 0x2C-byte slot entries while the sync object, the sync state
// query and the manager state all allow it. Returns true as soon as an active
// slot entry has bit 0 set, false when the table was walked without a hit; the
// early exits also return true.
bool network__helper_007EA020()
{
    if (g_netSyncObject == nullptr)
        return true;
    if (static_cast<int32_t>(network_sync_state_query()) <= 1)
        return true;
    NetManagerView *manager = static_cast<NetManagerView *>(g_netManager);
    uint32_t state = manager->field_108;
    if (state != 0xFFFFFFFFu && static_cast<int32_t>(state) > 0)
        return true;
    if (manager->field_2764 != 0)
        return true;
    uint8_t *entry = g_netSlotTable;
    for (;;) {
        if (lan_slot_active_predicate(manager) != 0 && (entry[0] & 1) != 0)
            return true;
        entry += 0x2C;
        if (!(reinterpret_cast<intptr_t>(entry) <
              reinterpret_cast<intptr_t>(g_netSlotTableEnd)))
            return false;
    }
}
// @lift 0071D2C0
// @branches 10
// @indirect 0
//
// Connection-ready gate. In mode 1 it defers to 0x0071D190. Otherwise, when
// the sequence manager is in one of the states 2..6 or 0x39 and an event
// object exists, a positive slot-9 event check or a non-empty sync count
// clears the result; the lobby root's +0x14 byte and +0x165 byte are then
// both cleared. Always returns the result byte (BL).
bool network_ready_gate_0071D2C0()
{
    uint8_t result = 1;
    if (g_netModeByte == 1) {
        result = static_cast<uint8_t>(network_state_query_0071D190());
    } else {
        if (g_sequenceManager == nullptr)
            return result;
        int32_t state = static_cast<SeqManagerView *>(g_sequenceManager)->field_3C;
        if (!((state >= 2 && state <= 6) || state == 0x39))
            return result;
        NetEventView *event = static_cast<NetEventView *>(g_netEventObject);
        if (event == nullptr)
            return result;
        if (clItemSelectScene__member_008001F0(event->field_14) != 0)
            result = 0;
        if (g_netSyncObject != nullptr) {
            if (static_cast<NetSyncCountView *>(g_netSyncObject)->field_08 >= 1) {
                result = 0;
                goto clear_lobby;
            }
        }
    }
    if (result != 0)
        return result;
clear_lobby:
    NetLobbyRoot *lobby = static_cast<NetLobbyRoot *>(g_netLobbyRoot);
    lobby->field_04->byte_14 = 0;
    lobby->byte_165 = 0;
    return result;
}
// @lift 00803330
// @this edi
// @class Object803330
// @branches 8
// @indirect 1
// @extra 0x0
// @delegatedGlobals 0x00A57ABC
//
// AMCUS presence gate: returns false when the object's +4 is set or its kind
// is 1 or 2. Otherwise queries the AMCUS interface (slot 9, out buffer) when
// the wrapper is live and returns true when the out dword at +8 is above
// 0x69. Falls back to two state predicates and finally to the +0x54 counter
// (true when it is above 0x1C20). The /GS cookie check is elided.
bool network__helper_00803330(Object803330 *object)
{
    if (object->field_04 != 0)
        return false;
    if (object->field_00 == 1)
        return false;
    if (object->field_00 == 2)
        return false;
    AmcusWrapper *amcus = static_cast<AmcusWrapper *>(g_pAmcus);
    if (amcus->state_00 != 0) {
        AmcusInner *inner = static_cast<AmcusInner *>(amcus->inner_04);
        uint32_t out[0x34];
        void (*query)(AmcusInner *, void *) =
            reinterpret_cast<void (*)(AmcusInner *, void *)>(
                inner->vtable_00[9]);
        query(inner, out);
        if (static_cast<int32_t>(out[2]) > 0x69)
            return true;
    }
    if (net_state_active_3_8(amcus) != 0)
        return true;
    if (allnet_auth__status_predicate_00401360(amcus) == 1)
        return true;
    if (object->field_54 > 0x1C20)
        return true;
    return false;
}
    }
}
