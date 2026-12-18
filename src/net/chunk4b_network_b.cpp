// chunk4b_network_b - B17-net continuation, second pass over chunk 4.
// Functions: 0074E9A0, 007F3760, 00802D50.
#include "mkdx/net/chunk4b_network.h"
#include <string.h>
namespace mkdx {
    namespace net {
// --- external call targets used in this file ------------------------------
void network__helper_0074EC00(SortRecord **mid, SortRecord *begin,
                              SortRecord *end);                     // 0x0074EC00
void mem_copy_0074EF80(SortRecord *begin, SortRecord *end);         // 0x0074EF80 (end in eax)
void mem_copy_0074F080(SortRecord *begin, SortRecord *end);         // 0x0074F080 (end in eax)
void network__helper_0074F120(SortRecord *begin, SortRecord *end);  // 0x0074F120
int32_t alias_of_lazy_singleton_getter_00430100(uint32_t index);    // 0x00430100
int32_t network_sync_state_query();                                  // 0x0071D870
void uses_crt_00854810(GuestTimeFields *out, GuestTimeFields *in,
                       uint32_t flags);                             // 0x00854810
void clock_time_normalize();                                        // 0x00854600
int32_t amcus_update_gate_00802B80();                                // 0x00802B80
int32_t set_field_0x50_00802D20(NetUpdateObject *self);             // 0x00802D20
// Record count of a 0x30-byte-stride range: the lift's signed division by
// 0x30 through the 0x2AAAAAAB multiply.
static inline int32_t recordSpan(const SortRecord *begin, const SortRecord *end)
{
    return (int32_t)((uintptr_t)end - (uintptr_t)begin) / 0x30;
}
// @lift 0074E9A0
// @branches 8
// @indirect 0
//
// Recursive range-sort driver over 0x30-byte records. A "budget" argument
// shrinks to three quarters on every recursion; 0x0074EC00 picks the split
// point, the smaller side is sorted recursively and the loop continues on the
// range that is still larger than 0x20 records. When the budget runs out, two
// bulk helpers finish the range; when the range is small, one compare-swap
// pass does. The second local is read before it is ever written (the lift
// shows no store to [ebp-8]); reproduced as is instead of inventing a value.
void network__helper_0074E9A0(SortRecord *begin, SortRecord *end, int32_t budget)
{
    SortRecord *other;  // uninitialised in the lift: read before written
    int32_t count = recordSpan(begin, end);
    if (count <= 0x20)
        goto small;
    for (;;) {
        if (budget <= 0)
            goto overBudget;
        SortRecord *mid;
        network__helper_0074EC00(&mid, begin, end);
        budget = budget / 2 + (budget / 2) / 2;
        int32_t rightCount = recordSpan(other, end);
        int32_t leftCount = recordSpan(begin, mid);
        int32_t pivotCount = rightCount;
        if (leftCount < pivotCount) {
            network__helper_0074E9A0(begin, mid, budget);
            begin = other;
        } else {
            network__helper_0074E9A0(other, end, budget);
            end = mid;
        }
        count = recordSpan(begin, end);
        if (count <= 0x20)
            goto small;
    }
overBudget:
    if (count <= 0x20)
        goto small;
    count = recordSpan(begin, end);
    if (count > 1)
        mem_copy_0074EF80(begin, end);
    mem_copy_0074F080(begin, end);
    return;
small:
    if (count > 1 && begin != end)
        network__helper_0074F120(begin, end);
}
// @lift 007F3760
// @this edi
// @class NetMenuState
// @branches 29
// @indirect 0
//
// Menu state selection by name. The caller's string is compared with the 28
// fixed state names at 0xA77C38; the index of the match minus six selects a
// state through the PE byte table at 0x7F3900 and the four-entry target table
// at 0x7F38F0 (the fourth entry is the end block fall-through). Each target block decides a state value at +0x2C4 from the
// panel-active byte at +0x2CC, the singleton getter, the playdata value at
// +0x108 or the sync state query. The selected index is published at +0x2B8
// and, when the panel is inactive, at [0xEAEE5C]+0x26EC. Returns whether a
// block ran. The name argument is on the stack (ret 4).
bool network__helper_007F3760(NetMenuState *self, const char *name)
{
    const uint32_t kBlockA = 0x007F37D3u;
    const uint32_t kBlockB = 0x007F3828u;
    const uint32_t kBlockC = 0x007F3879u;

    self->field_2C4 = 0;
    int32_t index;
    for (index = 0; index < 0x1C; ++index) {
        if (strcmp(name, g_menuStateNames[index]) == 0)
            break;
    }
    if (index == 0x1C)
        return false;
    uint32_t state = (uint32_t)(index - 6);
    bool found = true;
    if (state > 0x15)
        goto endBlock;
    {
        uint32_t target =
            g_menuStateCaseTargets[g_menuStateCaseIndex[state]];
        if (target == kBlockA) {
            if (self->field_2CC != 0) {
                if ((int8_t)alias_of_lazy_singleton_getter_00430100(0xA0) < 0)
                    goto endBlock;
                self->field_2C4 = 1;
            } else {
                int32_t value = *(int32_t *)((uint8_t *)g_playData + 0x108);
                if (value != -1 && value > 0)
                    goto endBlock;
                self->field_2C4 = 1;
            }
            goto endBlock;
        }
        if (target == kBlockB) {
            if (self->field_2CC != 0) {
                if ((int8_t)alias_of_lazy_singleton_getter_00430100(0xA0) >= 0)
                    goto endBlock;
                self->field_2C4 = 2;
            } else {
                int32_t value = *(int32_t *)((uint8_t *)g_playData + 0x108);
                if (value != -1 && value > 0)
                    goto endBlock;
                if (network_sync_state_query() < 2)
                    goto endBlock;
                self->field_2C4 = 2;
            }
            goto endBlock;
        }
        if (target == kBlockC) {
            void *scene = g_sceneManager;
            if (*(uint8_t *)((uint8_t *)scene + 0x60) != 0 || g_sceneFlagA != 0 ||
                network_sync_state_query() <= 1)
                return false;
            uint32_t cls = g_playerClass;
            if (cls != 4 && cls != 0xC && cls != 0xD && cls != 0)
                return false;
            found = false;
            goto endBlock;
        }
    }
endBlock:
    if (self->field_2CC == 0)
        *(uint32_t *)((uint8_t *)g_playData + 0x26EC) = (uint32_t)index;
    self->field_2B8 = (uint32_t)index;
    if (found)
        g_sceneFlagB = 1;
    return true;
}
// @lift 00802D50
// @this esi
// @class NetUpdateObject
// @branches 23
// @indirect 0
//
// Per-frame network update. It runs only while the sequence manager exists
// and its +0x3C selector is 0/1 or 4..8. A time field block is sampled
// through 0x00854810/0x00854600 and compared with +0x44/+0x48; the countdown
// at +0x50 is decremented and, when it reaches zero, the gate at 0x00802D20
// is asked to take over. Otherwise the AMCUS float at [0xEC29FC]+0xC decides
// (with a second compare against the double at 0xA178D0) whether the update
// object is parked for 0x1C20 frames; the state byte at [0xEC2A00]+9 is
// cleared on the way out. The x87 flag sequence is kept as two plain float
// compares; the exact source idiom is not established.
void network_state_tick_00802D50(NetUpdateObject *self)
{
    if (g_sequenceManager == nullptr)
        return;
    int32_t selector = *(int32_t *)((uint8_t *)g_sequenceManager + 0x3C);
    uint32_t span = (uint32_t)(selector - 4);
    if (span > 4)
        return;
    uint32_t one = 1;
    if (selector < 4)
        goto narrow;
    if (selector > 8)
        goto narrow;
    goto build;
narrow:
    if ((uint32_t)selector > one)
        return;
build:
    {
        GuestTimeFields timeFields;
        GuestTimeFields secondFields;
        uses_crt_00854810(&secondFields, &timeFields, 0);
        clock_time_normalize();
        if (timeFields.field_0C == self->field_44)
            return;
        if ((int32_t)timeFields.field_08 < 7)
            return;
        if ((int32_t)timeFields.field_04 < (int32_t)self->field_48)
            return;
    }
    if (g_networkObject == nullptr)
        return;
    if (g_networkObject == nullptr)
        return;
    if (*(uint8_t *)((uint8_t *)g_networkObject + 9) == 0)
        return;
    if (self->field_4C == one) {
        if ((int32_t)self->field_50 <= 0x1C20) {
            self->field_4C = 2;
            if (set_field_0x50_00802D20(self) != 0)
                return;
        }
    }
    if ((int32_t)self->field_50 > 0)
        self->field_50 = self->field_50 - 1;
    if ((int32_t)self->field_50 > 0)
        return;
    if (set_field_0x50_00802D20(self) != 0)
        return;
    float amcusValue = *(float *)((uint8_t *)g_amcusState + 0xC);
    if (amcus_update_gate_00802B80() == 1)
        goto skip;
    if (amcusValue != 0.0f)
        goto afterFloat;
    if (amcusValue == g_amcusCompareConstant)
        goto skip;
afterFloat:
    if (*(uint8_t *)((uint8_t *)g_testModeState + 0x35) == 0)
        goto skip;
    if (g_datagramSource != nullptr &&
        *(uint8_t *)(*(uint32_t *)g_datagramSource + 0xCDC) != 0)
        goto skip;
    self->field_163F = 0;
    if (self->field_30 == 0 || self->field_30 == 2) {
        *(uint32_t *)((uint8_t *)g_amcusState + 0x20) = one;
        *(uint32_t *)((uint8_t *)g_amcusState + 0x18) = 0;
        *(uint8_t *)((uint8_t *)g_amcusState + 0x24) = 0;
        self->field_34 = 0;
        self->field_30 = one;
    }
    self->field_50 = 0x1C20;
    self->field_4C = one;
    self->field_5C = (uint8_t)one;
skip:
    *(uint8_t *)((uint8_t *)g_networkObject + 9) = 0;
}
    }
}
