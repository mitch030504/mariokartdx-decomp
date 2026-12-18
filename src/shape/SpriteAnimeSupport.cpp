// ---------------------------------------------------------------------------
// SpriteAnimeSupport.cpp - array helpers and static frame-controller setup.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Catalog group: SpriteAnimeDrawObjectProcessorMaskSet, but no function here
// is a MaskSet method (see the header). VAs are authoritative.
// ---------------------------------------------------------------------------
#include "mkdx/shape/SpriteAnimeSupport.h"
#include <cstdlib>
namespace mkdx::shape {
uint32_t g_frameControllerGuard = 0;
StaticFrameController g_frameController5;
StaticFrameController g_frameController6;
StaticFrameController g_frameController7;
// ===========================================================================
// PointerArray
// ===========================================================================
// @lift 008878F0
// @this edi   (__fastcall: array header in EDI, index in EAX, count in EDX)
// @class PointerArray
// @branches 6
// @indirect 0
// @extra 0x0 ([edi] reaches the first member without a displacement)
// The exact body of std::vector<void *>::erase(first + index,
// first + index + count) with a manual clamp; the header at [edi] holds
// begin (+0x00), capacity (+0x04) and end (+0x08). The signed compares of the
// lift are preserved.
void PointerArray::eraseAt(uint32_t index, uint32_t count)
{
    ArrayHeader *h = header;
    uint32_t end = reinterpret_cast<uint32_t>(h->end);
    if (static_cast<int32_t>(index) < 0)
        return;
    if (static_cast<int32_t>(end) <= static_cast<int32_t>(index))
        return;
    if (static_cast<int32_t>(count) <= 0)
        return;

    uint32_t last = index + count;
    if (static_cast<int32_t>(last) > static_cast<int32_t>(end))
        count = end - index;
    uint32_t newEnd = end - count;
    uint32_t source = index + count;

    if (static_cast<int32_t>(index) < static_cast<int32_t>(newEnd)) {
        for (uint32_t i = index, s = source; i < newEnd; ++i, ++s)
            h->begin[i] = h->begin[s];
    }
    h->end = reinterpret_cast<void **>(newEnd);
}
// ===========================================================================
// ChunkList
// ===========================================================================
// @lift 0088EEB0
// @this eax   (the owner arrives in EAX; the value is [ebp+8]; ret 4)
// @class ChunkList
// @branches 2
// @indirect 0
// @extra 0x0,0x14 (header read through [eax]; record base reached via a nested
//                 add the checker's field pattern does not match)
void ChunkList::pushBack(void *value)
{
    if (currentBlock != nullptr) {
        uint8_t *block = static_cast<uint8_t *>(currentBlock);
        uint32_t *blockHeader = *reinterpret_cast<uint32_t **>(block);
        uint32_t capacity = blockHeader[1];
        uint32_t used = usedCount;
        if (used != capacity) {
            ChunkRecord *record = records + recordCount;
            record->block = currentBlock;
            record->used = used;
            record->free = capacity - used;

            // The live pointer store is the first element of the array; its
            // count sits at +0x08 and its data pointer at +0x00.
            uint8_t *store = static_cast<uint8_t *>(header->begin[0]);
            uint32_t n = *reinterpret_cast<uint32_t *>(store + 8);
            *reinterpret_cast<uint32_t *>(store + 8) = n + 1;
            (*reinterpret_cast<void ***>(store))[n] = record;

            ++recordCount;
            usedCount = capacity;
        }
    }

    // Append the value to the pointer store.
    uint8_t *store = static_cast<uint8_t *>(header->begin[0]);
    uint32_t n = *reinterpret_cast<uint32_t *>(store + 8);
    *reinterpret_cast<uint32_t *>(store + 8) = n + 1;
    (*reinterpret_cast<void ***>(store))[n] = value;
}
// ===========================================================================
// Static frame controllers
// ===========================================================================
// @lift 00889DA0
// @branches 7
// @indirect 0
// Lazily constructs three function-local static frame controllers (each with
// an atexit destructor) and then registers one of them into the owner's slot
// array according to [source+0x08] - 5 (5, 6 or 7).
void registerStaticFrameController(void *player, void *source)
{
    if ((g_frameControllerGuard & 1) == 0) {
        g_frameControllerGuard |= 1;                 // dword OR in the lift
        g_frameController5.vtable = reinterpret_cast<void *>(0x00A14798);
        atexit(reinterpret_cast<void (*)(void)>(0x00942E70));
    }
    if ((g_frameControllerGuard & 2) == 0) {
        g_frameControllerGuard |= 2;
        g_frameController6.vtable = reinterpret_cast<void *>(0x00A147A4);
        atexit(reinterpret_cast<void (*)(void)>(0x00942E60));
    }
    if ((g_frameControllerGuard & 4) == 0) {
        g_frameControllerGuard |= 4;
        g_frameController7.vtable = reinterpret_cast<void *>(0x00A147B0);
        atexit(reinterpret_cast<void (*)(void)>(0x00942E50));
    }

    uint8_t *owner = static_cast<uint8_t *>(player);
    ChunkList *list = *reinterpret_cast<ChunkList **>(owner);
    uint32_t type = *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(source) + 8) - 5;

    switch (type) {
    case 0: {                                        // source type 5
        list->pushBack(&g_frameController5);
        *reinterpret_cast<int32_t *>(owner + 0x28) =
            static_cast<int32_t>(reinterpret_cast<uint32_t *>(list->header->begin)[2]) - 1;
        break;
    }
    case 1: {                                        // source type 6
        list->pushBack(&g_frameController6);
        *reinterpret_cast<int32_t *>(owner + 0x2C) =
            static_cast<int32_t>(reinterpret_cast<uint32_t *>(list->header->begin)[2]) - 1;
        break;
    }
    case 2: {                                        // source type 7
        list->pushBack(&g_frameController7);
        int32_t first = *reinterpret_cast<int32_t *>(owner + 0x28);
        int32_t last = static_cast<int32_t>(reinterpret_cast<uint32_t *>(list->header->begin)[2]) - 1;
        if (first + 1 == last) {
            PointerArray array;
            array.header = list->header;
            array.eraseAt(static_cast<uint32_t>(first),
                          static_cast<uint32_t>(last - first + 1));
            *reinterpret_cast<int32_t *>(owner + 0x28) = -1;
            *reinterpret_cast<int32_t *>(owner + 0x2C) = -1;
        }
        break;
    }
    default:
        break;
    }
}
}
