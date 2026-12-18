// ---------------------------------------------------------------------------
// clRaceStateGoalHelpers.cpp - Goal-group helpers
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// Evidence: lift/<VA>.c for every function below; race-flow.md §6.7;
//           race-state.md §A2.
//
// 0x006F4760/0x006F5630 manage a 0x14-byte record array held by the result
// object [0x00EAEEB8] (records at +0x14 and +0x258, timer fields at +0x4A8).
// 0x0074B880 sums the per-class coin counters, 0x0069EFC0 records the race
// result, and 0x006B7E80 prepares the start gate for the Goal state.
// ---------------------------------------------------------------------------
#include "mkdx/race/clRaceStateGoal.h"
namespace mkdx {
int32_t g_field_8F90 = 0;       // 0x00EB8F90
int32_t g_field_8FBC = 0;       // 0x00EB8FBC
int32_t g_field_8FC0 = 0;       // 0x00EB8FC0
uint8_t g_field_EAF507 = 0;     // 0x00EAF507
int32_t g_coinCounters[16] = {0}; // 0x00EB90E8
int32_t g_field_9118 = 0;       // 0x00EB9118
int32_t g_field_911C = 0;       // 0x00EB911C
int32_t g_field_9118_end = 0;   // 0x00EB9120
void *g_field_EAFA0C = nullptr; // 0x00EAFA0C
void *g_raceGlobalEC4 = nullptr; // 0x00EAEEC4
void *g_raceGlobalE88 = nullptr; // 0x00EAEE88
void *g_randomSource = nullptr; // 0x009434D0
// @lift 006F4760
// @this none
// @class clRaceStateGoal
// @branches 9
// @indirect 1
void weightedRandomSelect(void *objectArg)
{
    uint8_t *object = static_cast<uint8_t *>(objectArg);
    int32_t *a = reinterpret_cast<int32_t *>(object + 0x14);  // first record
    for (int32_t outer = 0;; outer++) {
        if (a[0] == -1) break;                       // 0x6F4776
        if (outer >= 0x1D) break;                    // 0x6F477E
        int32_t *b = reinterpret_cast<int32_t *>(object + 0x258);
        for (int32_t inner = 0x1D - outer; inner > 0; inner--, b -= 5) {
            if (b[0] == -1) continue;                // 0x6F4790
            if (a[3] >= b[3]) continue;              // 0x6F479B
            for (int k = 0; k < 5; k++) {            // 0x6F47A0..E4
                int32_t t = a[k];
                a[k] = b[k];
                b[k] = t;
            }
        }
        a += 5;                                     // 0x6F47F6
    }
    // 0x6F4805: pick a random record among the entries matching a[3].
    int32_t *first = reinterpret_cast<int32_t *>(object + 0x14);
    int32_t match = first[3];
    int32_t count = 1;
    int32_t *record = reinterpret_cast<int32_t *>(object + 0x34);
    for (int32_t i = 1; i < 0x1E; i++, record += 5) {
        if (record[-3] == -1) continue;              // 0x6F4830
        if (record[0] != match) break;               // 0x6F4836
        count++;
    }
    typedef uint32_t (*RandFn)();
    uint32_t random = reinterpret_cast<RandFn>(g_randomSource)(); // call [0x9434D0]
    int32_t chosen = static_cast<int32_t>(random >> 2) % count;
    int32_t *pick = reinterpret_cast<int32_t *>(object + 0x14 + chosen * 0x14);
    for (int k = 0; k < 5; k++) {
        int32_t t = first[k];
        first[k] = pick[k];
        pick[k] = t;
    }
}
// @lift 006F5630
// @this edi   (the result object [0x00EAEEB8] is inherited in EDI)
// @class clRaceResultTimerView
// @branches 7
// @indirect 0
void goalHelper_006F5630(clTimerTriple *timer, clRaceResultTimerView *result,
                         int32_t gameMode)
{
    int32_t value = timer->value_ms;                 // 0x6F5638
    int32_t totalSeconds = value / 1000;             // 0x6F563A..49
    int32_t ms = value - totalSeconds * 1000;
    int32_t minutes = totalSeconds / 60;             // 0x6F5655..66
    int32_t seconds = totalSeconds - minutes * 60;
    // The original splits and reassembles the value; the result is `value`.
    int32_t rebuilt = (seconds + minutes * 60) * 1000 + ms;
    int32_t lo = result->value_min;                  // +0x4AC
    int32_t hi = result->value_max;                  // +0x4B0
    if (rebuilt > hi) rebuilt = hi;                  // 0x6F569C
    else if (rebuilt < lo) rebuilt = lo;             // 0x6F56A4
    result->value_ms = rebuilt;                      // 0x6F56AA
    result->dirty = 0;                              // 0x6F56B0
    if (gameMode == 0) {
        helper_006F5710(result, g_field_8FA8, g_field_8FAC);
        weightedRandomSelect(result);               // 0x6F56D0
        return;
    }
    if (gameMode == 4 || gameMode == 3 || gameMode == 6 || gameMode == 8) {
        helper_006F60F0(result);                    // 0x6F56F2
    }
    weightedRandomSelect(result);                   // 0x6F56F8
}
// @lift 0074B880
// @this none
// @class clRaceStateGoal
// @branches 2
// @indirect 1
int32_t sumClassCoins()
{
    int32_t total = 0;                              // 0x74B889 ebx
    int32_t *out = &g_field_9118;                    // 0x74B88D esi
    for (int32_t firstSlot = 0; out < &g_field_9118_end; firstSlot++, out++) {
        clRacerList *racerList = g_racerList;
        int32_t value;
        if (racerList != nullptr) {
            void *racer = InvokeThisPtr(racerList, 0x20);    // 0x74B89B slot 8
            int32_t classId = *reinterpret_cast<int32_t *>(
                static_cast<uint8_t *>(racer) + 0x320);
            value = g_coinCounters[firstSlot + classId * 2];
            out[0] = value;
        } else {
            value = out[0];
        }
        total += value;
    }
    return total;
}
// @lift 0069EFC0
// @this esi
// @class clPlayDataPlayerGoalView
// @branches 19
// @indirect 0
// @extra 0x21C0,0x21EC,0x2218,0x2244,0x231C,0x2534,0x25AC (array bases reached through indexed accesses the tool does not match)
void recordPlayerStats(clPlayDataPlayerGoalView *player, int32_t rank)
{
    player->flag_26FF = 0;                           // 0x69EFC4
    int32_t gameMode = g_gameMode;                   // 0x69EFD3
    if (g_debugGateMode == 0) {                      // 0x69EFCB
        if (player->field_BC >= 0) player->counts_231C[player->field_BC]++;
        if (player->field_C0 >= 0) player->counts_231C[player->field_C0]++;
        if (player->field_C4 >= 0) player->counts_231C[player->field_C4]++;
    }
    player->counts_2534[player->field_A4]++;         // 0x69F019
    player->counts_25AC[player->field_A0 + player->field_9C * 4]++; // 0x69F02F

    player->perClass_21C0[gameMode]++;               // 0x69F036
    {
        int32_t value = player->perClass_21C0[gameMode];
        if (value < 0) value = 0;
        else if (value > 0x5F5E0FF) value = 0x5F5E0FF;
        player->perClass_21C0[gameMode] = value;
    }
    player->field_2270++;                           // 0x69F064
    {
        int32_t value = player->field_2270;
        if (value > 0x5F5E0FF) value = 0x5F5E0FF;
        player->field_2274++;                       // 0x69F07C
        player->field_2270 = value;
        int32_t total = player->field_2274;
        if (total > 0x7FFFFFFF) total = 0x7FFFFFFF;
        player->field_2274 = total;
    }
    if (player->flag_26FF != 0) goto checkRank;      // 0x69F0A7
    if (gameMode == 0) helper_0069F170(player, rank); // 0x69F0B2
checkRank:
    if (player->flag_26FF != 0) goto lossPath;       // 0x69F0B7
    if (rank != 1) goto lossCount;                   // 0x69F0C0
    player->perClass_21EC[gameMode]++;               // 0x69F0C5 wins
    {
        int32_t value = player->perClass_21EC[gameMode];
        if (value < 0) value = 0;
        else if (value > 0x3B9AC9FF) value = 0x3B9AC9FF;
        player->perClass_2244[gameMode]++;           // 0x69F0E5 streak
        player->perClass_21EC[gameMode] = value;
        int32_t streak = player->perClass_2244[gameMode];
        if (streak < 0) {
            player->perClass_2244[gameMode] = 0;
            return;                                 // 0x69F108
        }
        if (streak > 0x7FFFFFFF) streak = 0x7FFFFFFF;
        player->perClass_2244[gameMode] = streak;
    }
    return;                                         // 0x69F121
lossPath:
    if (rank == 1) return;                           // 0x69F124
lossCount:
    player->perClass_2218[gameMode]++;               // 0x69F129 losses
    {
        int32_t value = player->perClass_2218[gameMode];
        player->perClass_2244[gameMode] = 0;
        if (value < 0) {
            player->perClass_2218[gameMode] = 0;
            return;                                 // 0x69F150
        }
        if (value > 0x7FFFFFFF) value = 0x7FFFFFFF;
        player->perClass_2218[gameMode] = value;
    }
}
// @lift 006B7E80
// @this esi
// @class clStartGateObject
// @branches 0
// @indirect 2
// @extra 0x4 (float store via wrf32, not matched by the integer access regex)
void initGateTracking(clStartGateObject *gate)
{
    // 0x6B7E8D: the receiver is the embedded subobject at +0x64, the stack
    // argument comes from +0x2D8 / +0x2DC.
    InvokeThisVoidArg(&gate->field_64, 0x14,
                      static_cast<uint32_t>(reinterpret_cast<uintptr_t>(gate->field_2D8)));
    InvokeThisVoidArg(&gate->field_64, 0x14,
                      static_cast<uint32_t>(reinterpret_cast<uintptr_t>(gate->field_2DC)));
    gate->field_04 = 0.0f;                           // 0x6B7EAD
    gate->flag_08 = 1;                              // 0x6B7EB0
    gate->flag_2D2 = 1;                             // 0x6B7EB3
}
// @lift 006A0DC0
// @this none   (ECX carries the mode block &g_gameMode, not a state object)
// @class clRaceStateGoal
// @branches 5
// @indirect 0
// @indirect_jmp 1
uint8_t modeIndexHelper(void *modeBlock)
{
    // Jump table 0x6A0E0C (3 targets) indexed by the byte table 0x6A0E18:
    // selector 0 -> case 0, selectors 3/4/6/8 -> case 1 (return 0),
    // selectors 1/2/5/7 and > 8 -> default.
    static const uint8_t kModeCase[9] = {0, 2, 2, 1, 1, 2, 1, 2, 1}; // 0x006A0E18
    int32_t selector = *reinterpret_cast<int32_t *>(modeBlock);      // 0x6A0DC0
    clPlayDataPlayerGoalView *player =
        reinterpret_cast<clPlayDataPlayerGoalView *>(g_playerData);  // 0x00EAEE5C
    if (selector > 8) goto defaultCase;                              // 0x6A0DC5
    if (kModeCase[selector] == 0) {
        int32_t value = *reinterpret_cast<int32_t *>(
            static_cast<uint8_t *>(modeBlock) + 0x20);               // 0x6A0DD5
        if (value >= 6) return 0;                                    // 0x6A0DDB..0x6A0DF9
        int32_t base = *reinterpret_cast<int32_t *>(
            static_cast<uint8_t *>(modeBlock) + 0x24);
        int32_t base2 = *reinterpret_cast<int32_t *>(
            static_cast<uint8_t *>(modeBlock) + 0x28);
        int32_t offset = (base + value * 20) * 4;
        return player->modeTable[base2 + offset];                    // 0x6A0DF1
    }
    if (kModeCase[selector] == 1) return 0;                          // 0x6A0DF9
defaultCase:
    return player->classTable[selector];                            // 0x6A0DFC..0x6A0E02
}
// @lift 006F7980
// @this esi   (esi = eax at entry)
// @class clRaceStateGoalUi
// @branches 12
// @indirect 1
// @extra 0x70,0x74,0x78,0x7C (float stores via wrf32/rdf32),0x80 (reached only through lea)
// NOTE: the guard `if (field_68 != 0) return 0` makes the kind switch
// unreachable for kinds 1..3; the code is kept as the lift has it.
uint8_t goalHelper_006F7980(void *selfArg, int32_t kind)
{
    clRaceStateGoalUi *ui = static_cast<clRaceStateGoalUi *>(selfArg);
    if (helper_006F7880(ui) == 0) return 0;          // 0x6F7983
    if (ui->field_68 != 0) return 0;                 // 0x6F7990
    // 0x6F799A: three 0x1C-byte registered sub-objects.
    {
        void *mem = operator_new(0x1C);
        ui->field_50 = (mem != nullptr)
                           ? helper_00847830(ui, reinterpret_cast<void *>(0x006F7750), 0, 5)
                           : 0;
    }
    {
        void *mem = operator_new(0x1C);
        ui->field_54 = (mem != nullptr)
                           ? helper_00847830(ui, reinterpret_cast<void *>(0x006F7780), 0, 0xC)
                           : 0;
    }
    {
        void *mem = operator_new(0x1C);
        ui->field_58 = (mem != nullptr)
                           ? helper_00847830(ui, reinterpret_cast<void *>(0x006F77B0), 1, 0xD)
                           : 0;
    }
    switch (kind) {                                 // 0x6F7A0F
    case 1:
        ui->field_48 = ui->field_38;
        ui->field_4C = ui->field_3C;
        helper_006F7C40(ui, 4);
        helper_0068D2A0(ui, ui->field_48, 0, 0, 0);
        helper_0068D2A0(ui, ui->field_4C, 0, 0, 0);
        ui->field_70 = g_raceHudValueI;              // 0x0098C61C
        ui->field_74 = g_raceHudScale;               // 0x00A17C78
        ui->field_78 = g_raceHudValueB;              // 0x00A182C8
        ui->field_7C = g_raceHudValueA;              // 0x00A182C4
        break;
    case 2:
        ui->field_4C = ui->field_40;
        ui->field_48 = ui->field_38;
        helper_0068D2A0(ui, ui->field_48, 0, 0, 0);
        helper_0068D2A0(ui, ui->field_4C, 0, 0, 0);
        if (g_field_8FA8 >= 3 || g_mirrorFlag == 2) {
            // 0x6F7AC1: attach the HUD callback and clear +0x310.
            void *node = *reinterpret_cast<void **>(ui->field_4C + 0x108);
            if (*reinterpret_cast<void **>(node) != nullptr) {
                void *obj = *reinterpret_cast<void **>(node);
                void *vtable = *reinterpret_cast<void **>(obj);
                reinterpret_cast<void (*)(void *, int32_t, void *)>(
                    *reinterpret_cast<void **>(static_cast<uint8_t *>(vtable) + 0x10C))(
                    obj, 0, ui->field_80);
            }
            void *node2 = *reinterpret_cast<void **>(ui->field_4C + 0x108);
            void *obj2 = *reinterpret_cast<void **>(node2);
            if (obj2 != nullptr) *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(obj2) + 0x310) = 0;
        }
        ui->field_70 = g_raceHudScale;               // 0x00A17C78
        ui->field_74 = g_raceHudValueI;              // 0x0098C61C
        ui->field_78 = g_raceHudValueD;              // 0x00A182D0
        ui->field_7C = g_raceHudValueC;              // 0x00A182CC
        break;
    case 3:
        ui->field_4C = ui->field_44;
        ui->field_48 = ui->field_38;
        helper_0068D2A0(ui, ui->field_48, 0, 1, 1);
        helper_0068D2A0(ui, ui->field_4C, 0, 1, 1);
        ui->field_70 = g_raceHudValueF;              // 0x0098BEE8
        ui->field_74 = g_raceHudValueG;              // 0x00992264
        ui->field_78 = g_raceHudValueH;              // 0x00A17DA0
        ui->field_7C = g_raceHudValueE;              // 0x00A182D4
        break;
    default:
        break;
    }
    // 0x6F7B7C
    *reinterpret_cast<uint8_t *>(
        static_cast<uint8_t *>(
            *reinterpret_cast<void **>(ui->field_48 + 0x108)) + 0x18) = 1;
    *reinterpret_cast<uint8_t *>(
        static_cast<uint8_t *>(
            *reinterpret_cast<void **>(ui->field_4C + 0x108)) + 0x18) = 1;
    helper_006F77E0(ui);                             // 0x6F7B98
    return 1;
}
// @lift 006B7EC0
// @this none   (ECX is only a scratch local; the record is the stack argument)
// @class clRaceStateGoal
// @branches 15
// @indirect 2
void checkGoalGates(clStartGateObject *gate, void *finishRecordArg)
{
    clFinishRecordView *record = static_cast<clFinishRecordView *>(finishRecordArg);
    uint8_t seen[4];                                 // overlays the argument home slot
    (void)gate;
restart:
    seen[0] = 0;
    for (int32_t i = 0;; i++) {
        if (i >= 5) return;                         // 0x6B7EDF
        clRacerList *racerList = g_racerList;
        void *racer = InvokeThisPtr(racerList, 0x24); // 0x6B7EF1 slot 9
        if (racer == nullptr && g_gameMode == 0) return; // 0x6B7F03
        int32_t j = 0;
        for (; j < 4; j++) {                        // 0x6B7F10
            if (seen[j] != 0) continue;
            racerList = g_racerList;
            racer = InvokeThisPtr(racerList, 0x1C);  // 0x6B7F23 slot 7
            if (racer == nullptr) continue;
            if (*reinterpret_cast<int32_t *>(
                    static_cast<uint8_t *>(racer) + 0x344) != record->field_1D8) {
                break;                             // 0x6B7F41
            }
        }
        if (j >= 4) continue;
        seen[j] = 1;                               // 0x6B7F48
        if (record->flag_251 != 0) {
            clRacerGoalView *view = static_cast<clRacerGoalView *>(racer);
            if (view->flag_C30 != 0 ||
                RacerBitsTest(view->bitmap, view->modulus, 11)) {
                record->field_208++;               // 0x6B7F79
            }
        }
        if (racer == nullptr) return;               // 0x6B7F7F
        if (record->flag_251 != 0) {
            void *racerHolder = *reinterpret_cast<void **>(g_raceGlobalA40);
            if (*reinterpret_cast<uint8_t *>(
                    static_cast<uint8_t *>(racerHolder) + 0x34A) != 0) {
                record->flag_251 = 0;              // 0x6B7FD7
                goto restart;
            }
            clRacerGoalView *view = static_cast<clRacerGoalView *>(racer);
            if (view->flag_C30 == 0 &&
                !RacerBitsTest(view->bitmap, view->modulus, 11)) {
                continue;                          // 0x6B7FCE
            }
        }
        assignFinishOrder(racer, record);          // 0x6B7FC9
    }
}
// @lift 006B7FF0
// @this none   (the racer arrives in EAX and moves to ESI; EAX is later the status object)
// @class clRacerGoalView
// @branches 5
// @indirect 0
void assignFinishOrder(void *racerArg, clFinishRecordView *record)
{
    clRacerGoalView *racer = static_cast<clRacerGoalView *>(racerArg);
    int32_t rank = 1;
    void *status = racer->status;
    if (status != nullptr) {
        rank = *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(status) + 0x1D4);
    }
    int32_t index = rank - 1;                       // 0x006B8015
    if (racer->flag_348 != 0) return;                // 0x006B8018
    if (index >= record->field_1CC) index--;         // 0x006B8028
    if (record->gateEntry[index] != 0) return;       // 0x006B8033
    helper_00830E90(reinterpret_cast<void *>(0x009DADFC),
                    racer->field_344, 3);           // 0x006B804A
    uint8_t *slot = reinterpret_cast<uint8_t *>(record) + index * 0x38;
    *reinterpret_cast<int32_t *>(slot + 0xB8) = racer->field_38C; // 0x006B8061
    rank = 1;
    status = racer->status;
    if (status != nullptr) {
        rank = *reinterpret_cast<int32_t *>(static_cast<uint8_t *>(status) + 0x1D4);
    }
    *reinterpret_cast<int32_t *>(slot + 0xB4) = rank - 1;         // 0x006B8088
    *reinterpret_cast<int32_t *>(slot + 0xC0) = racer->field_344; // 0x006B8094
    *reinterpret_cast<void **>(slot + 0xC4) = racer;              // 0x006B809F
    *reinterpret_cast<int32_t *>(slot + 0xBC) = racer->field_398; // 0x006B80AC
    uint32_t *src = static_cast<uint32_t *>(helper_007B8780(
        g_field_EC3840, *reinterpret_cast<int32_t *>(slot + 0xB8))); // 0x006B80B2
    uint32_t *dst = reinterpret_cast<uint32_t *>(slot + 0xCC);       // rep movsd, 8 dwords
    for (int i = 0; i < 8; i++) dst[i] = src[i];
    record->gateEntry[index] = 1;                    // 0x006B80C9
}
}
