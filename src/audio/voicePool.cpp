// ---------------------------------------------------------------------------
// voicePool.cpp - voice slot release and listener-state defaults
//
// Reconstructed from the lifted bodies (lift/<VA>.c). The voice slot logic is
// a free-list unlink with two occupancy bitmaps kept in the caller's frame;
// the listener init is a pure table of offset/value stores.
// ---------------------------------------------------------------------------
#include "mkdx/audio/nusoundCore.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
// 0x008D5A60 - release one voice slot. When `index` is -1 a slot is picked
// from the available mask at +0x14 (highest set bit, exact bit-scan kept
// below); otherwise the caller-supplied index/field pair is used. The slot is
// unlinked from the free list, its bit cleared in the two caller bitmaps and
// the pool's mask subtracted from the caller's counter.
// ABI: pool in ESI, index in EDX, field in ECX, caller frame on the stack.
// @lift 008D5A60
// @this esi
// @class VoicePool
// @branches 9
// @indirect 0
void ReleaseVoiceSlot(VoicePool *pool, int32_t index, uint32_t field,
                      void *frameBase)
{
    uint8_t *frame = static_cast<uint8_t *>(frameBase);
    uint32_t *counter = reinterpret_cast<uint32_t *>(frame + 0x08);
    uint32_t *table = reinterpret_cast<uint32_t *>(frame + 0x0C);
    uint32_t *maskD8C = reinterpret_cast<uint32_t *>(frame + 0xD8C);
    uint32_t *maskD90 = reinterpret_cast<uint32_t *>(frame + 0xD90);

    if (index == -1) {
        uint32_t mask = pool->mask14;
        if (mask == 0) {
            index = 0;
        } else {
            uint32_t bit = 0x80000000u;
            index = 0x1F;
            if (mask < 0x80000000u) {            // js: bit 31 already set
                do {
                    bit >>= 1;
                    --index;
                } while ((mask & bit) == 0);
            }
        }
        index -= 5;
        field = (mask >> (static_cast<uint32_t>(index) & 0x1F)) & 0x1F;
    }

    uint32_t slot = (static_cast<uint32_t>(index) << 5) + field;
    uint32_t entry = pool->field0C;
    if (pool != reinterpret_cast<VoicePool *>(table[slot])) {
        uint32_t head = pool->field10;
        *reinterpret_cast<uint32_t *>(
            static_cast<uintptr_t>(head) + 0x0C) = entry;
        if (entry)
            *reinterpret_cast<uint32_t *>(
                static_cast<uintptr_t>(entry) + 0x10) = head;
    } else {
        table[slot] = entry;
        if (entry)
            *reinterpret_cast<uint32_t *>(
                static_cast<uintptr_t>(entry) + 0x10) = 0;
    }

    if (table[slot] == 0) {
        uint32_t bit = ~(1u << (field & 0x1F));
        maskD90[index] &= bit;
        if (maskD90[index] == 0) {
            bit = ~(1u << (static_cast<uint32_t>(index) & 0x1F));
            *maskD8C &= bit;
        }
    }
    pool->field10 = 0;
    pool->field0C = 0;
    pool->field18 = 0;
    *counter -= pool->mask14;
}
// 0x007D4A30 - initialise the 0x118-byte listener state. Every store is an
// immediate 0.0 or 1.0 float (or a final zero dword/word and a 1 byte); the
// table keeps the exact offsets and order of the lift.
// @lift 007D4A30
// @branches 0
// @indirect 0
void InitListenerState(void *object)
{
    uint8_t *base = static_cast<uint8_t *>(object);
    *reinterpret_cast<uint32_t *>(base) = 0;     // +0x00
    *reinterpret_cast<uint32_t *>(base + 0x04) = 0; // +0x04

    struct FloatStore {
        uint32_t offset;
        float value;
    };
    static const FloatStore kStores[] = {
        {0x40, 0.0f}, {0x3C, 0.0f}, {0x38, 0.0f}, {0x34, 0.0f},
        {0x2C, 0.0f}, {0x28, 0.0f}, {0x24, 0.0f}, {0x20, 0.0f},
        {0x18, 0.0f}, {0x14, 0.0f}, {0x10, 0.0f}, {0x0C, 0.0f},
        {0x44, 1.0f}, {0x30, 1.0f}, {0x1C, 1.0f}, {0x08, 1.0f},
        {0x84, 1.0f}, {0x70, 1.0f}, {0x5C, 1.0f}, {0x48, 1.0f},
        {0x80, 0.0f}, {0x7C, 0.0f}, {0x78, 0.0f}, {0x74, 0.0f},
        {0x6C, 0.0f}, {0x68, 0.0f}, {0x64, 0.0f}, {0x60, 0.0f},
        {0x58, 0.0f}, {0x54, 0.0f}, {0x50, 0.0f}, {0x4C, 0.0f},
        {0xC0, 0.0f}, {0xBC, 0.0f}, {0xB8, 0.0f}, {0xB4, 0.0f},
        {0xAC, 0.0f}, {0xA8, 0.0f}, {0xA4, 0.0f}, {0xA0, 0.0f},
        {0x98, 0.0f}, {0x94, 0.0f}, {0x90, 0.0f}, {0x8C, 0.0f},
        {0xC4, 1.0f}, {0xB0, 1.0f}, {0x9C, 1.0f}, {0x88, 1.0f},
        {0xD0, 0.0f}, {0xCC, 0.0f}, {0xC8, 0.0f},
        {0xDC, 0.0f}, {0xD8, 0.0f}, {0xD4, 0.0f},
        {0xE0, 0.0f}, {0xE4, 0.0f}, {0xE8, 0.0f}, {0xEC, 0.0f},
        {0xF0, 0.0f}, {0xF4, 0.0f},
        {0x100, 0.0f}, {0xFC, 0.0f}, {0xF8, 0.0f},
        {0x10C, 0.0f}, {0x108, 0.0f}, {0x104, 0.0f},
    };
    for (const FloatStore &store : kStores)
        *reinterpret_cast<float *>(base + store.offset) = store.value;

    *reinterpret_cast<uint32_t *>(base + 0x110) = 0;
    *reinterpret_cast<uint16_t *>(base + 0x114) = 0;
    *reinterpret_cast<uint8_t *>(base + 0x116) = 1;
}
// 0x007D12E0 - process one pending queue record. The queue holds 8-byte
// entries {id, second}; a slot index is id*3 + 0x15 + second. When the slot is
// still free (-1) the record is filled and submitted (0x00620540), else the
// cursor advances and the walk continues. The queue is acquired with
// 0x00620940 first; its argument is the field at +0x1C8.
// @lift 007D12E0
// @this esi
// @class SoundQueue
// @branches 6
// @indirect 0
void ProcessSoundQueue(SoundQueue *queue)
{
    struct QueueRecord {
        uint32_t field00;               // +0x00
        uint32_t field04;               // +0x04
        uint32_t field08;               // +0x08
        uint32_t field0C;               // +0x0C
        uint32_t field10;               // +0x10
        uint32_t field14;               // +0x14
        uint16_t field18;               // +0x18
        uint32_t field1A;               // +0x1A (overlaps the word's tail)
        uint32_t field1E;               // +0x1E
        uint32_t field20;               // +0x20
        uint8_t tail[0x0C];              // +0x24..0x30
    };
    uint32_t begin = queue->field658;
    if (begin == queue->field65C)
        return;
    uint32_t count = static_cast<uint32_t>(
        static_cast<int32_t>(queue->field65C - begin) >> 3);
    if (queue->field668 >= count)
        return;
    if (QueueAcquire(queue->field1C8) == 0)
        return;
    count = static_cast<uint32_t>(
        static_cast<int32_t>(queue->field65C - begin) >> 3);
    if (queue->field668 >= count)
        return;
    uint32_t table = begin;
    for (;;) {
        uint32_t index = queue->field668;
        uint32_t id = *reinterpret_cast<uint32_t *>(table + index * 8);
        uint32_t second =
            *reinterpret_cast<uint32_t *>(table + index * 8 + 0x04);
        uint32_t slot = id * 3 + 0x15 + second;
        if (*reinterpret_cast<uint32_t *>(
                reinterpret_cast<uint8_t *>(queue) + slot * 4) != 0xFFFFFFFF) {
            ++index;
            queue->field668 = index;
            uint32_t limit = static_cast<uint32_t>(
                static_cast<int32_t>(queue->field65C - table) >> 3);
            if (index < limit)
                continue;
            return;
        }
        QueueRecord record;
        memset(&record, 0, 0x2C);                // 0x008C6F7E
        record.field00 = queue->field3C;
        record.field04 = id;
        record.field08 = 0;
        record.field0C = second;
        record.field14 = 2;
        record.field18 = 0x100;
        record.field1A = 0;
        record.field20 = queue->field44;
        uint32_t result = QueueSubmit(&record, queue->field1C8);
        uint32_t first = *reinterpret_cast<uint32_t *>(table + index * 8);
        uint32_t slot2 = first * 3 + 0x15 + second;
        *reinterpret_cast<uint32_t *>(
            reinterpret_cast<uint8_t *>(queue) + slot2 * 4) = result;
        return;
    }
}
}
