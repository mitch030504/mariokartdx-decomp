// B12-render continuation, render group: shared refs and draw-batch flush.
#include <cstdint>
#include "mkdx/render/RefsDraw.h"
#include "mkdx/render/RenderState.h"
namespace render {
using u32 = uint32_t;
// Reconstructed by the cont-backend pass (0x008B2F71 / 0x008B2F99).
u32* TableAAA538Set(u32* index, u32 value);
void TableAAA538Lookup(u32* index);
// Out-of-batch edge (tools/externals.tsv).
void* AcquireRef(void* value, void** slot); // 0x0074E100
// @lift 0074F8C0
// @branches 5
// @indirect 1   (release through vtable slot 0)
// @cc stdcall 2 (dst at [ebp+8], src at [ebp+0xC])
//
// Shared-pointer assignment: when the two pointers differ, the old object's
// strong count is decremented (unless 0 or -1), the old object is released
// through vtable slot 0 with argument 1 when the count reached 0, then the new
// pointer is stored and its count incremented unless -1. Each side is guarded
// by the AAA538 lock table (index 0).
void* AssignSharedRef(void** dst, void** src)
{
    void* old = *dst;                                    // 0x0074F8CB
    if (old == *src)                                     // 0x0074F8CD
        return dst;
    TableAAA538Set(reinterpret_cast<u32*>(dst), 0);      // 0x0074F8D6
    RefCountBlock* oldBlock = reinterpret_cast<RefCountBlock*>(old);
    uint32_t oldUses = oldBlock->uses;                    // 0x0074F8DB +0x04
    if (oldUses != 0 && oldUses != 0xFFFFFFFFu)           // 0x0074F8E0/E5
        oldBlock->uses = oldUses - 1;                     // 0x0074F8E8
    TableAAA538Lookup(reinterpret_cast<u32*>(dst));       // 0x0074F8F8
    if (oldUses == 0) {                                   // 0x0074F8FF
        void** vt = *reinterpret_cast<void***>(old);
        reinterpret_cast<void (*)(void*, int)>(vt[0])(old, 1); // 0x0074F909
    }
    void* fresh = *src;                                  // 0x0074F90E
    *dst = fresh;                                        // 0x0074F915
    TableAAA538Set(reinterpret_cast<u32*>(src), 0);      // 0x0074F917
    RefCountBlock* newBlock = reinterpret_cast<RefCountBlock*>(fresh);
    uint32_t newUses = newBlock->uses;                    // 0x0074F91C
    if (newUses != 0xFFFFFFFFu)                           // 0x0074F922
        newBlock->uses = newUses + 1;                     // 0x0074F925
    TableAAA538Lookup(reinterpret_cast<u32*>(src));       // 0x0074F92B
    return dst;                                          // 0x0074F932
}
// @lift 00847950
// @this ecx
// @class render::DrawBatchList
// @delegated 0x18 (owner byte, ECX repurposed as entry->field10)
// @extra 0x4 (entries base is read through EAX, not ECX)
// @branches 10
// @indirect 1   (per-entry draw callback)
// @cc cdecl 2 (list at [ebp+8], type in EAX, ret 4)
//
// Flush one per-type draw list: entries live at list->entries + type*0x80,
// 0x10 eight-byte slots. Each non-null slot is a singly linked chain of
// DrawBatchEntry. The low two bits of the global flag byte select entries by
// their +0x18 flags; an entry is drawn when the first filter passes and the
// owner at +0x10 has a zero +0x18 byte, by calling +0x14.
void FlushDrawBatch(DrawBatchList* list, u32 type)
{
    if (list->busy)                                      // 0x00847957 +0x08
        return;
    uint8_t flags = g_spriteFlagByte;                      // 0x0084795D [0xEAF4C8]
    uint8_t* slot = reinterpret_cast<uint8_t*>(list->entries) + type * 0x80; // 0x00847965
    for (int i = 0; i < 0x10; ++i, slot += 8) {            // 0x0084796B [ebp-4]
        DrawBatchEntry* entry = *reinterpret_cast<DrawBatchEntry**>(slot); // 0x0084797D
        while (entry) {
            uint32_t keep = 1;                            // 0x00847984
            if (flags & 1) {                              // 0x00847986
                if (!(entry->flags18 & 1))                   // 0x0084798A
                    keep = 0;                             // 0x0084798F
            }
            if (flags & 2) {                              // 0x00847991
                if (!(entry->flags18 & 2))                   // 0x00847996
                    goto next_entry;                      // 0x0084799A
            }
            if (keep != 1)                               // 0x0084799C
                goto next_entry;
            if (reinterpret_cast<uint8_t*>(entry->field10)[0x18] != 0) // 0x008479A3
                goto next_entry;
            entry->draw();                                // 0x008479AC +0x14
            flags = g_spriteFlagByte;                      // 0x008479AE
        next_entry:
            entry = entry->next;                          // 0x008479B4 +0x0C
        }
    }
}
// @lift 0074D110
// @this ebx
// @class render::SharedOwner
// @extra 0x8 (the shared reference is reached through LEA to ebx+8)
// @branches 4
// @indirect 1   (release through vtable slot 0)
// @cc stdcall 2 (self at [ebp+8], value in EAX)
//
// Store the raw count at +4, acquire the +8 shared reference from it, then
// release the previous count under the AAA538 lock. The null-self path still
// stores to +0x4C in the original (a null write); it is preserved.
void InitSharedRef(SharedOwner* self, RefCountBlock* value)
{
    self->field4 = value;                                // 0x0074D122
    void* acquired = AcquireRef(value, &self->field8);    // 0x0074D125
    AssignSharedRef(&self->field8, &acquired);            // 0x0074D12C
    if (self) {                                          // 0x0074D136
        uint32_t lockIndex = 0;                           // [ebp-4]
        TableAAA538Set(&lockIndex, 0);                    // 0x0074D13D
        RefCountBlock* block = reinterpret_cast<RefCountBlock*>(self->field4);
        uint32_t uses = block->uses;                      // 0x0074D142
        if (uses != 0 && uses != 0xFFFFFFFFu)             // 0x0074D147/4C
            block->uses = uses - 1;                       // 0x0074D14F
        TableAAA538Lookup(&lockIndex);                    // 0x0074D160
        if (uses == 0) {                                  // 0x0074D169
            void** vt = *reinterpret_cast<void***>(block);
            reinterpret_cast<void (*)(void*, int)>(vt[0])(block, 1); // 0x0074D173
        }
        self->field4C = nullptr;                         // 0x0074D175
    } else {
        self->field4C = nullptr;                         // 0x0074D183 (null in the original)
    }
}
}
