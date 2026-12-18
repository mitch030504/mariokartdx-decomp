// condition_resource_cont2.cpp - see
// include/mkdx/core/condition_resource_cont2.h.
#include "mkdx/core/condition_resource_cont2.h"
namespace mkdx {
// 0x0088D500 - vtable slot 5 of the 0x00A143F0 vtable: rebuilds the table at
// +0x2C..+0x38 from the descriptor at [ebp+8] and returns true.
//
// Shape: record stride (+0x30), count (+0x34) and base (+0x2C); allocate a
// count*8+4 block with the MSVC overflow-guarded operator new; construct the
// 8-byte elements (ctor 0x0088B8F0, dtor 0x00886CD0) with __ArrayConstruct;
// release the previous array through __ArrayUnwind + free; then fill the new
// array element by element (worker 0x008922C0, slot from 0x0088D750). When a
// malloc fails the CRT debug reporting at [0x0094365C]/[0x009434CC]/
// [0x00943658] runs instead of the second allocation. The exact container
// semantics of the two 8-byte blocks are not established; the control flow
// and every call are the lift's.
//
// SEH frame and /GS cookie epilogue are compiler scaffolding (not
// reconstructed).
// @lift 0088D500
// @this ebx   (ebx = ecx at entry)
// @class ConditionResourceFull
// @branches 8
// @indirect 9
// @extra 0x3C (the owner slot is only taken by lea)
bool ConditionResourceFull::RebuildTable(ConditionTableDescriptor *desc, void *)
{
    field30 = desc->field08;                    // +0x30
    u32 stride = desc->field04;
    u32 base = desc->field0C;
    u32 mid = field30 * stride + base;           // [esp+0x18]
    u32 limit = mid + stride * 8;                // [esp+0x1C]
    field2C = base;                             // +0x2C
    field34 = stride;                           // +0x34

    // MSVC overflow-guarded operator new(stride * 8 + 4): `mul` sets OF when
    // the high half is non-zero.
    u32 bytes = stride * 8;
    if (stride != 0 && bytes / 8 != stride)
        bytes = 0xFFFFFFFF;
    u32 *block = (u32 *)OperatorNew(bytes + 4);  // 0x00830CA0
    block[0] = stride;
    u32 *elements = block + 1;
    ArrayConstruct(elements, 8, stride, (void (*)(void *))0x0088B8F0,
                   (void *)0x00886CD0);         // 0x008C6920

    u32 *old = (u32 *)(uintptr_t)field38;
    field38 = (u32)(uintptr_t)elements;          // +0x38
    if (old != nullptr) {
        ArrayUnwind(old, 8, old[-1], (void (*)(void *))0x00886CD0);  // 0x008C69E3
        --g_liveBlockCount;
        g_free(old - 1);
    }

    u32 key = 0;                                // [esp+0x10]
    u32 saved20 = 0;                            // [esp+0x20] (written, never read)
    for (u32 i = 0; i < field34; i++) {
        void *node = g_iat943374(8);             // [0x00943374] malloc(8)
        if (node != nullptr) {
            u32 *table = (u32 *)(uintptr_t)field38;
            u32 index = table[i * 2];
            void *dst = (void *)(uintptr_t)(limit + index * 0xC * 4);
            key = (u32)(uintptr_t)ConditionElementWorker(dst, node);  // 0x008922C0
        } else {
            g_iat94365C(nullptr, nullptr);       // [0x0094365C]
            g_iat9434CC((void *)0x00EAB8A0, (void *)0x00A10178,
                        8, g_liveBlockCount);   // [0x009434CC]
            g_iat943658(0, (void *)0x00EAB8A0,
                        (void *)0x00A10168, 0x51000);  // [0x00943658]
            key = 0;
        }
        void *second = nullptr;
        if (key != 0) {
            ++g_liveBlockCount;
            second = g_iat943374(8);            // [0x00943374]
            if (second == nullptr) {
                g_iat94365C(nullptr, nullptr);   // [0x0094365C]
                g_iat9434CC((void *)0x00EAB8A0, (void *)0x00A10178,
                            8, g_liveBlockCount);  // [0x009434CC]
                g_iat943658(0, (void *)0x00EAB8A0,
                            (void *)0x00A10168, 0x51000);  // [0x00943658]
                second = nullptr;
            }
        }
        u32 *element = (u32 *)(uintptr_t)field38 + i * 2;
        u32 old0 = element[0];
        u32 old1 = element[1];
        element[1] = (u32)(uintptr_t)second;
        element[0] = key;
        u32 pair[2] = {old0, old1};
        ConditionElementDtor(pair);             // 0x00886CD0
        u32 offset = field30 * i + field2C;
        if (offset != 0)
            saved20 = offset;
        u32 *slot = (u32 *)SpriteAnimeTextureProducerHelper(pair, &field3C);  // 0x0088D750
        *slot = i;
    }
    (void)saved20;
    return true;
}
}
