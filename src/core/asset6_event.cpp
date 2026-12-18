// asset6_event.cpp - cont-asset6 event-data asset functions (see
// include/mkdx/core/asset_cont6.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept.
#include "mkdx/core/asset_cont6.h"
#include "mkdx/core/clLineManager.h"
namespace mkdx {
// The vector owner reached through the container argument: a begin/end pair
// at +0x10/+0x14 of 0x50-byte elements.
class EventVectorOwner {
public:
    u8 pad00[0x10];
    u32 field10;              // +0x10 begin
    u32 field14;              // +0x14 end
};
// The two string-copy slots used on the source elements and the destination
// records (0x80 bytes each, destination at +0x20 / +0xA0 of the record).
extern void (*g_iat943348)(u32 source, void *destination, u32 size);      // 0x00943348
extern void (*g_iat943464)(const char *source, void *destination, u32 size); // 0x00943464
void *Sub713230(void *container, u32 end);              // 0x00713230
void Sub7132A0(void *newEnd, u32 end, void *container); // 0x007132A0
void Sub71FF10(void *vector, u32 index);                // 0x0071FF10
void AssetBootLimitLoad(void *a, void *b, u32 size, u32 one);   // 0x0071DDF0
void ArrayConstruct(void *data, u32 size, u32 count, void *a, void *b);   // 0x008C6920
void ArrayUnwind(void *data, u32 size, u32 count, void *dtor);           // 0x008C69E3
// Another vector owner shape (begin/end at +0x00/+0x04, array at +0x20) used
// by 0071F590; elements are 0x58 bytes and the records 0x78 bytes.
class EventBinVectorOwner {
public:
    u32 begin;                // +0x00
    u32 end;                  // +0x04
    u8 pad08[0x18];
    u32 field20;              // +0x20
};
void *Sub720110(void *container, u32 end);              // 0x00720110
void Sub712600(void *newEnd, u32 end, void *container); // 0x00712600
void Sub71FD90(void *vector, u32 index);                // 0x0071FD90
// [cont-asset6: next function]
// 0x0071F850 - event data-list load (symbol map
// asset_event_ta_data_list_bin_0071F850). Two stack arguments (container at
// [ebp+8], index at [ebp+0xC], ret 8). It shrinks the 0x50-byte element vector
// to its live end, reserves the index, allocates count*0x134 bytes for the
// records, copies the element strings (0x80-byte slots at +0x20/+0xA0), then
// releases the vector and either opens the two path strings or submits the
// records to 0x0071DDF0; the record array is unwound and freed at the end.
// @lift 0071F850
// @this none
// @branches 8
// @indirect 6
void EventDataListLoad(void *container, u32 index)
{
    u8 *containerBytes = (u8 *)container;
    EventVectorOwner *owner = *(EventVectorOwner **)containerBytes;

    // 0071F879: shrink the vector to its live end.
    if (owner->field10 != owner->field14) {
        void *newEnd = Sub713230(container, owner->field14);   // 0x00713230
        Sub7132A0(newEnd, owner->field14, container);           // 0x007132A0
        owner->field14 = (u32)(uintptr_t)newEnd;
    }

    // 0071F8A6: reserve the requested index.
    Sub71FF10((void *)(uintptr_t)(*(u32 *)containerBytes + 0x10), index);  // 0x0071FF10

    // 0071F8B4: element count = (end - begin) / 0x50.
    u8 *vector = *(u8 **)containerBytes;
    u32 count = (*(u32 *)(vector + 0x14) - *(u32 *)(vector + 0x10)) / 0x50;

    // 0071F8D1: count * 0x134 bytes with the mul/seto overflow guard.
    u32 size = count * 0x134;
    bool overflow = (count != 0) && (size / 0x134 != count);
    u32 allocation = (u32)(uintptr_t)OperatorNew(overflow ? 0xFFFFFFFFu : size);  // 0x00830CA0

    // 0071F8FF: header {count} + ArrayConstruct over the element records.
    u32 array = 0;
    if (allocation != 0) {
        *(u32 *)(uintptr_t)allocation = count;
        u32 data = allocation + 4;
        ArrayConstruct((void *)(uintptr_t)data, 0x134, count,
                       (void *)0x0071E030, (void *)0x00625D90);   // 0x008C6920
        array = data;
    }

    // 0071F931: copy each 0x50-byte element into its 0x134-byte record.
    if (count > 0) {
        u8 *destination = (u8 *)(uintptr_t)(array + 0x14);
        u32 remaining = count;          // [ebp+0xC]
        u32 offset = 0;
        do {
            u8 *source = *(u8 **)containerBytes;
            source = *(u8 **)(source + 0x10) + offset;
            g_iat943348(*(u32 *)(source + 0x00), destination - 0x10, 0xA);  // [0x943348]
            g_iat943348(*(u32 *)(source + 0x08), destination, 0xA);
            g_iat943348(*(u32 *)(source + 0x10), destination + 0x10, 0xA);
            u8 *text = source + 0x18;
            g_iat943464((*(u32 *)(text + 0x14) >= 0x10)
                            ? *(const char **)text : (const char *)text,
                        destination + 0x20, 0x80);       // [0x943464]
            text = source + 0x34;
            g_iat943464((*(u32 *)(text + 0x14) >= 0x10)
                            ? *(const char **)text : (const char *)text,
                        destination + 0xA0, 0x80);
            offset += 0x50;
            destination += 0x134;
            remaining--;
        } while (remaining != 0);
    }

    // 0071F9EB: the vector is now released.
    u8 *vector2 = *(u8 **)containerBytes;
    if (*(u32 *)(vector2 + 0x10) == *(u32 *)(vector2 + 0x14)) {
        // 0071F9F5: two path strings and FileOpenPair.
        GuestString name;
        name.capacity = 0xF;
        name.size = 0;
        name.data.sso[0] = 0;
        StringAssign(&name, (const char *)0x009EE80C, 0x16);   // 0x00404BA0
        GuestString base;
        base.capacity = 0xF;
        base.size = 0;
        base.data.sso[0] = 0;
        StringAssign(&base, (const char *)0x009B0C88, 0xA);    // 0x00404BA0
        FileOpenPair(&name, &base);                            // 0x00850B00
    } else {
        // 0071FA4C: submit the records (count * 0x134 bytes).
        u32 n = (*(u32 *)(vector2 + 0x14) - *(u32 *)(vector2 + 0x10)) / 0x50;
        AssetBootLimitLoad((void *)0x009EE80C, (void *)0x009B0C88,
                           n * 0x134, 9);                     // 0x0071DDF0
    }

    // 0071FA81: unwind and free the record array.
    if (array != 0) {
        void *header = (void *)(uintptr_t)(array - 4);
        u32 elements = *(u32 *)(uintptr_t)(array - 4);
        ArrayUnwind(header, 0x134, elements,
                    (void *)0x00625D90);                     // 0x008C69E3
        g_liveBlockCount--;                                  // 0x00EAF02C
        g_free(header);                                      // 0x00943480
    }
}
// 0x0071F590 - event data-list load of the second container shape (symbol map
// asset_event_data_list_bin_0071F590). Two stack arguments (container at
// [ebp+8], index at [ebp+0xC], ret 8). The 0x58-byte element vector is shrunk,
// the index reserved, its +0x20 array unwound and rebuilt as 0x78-byte
// records (count*0x78 bytes, ArrayConstruct), the element strings copied into
// the records, and the records either submitted to 0x0071DDF0 or - for an
// empty vector - handed to FileOpenPair through two path strings.
// @lift 0071F590
// @this none
// @branches 9
// @indirect 6
void EventDataListLoadBin(void *container, u32 index)
{
    u8 *containerBytes = (u8 *)container;
    EventBinVectorOwner *owner = *(EventBinVectorOwner **)containerBytes;

    // 0071F5B9: shrink the vector to its live end.
    if (owner->begin != owner->end) {
        void *newEnd = Sub720110(container, owner->end);   // 0x00720110
        Sub712600(newEnd, owner->end, container);           // 0x00712600
        owner->end = (u32)(uintptr_t)newEnd;
    }

    // 0071F5E5: reserve the index.
    Sub71FD90(owner, index);                               // 0x0071FD90

    // 0071F5F2: unwound old array at +0x20.
    if (owner->field20 != 0) {
        void *base = (void *)(uintptr_t)(owner->field20 - 4);
        u32 elements = *(u32 *)(uintptr_t)(owner->field20 - 4);
        ArrayUnwind(base, 0x78, elements, (void *)0x00625D90);   // 0x008C69E3
        g_liveBlockCount--;                                // 0x00EAF02C
        g_free(base);                                      // 0x00943480
        owner->field20 = 0;                                // 0071F625
    }

    // 0071F62C: record count = (end - begin) / 0x58.
    u32 count = (owner->end - owner->begin) / 0x58;

    // 0071F648: count * 0x78 bytes with the mul/seto overflow guard.
    u32 size = count * 0x78;
    bool overflow = (count != 0) && (size / 0x78 != count);
    u32 allocation = (u32)(uintptr_t)OperatorNew(overflow ? 0xFFFFFFFFu : size);  // 0x00830CA0

    // 0071F679: header {count} + ArrayConstruct.
    u32 array = 0;
    if (allocation != 0) {
        *(u32 *)(uintptr_t)allocation = count;
        u32 data = allocation + 4;
        ArrayConstruct((void *)(uintptr_t)data, 0x78, count,
                       (void *)0x0071DFC0, (void *)0x00625D90);   // 0x008C6920
        array = data;
    }

    // 0071F69C: publish the array.
    owner->field20 = array;                // +0x20

    // 0071F6A3: copy each 0x58-byte element into its 0x78-byte record.
    if ((s32)count > 0) {
        u32 remaining = count;             // [ebp+8]
        u32 sourceOffset = 0;
        u32 destinationOffset = 0;
        do {
            u8 *source = (u8 *)(uintptr_t)(owner->begin + sourceOffset);
            u8 *destination = (u8 *)(uintptr_t)(owner->field20 + destinationOffset);
            g_iat943348(*(u32 *)(source + 0x00), destination + 0x00, 0xA);   // [0x943348]
            g_iat943348(*(u32 *)(source + 0x08), destination + 0x10, 0xA);
            g_iat943348(*(u32 *)(source + 0x10), destination + 0x20, 0xA);
            u8 *text = source + 0x20;
            g_iat943464((*(u32 *)(text + 0x14) >= 0x10)
                            ? *(const char **)text : (const char *)text,
                        destination + 0x35, 0x20);         // [0x943464]
            text = source + 0x3C;
            g_iat943464((*(u32 *)(text + 0x14) >= 0x10)
                            ? *(const char **)text : (const char *)text,
                        destination + 0x55, 0x20);
            *(u32 *)(destination + 0x30) = *(u32 *)(source + 0x18);
            *(u8 *)(destination + 0x34) = *(u8 *)(source + 0x1C);
            sourceOffset += 0x58;
            destinationOffset += 0x78;
            remaining--;
        } while (remaining != 0);
    }

    // 0071F779: submit or open.
    if (owner->begin == owner->end) {
        // 0071F782: two path strings and FileOpenPair.
        GuestString name;
        name.capacity = 0xF;
        name.size = 0;
        name.data.sso[0] = 0;
        StringAssign(&name, (const char *)0x009EE7F8, 0x13);   // 0x00404BA0
        GuestString base;
        base.capacity = 0xF;
        base.size = 0;
        base.data.sso[0] = 0;
        StringAssign(&base, (const char *)0x009B0C88, 0xA);    // 0x00404BA0
        FileOpenPair(&name, &base);                            // 0x00850B00
    } else {
        // 0071F7F3: submit the records (count * 0x78 bytes).
        u32 n = (owner->end - owner->begin) / 0x58;
        AssetBootLimitLoad((void *)0x009EE7F8, (void *)0x009B0C88,
                           n * 0x78, 9);                     // 0x0071DDF0
    }
}
}
