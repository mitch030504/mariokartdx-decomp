// chunk4_network_f - B17-net continuation, chunk 4 (second update variant,
// record-vector growth, float position accessor).
#include "mkdx/net/chunk4_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file -------------------------------
void error_queue_emit(void *owner, uint32_t code);                 // 0x006095C0
void crt_vsprintf_s_256_00607A30(char *buffer, const char *format);  // 0x00607A30
void screen_label_append(uint32_t regEcx, uint32_t regEdx, const char *label,
                         uint32_t zero, float a, float b, float c,
                         float d);                                // 0x00849910
void mem_copy_0074DC50(void *self, uint32_t *out, void *srcBegin,
                       void *srcEnd);                             // 0x0074DC50
void std_vector_18_reserve_0074DCA0(void *self, uint32_t extra);   // 0x0074DCA0
void mem_copy_0074EB60(void *dst, uint32_t count, uint32_t value); // 0x0074EB60
// @lift 00759710
// @this ecx
// @class UpdateCounterObject
// @branches 5
// @indirect 0
// @delegatedGlobals 0x00A57ABC
//
// Second per-frame update variant: same state machine as 0x00756EE0 but the
// counter object's state at +0x3C is set to 4 instead of +0x44 to 6. The /GS
// cookie is elided.
void network__member_00759710(UpdateCounterObject *counter)
{
    NetUpdateObject *update = static_cast<NetUpdateObject *>(g_netUpdateObject);
    if (update->byte_118 != 0) {
        uint32_t state = update->field_04;
        uint8_t flag = 0;
        if (state == 3)
            flag = 1;
        if (state == 6) {
            update->field_04 = 3;
            update->byte_11A = 0;
            counter->field_2C = 0;
            counter->field_3C = 4;
        } else if (flag == 0) {
            goto advance;
        } else {
            counter->field_2C = 0;
            counter->field_3C = 4;
        }
    }
advance:
    ++counter->field_2C;
    if (static_cast<int32_t>(counter->field_2C) > 0x1E0) {
        void *owner = *static_cast<void **>(g_netErrorOwner);
        error_queue_emit(owner, 0x64);
    }
    {
        void *stringOwner = g_netStringOwner;
        (void)stringOwner;  // loaded by the lift, not consumed before the call
        char buffer[256];
        crt_vsprintf_s_256_00607A30(buffer, g_netRenderType);
        screen_label_append(0xAA, 0x64, buffer, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    }
}
// @lift 0074D060
// @this esi
// @class NetVector30
// @branches 2
// @indirect 0
// @extra 0x0
//
// Keeps a vector of 0x30-byte records at a capacity of 10: with more than 10
// records it copies the tail starting at begin+0x1E0 into a scratch slot and
// returns; with fewer it reserves the difference, copies the spare capacity
// and advances the end pointer by 0x30 per free slot. NOTE: the scratch dword
// is read uninitialised in the reserve path, exactly as in the lift.
void network__member_0074D060(NetVector30 *vector)
{
    NetRecord30 *begin = vector->begin_00;
    NetRecord30 *end = vector->end_04;
    uint32_t scratch;
    uint32_t count = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(end) - reinterpret_cast<uintptr_t>(begin)) / 0x30;
    if (count > 0xA) {
        mem_copy_0074DC50(vector, &scratch, begin + 0xA, end);
        return;
    }
    if (count >= 0xA)
        return;
    std_vector_18_reserve_0074DCA0(vector, 0xA - count);
    end = vector->end_04;
    uint32_t count2 = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(end) - reinterpret_cast<uintptr_t>(begin)) / 0x30;
    uint32_t freeSlots = 0xA - count2;
    mem_copy_0074EB60(end, freeSlots, scratch);
    vector->end_04 = reinterpret_cast<NetRecord30 *>(
        reinterpret_cast<uint8_t *>(end) + 0x30 * freeSlots);
}
// @lift 0084D5E0
// @this eax
// @class NetPosition
// @branches 4
// @indirect 0
// @extra 0x134
//
// Reads the three position floats and the radius from the object on the stack.
// Each non-null output pointer receives one value: +0x78 - radius, +0x80 -
// radius, +0x78 + radius, +0x80 + radius (the x87 stack order of the faddp
// form is reproduced from the lift; +0x7C is loaded but never used).
void network__member_0084D5E0(float *outA, float *outB, float *outC,
                              float *outD, NetPosition *position)
{
    float x = position->field_78;
    float unused = position->field_7C;  // dead load in the lift
    (void)unused;
    float z = position->field_80;
    if (outA != nullptr)
        *outA = x - position->field_134;
    if (outB != nullptr)
        *outB = z - position->field_134;
    if (outC != nullptr)
        *outC = x + position->field_134;
    if (outD != nullptr)
        *outD = z + position->field_134;
}
    }
}
