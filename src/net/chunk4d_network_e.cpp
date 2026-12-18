// chunk4d_network_e - 007BDD30, the sequence state dispatcher.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// The two dispatch tables live in the PE image and are not reproduced here.
// g_stateDispatchBytes_7BE3F0 is indexed by (state - 2) and yields a selector;
// g_stateDispatchTable_7BE364 is the selector -> handler jump table. The
// handler enum below numbers the unique targets in the order the lift lists
// them (ascending address); the real selector values are not established.
enum StateHandler : uint32_t {
    k7BDD6B = 0, k7BDD77, k7BDD83, k7BDD8F, k7BDDCE, k7BDDDA, k7BDE53, k7BDE5F,
    k7BDE6B, k7BDEA4, k7BDF1F, k7BDF38, k7BDF51, k7BDFD2, k7BDFF3, k7BDFFF,
    k7BE00B, k7BE017, k7BE023, k7BE03C, k7BE070, k7BE07C, k7BE0B7, k7BE0CC,
    k7BE0E1, k7BE0FA, k7BE106, k7BE1B1, k7BE1F7, k7BE214, k7BE2ED, k7BE2F9,
    k7BE324, k7BE341, k7BE34D, k7BE359,
};
// ---------------------------------------------------------------------------
// @lift 007BDD30
// @branches 93
// @indirect 0
// ---------------------------------------------------------------------------
// sequence_state_dispatch: returns the next sequence state id for the current
// mode. The object arrives in EAX (not ECX; `mov esi, eax`), its mode word is
// +0x3C. state-2 is range-checked against 0x40, mapped through the byte table
// at 0x7BE3F0 and dispatched through the jump table at 0x7BE364. Each handler
// below is one entry of that table; several entries fall through into the
// return of a neighbouring handler, which is kept as a goto.
int32_t sequence_state_dispatch(SequenceState *self)
{
    (void)self;
    uint32_t state = g_EAEE58 ? g_EAEE58->mode_3C : 0xFFFFFFFFu;
    state -= 2;
    if (state > 0x40)
        return -1;

    uint32_t handler = g_stateDispatchBytes_7BE3F0[state];
    uint32_t target = g_stateDispatchTable_7BE364[handler]; // real jump target
    (void)target;
    switch (handler) {
    case k7BDD6B: return 3;                                        // 0x7BDD6B
    case k7BDD77: return 4;                                        // 0x7BDD77
    case k7BDD83: return 0x16;                                     // 0x7BDD83
    case k7BDD8F:                                                 // 0x7BDD8F
        if (g_EB90A9 != 0)
            return 0x11;
        if (g_EB8F98 == 0xFFFFFFFFu)
            return 0x10;
        if (g_EB90A8 != 0) {
            g_EB8F9C = 0;
            g_EB8FDC = 0;
        }
        return 0x14;                                              // falls to 0x7BDDCE
    case k7BDDCE: return 0x14;                                     // 0x7BDDCE
    case k7BDDDA: {                                               // 0x7BDDDA
        uint32_t count = 0;
        uint8_t *p = (uint8_t *)(g_sceneManager + 0x672);
        for (int i = 0; i < 5; ++i, p += 0x0C) {
            if (p[-2]) ++count;
            if (p[0]) ++count;
            if (p[2]) ++count;
            if (p[4]) ++count;
            if (p[6]) ++count;
            if (p[8]) ++count;
        }
        if (g_EAF498 == 0)
            return 0x13;
        if (single_call_008F1B90_0084E0B0(0x24) != 0)
            return 0x13;
        return 0x13 + (count <= 1 ? 1 : 0);                        // 0x7BDE49
    }
    case k7BDE53: return 0x0F;                                     // 0x7BDE53
    case k7BDE5F: return 0x19;                                     // 0x7BDE5F
    case k7BDE6B:                                                 // 0x7BDE6B
        if ((int32_t)network_sync_state_query() > 1)
            goto dea4;
        if (g_EAEE58->flag_60 == 0) {
            uint32_t v = network_sync_state_query();               // 0x7BDE87
            uint32_t ge = (int32_t)v >= 2 ? 1u : 0u;
            return 0x15 + ((ge - 1) & 0xE);                        // 0x15 or 0x23
        }
        goto de7b;
    dea4:                                                         // 0x7BDEA4
        if (g_EAEE58->flag_60 != 0)
            goto de7b;
        if (network_sync_state_query() == 2)
            goto dec7;
        if ((int32_t)network_sync_state_query() <= 0)
            goto debb;
        if ((int32_t)network_sync_state_query() <= 4)
            goto ded9;
    debb:                                                         // 0x7BDEBB
        return 0x15;
    dec7:                                                         // 0x7BDEC7
        if (network__helper_007EA020() && g_EB90A8 == 0)
            goto debb;
    ded9:                                                         // 0x7BDED9
        g_EB8FA8 = 1;
        g_EB8F88 = (g_EAD0D0 == 1 ? 2u : 0u) + 4;
        if (g_EB90A8 == 0)
            return 0x19;
        if (race_flag_gate_007BF6F0())
            return 0x12;
        return 0x19;
    de7b:                                                         // 0x7BDE7B
        return race_mode_router_007BE440();
    case k7BDF1F: {                                               // 0x7BDF1F
        uint32_t v = g_EB8F88 - 4;
        uint32_t n = v != 0 ? 0xFFFFFFFFu : 0u;                     // neg/sbb
        return (n & 0xFFFFFFEEu) + 0x42;                           // 0x42 or 0x30
    }
    case k7BDF38: {                                               // 0x7BDF38
        uint32_t v = helper_clCharacterSelectScene_007BDD10() - 0x25;
        uint32_t n = v != 0 ? 0xFFFFFFFFu : 0u;
        return (n & 0xFFFFFFEFu) + 0x39;                           // 0x39 or 0x28
    }
    case k7BDF51:                                                 // 0x7BDF51
        if ((int32_t)network_sync_state_query() >= 2)
            goto dfaf;
        if (g_EB8F88 == 0)
            return 0x16;
        if (g_EB8F88 != 1)
            return 0xFFFFFFFFu;
        {
            uint32_t obj = *(uint32_t *)g_EAEEC4;
            uint32_t *p = (uint32_t *)(obj + 4);
            uint32_t n = 0;
            uint32_t nonzero = (*(uint32_t *)(obj + 0x1BC) != 0);
            while (!nonzero && *p == 0 && n < 0x32) { ++n; ++p; } // 0x7BDF86
            if (n < 0x32)
                return 0x1F;                                      // 0x7BDFA3
            return 0x1D;                                          // 0x7BDF97
        }
    dfaf:                                                         // 0x7BDFAF
        g_EB8FA8 = 1;
        if (g_EB8F88 != 8)
            return 0x19;
        return 0x1B;
    case k7BDFD2:                                                 // 0x7BDFD2
        if (g_sceneManager->field_D8 != 0)
            return 0x1F;
        if (g_sceneManager->field_D4 != 0)
            return 0x1F;
        return 0x1E;
    case k7BDFF3: return 0x3C;                                     // 0x7BDFF3
    case k7BDFFF: return 0x24;                                     // 0x7BDFFF
    case k7BE00B: return 0x21;                                     // 0x7BE00B
    case k7BE017: return 0x17;                                     // 0x7BE017
    case k7BE023: {                                               // 0x7BE023
        uint32_t sub = g_EAEE58->field_14;                         // esi = [esi+0x14]
        (void)sub;
        uint32_t v = clScene__elapsed_frames();
        uint32_t n = v != 0 ? 0xFFFFFFFFu : 0u;
        return (n & 0xFFFFFFF3u) + 0x25;                           // 0x25 or 0x18
    }
    case k7BE03C:                                                 // 0x7BE03C
        if (g_EB8F8C == 2) {
            if (g_EB8FA8 >= 3)
                return 0x25;
            g_EB8FA8 += 3;
            return 0x25;
        }
        if (g_EB8FA8 >= 3)
            g_EB8FA8 -= 3;
        return 0x25;                                              // 0x7BE070
    case k7BE070: return 0x25;                                     // 0x7BE070
    case k7BE07C:                                                 // 0x7BE07C
        if (g_EC2A34 != 0) {
            nus3_sound_object_004B7D00(0, 0x3E80);
            if (g_EC2A34 != 0)
                nus3_sound_object_004B7D00(1, 0x3E80);
        }
        return 0x28;                                              // 0x7BE0AB
    case k7BE0B7:                                                 // 0x7BE0B7
        if (helper_clSequenceRace_007BE580())
            return 0x3F;
        if (helper_clSequenceRace_007BE5C0())
            return 0x40;
        {
            uint32_t v = (uint8_t)helper_clSequenceRace_007BE4F0();
            uint32_t n = v != 0 ? 0xFFFFFFFFu : 0u;
            return (n & 0x14u) + 0x2D;                             // 0x2D or 0x41
        }
    case k7BE0CC: return 0x2D;                                     // 0x7BE0FA
    case k7BE0E1: return 0x2D;
    case k7BE0FA: return 0x2D;
    case k7BE106: {                                               // 0x7BE106
        if (g_EAEE58->flag_C4 != 0)
            return 0x2E;
        g_sceneManager->field_E4 += g_EB8FCC;
        uint32_t v = g_sceneManager->field_E4;
        if (v > 0x3B9AC9FFu)
            v = 0x3B9AC9FFu;
        else if ((int32_t)v < 0)
            v = 0;
        g_sceneManager->field_E4 = v;
        uint32_t pendingObject = g_EAEEB8;
        race_flow_update_006F6CE0(pendingObject, g_EB8F88); // 0x7BE15B
        if (*(uint32_t *)(pendingObject + 0x14) != 0xFFFFFFFFu)
            return 0x2F;
        {
            uint32_t q = network_sync_state_query();
            uint32_t n = (q - 1) != 0 ? 0xFFFFFFFFu : 0u;
            return (n & 3u) + 0x30;                                // 0x30 or 0x33
        }
    }
    case k7BE1B1: {                                               // 0x7BE1B1
        uint32_t *p = (uint32_t *)g_EAEEB8;
        uint32_t a = p[6], b = p[5], c = p[7], d = p[8], e = p[9];
        (void)a; (void)b; (void)c; (void)d; (void)e;
        if (p[5] != 0xFFFFFFFFu)
            return 0x2F;
        uint32_t q = network_sync_state_query();
        uint32_t le = (int32_t)q <= 1 ? 1u : 0u;
        return ((le - 1) & 3u) + 0x30;                             // 0x30 or 0x33
    }
    case k7BE1F7: {                                               // 0x7BE1F7
        uint32_t q = network_sync_state_query();
        uint32_t le = (int32_t)q <= 1 ? 1u : 0u;
        return ((le - 1) & 3u) + 0x30;                             // 0x30 or 0x33
    }
    case k7BE214: {                                               // 0x7BE214
        if (g_EAEE58->flag_60 != 0) {
            uint32_t q = network_sync_state_query();
            uint32_t lt = (int32_t)q < 2 ? 1u : 0u;
            return ((lt - 1) & 0x25u) + 0x0F;                      // 0x0F or 0x34
        }
        helper_clContinueScene_0074AE40();                          // 0x7BE237
        g_EB8FBC = 0;
        uint8_t ready = 0;                                        // [esp+0x13]
        uint8_t flag;
        if (alias_of_net_state_active_3_8_0071DAD0()) {
            flag = 1;
        } else {
            flag = get_field_0046C330(g_sceneManager);
            uint32_t mode = g_EB8F88;
            if (mode == 4 || mode == 8 || mode == 3) {
                flag = 1;
                if (continue_available_007BEAB0()) {
                    if (!get_field_0046C330(g_sceneManager)) {
                        ready = flag;
                    }
                }
            }
        }
        if (g_EC29C8->byte_35 != 0) {
            if (g_amidInfo != 0 && *(uint8_t *)(*(uint32_t *)g_amidInfo + 0xCDC) != 0)
                goto afterReady;
        }
        if (amcus_instances_ready_00802B60()) {
            if (amcus_update_gate_00802B80())
                flag = 1;
        }
    afterReady:                                                   // 0x7BE2C8
        if (ready != 0)
            return 0x3D;
        return 0x36 + (flag != 0 ? 2 : 0);                         // 0x36 or 0x38
    }
    case k7BE2ED: return 5;                                        // 0x7BE2ED
    case k7BE2F9:                                                 // 0x7BE2F9
        if (helper_clCharacterSelectScene_007BDD10() == 0x30)
            return 0x0F;
        {
            uint32_t q = network_sync_state_query();
            uint32_t lt = (int32_t)q < 2 ? 1u : 0u;
            return ((lt - 1) & 0x23u) + 0x0F;                      // 0x0F or 0x32
        }
    case k7BE324: {                                               // 0x7BE324
        uint32_t q = network_sync_state_query();
        uint32_t lt = (int32_t)q < 2 ? 1u : 0u;
        return ((lt - 1) & 0x23u) + 0x0F;                          // 0x0F or 0x32
    }
    case k7BE341: return 0x38;                                     // 0x7BE341
    case k7BE34D: return 0x30;                                     // 0x7BE34D
    case k7BE359:
    default:      return -1;                                      // 0x7BE359
    }
}
    }
}
