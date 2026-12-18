// chunk4_network_k - B17-net continuation, chunk 4 (menu latch and the sync
// state query).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file -------------------------------
void CHandle__vtable_init_004B75D0(void *owner, uint32_t value, uint32_t regEcx,
                                  uint32_t regEdx);  // 0x004B75D0
uint32_t clNBGPAttractSync__helper_00717B40(uint32_t index);  // 0x00717B40
namespace {

// Calls the +0x20 handler of [host+0x58]; the receiver is host+0x58 itself.
void *HandlerOf(void *host)
{
    uint8_t *slice = static_cast<uint8_t *>(host) + 0x58;
    void *inner = *reinterpret_cast<void **>(slice);
    return *reinterpret_cast<void **>(static_cast<uint8_t *>(inner) + 0x20);
}

uint32_t Invoke1(void *host, uint32_t key)
{
    uint32_t (*fn)(void *, uint32_t) =
        reinterpret_cast<uint32_t (*)(void *, uint32_t)>(HandlerOf(host));
    return fn(static_cast<uint8_t *>(host) + 0x58, key);
}

uint32_t Invoke2(void *host, uint32_t key, uint32_t arg)
{
    uint32_t (*fn)(void *, uint32_t, uint32_t) =
        reinterpret_cast<uint32_t (*)(void *, uint32_t, uint32_t)>(HandlerOf(host));
    return fn(static_cast<uint8_t *>(host) + 0x58, key, arg);
}

}  // namespace
// @lift 00776750
// @this esi
// @class MenuUpdateObject
// @branches 16
// @indirect 4
// @extra 0x4
//
// Menu update variant: the first threshold latches +0xA3 (CHandle helper with
// key 0x61A). Then four handler queries on +0x84/+0x58 (keys ACB536E0 with
// the incoming EBX, 22754D52, 350E5911, 691B5603) accumulate a flag when any
// answer is neither 2 nor 4. With no flag, a state in 2..6, +0x9C clear and
// +0xA0 set stores 5 at +0x8C; otherwise 3.
void network__member_00776750(MenuUpdateObject *menu, uint32_t regEbx)
{
    if (!ParityEven(FpuCompareAh(g_menuThresholdD, menu->field_04) & 0x05)) {
        if (menu->byte_A3 == 0) {
            if (g_menuTickOwner != nullptr)
                CHandle__vtable_init_004B75D0(g_menuTickOwner, 0x61A, 0, 5);
            menu->byte_A3 = 1;
        }
    }
    uint32_t answer = Invoke2(menu->field_84, 0xACB536E0, regEbx);
    uint8_t flag = (answer != 2 && answer != 4) ? 1 : 0;
    answer = Invoke1(menu->field_84, 0x22754D52);
    flag = flag | ((answer != 2 && answer != 4) ? 1 : 0);
    answer = Invoke1(menu->field_84, 0x350E5911);
    flag = flag | ((answer != 2 && answer != 4) ? 1 : 0);
    answer = Invoke1(menu->field_84, 0x691B5603);
    flag = flag | ((answer != 2 && answer != 4) ? 1 : 0);
    if (flag == 0) {
        uint32_t state = menu->field_98;
        if (state >= 2 && state <= 6 && menu->field_9C == 0 &&
            menu->byte_A0 != 0) {
            menu->field_8C = 5;
            return;
        }
    }
    menu->field_8C = 3;
}
// @lift 0071D190
// @branches 25
// @indirect 0
//
// Walks the 26-entry table under g_netSyncObject (0x14 stride, 4-byte cursor)
// while each entry's +0x84 byte is 1. For each entry it resolves a pair of
// states: the test-mode state when the index matches the test-mode owner,
// otherwise a 0x00717B40 lookup (only for indices <= 3 with sync active).
// States 1/2/7/8 short-circuit to the final per-entry compare; otherwise
// the second state set 0/4/5/7/8/0xC decides. The final compare checks
// [entry+0x58+index*4] against the entry's slot value. The result byte starts
// as 1 and is cleared on any mismatch or when the sync object's +8 count is
// below 1.
uint8_t network_state_query_0071D190()
{
    uint32_t edi = 0;
    uint32_t eax = reinterpret_cast<uint32_t>(g_netSyncObject);
    uint8_t result = 1;
    if (eax == 0)
        return 1;
    uint32_t edx = reinterpret_cast<uint32_t>(g_testModeNetwork);
    uint32_t ebx = 0x58;
    uint32_t entryOffset = 0;
    do {
        if (eax == 0)
            goto advance;
        {
            uint32_t entry = *reinterpret_cast<uint32_t *>(eax + 4);
            uint32_t second;
            if (*reinterpret_cast<uint8_t *>(entry + entryOffset + 0x84) != 1)
                goto advance;
            uint32_t first;
            if (edx == edi) {
                first = g_testModeNetworkState;
            } else if (edi <= 3 && g_netSyncFlag != 0) {
                first = clNBGPAttractSync__helper_00717B40(edi);
                edx = reinterpret_cast<uint32_t>(g_testModeNetwork);
                eax = reinterpret_cast<uint32_t>(g_netSyncObject);
            } else {
                first = 0;
            }
            if (edx == edi) {
                second = g_testModeNetworkState;
            } else if (edi <= 3 && g_netSyncFlag != 0 && eax != 0) {
                second = clNBGPAttractSync__helper_00717B40(edi);
                edx = reinterpret_cast<uint32_t>(g_testModeNetwork);
                eax = reinterpret_cast<uint32_t>(g_netSyncObject);
            } else {
                second = 0;
            }
            bool known = second == 2 || second == 7 || second == 8 ||
                         second == 1;
            if (!known) {
                bool knownFirst = first == 0xC || first == 7 || first == 8 ||
                                  first == 0 || first == 4 || first == 5;
                if (!knownFirst)
                    result = 0;
            }
            if (first != 7)
                goto advance;
            {
                uint32_t inner = *reinterpret_cast<uint32_t *>(eax + 4);
                uint32_t slot = *reinterpret_cast<uint32_t *>(ebx + inner);
                uint32_t expected = *reinterpret_cast<uint32_t *>(
                    inner + edx * 4 + 0x58);
                if (slot != expected)
                    result = 0;
            }
        }
    advance:
        entryOffset += 0x14;
        ebx += 4;
        ++edi;
    } while (ebx < 0x68);
    if (eax == 0 ||
        static_cast<int32_t>(*reinterpret_cast<uint32_t *>(eax + 8)) < 1)
        result = 0;
    return result;
}
    }
}
