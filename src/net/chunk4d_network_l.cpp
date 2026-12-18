// chunk4d_network_l - 008EA110, the voice-list builder (SSE compare chain).
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 008EA110
// @this esi
// @class VoiceState
// @branches 33
// @indirect 1
// ---------------------------------------------------------------------------
// network__member_008EA110: builds the eight-voice table of a sound object
// (ESI = self). The source list at self->field_30 (+0x10 array, +0x0C count)
// has 0xC-byte entries: (key, id, float). Entries with a valid id are marked
// in byte_E4[id] and cached in field_EC[id]; the rest are appended as 8-byte
// (uint32, float) pairs, keyed by the virtual 0xA58AC0 call, and sorted
// descending by the float with an insertion pass. The +0x35 gate clamps the
// floats against the 0xA17964 limits. Returns 0x80000016 for an empty list.
uint32_t network__member_008EA110(VoiceState *self)
{
    uint32_t sourceCount = *(uint32_t *)(self->field_30 + 0x0C); // 0x8EA116/20
    if (sourceCount == 0)                        // 0x8EA123
        return 0x80000016u;                     // 0x8EA125

    self->field_40 = 0;                          // 0x8EA130
    self->field_3C = 0;                          // 0x8EA133
    self->field_38 = 0;                          // 0x8EA136
    for (uint32_t i = 0; i < 8; ++i) {             // 0x8EA141 loop
        ((uint8_t *)self)[0xE4 + i] = 0;          // 0x8EA141
        ((uint32_t *)((uint8_t *)self + 0xEC))[i] = 0; // 0x8EA148
    }
    self->byte_35 = (g_EAFA7C == 2) ? 1 : 0;      // 0x8EA153..62

    float epsilon = g_voiceEpsilon_A17850;        // 0x8EA168 xmm1
    uint32_t used = 0;                            // [esp+0x14]
    for (uint32_t at = 0; at < sourceCount; at += 0xC) { // 0x8EA180 loop
        uint32_t array = *(uint32_t *)(self->field_30 + 0x10); // 0x8EA183
        uint32_t id = *(uint32_t *)(array + at + 4); // 0x8EA186
        if (id != 0xFFFFFFFFu) {                  // 0x8EA18A
            ((uint8_t *)self)[0xE4 + id] = 1;     // 0x8EA18F
            ((uint32_t *)((uint8_t *)self + 0xEC))[id] = *(uint32_t *)(array + at); // 0x8EA1A0
        }
        uint32_t added;
        if (id == 3) {                           // 0x8EA1A7
            added = 1;                           // 0x8EA218
        } else {
            float key = *(float *)(array + at + 8); // 0x8EA1B2 xmm0
            float value = g_voiceKeyFunction(key, epsilon); // 0x8EA1C6 call [0xA58AC0]
            if (value > 0.0f)                     // 0x8EA1E7
                value += epsilon;                // 0x8EA1E9
            (&self->pairTable)[1 + self->field_3C * 2] = value; // 0x8EA1F0 +0x50
            (&self->pairTable)[self->field_3C * 2] =
                *(uint32_t *)(array + at);        // 0x8EA202 +0x4C
            ++self->field_3C;                    // 0x8EA20B
            added = 1;
            if (id != 2)                         // 0x8EA20E
                ++self->field_40;                // 0x8EA213
        }
        self->field_38 += added;                  // 0x8EA221
        used += added;                           // 0x8EA227
    }
    if (self->field_38 == 0)                      // 0x8EA23B
        return 0x80000016u;                      // 0x8EA125

    if (self->field_3C != 0) {                    // 0x8EA247
        if (self->field_3C - 1 != 0) {            // 0x8EA250
            // insertion pass: push each element down while the neighbour is
            // greater (descending float order)
            for (uint32_t i = 1; i < self->field_3C; ++i) { // 0x8EA260 outer
                uint32_t *cur = (&self->pairTable) + i * 2;    // ecx
                uint32_t *next = cur + 2;                   // eax
                for (uint32_t j = i; j < self->field_3C; ++j) { // 0x8EA270 inner
                    if (!(cur[1] > next[1]))          // 0x8EA275 comiss / jbe
                        break;
                    uint32_t nextFloat = next[1];    // 0x8EA27B
                    uint32_t nextKey = next[0];      // 0x8EA27E
                    next[0] = cur[0];                // 0x8EA286
                    next[1] = cur[1];                // 0x8EA28B
                    cur[0] = nextKey;                // 0x8EA28E
                    cur[1] = nextFloat;              // 0x8EA294
                    ++j;
                    next += 2;                       // 0x8EA29C
                }
                cur += 2;                            // 0x8EA2AC
                ++i;                                 // 0x8EA2A7
            }
        }
        {   // 0x8EA2B7: move the last pair to the front
            uint32_t n = self->field_3C;
            self->field_44 = *(uint32_t *)((uint8_t *)self + n * 8 + 0x44);
            uint8_t *p = (uint8_t *)self + n * 8;
            self->field_48 = *(uint32_t *)(p + 0x48);
            self->field_48 = *(float *)&self->field_48 - epsilon; // 0x8EA2D2
            *(uint32_t *)(p + 0x4C) = (&self->pairTable)[0];
            *(uint32_t *)(p + 0x50) = self->field_50;
            float last = *(float *)((uint8_t *)self + n * 8 + 0x50) + epsilon;
            *(float *)((uint8_t *)self + n * 8 + 0x50) = last;   // 0x8EA2F5
        }
        if (self->byte_35 != 0) {                 // 0x8EA2F9
            // clamp every pair's float against the limit table
            uint32_t count = self->field_3C + 2;  // 0x8EA308
            for (uint32_t i = 0, p = (uint32_t)self + 0x48; i < count;
                 ++i, p += 8) {                  // 0x8EA340 loop
                float x = *(float *)p;           // 0x8EA340
                float y;
                if (x < g_voiceLimits_A17964[6] &&
                    x > g_voiceLimits_A17964[5]) // 0x8EA344/349
                    y = g_voiceLimits_A17964[4];
                else if (x < 0.0f && x > g_voiceLimits_A17964[6]) // 0x8EA353/358
                    y = g_voiceLimits_A17964[2];
                else if (x > 0.0f && x < g_voiceOther_996E80) // 0x8EA367/36C
                    y = g_voiceOther_99239C;
                else if (x > g_voiceOther_996E80 && x < epsilon) // 0x8EA37B/380
                    y = g_voiceLimits_A17964[1];
                else if (x > epsilon && x < g_voiceLimits_A17964[3]) // 0x8EA38F/394
                    y = g_voiceLimits_A17964[0];
                else
                    y = x;
                *(float *)p = y;                 // 0x8EA3A1
            }
        }
    }

    {   // 0x8EA3B3: compact the pair table in place
        uint32_t bound = self->field_3C + 1;      // 0x8EA3BB
        if (bound >= 1) {
            uint8_t *dst = (uint8_t *)self + 0x9C;
            uint32_t *src = &self->pairTable;      // self+0x4C
            for (uint32_t i = 1; i <= self->field_3C + 1; ++i) { // 0x8EA3D0
                if (!(self->byte_E6 != 0 && self->field_F4 == src[0])) {
                    *(uint32_t *)dst = src[0];     // 0x8EA3E5
                    *(uint32_t *)(dst + 4) = src[1]; // 0x8EA3EA
                    dst += 8;
                }
                src += 2;                         // 0x8EA3F5
            }
        }
        {   // 0x8EA3FC: move the last pair of the second table to the front
            uint32_t n = self->field_40;
            self->field_94 = *(uint32_t *)((uint8_t *)self + n * 8 + 0x94);
            uint8_t *p = (uint8_t *)self + n * 8;
            self->field_98 = *(uint32_t *)(p + 0x98);
            self->field_98 = *(float *)&self->field_98 - epsilon; // 0x8EA429
            *(uint32_t *)(p + 0x9C) = self->field_9C;
            *(uint32_t *)(p + 0xA0) = self->field_A0;
            float last = *(float *)((uint8_t *)self + n * 8 + 0xA0) + epsilon;
            *(float *)((uint8_t *)self + n * 8 + 0xA0) = last; // 0x8EA45E
        }
    }
    (void)used;
    return 0;                                    // 0x8EA463
}
    }
}
