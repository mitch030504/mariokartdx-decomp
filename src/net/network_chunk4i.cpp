// network_chunk4i - B17-net continuation slice 4c3.
// 0x0060 game-server state init, boot privilege elevation, vector helper.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
#include <cstring>
namespace mkdx {
    namespace net {
extern void logMessage_00464670(const char *format);  // 00464670
extern void assetBootLimit_004681D0(uint32_t session, uint32_t flag, uint32_t mode);  // 004681D0
extern void all_net_auth_state_00461810(uint32_t value);  // 00461810
extern void network__member_00464760(uint32_t object);  // 00464760
extern void *clTaskBase__vtable_init_007B5720(void *object);  // 007B5720
extern void *operator_new(uint32_t size);  // 00830CA0
extern uint32_t update_server_le_installed(uint32_t root);  // 004013E0
extern uint32_t allnet_auth__content_version_online_004014E0(uint32_t root);  // 004014E0
extern uint32_t allnet_auth__content_version_check_00401540(uint32_t root);  // 00401540
extern uint32_t network__helper_004016C0(uint32_t root);  // 004016C0
extern uint32_t network__helper_00401720(uint32_t root);  // 00401720
extern uint32_t network__helper_00401780(uint32_t root);  // 00401780
extern uint32_t network__helper_004017E0(uint32_t root);  // 004017E0
extern void allnet_auth__status_dump_00401BA0(uint32_t root);  // 00401BA0
extern void std_string_dtor(void *string);  // 00404710
extern void *iostream_state_buffer_copy(const char *text, void *stream);  // 004BD630
extern void ios_base__helper_006008B0(void *stream, uint32_t text, uint32_t value);  // 006008B0
extern void allnet_check_page_emit(void *self, uint32_t code);  // 00602190
extern void basic_ostringstream__vtable_init_006041A0(void *stream);  // 006041A0
extern void message_queue_push(void *self, uint32_t message, const char *text,
                               uint32_t code, int32_t extra);  // 00604470
extern void set_field_0x2_00604980(void *stream, uint32_t value);  // 00604980
extern void basic_ios__vtable_init_006049F0(void *stream);  // 006049F0
extern void single_call_004BBA50_00604AD0(void *out, void *in);  // 00604AD0
extern void error_queue_emit(uint32_t code);  // 006095C0
extern uint32_t alias_of_net_state_active_3_8_0071DAD0();  // 0071DAD0
extern void uses_crt_007B5AA0(uint32_t object, void *text);  // 007B5AA0
extern void update_progress_display_007B5BD0(uint32_t object, int32_t value);  // 007B5BD0
extern uint32_t update_progress_bit(uint32_t object);  // 007B5DA0
extern void contents_manager_cmd1_007B5DD0(uint32_t object);  // 007B5DD0
extern void contents_manager_cmd2_007B5E20(uint32_t object);  // 007B5E20
extern void contents_manager_cmd3_007B5E70(uint32_t object);  // 007B5E70
extern uint32_t amcus_update_apply_00802BE0();  // 00802BE0
extern uint32_t update_apply_gate();  // 00802C60
extern uint32_t update_check_predicate(uint32_t object);  // 00803280
extern uint32_t network__helper_00803330();  // 00803330
extern uint32_t helper_clTestModeMenuUpDateCheck_008033D0();  // 008033D0
extern void update_detail_strings_copy();  // 00803A30
// One 0x14-byte error record of the array at NetGameServerState+0x7C.
struct NetErrorRecord {
    uint32_t text;   // +0x0
    uint32_t code;   // +0x4
    uint32_t line;   // +0x8
    uint32_t message;  // +0xC
    uint32_t reason;  // +0x10
};
// @lift 00603830
// @branches 59
// @indirect 9
// @delegatedGlobals 0x00A57ABC
//
// Game-server boot state machine (object in ECX, moved to EBX; the network
// root at [0xEC29FC] is EDI, the player state at [0xEC2A10] is ESI). The
// primary state is self->field_B9C, the boot phase self->field_64, with a
// parallel sub-state self->field_68. It drives the All.Net content-version
// handshake, the server-installed check, the progress/task object at
// +0xB98, and finally the shutdown-privilege elevation + ExitWindowsEx.
// SEH frame (fs:[0], filter 0x0090C41C) and the /GS cookie are elided.
// The stringstream formatting block is reproduced as its exact call
// sequence with the stream buffers named, not re-derived.
void serverStateMachine_00603830(NetGameServerState *self)
{
    NetNetworkRoot *const root = reinterpret_cast<NetNetworkRoot *>(uintptr_t(g_networkRoot));
    NetGameServerState *const server =
        reinterpret_cast<NetGameServerState *>(uintptr_t(g_serverState));
    const bool rootLive = g_networkRoot != 0;

    if ((self->field_60 == 3 && self->field_64 == 1) || (!rootLive && self->field_64 == 1)) {
        self->field_64 = 3;
        self->field_68 = 1;
        self->field_B9C = 1;
        self->field_70 = 0;
    } else if (rootLive) {
        switch (self->field_B9C) {
        case 2: {
            if (update_progress_bit(self->field_B98) != 0 &&
                helper_clTestModeMenuUpDateCheck_008033D0() != 0)
                self->field_BB4 += 1;
            if (self->field_BB4 < 0x3C || update_apply_gate() == 0)
                break;
            // Log block: two ostringstreams at [esp+0x2C] and [esp+0xC4];
            // version words take the root in EDI. Call order from the lift.
            const uint32_t version0 = (uint16_t)network__helper_004016C0(g_networkRoot);
            const uint32_t version1 = (uint16_t)network__helper_00401720(g_networkRoot);
            const uint32_t version2 = (uint16_t)network__helper_00401780(g_networkRoot);
            const uint32_t version3 = (uint16_t)network__helper_004017E0(g_networkRoot);
            uint32_t streamA[0x100] = {};
            uint32_t streamB[0x100] = {};
            set_field_0x2_00604980(&streamA[0], version0);
            set_field_0x2_00604980(&streamA[1], version1);
            set_field_0x2_00604980(&streamB[0], version2);
            set_field_0x2_00604980(&streamB[1], version3);
            basic_ios__vtable_init_006049F0(&streamA[0]);
            basic_ios__vtable_init_006049F0(&streamB[0]);
            ios_base__helper_006008B0(&streamA[0], 0, 0);
            iostream_state_buffer_copy(g_text_9B2398, &streamA[0]);
            single_call_004BBA50_00604AD0(&streamA[0], &streamB[0]);
            std_string_dtor(&streamA[0]);
            std_string_dtor(&streamB[0]);
            uses_crt_007B5AA0(self->field_B98, &streamA[0]);

            // fcomp [root+0xC] against the double threshold; parity -> state 5.
            const bool unordered = root->field_0C != root->field_0C ||
                                   g_timeThreshold != g_timeThreshold;
            if (unordered) {
                self->field_B9C = 5;
                server->field_16C = 1;
                server->field_165 = 1;
                server->field_1A2 = 0;
                self->field_BA8 = 1;
            } else {
                self->field_B9C = 3;
            }
            basic_ostringstream__vtable_init_006041A0(&streamB[0]);
            basic_ostringstream__vtable_init_006041A0(&streamA[0]);
            break;
        }
        case 3: {
            self->field_BB0 += 1;
            contents_manager_cmd3_007B5E70(self->field_B98);
            if (!(root->field_0C < (float)g_timeThreshold))
                server->field_1A2 = 0;
            // fldz; fcom [root+0x10]; keep the larger, then __ftol2
            const float span = (0.0f > root->field_10) ? 0.0f : root->field_10;
            update_progress_display_007B5BD0(self->field_B98, __ftol2(span));
            if (root->field_0C < (float)g_timeThreshold)
                break;
            self->field_B9C = 5;
            server->field_16C = 1;
            server->field_165 = 1;
            server->field_1A2 = 0;
            self->field_BA8 = 1;
            break;
        }
        case 5: {
            contents_manager_cmd1_007B5DD0(self->field_B98);
            NetVtableHolder *const holder = reinterpret_cast<NetVtableHolder *>(
                uintptr_t(*reinterpret_cast<uint32_t *>(uintptr_t(g_eventObject))));
            typedef uint32_t (*EventSlotFn)(NetVtableHolder *);
            const uint32_t result =
                reinterpret_cast<EventSlotFn>(holder->vtable_00[3])(holder);
            if (result == 0)
                break;
            self->field_B9C = 6;
            server->field_165 = 0;
            break;
        }
        case 6:
            contents_manager_cmd2_007B5E20(self->field_B98);
            self->field_B9C = 8;
            break;
        case 8:
            self->field_B9C = 9;
            break;
        case 9: {
            self->field_BA0 += 1;
            if (self->field_BA0 < 0x708)
                break;
            // shutdown privilege elevation
            uint32_t token = 0;
            uint32_t luid[2] = {};
            uint8_t tokenState[0x30] = {};
            const uint32_t process = g_getCurrentProcess();
            g_openProcessToken(process, 0x28, &token);
            g_closeHandle(process);
            g_lookupPrivilegeValueW(nullptr, reinterpret_cast<const wchar_t *>(g_text_9B5A50),
                                   luid);
            // TOKEN_PRIVILEGES built on the stack: count 1, attributes 2.
            g_adjustTokenPrivileges(&tokenState[0], 0, &tokenState[0], 0x10, nullptr,
                                    nullptr);
            g_closeHandle(token);
            if (g_exitWindowsEx(6, 0) == 0)
                self->field_BA0 = 0;
            break;
        }
        default:
            break;
        }

        if (self->field_B9C <= 1) {
            const uint32_t phase = self->field_64;
            if (phase == 2) {
                // The lift has no null check on g_authContext.
                if (reinterpret_cast<NetAuthContext *>(uintptr_t(g_authContext))->field_35 == 0) {
                    message_queue_push(self, 0x1EE, g_text_9B5A3C, 0x3E, -1);
                    return;
                }
                if (g_serverObject != 0 &&
                    reinterpret_cast<NetServerChild *>(uintptr_t(
                        *reinterpret_cast<uint32_t *>(uintptr_t(g_serverObject))))
                            ->field_CDC != 0) {
                    message_queue_push(self, 0x1EE, g_text_9B5A3C, 0x3E, -1);
                    return;
                }
                if (amcus_update_apply_00802BE0() == 0)
                    goto tailLow;
                if (update_server_le_installed(g_networkRoot) != 0 ||
                    self->field_BC5 != 0) {
                    self->field_BC5 = 1;
                    message_queue_push(self, 0x1EE, g_text_9B59D0, 0x49, -1);
                    return;
                }
                self->field_BB8 += 1;
                if (self->field_BB8 <= 0x3C || update_apply_gate() == 0)
                    goto tailLow;
                if (root->field_0C != root->field_0C ||
                    g_timeThreshold != g_timeThreshold) {
                    message_queue_push(self, 0x1EE, g_text_9B5A10, 0x48, -1);
                } else {
                    message_queue_push(self, 0x1EE, g_text_9B59E4, 0x46, -1);
                }
                self->field_B9C = 2;
                self->field_BB4 = 0;
                return;
            }
            if (phase == 3) {
                if (self->field_BC4 != 0)
                    message_queue_push(self, 0x1EE, g_text_9B59A4, 0x45, -1);
                else
                    message_queue_push(self, 0x1EE, g_text_9B599C, 0x3F, -0x10000);
                return;
            }
            if (phase == 1) {
                if (self->field_BC4 != 0) {
                    self->field_64 = 3;
                    self->field_68 = 1;
                    self->field_70 = 0;
                    self->field_B9C = 1;
                }
                if (reinterpret_cast<NetAuthContext *>(uintptr_t(g_authContext))->field_35 != 0 &&
                    g_serverObject != 0 &&
                    reinterpret_cast<NetServerChild *>(uintptr_t(
                        *reinterpret_cast<uint32_t *>(uintptr_t(g_serverObject))))
                            ->field_CDC != 0) {
                    goto phaseSet2;
                }
                if (self->field_B9C == 0) {
                    self->field_BAC = 0;
                    const bool active = alias_of_net_state_active_3_8_0071DAD0() != 0 ||
                                        allnet_auth__content_version_online_004014E0(
                                            g_networkRoot) == 1;
                    self->field_BC4 = active ? 1 : 0;
                    self->field_BC5 = 0;
                    self->field_B9C = 1;
                    goto tailLow;
                }
                if (allnet_auth__content_version_check_00401540(g_networkRoot) == 0) {
                    // EDI = [g_objectList] is passed in a register.
                    error_queue_emit(0x24);
                    self->field_64 = 3;
                    self->field_68 = 1;
                    self->field_70 = 0;
                }
                if (update_check_predicate(g_playerState) == 1) {
                    update_detail_strings_copy();
                    const int64_t now = g_time64(nullptr);
                    server->field_38 = (uint32_t)now;
                    server->field_3C = (uint32_t)((uint64_t)now >> 32);
                    if (update_server_le_installed(g_networkRoot) != 0) {
                        self->field_68 = 1;
                        self->field_70 = 0;
                    } else {
                        if (server->field_04 == 0) {
                            server->field_04 = 6;
                            server->field_5E = 0;
                        }
                        self->field_70 = 0;
                    }
                    goto phaseSet2;
                }
                if (network__helper_00803330() != 1) {
                    self->field_BD8 += 1;
                    if (self->field_BD8 > 0x1C20) {
                        allnet_auth__status_dump_00401BA0(g_networkRoot);
                        goto tailLow;
                    }
                }
                server->field_54 = 0x1C21;
                error_queue_emit(self->field_BD8 > 0x1C20 ? 0x32 : 0x31);
                self->field_64 = 3;
                self->field_68 = 1;
                self->field_70 = 0;
                return;
            }
        phaseSet2:
            self->field_64 = 2;
        }

    tailLow:
        if (self->field_B9C >= 2 && helper_clTestModeMenuUpDateCheck_008033D0() != 0) {
            if (root->field_0C != root->field_0C ||
                g_timeThreshold != g_timeThreshold) {
                message_queue_push(self, 0x1EE, g_text_9B5A10, 0x48, -1);
            } else {
                message_queue_push(self, 0x1EE, g_text_9B59E4, 0x46, -1);
            }
        }
        if (self->field_B9C <= 1)
            allnet_check_page_emit(self, 0x13);
        return;
    }

    // --- error record block (L_006040A7) ------------------------------------
    self->field_A7C += 1;
    NetErrorRecord *const record = reinterpret_cast<NetErrorRecord *>(
        reinterpret_cast<uint8_t *>(self) + 0x7C + self->field_A7C * 0x14);
    if (self->field_BC4 != 0) {
        record->line = 0x1F4;
        record->message = 0x1EE;
        record->text = 0x009B59A4;
        record->code = 0x45;
        record->reason = 0xFFFFFFFFu;
    } else {
        record->line = 0x1F4;
        record->message = 0x1EE;
        record->text = 0x009B599C;
        record->code = 0x3F;
        record->reason = 0xFFFF0000u;
    }

}
// @lift 00601EC0
// @this edi
// @class NetGameServerState
// @branches 9
// @indirect 0
// @delegatedGlobals 0x00A57ABC
// @extra 0x4, 0x172, 0x190, 0x1AC, 0x1B0, 0x1BC, 0x1C0, 0xBA9
//
// Game-server state initialiser (GameServerCheckReset side, no stack args).
// Clears the 0x34-byte block at +0x3C and the 0xA00-byte block at +0x7C,
// allocates and links a 0x1C-byte event node (kind 0x1E, handler 0x00604920)
// into the queue at [[g_manager]+4], seeds the +0xAD4 counters from
// [[g_serverState+0x190]+0x34], allocates a 0x110-byte task object, and
// resets the request/session handshake.
// SEH frame (fs:[0] at [ebp-0xC], filter 0x009157DB) and the /GS cookie from
// 0x00A57ABC are compiler scaffolding and are elided.
void initGameServerState_00601EC0(NetGameServerState *self)
{
    std::memset(reinterpret_cast<uint8_t *>(self) + 0x3C, 0, 0x34);
    self->field_70 = 0;
    self->field_74 = 0;
    self->field_78 = 0;
    std::memset(reinterpret_cast<uint8_t *>(self) + 0x7C, 0, 0xA00);
    self->field_A7C = 0xFFFFFFFFu;

    uint32_t nodeAddress = reinterpret_cast<uint32_t>(uintptr_t(operator_new(0x1C)));
    if (nodeAddress != 0) {
        NetEventNode *const node = reinterpret_cast<NetEventNode *>(uintptr_t(nodeAddress));
        node->field_00 = 0x1E;
        node->field_04 = 0;
        node->field_08 = 0;
        node->field_0C = 0;
        node->field_10 = reinterpret_cast<uint32_t>(uintptr_t(self));
        node->field_14 = 0x00604920;
        node->field_18 = 0;
        if (g_manager != 0) {
            NetEventQueue *const queue = reinterpret_cast<NetEventQueue *>(uintptr_t(
                reinterpret_cast<NetManager *>(uintptr_t(g_manager))->field_04));
            if (queue->field_F00 == 0)
                queue->field_F00 = nodeAddress;
            if (queue->field_F04 != 0) {
                reinterpret_cast<NetEventNode *>(uintptr_t(queue->field_F04))->field_0C =
                    nodeAddress;
                node->field_08 = queue->field_F04;
            }
            queue->field_F04 = nodeAddress;
        }
    } else {
        nodeAddress = 0;
    }
    self->field_A80 = nodeAddress;

    self->field_BC5 = 0;
    self->field_A8C = 0;
    self->field_A84 = 0;

    NetGameServerState *const state =
        reinterpret_cast<NetGameServerState *>(uintptr_t(g_serverState));
    NetStateVector *const vector = reinterpret_cast<NetStateVector *>(uintptr_t(state->field_190));
    NetStateHeader *const header = reinterpret_cast<NetStateHeader *>(uintptr_t(vector->field_34));
    self->field_AD4 = header->field_19;
    self->field_AD8 = header->field_1A;
    self->field_ADC = header->field_1B;
    self->field_AE0 = header->field_1C;
    state->field_172 = 0;

    self->field_BD8 = 0;
    self->field_B94 = 0;

    void *task = operator_new(0x110);
    task = (task != nullptr) ? clTaskBase__vtable_init_007B5720(task) : nullptr;
    self->field_B98 = reinterpret_cast<uint32_t>(uintptr_t(task));

    self->field_B9C = 0;
    self->field_BA8 = 0;  // mov word ptr [+0xBA8], 0x100
    self->field_BA9 = 1;
    self->field_BA0 = 0;
    self->field_BA4 = 0;
    self->field_BAC = 0;
    self->field_BB0 = 0;
    self->field_BB4 = 0;
    self->field_BB8 = 0;

    if (g_netRequest != 0)
        all_net_auth_state_00461810(0);
    // The lift dereferences [g_netRequest+0x2C] with no null guard.
    const NetRequestObject *const request =
        reinterpret_cast<NetRequestObject *>(uintptr_t(g_netRequest));
    uint8_t flag = (int32_t)request->field_2C < 3 ? 0 : 1;

    if (g_netSession != 0) {
        assetBootLimit_004681D0(g_netSession, flag, 0);
        if (g_netSession != 0) {
            NetSessionObject *const session =
                reinterpret_cast<NetSessionObject *>(uintptr_t(g_netSession));
            session->field_00 = 0;
            network__member_00464760(g_netSession);
            logMessage_00464670(g_logError);
            state->field_1C0 = 3;
            state->field_1AC = 0;
            state->field_1B0 = 0;
            state->field_1BC = 0;
        }
    }
    self->field_BD4 = 0;
}
extern void sub_3_component_vector_subtract_00410140(float *dst, const float *rhs);  // 00410140
extern void car_act_helper_0065EFD0(void *object, uint32_t flag);  // 0065EFD0
namespace {

// x87 006220C7..00622130, annotated by push order. The stack rotates after
// every pop, so the pairing is LIKELY:
//   delta = gain - listenerDistance;
//   if (delta == 0) volume = 0;
//   else { volume = gain / referenceGain; clamp to [0,1] with fcom 1.0
//          and fucompp 0.0; }
// The divisor is LIKELY the reference gain: it is the only float pushed in
// both arms before the fdivrp.
float attenuateGain(float &gain, float listenerDistance, float referenceGain)
{
    const float delta = gain - listenerDistance;
    float volume = 0.0f;
    if (delta != 0.0f) {
        volume = gain / referenceGain;
        if (volume > 1.0f)
            volume = 1.0f;
        if (!(volume > 0.0f))
            volume = 0.0f;
    }
    gain = volume;
    return volume;
}

}  // namespace
// @lift 00621FF0
// @branches 12
// @indirect 2
//
// Proximity mix update (ret 4). The owner object arrives in EAX: four entry
// pairs at +0x98 (two object pointers each) and the gain written back at
// +0xB8. [ebp+8] is the listener distance. For each live pair both objects'
// vtable slot 30 is asked whether it is active, the squared distance of their
// +0x354 positions is computed through 0x00410140, and the attenuation is
// updated against the radius/reference gain of the audio object at 0xEAED9C.
// The two indirect calls are the vtable slot reads.
void updateProximityMix_00621FF0(NetProximityOwner *owner, float listenerDistance)
{
    const NetAudioObject *const audio =
        reinterpret_cast<NetAudioObject *>(uintptr_t(g_audioObject));
    const float radiusSquared = audio->field_29C;
    const float referenceGain = audio->field_2A0;
    float *const gainOut = &owner->field_B8;

    for (int i = 0; i < 4; ++i) {
        NetProximityEntry *const entry = &owner->entries_98[i];
        if (entry->field_00 == nullptr || entry->field_04 == nullptr)
            continue;
        typedef uint32_t (*VslotFn)(void *);
        NetMixObject *const a = entry->field_00;
        NetMixObject *const b = entry->field_04;
        if (!reinterpret_cast<VslotFn>(a->vtable_00[30])(a)) {
            if (!reinterpret_cast<VslotFn>(b->vtable_00[30])(b))
                continue;
        }

        float delta[3];
        // ECX = b->field_354, EAX = &delta.
        sub_3_component_vector_subtract_00410140(delta, a->field_354);
        const float distanceSquared =
            delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];

        float volume;
        if (distanceSquared < radiusSquared) {
            const int32_t levelDelta = (int32_t)a->field_328 - (int32_t)b->field_328;
            const int32_t magnitude = levelDelta < 0 ? -levelDelta : levelDelta;
            if (magnitude < 0x1E) {
                *gainOut = referenceGain;
                volume = 0.0f;
            } else {
                volume = attenuateGain(*gainOut, listenerDistance, referenceGain);
            }
        } else {
            volume = attenuateGain(*gainOut, listenerDistance, referenceGain);
        }
        *gainOut = volume;
        // fucompp against 0: unordered or <= 0 selects the "1" notification.
        const uint32_t notify = (volume > 0.0f) ? 0 : 1;
        car_act_helper_0065EFD0(entry->field_00, notify);
        car_act_helper_0065EFD0(entry->field_04, notify);
    }
}
    }
}
