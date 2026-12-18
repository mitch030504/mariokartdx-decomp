// chunk4b_network_d - B17-net continuation, second pass over chunk 4.
// Functions: 0074B8D0, 0088DE70, 0089A850, 0089A9A0.
#include "mkdx/net/chunk4b_network.h"
namespace mkdx {
    namespace net {
// --- external call targets used in this file ------------------------------
void *operator_new(uint32_t size);                                  // 0x00830CA0
uint32_t helper_clMatchingScene_00855220(char *text);               // 0x00855220 (text in EDX)
uint32_t clSkinMeshTest__task_schedule(void *self, uint32_t arg1,
                                      uint32_t arg2, uint32_t arg3); // 0x0089C2C0
// Adds delta to a timer field unless the field holds the -1 sentinel, which
// is reset to 0 instead.
static void addToTimer(uint32_t *field, uint32_t delta)
{
    if (*field == 0xFFFFFFFFu)
        *field = 0;
    else
        *field += delta;
}
// @lift 0074B8D0
// @this ecx
// @class DateTimeRecord
// @branches 7
// @indirect 0
//
// Compares two records of the same 0x30-byte shape. Each record gets a packed
// date key (year*15 + month, times 4, times 1000, plus the word at +0x1E);
// a record whose key is zero is treated as unset. When both keys are set or
// both unset, a second key difference decides, then a 64-bit key built from
// the bytes at +0x24..+0x2A, and finally the dword at +0x20. The second record
// arrives in EAX, the first in ECX. Returns 1 when the lift's signed tests say
// the first record is the greater one, 0 otherwise.
uint32_t date_record_compare_0074B8D0(DateTimeRecord *a, DateTimeRecord *b)
{
    int32_t keyA = (int32_t)((a->month_1C + (a->year_1B * 15) * 4) * 1000 +
                            a->day_1E);
    int32_t keyB = (int32_t)((b->month_1C + (b->year_1B * 15) * 4) * 1000 +
                            b->day_1E);
    int32_t diff = (keyB == 0 ? 1 : 0) - (keyA == 0 ? 1 : 0);
    if (diff != 0)
        return diff < 0 ? 1 : 0;
    int32_t second = ((b->year_1B - a->year_1B) * 15 * 4 -
                      a->month_1C + b->month_1C) * 1000 -
                     a->day_1E + b->day_1E;
    if (second != 0)
        return second < 0 ? 1 : 0;
    int32_t packedA = (int32_t)(((((a->word_24 * 13 + a->byte_26) * 32 +
                                    a->byte_27) * 3 + a->byte_28) * 15 +
                                  a->byte_29) * 15 + a->byte_2A);
    int32_t packedB = (int32_t)(((((b->word_24 * 13 + b->byte_26) * 32 +
                                    b->byte_27) * 3 + b->byte_28) * 15 +
                                  b->byte_29) * 15 + b->byte_2A);
    int64_t wide = (int64_t)packedB - (int64_t)packedA;
    if (wide != 0)
        return wide < 0 ? 1 : 0;
    int32_t tail = (int32_t)b->field_20 - (int32_t)a->field_20;
    if (tail == 0)
        return 0;
    return tail < 0 ? 1 : 0;
}
// @lift 0088DE70
// @this edi
// @class PlaydataNameArg
// @branches 16
// @indirect 1
// @delegatedGlobals 0x00A57ABC
// @extra 0x0 0x1C (root and base are read through the argument register, not EDI)
//
// Rebuilds the name/value table at this+0x50. The caller descriptor holds the
// table root at +0 and the source base at +0x1C; the root gives the entry
// count (+0x1C) and stride (+0x20). A count*0x10 buffer is allocated (an
// overflow requests 0xFFFFFFFF), the 2nd..4th dwords of every entry are
// zeroed, the old buffer is freed under the live-block counter, and each
// source string is split at '/' into name and value: the name is terminated
// at the separator, hashed with the CRC32 table at 0xA5C3B0, and the value is
// parsed by 0x855220. The descriptor arrives in EAX, `this` in ECX.
void network__member_0088DE70(PlaydataNameArg *self)
{
    PlaydataNameTable *table = self->table_00;
    int32_t count = table->count_1C;
    if (count <= 0)
        goto end;
    {
        uint64_t bytes = (uint64_t)(uint32_t)count * 0x10;
        uint32_t request = (uint32_t)bytes;
        if ((bytes >> 32) != 0)
            request = 0xFFFFFFFFu;
        uint32_t *block = static_cast<uint32_t *>(operator_new(request));
        PlaydataNameEntry *entries =
            reinterpret_cast<PlaydataNameEntry *>(block);
        if (block != 0) {
            for (int32_t i = count - 1; i >= 0; --i) {
                entries->hash_04 = 0;
                entries->value_08 = 0;
                entries->field_0C = 0;
                ++entries;
            }
        }
        uint32_t old = self->field_50;
        self->field_50 = (uint32_t)(uintptr_t)block;
        if (old != 0) {
            --g_liveBlockCount;
            g_free(reinterpret_cast<void *>(old));
        }
    }
    {
        int32_t index = 0;
        uint32_t offset = 0;
        do {
            uint8_t *record = self->base_1C + table->stride_20 * index;
            if (record == nullptr)
                goto next;
            {
                uint8_t text[0x104];
                uint8_t *write = text;
                uint8_t ch = record[0];
                while (ch != 0 && ch != '/') {
                    *write++ = ch;
                    ++record;
                    ch = record[0];
                }
                *write = 0;
                uint32_t crc = 0xFFFFFFFFu;
                for (const uint8_t *p = text; *p != 0; ++p) {
                    uint32_t v = (uint32_t)(*p) ^ (crc & 0xFFu);
                    crc >>= 8;
                    crc ^= g_crc32Table[v & 0xFFu];
                }
                uint32_t *target = reinterpret_cast<uint32_t *>(
                    reinterpret_cast<uint8_t *>(self) + 0x50);
                target[offset / 4 + 1] = ~crc;
                if (record[0] == 0)
                    goto next;
                ++record;
                write = text;
                ch = record[0];
                while (ch != 0) {
                    ++record;
                    *write++ = ch;
                    ch = record[0];
                }
                *write = 0;
                uint32_t value = helper_clMatchingScene_00855220(
                    reinterpret_cast<char *>(text));
                target = reinterpret_cast<uint32_t *>(
                    reinterpret_cast<uint8_t *>(self) + 0x50);
                target[offset / 4 + 2] = value;
            }
        next:
            ++index;
            offset += 0x10;
        } while (index < count);
    }
end:
    return;
}
// @lift 0089A850
// @this eax
// @class NetTimerBlock
// @branches 14
// @indirect 0
//
// Adds two deltas to a block of timer fields: EDI is added to the fields at
// +0x18, +0xAC, +0xB0, EDX to the others. A field holding -1 is reset to 0
// instead. The +0x14 field is stored again and a task is scheduled with the
// block, both deltas and the +4 value; the task result plus +4 is returned.
uint32_t network__member_0089A850(NetTimerBlock *self, uint32_t deltaEdi,
                                  uint32_t deltaEdx)
{
    addToTimer(&self->field_18, deltaEdi);
    addToTimer(&self->field_58, deltaEdx);
    addToTimer(&self->field_A0, deltaEdx);
    addToTimer(&self->field_AC, deltaEdi);
    addToTimer(&self->field_B0, deltaEdi);
    addToTimer(&self->field_120, deltaEdx);
    addToTimer(&self->field_148, deltaEdx);
    addToTimer(&self->field_194, deltaEdx);
    addToTimer(&self->field_1BC, deltaEdx);
    addToTimer(&self->field_20C, deltaEdx);
    addToTimer(&self->field_234, deltaEdx);
    addToTimer(&self->field_284, deltaEdx);
    addToTimer(&self->field_298, deltaEdx);
    addToTimer(&self->field_14, deltaEdx);
    uint32_t field14 = self->field_14;
    self->field_14 = field14;
    uint32_t esi = self->field_04;
    uint32_t result = clSkinMeshTest__task_schedule(self, deltaEdi, deltaEdx,
                                                    esi);
    return result + esi;
}
// @lift 0089A9A0
// @this eax
// @class NetTimerBlock
// @branches 15
// @indirect 0
//
// Twin of 0x0089A850 over a different field set: EDI goes to +0x18, +0x6C,
// +0xD4, +0xD8, EDX to the rest; -1 fields reset to 0. Same task scheduling at
// the end.
uint32_t network__member_0089A9A0(NetTimerBlock *self, uint32_t deltaEdi,
                                  uint32_t deltaEdx)
{
    addToTimer(&self->field_18, deltaEdi);
    addToTimer(&self->field_5C, deltaEdx);
    addToTimer(&self->field_6C, deltaEdi);
    addToTimer(&self->field_C8, deltaEdx);
    addToTimer(&self->field_D4, deltaEdi);
    addToTimer(&self->field_D8, deltaEdi);
    addToTimer(&self->field_148, deltaEdx);
    addToTimer(&self->field_170, deltaEdx);
    addToTimer(&self->field_1BC, deltaEdx);
    addToTimer(&self->field_1E4, deltaEdx);
    addToTimer(&self->field_234, deltaEdx);
    addToTimer(&self->field_25C, deltaEdx);
    addToTimer(&self->field_2AC, deltaEdx);
    addToTimer(&self->field_2C0, deltaEdx);
    addToTimer(&self->field_14, deltaEdx);
    uint32_t field14 = self->field_14;
    self->field_14 = field14;
    uint32_t esi = self->field_04;
    uint32_t result = clSkinMeshTest__task_schedule(self, deltaEdi, deltaEdx,
                                                    esi);
    return result + esi;
}
    }
}
