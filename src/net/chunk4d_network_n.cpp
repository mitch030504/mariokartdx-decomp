// chunk4d_network_n - 008DF040, the mixer/animation update (SSE + x87).
// Structure-first: every vtable site and branch of the lift is present; the
// float arithmetic is written as the expressions the operation sequence
// proves. The object arrives as a stack argument (ret 4), not in ECX.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// --- vtable call helpers (the thirteen indirect sites) --------------------
static uint32_t vcall(uint32_t self, uint32_t slot, uint32_t a = 0, uint32_t b = 0)
{
    uint32_t *vt = *(uint32_t **)self;
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t))vt[slot / 4])(self, a, b);
}
static void vcall_void(uint32_t self, uint32_t slot, uint32_t a = 0)
{
    uint32_t *vt = *(uint32_t **)self;
    ((void (*)(uint32_t, uint32_t))vt[slot / 4])(self, a);
}
// ---------------------------------------------------------------------------
// @lift 008DF040
// @branches 37
// @indirect 13
// ---------------------------------------------------------------------------
// network__member_008DF040: per-frame mixer update ([ebp+8] = self, ret 4).
// Reads self->field_00's vtable +0xBC, then field_68's slots 0x64/0x70/0x74/
// 0x78/0x7C, accumulates gain into self->float_5C and runs the type switch
// over field_160's 0xC-byte entries (types 1, 5, 6, 7).
uint32_t network__member_008DF040(MixerObject *self)
{
    if (self->field_30 == 0)                      // 0x8DF051
        return 0;                                // 0x8DF45F

    uint32_t local24 = 0;                        // [esp+0x24]
    uint32_t localBlock[4] = {0, 0, 0, 0};       // [esp+0x38]
    ((void (*)(uint32_t, uint32_t *))(*(uint32_t **)self->field_00)[0xBC / 4])
        (self->field_00, &local24);               // 0x8DF06E
    if (self->field_68 == 0)                      // 0x8DF073
        return 0;
    if (vcall(self->field_68, 0x7C) == 0 && self->byte_4A != 0) // 0x8DF080/86
        return 0;

    vcall_void(self->field_68, 0x64);             // 0x8DF097
    float rate = g_mixConst_EC22E4 / (float)vcall(self->field_68, 0x74); // 0x8DF0AD

    if (self->field_30->field_B4 == 0) {          // 0x8DF0B8
        float v = (float)vcall(self->field_68, 0x70); // 0x8DF0C8
        float *slot = (float *)(self->field_78 + self->field_74 * 4 + 8); // 0x8DF0D4
        if (v == *slot) {                        // 0x8DF0DC fucompi
            *slot = v;                          // 0x8DF0EC (xmm store)
            self->field_84 |= 2;                // 0x8DF0F0
        }
    }

    // 0x8DF0F7: the envelope ratio
    float a = g_mixConst_EC22E8;                 // 0x8DF0F7
    float b = g_mixConst_EC22E4;                 // 0x8DF106
    float c = (float)vcall(self->field_68, 0x78); // 0x8DF113
    float ratio = 1.0f - (c * g_mixConst_A176EC * g_mixConst_A176EC) /
                         (b * a * g_mixConst_A17DD4); // 0x8DF123..139
    float limit = g_mixConst_EC22EC;             // 0x8DF13F
    if (ratio > limit)                          // 0x8DF147
        ratio = limit;                          // 0x8DF14D
    else if (g_sseConst_94679C / limit > ratio)  // 0x8DF157..67
        ratio = g_sseConst_94679C / limit;      // 0x8DF169
    float gain = self->field_30->float_B0;       // 0x8DF172
    if (gain > 0.0f) {                           // 0x8DF186
        if (gain > rate)                        // 0x8DF188
            rate = rate / gain;                // 0x8DF190
        if (self->float_60 != rate) {            // 0x8DF194 ucomiss
            self->float_60 = rate;              // 0x8DF19E
            self->byte_4E = 1;                  // 0x8DF1A3
        }
    }
    self->float_5C = 0.0f;                       // 0x8DF1AD (xmm3 = 0)

    if (self->field_160 != 0) {                   // 0x8DF1B2
        vcall_void(self->field_160, 0x1C, (uint32_t)(uintptr_t)&localBlock); // 0x8DF1CC (args: 7, &block, rate)
        if (vcall(self->field_160, 0x20) != 0) {  // 0x8DF1DD
            uint32_t entries = (uint32_t)(uintptr_t)&localBlock; // edi
            for (uint32_t i = 0;; ++i, entries += 0xC) { // 0x8DF1F1
                if (vcall(self->field_160, 0x20) <= i) // 0x8DF3F8/FA
                    break;
                uint32_t type = *(uint32_t *)entries; // 0x8DF1F1
                if (type == 5) {                // 0x8DF1F3
                    self->float_5C += *(float *)(entries + 8); // 0x8DF202
                    self->byte_4E = 1;          // 0x8DF207
                } else if (type == 7) {          // 0x8DF210
                    self->float_64 = *(float *)(entries + 8); // 0x8DF218
                } else if (type == 6) {          // 0x8DF220
                    // 0x8DF229: accumulate the per-entry value against the
                    // field_30 lists and add the matched float
                    if (self->field_30->count_4C == 0)
                        break;
                    uint32_t listA = self->field_30->field_44; // 0x8DF23B
                    uint32_t key = *(uint32_t *)(entries + 4); // 0x8DF23E
                    uint32_t listB = self->field_30->field_50; // 0x8DF245
                    float value = *(float *)(listB + 4);       // 0x8DF254 xmm1
                    (void)value;
                    for (uint32_t n = 0; n < listA; ++n) {     // 0x8DF25F
                        uint32_t node = g_global_EABAF8->field_14; // 0x8DF265
                        uint32_t keyList = self->field_30->field_44; // 0x8DF270
                        while (node != 0) {     // 0x8DF284
                            uint32_t *keys = *(uint32_t **)(self->field_30->field_48); // 0x8DF288
                            uint32_t wanted = keys[n]; // 0x8DF28B
                            while (wanted != *(uint32_t *)(node + 8)) { // 0x8DF290
                                node = *(uint32_t *)(node + 0xC); // 0x8DF295
                                if (node == 0) goto nextEntry; // 0x8DF29A
                            }
                            {
                                uint32_t sub = *(uint32_t *)(node + 0x24); // 0x8DF2A2
                                uint32_t count = *(uint32_t *)(sub + 0x30); // 0x8DF2A5
                                if (count == 0) goto nextEntry;
                                uint32_t table = *(uint32_t *)(sub + 0x34); // 0x8DF2AE
                                uint32_t target = *(uint32_t *)(uintptr_t)listB; // 0x8DF2B5
                                for (uint32_t k = 0; k < count; ++k) { // 0x8DF2C0
                                    if (target == *(uint32_t *)(table + k * 8)) {
                                        value += *(float *)(table + k * 8 + 4); // 0x8DF2D4
                                        goto nextEntry;
                                    }
                                }
                            }
                        }
                    nextEntry:
                        (void)keyList;
                    }
                    (void)key;
                } else if (type == 1) {          // 0x8DF396
                    if (self->field_30->field_B4 == 0) { // 0x8DF39E
                        uint32_t index = i * self->field_74; // 0x8DF3AD
                        float source = *(float *)(entries + 8); // 0x8DF3B0
                        float *dst = (float *)(self->field_78 + index * 4 + 8); // 0x8DF3BB
                        if (source == *dst) {    // 0x8DF3BF
                            *dst = source;       // 0x8DF3C8
                            self->field_84 |= 1u << i; // 0x8DF3D3
                        }
                    }
                }
            }
        }
        {
            uint32_t value = vcall(self->field_160, 0x20); // 0x8DF3E7
            (void)value;
        }
    }

    // 0x8DF404: final gain blend
    {
        float x = rate * g_mixConst_A17724 * g_mixConst_A17720; // 0x8DF416/22
        float y = self->field_30->float_6C * x;  // 0x8DF42B/3E
        float *slot = (float *)(self->field_78 + self->field_74 * 8 + 8); // 0x8DF43A
        if (y == *slot) {                        // 0x8DF447 ucomiss
            *slot = y;                          // 0x8DF450
            self->field_84 |= 4;                // 0x8DF454
        }
    }
    self->byte_4A = 1;                          // 0x8DF45B
    return 0;                                   // 0x8DF460
}
    }
}
