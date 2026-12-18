// ConditionResource.cpp - see include/mkdx/core/ConditionResource.h.
#include "mkdx/core/ConditionResource.h"
namespace mkdx {
// 0x008831C0 - deleting destructor (vtable 0x00A143F0): runs the helper,
// then frees the object when the deleting flag is set. Returns the object.
// @lift 008831C0
// @this ecx
// @class ConditionResource
// @branches 1
// @indirect 1
void *ConditionResource::Release(bool deleting)
{
    ConditionResourceHelper8831F0(this);   // 0x008831F0
    if ((deleting & 1) != 0) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
namespace {
// Guest buffer 0x00EAB8A0: text of the allocation-failure report.
char s_mallocText[0x100];

// 0x0088B8F0 is the element constructor and the guest passes the cleanup
// routine 0x00886CD0 as its context word; the adapter keeps that pairing.
void ConditionEntryCtorAdapter(void *element)
{
    ConditionEntryCtor(element, (void *)ConditionEntryCleanup);
}
}  // namespace
// ---------------------------------------------------------------------------
// 0x0088D500 - ConditionResource::Rebuild (vtable slot 5).
//
// Copies the source descriptor into the resource, allocates a fresh array of
// 8-byte elements, installs it and releases the old one, then walks the
// source list: for each element it resolves the state node through
// 0x008922C0, swaps the array element for {state, pair}, cleans the old pair
// and records the element address in the map at +0x3C.
//
// `this` arrives in ECX (moved to EBX); arg1 (the descriptor) is the only
// stack argument used; ret 8. The SEH prologue (0x0088D506-0x0088D526) is
// compiler scaffolding and is not reconstructed.
// ---------------------------------------------------------------------------
// @lift 0088D500
// @this ebx (ConditionResource in ECX at entry, moved to EBX)
// @class ConditionResource
// @branches 8
// @indirect 9
// @extra 0x3C (map head: only its address is taken with lea)
bool ConditionResource::Rebuild(ConditionResourceSource *source)
{
    // 0x0088D52E-0x0088D557: publish the source descriptor.
    stride30 = source->stride;      // +0x30
    u32 count = source->count;       // +0x04, kept in ESI
    base2C = source->base;           // +0x2C
    count34 = count;                 // +0x34

    // 0x0088D547: [esp+0x18] = first source element, [esp+0x1C] = its end.
    u8 *srcFirst = base2C + count * stride30;
    u8 *srcEnd = srcFirst + count * 8;

    // 0x0088D55A-0x0088D577: allocate the new element array. The byte count
    // is the MSVC new[] cookie size: count*8 + 4, or -1 on overflow.
    u32 bytes = count * 8;
    u32 cookieSize = (count > 0x1FFFFFFFu) ? 0xFFFFFFFFu : bytes + 4;
    void *block = OperatorNew(cookieSize);   // 0x00830CA0
    if (block != 0) {
        *(u32 *)block = count;                // new[] cookie
        ArrayConstruct((char *)block + 4, 8, count, ConditionEntryCtorAdapter,
                       (void *)ConditionEntryCleanup);
    }
    u32 elementSlot = (u32)block;    // [esp+0x20], seeded with the block

    // 0x0088D5A5: install the new array and release the old one.
    ConditionElement *old = array38; // +0x38
    array38 = (ConditionElement *)((char *)block + 4);
    if (old != 0) {
        u32 oldCount = ((u32 *)old)[-1];
        ArrayUnwind(old, 8, oldCount, ConditionEntryCleanup);
        g_liveBlockCount--;
        g_free((char *)old - 4);       // 0x00943480
    }

    // 0x0088D5DB-0x0088D6F2: element loop.
    u32 i = 0;
    void *state = 0;
    while (i < count34) {
        // 0x0088D5EA: allocate the 8-byte state node.
        g_liveBlockCount++;
        void *node = g_malloc(8);      // 0x00943374
        if (node != 0) {
            // 0x0088D70F-0x0088D726: 0x008922C0 reads the source element's
            // first word as a key: 3*key goes to ECX and srcEnd + 12*key to
            // EDI (non-standard ABI); the new node is in ESI.
            u32 key = ((u32 *)srcFirst)[i * 2];
            state = ConditionResourceLookup(node, key * 3, srcEnd + key * 12);
        } else {
            // 0x0088D605: inlined operator-new failure tail.
            ChangeDisplaySettingsW(0, 0);
            Sprintf(s_mallocText, "malloc fail size(%d), cnt(%d)", 8,
                    (int)g_liveBlockCount);
            MessageBoxA(0, s_mallocText, "malloc error!!", 0x51000);
            state = 0;               // 0x0088D640
        }

        // 0x0088D648: replace array[i] with {state, incoming}.
        ConditionElement *slot = &array38[i];
        void *incoming = 0;
        if (state != 0) {
            g_liveBlockCount++;
            ConditionElement *pair = (ConditionElement *)g_malloc(8);
            if (pair != 0) {
                pair->first = 1;     // 0x0088D738
                pair->second = 0;
            } else {
                // 0x0088D66F: the same fatal tail, then a null pair.
                ChangeDisplaySettingsW(0, 0);
                Sprintf(s_mallocText, "malloc fail size(%d), cnt(%d)", 8,
                        (int)g_liveBlockCount);
                MessageBoxA(0, s_mallocText, "malloc error!!", 0x51000);
                pair = 0;
            }
            incoming = pair;
        }

        // 0x0088D6AD: save the old element, store the new one, clean the old.
        ConditionElement saved = *slot;
        slot->second = (u32)incoming;
        slot->first = (u32)state;
        ConditionEntryCleanup(&saved);  // 0x00886CD0

        // 0x0088D6CC: element address = base + i*stride. The guest keeps the
        // previous slot value when the sum is zero (a `je` after `add`).
        u32 element = (u32)base2C + i * stride30;
        if (element != 0) {
            elementSlot = element;
        }
        // 0x0088D6E3: the map is keyed by that element address; the mapped
        // value is the element index.
        *(u32 *)ConditionMapGetSlot(map3C, &elementSlot) = i;
        i++;
    }
    return true;
}
}
