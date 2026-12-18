// clBackGroundLoadTask.cpp - see include/mkdx/core/clBackGroundLoadTask.h.
#include "mkdx/core/clBackGroundLoadTask.h"
namespace mkdx {
// 0x00794D30 - returns the constant pointer 0x009FA2A4 (an asset name block).
// @lift 00794D30
// @this none
// @branches 0
// @indirect 0
void *GetBackgroundAssetName()
{
    return (void *)0x009FA2A4;
}
// 0x007955D0 - deleting destructor (vtable 0x009FA4FC): chains into the
// clTaskBase vtable init, then frees the object when the deleting flag is set.
// @lift 007955D0
// @this ecx
// @class clBackGroundLoadTask
// @branches 1
// @indirect 1
void *clBackGroundLoadTask::Release(bool deleting)
{
    clTaskBase__vtable_init_00795600();      // 0x00795600
    if ((deleting & 1) != 0) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x0079A830 - copies a range of (object, ref) pairs into consecutive output
// pairs: retains the new ref block, releases the old one and frees it when
// both its counts drop to zero. Destination in EAX, begin in ECX, end is the
// stack argument; returns the advanced destination.
// @lift 0079A830
// @this ecx   (the range begin)
// @class RefPair
// @branches 6
// @indirect 1
// @extra 0x00 (the object load is `[edi]`, with no explicit +0 offset)
void **CopyRefRange(void **out, RefPair *begin, RefPair *end)
{
    if (begin == end)
        return out;
    do {
        u32 *ref = begin->ref;              // +0x04
        void *object = begin->object;       // +0x00
        if (ref != nullptr)
            ref[1]++;
        out[0] = object;
        u32 *old = (u32 *)out[1];
        out[1] = ref;
        if (old != nullptr) {
            u32 count = old[1] - 1;
            old[1] = count;
            if (old[0] == 0 && count == 0) {
                --g_liveBlockCount;
                g_free(old);
            }
        }
        begin++;
        out += 2;
    } while (begin != end);
    return out;
}
// 0x0079A890 - releases a range of (object, ref) pairs: decrements each ref
// block, frees it when both counts are zero and clears the slot. The live
// block counter is cached in EDI for the whole walk. Range begin in EAX, end
// on the stack.
// @lift 0079A890
// @this eax   (the range begin)
// @class RefPair
// @branches 5
// @indirect 1
void ReleaseRefRange(RefPair *begin, RefPair *end)
{
    if (begin == end)
        return;
    u32 liveBlocks = g_liveBlockCount;
    do {
        u32 *ref = begin->ref;              // +0x04
        if (ref != nullptr) {
            ref[1]--;
            if (ref[0] == 0 && ref[1] == 0) {
                liveBlocks--;
                g_free(ref);
            }
        }
        begin->ref = nullptr;
        begin++;
    } while (begin != end);
    g_liveBlockCount = liveBlocks;
}
// 0x006C13E0 - copies one (object, ref) pair out of the source and retains the
// ref block twice (once before the stores, once after), then releases the
// temporary pair through 0x0060D900. Source in ECX, out slot on the stack;
// returns the out slot.
// @lift 006C13E0
// @this ecx
// @class RefSourcePair
// @branches 4
// @indirect 0
// @extra 0x00 (the object load is `[ecx]`, with no explicit +0 offset)
RefPair *AcquireRefPair(RefSourcePair *source, RefPair *out)
{
    RefPair temporary;
    temporary.object = nullptr;
    temporary.ref = nullptr;
    u32 *ref = source->ref;                 // +0x04
    if (ref != nullptr && ref[0] != 0) {
        void *object = source->object;      // +0x00
        temporary.object = object;
        temporary.ref = ref;
        if (object != nullptr)
            ref[0]++;
        out->object = object;
        out->ref = ref;
        if (ref != nullptr)
            ref[0]++;
    } else {
        out->object = nullptr;
        out->ref = nullptr;
    }
    RefcountReleaseObject(&temporary);      // 0x0060D900
    return out;
}
// 0x00794D40 - background-load update: walks the live (object, ref) pair range,
// starts each not-yet-started load object once, and drops pairs whose object is
// missing or already busy. Dropping shifts the remaining range down by one pair
// and releases the tail pair and its control block. Object in ECX; one stack
// argument is passed but never read (ret 4).
// @lift 00794D40
// @this edi   (ecx at entry, moved to edi)
// @class clBackGroundLoadTaskFull
// @branches 17
// @indirect 3
// @delegated 0x04 0x150 0x154 (refcount block and toggled sub-object fields reached through ECX after it is reloaded)
void clBackGroundLoadTaskFull::Update()
{
    RefPair *end = (RefPair *)field20;              // +0x20
    if ((RefPair *)field1C == end)                  // +0x1C
        return;

    bool first = true;                             // [esp+0x13]
    RefPair *it = (RefPair *)field1C;
    do {
        RefPair pair = {};                         // [esp+0x14]
        AcquireRefPair((RefSourcePair *)it, &pair); // 0x006C13E0
        // the lift then clears a second temporary slot next to the pair

        BgLoadObject *obj = (BgLoadObject *)pair.object;
        if (obj != nullptr && obj->flag74 == 0) {   // +0x74
            if (obj->flag75 == 0 && first) {        // +0x75
                BgLoadSub *sub = obj->field08;      // +0x08
                if (sub != nullptr) {
                    sub->flag150 = 1;              // +0x150
                    sub->timer154 = 0x0A;           // +0x154
                }
                obj->flag75 = 1;
                if (obj->field08 != nullptr) {
                    if (obj->flag74 == 0)
                        Sub402DE0(obj);            // 0x00402DE0
                    if (obj->field08 != nullptr) {
                        Sub884F90(obj->field08, 1.0f);  // 0x00884F90
                        obj->field58.VCall2();          // virtual slot 2 at +0x58
                    }
                }
                sub = obj->field08;
                if (sub != nullptr) {
                    sub->flag150 = 0;
                    sub->timer154 = 0x0A;
                }
                first = false;
            }
            obj->flag75 = 0;
            it++;
            RefcountReleaseObject(&pair);          // 0x0060D900
        } else {
            // Drop this pair: shift the rest of the range down and release the
            // tail pair.
            RefPair *tail = (RefPair *)field20;
            CopyRefRange((void **)it, it + 1, tail);   // 0x0079A830
            ReleaseRefRange(tail - 1, tail);           // 0x0079A890
            field20 = (u8 *)field20 - 8;               // +0x20

            // The pair's control block loses one strong reference; at zero the
            // object is destroyed and the object and block are freed. (Which
            // stack slot is the block and which is the pair's second word is
            // not established; both are modelled as pair.ref.)
            u32 *block = pair.ref;
            if (block != nullptr) {
                --block[0];
                if (block[0] == 0) {
                    if (pair.object != nullptr) {
                        Sub402CD0(pair.object);         // 0x00402CD0
                        --g_liveBlockCount;             // 0x00EAF02C
                        g_free(pair.object);            // 0x00943480
                    }
                    --g_liveBlockCount;
                    g_free(block);
                }
            }
            pair.object = nullptr;
            pair.ref = nullptr;
        }
    } while (it != (RefPair *)field20);
}
}
