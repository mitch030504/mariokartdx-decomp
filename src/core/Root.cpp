// Root.cpp - see include/mkdx/core/Root.h.
//
// Group Root of the B09-core partition: chained boolean gates. Every function
// returns its result in AL.
#include "mkdx/core/Root.h"
#include "mkdx/core/Base.h"
#include "mkdx/core/UpdateInfo.h"
namespace mkdx {
void *g_blockPool;
u32 g_blockBytes;
void *g_poolEC2B68;
// ---------------------------------------------------------------------------
// Continuation: the entry-gate family, the list allocators and the type
// dispatch walkers. The gate functions are the per-tag handlers of the
// dispatch tables read from the PE (see the switch comments below).
// ---------------------------------------------------------------------------
// Shared inline pool-allocation protocol of this family: [0x00EC2B50] pool
// object, vtable slot 1 (bytes+0x10, 0), block header stamp, byte counter at
// [0x00EC2B28]. Returns the payload pointer (block+0x10) or null.
static u32 *RootAlloc(u32 bytes)
{
    if ((s32)bytes <= 0)
        return nullptr;
    void **object = (void **)g_blockPool;                // [0x00EC2B50]
    void *vt = object[0];
    void *(*alloc)(u32, u32) = (void *(*)(u32, u32))((void **)vt)[1];
    u32 *block = (u32 *)alloc(bytes + 0x10, 0);
    if (block == nullptr)
        return nullptr;
    block[0] = bytes;
    block[1] = 0;
    g_blockBytes += bytes;                              // [0x00EC2B28]
    return block + 4;
}
// 0x008A0870 - gate for entry type 8: allocate the +0x30 block, check
// 0x008A17D0(+0x38, +0x08), then dispatch vtable slot 6 (offset +0x18) with
// this in ECX and arg on the stack. this arrives in EAX.
// @lift 008A0870
// @this edi   (edi = eax at entry)
// @class RootNode
// @branches 3
// @indirect 1
// @extra 0x00
bool RootNode::CheckEntryA(u32 arg)
{
    if (!AllocateBlock(field30, (SlotOwner *)this))      // +0x30, 0x008A1580
        return false;
    if (!Sub8A17D0(field38, field08))                    // +0x38, +0x08
        return false;
    void *vt = vtable;                                  // +0x00
    bool (*slot6)(void *, u32) = (bool (*)(void *, u32))((void **)vt)[6];
    if (!slot6(this, arg))                              // vtable +0x18
        return false;
    return true;
}
// 0x008A0AC0 - gate for entry type 9: allocate via 0x008A19C0(+0x2C, this),
// check 0x008A1A20(+0x34, +0x08), then vtable slot 6.
// @lift 008A0AC0
// @this edi   (edi = eax at entry)
// @class RootNode
// @branches 3
// @indirect 1
// @extra 0x00
bool RootNode::CheckEntryB(u32 arg)
{
    if (!AllocateChildren0x60A(field2C, this))           // +0x2C, 0x008A19C0
        return false;
    if (!Sub8A1A20(field34, field08))                    // +0x34, +0x08
        return false;
    void *vt = vtable;                                  // +0x00
    bool (*slot6)(void *, u32) = (bool (*)(void *, u32))((void **)vt)[6];
    if (!slot6(this, arg))
        return false;
    return true;
}
// 0x008A0CF0 - gate for entry type 10: allocate via 0x008A1C20(+0xC4, this),
// check 0x008A1C80(+0xCC, +0x08), then vtable slot 6.
// @lift 008A0CF0
// @this edi   (edi = eax at entry)
// @class RootNode
// @branches 3
// @indirect 1
// @extra 0x00
bool RootNode::CheckEntryC(u32 arg)
{
    if (!Sub8A1C20(fieldC4, (u32)this))                       // +0xC4, 0x008A1C20
        return false;
    if (!Sub8A1C80(fieldCC, field08))                    // +0xCC, +0x08
        return false;
    void *vt = vtable;                                  // +0x00
    bool (*slot6)(void *, u32) = (bool (*)(void *, u32))((void **)vt)[6];
    if (!slot6(this, arg))
        return false;
    return true;
}
// 0x008A0EA0 - gate for entry type 11: same chain as 0x008A0870 but the
// middle predicate is 0x008A1DE0.
// @lift 008A0EA0
// @this edi   (edi = eax at entry)
// @class RootNode
// @branches 3
// @indirect 1
// @extra 0x00
bool RootNode::CheckEntryD(u32 arg)
{
    if (!AllocateBlock(field30, (SlotOwner *)this))      // +0x30
        return false;
    if (!Sub8A1DE0(field38, field08))                    // +0x38, +0x08
        return false;
    void *vt = vtable;                                  // +0x00
    bool (*slot6)(void *, u32) = (bool (*)(void *, u32))((void **)vt)[6];
    if (!slot6(this, arg))
        return false;
    return true;
}
// 0x008A1040 - gate for entry type 12: allocate via 0x008A1FD0(+0x3C, this),
// check 0x008A2030(+0x44, +0x08), then vtable slot 6.
// @lift 008A1040
// @this edi   (edi = eax at entry)
// @class RootNode
// @branches 3
// @indirect 1
// @extra 0x00
bool RootNode::CheckEntryE(u32 arg)
{
    if (!AllocateChildren0x60B(field3C, this))           // +0x3C, 0x008A1FD0
        return false;
    if (!Sub8A2030(field44, field08))                    // +0x44, +0x08
        return false;
    void *vt = vtable;                                  // +0x00
    bool (*slot6)(void *, u32) = (bool (*)(void *, u32))((void **)vt)[6];
    if (!slot6(this, arg))
        return false;
    return true;
}
// 0x008A19C0 - allocates count*0x60 bytes and stores the payload at
// owner+0x28. The count arrives in EAX, the owner on the stack (ret 4).
// @lift 008A19C0
// @this eax
// @class RootNode
// @branches 2
// @indirect 1
// @delegatedGlobals 0xEC2B28, 0xEC2B50
// @delegated 0x04
// @extra 0x28
bool RootNode::AllocateChildren0x60A(u32 count, RootNode *owner)
{
    u32 bytes = count * 0x60;                            // lea [eax+eax*2]; shl 5
    u32 *block = RootAlloc(bytes);
    owner->field28 = (u32)block;                         // +0x28
    return block != nullptr;
}
// 0x008A1FD0 - identical to 0x008A19C0 but stores the payload at owner+0x38.
// @lift 008A1FD0
// @this eax
// @class RootNode
// @branches 2
// @indirect 1
// @delegatedGlobals 0xEC2B28, 0xEC2B50
// @delegated 0x04
// @extra 0x38
bool RootNode::AllocateChildren0x60B(u32 count, RootNode *owner)
{
    u32 bytes = count * 0x60;                            // lea [eax+eax*2]; shl 5
    u32 *block = RootAlloc(bytes);
    owner->field38 = (u32)block;                         // +0x38
    return block != nullptr;
}
// 0x008A5370 - allocates count*0xC bytes and stores the payload at
// owner+0x108. Count in EAX, owner on the stack (ret 4).
// @lift 008A5370
// @this eax
// @class RootNode
// @branches 3
// @indirect 1
// @delegatedGlobals 0xEC2B28, 0xEC2B50
// @delegated 0x04
// @extra 0x108
bool RootNode::AllocateChildren0x0C(u32 count, RootNode *owner)
{
    if ((s32)count <= 0) {                               // test eax, eax; jg
        owner->field108 = 0;                             // +0x108
        return false;                                   // xor al, al
    }
    u32 bytes = count * 0xC;                             // *3, *2, *2
    u32 *block = RootAlloc(bytes);
    owner->field108 = (u32)block;                        // +0x108
    return block != nullptr;
}
// 0x008A2840 - allocates the +0xA8 block (count*0x34 bytes) and the +0xAC
// block (count*4 bytes), zeroes the first, and returns whether both exist.
// Count in EAX, owner on the stack (ret 4).
// @lift 008A2840
// @this eax
// @class RootNode
// @branches 7
// @indirect 2
// @delegatedGlobals 0xEC2B28, 0xEC2B50
// @delegated 0x04
// @extra 0xA8, 0xAC
bool RootNode::AllocateChildrenA8(u32 count, RootNode *owner)
{
    u32 firstBytes = count * 0x34;                       // imul edi, edi, 0x34
    owner->fieldA8 = (u32)RootAlloc(firstBytes);         // +0xA8
    u32 secondBytes = count * 4;                         // add esi,esi twice
    owner->fieldAC = (u32)RootAlloc(secondBytes);        // +0xAC
    if (owner->fieldA8 != 0)                             // +0xA8
        Memset((void *)owner->fieldA8, 0, firstBytes);   // 0x008C6F7E
    if (owner->fieldA8 == 0 || owner->fieldAC == 0)      // +0xA8, +0xAC
        return false;
    return true;
}
// 0x008A2FF0 - allocates the four state tables of the node:
// +0xC0 count*0xF8, +0xC4 count*4, +0xC8 count*4, +0xD0 (+0x14)*count.
// Calls 0x004BEAE0 when flag +0x0C is set and +0xC0 exists, then requires the
// tables to exist (the +0xD0 one only when +0x14 is non-zero). this in EDI.
// @lift 008A2FF0
// @this edi
// @class RootNode
// @branches 17
// @indirect 4
// @delegatedGlobals 0xEC2B28, 0xEC2B50
bool RootNode::AllocateTablesC0(u32 count)
{
    fieldC0 = (u32)RootAlloc(count * 0xF8);              // +0xC0
    fieldC4 = (u32)RootAlloc(count * 4);                 // +0xC4
    fieldC8 = (u32)RootAlloc(count * 4);                 // +0xC8
    fieldD0 = (u32)RootAlloc(field14 * count);           // +0xD0, +0x14
    if (flag0C != 0 && fieldC0 != 0)                      // +0x0C, +0xC0
        Sub4BEAE0();                                    // 0x004BEAE0
    if (field14 != 0) {                                  // +0x14
        if (fieldC0 == 0 || fieldC4 == 0 || fieldC8 == 0 || fieldD0 == 0)
            return false;
    } else {
        if (fieldC0 == 0 || fieldC4 == 0 || fieldC8 == 0)
            return false;
    }
    return true;
}
// The walkers below share one shape: iterate the type-tagged entry array,
// form the child pointer as base + *(int16*)offsets, and run the per-type
// handler. The switch case values come from the PE byte table at the address
// in each function's comment; every unlisted value takes the default branch.
// 0x008A26D0 - full check of the +0x04 list (bounded to 0x40 entries) against
// the +0xCC child base / +0x18 offset array. ret 8: this = [ebp+8], arg = [ebp+0xC].
// @lift 008A26D0
// @this edi   (edi = [ebp+8])
// @class RootNode
// @branches 18
// @indirect 0
// @extra 0x18
bool RootNode::CheckAll(u32 arg)
{
    if (fieldCC == 0)                                   // +0xCC
        return true;
    EntryList *list = field04;                           // +0x04
    u32 count = list->count10;                           // +0x10
    u32 limit = 0x40;
    if ((s32)(count - 0x40) < 0)
        limit = count;
    if (limit == 0)
        return true;
    s16 *offsets = (s16 *)&field18;                      // +0x18
    for (u32 i = 0; i < limit; ++i) {
        Entry *entry = (Entry *)list->items14[i];        // +0x14
        RootNode *child = (RootNode *)(fieldCC + (s32)*offsets);  // +0xCC
        bool ok;
        // switch table: byte table 0x008A2813 -> jump table 0x008A27E0
        switch (entry->type00) {                        // +0x00
        case 0: case 1: case 3: case 23:
            ok = child->CanDispatch(arg);               // 0x008A0240
            break;
        case 7:
            ok = child->CanUpdate(arg);                 // 0x008A06E0
            break;
        case 8:  ok = child->CheckEntryA(arg); break;    // 0x008A0870
        case 9:  ok = child->CheckEntryB(arg); break;    // 0x008A0AC0
        case 10: ok = child->CheckEntryC(arg); break;    // 0x008A0CF0
        case 11: ok = child->CheckEntryD(arg); break;    // 0x008A0EA0
        case 12: ok = child->CheckEntryE(arg); break;    // 0x008A1040
        case 22:
            ok = child->CheckAllDirect(arg);            // 0x008A24A0
            break;
        case 38:
            ok = child->CanDispatchAlt(arg);            // 0x008A0610
            break;
        default:
            ok = true;
            break;
        }
        if (!ok)
            return false;
        ++offsets;
    }
    return true;
}
// 0x008A2E80 - same dispatch as 0x008A26D0, with this in ECX and ret 4.
// @lift 008A2E80
// @this edi   (edi = ecx at entry)
// @class RootNode
// @branches 18
// @indirect 0
// @extra 0x18
bool RootNode::CheckAllAlt(u32 arg)
{
    if (fieldCC == 0)                                   // +0xCC
        return true;
    EntryList *list = field04;                           // +0x04
    u32 count = list->count10;                           // +0x10
    u32 limit = 0x40;
    if ((s32)(count - 0x40) < 0)
        limit = count;
    if (limit == 0)
        return true;
    s16 *offsets = (s16 *)&field18;                      // +0x18
    for (u32 i = 0; i < limit; ++i) {
        Entry *entry = (Entry *)list->items14[i];        // +0x14
        RootNode *child = (RootNode *)(fieldCC + (s32)*offsets);  // +0xCC
        bool ok;
        // switch table: byte table 0x008A2FC3 -> jump table 0x008A2F90
        switch (entry->type00) {
        case 0: case 1:
            ok = child->CanDispatch(arg);               // 0x008A0240
            break;
        case 7:
            ok = child->CanUpdate(arg);                 // 0x008A06E0
            break;
        case 8:  ok = child->CheckEntryA(arg); break;
        case 9:  ok = child->CheckEntryB(arg); break;
        case 10: ok = child->CheckEntryC(arg); break;
        case 11: ok = child->CheckEntryD(arg); break;
        case 12: ok = child->CheckEntryE(arg); break;
        case 22:
            ok = child->CheckAllDirect(arg);            // 0x008A24A0
            break;
        case 23:
            ok = child->CanDispatch(arg);               // 0x008A0240
            break;
        case 38:
            ok = child->CanDispatchAlt(arg);            // 0x008A0610
            break;
        default:
            ok = true;
            break;
        }
        if (!ok)
            return false;
        ++offsets;
    }
    return true;
}
// 0x008A24A0 - gate every entry of the second list (+0x94, count +0x98)
// against the +0x8C child base / +0x0C offset array. this in EDI, ret 4.
// @lift 008A24A0
// @this edi
// @class RootNode
// @branches 12
// @indirect 0
// @extra 0x0C
bool RootNode::CheckAllDirect(u32 arg)
{
    if (field8C == 0)                                   // +0x8C
        return true;
    if (field98 == 0)                                   // +0x98
        return true;
    void **items = *(void ***)(field94 + 4);             // +0x94, array at +0x04
    s16 *offsets = (s16 *)&field0C;                      // +0x0C
    for (u32 i = 0; i < field98; ++i) {                   // +0x98
        Entry *entry = (Entry *)items[i];
        RootNode *child = (RootNode *)(field8C + (s32)*offsets);  // +0x8C
        bool ok;
        // switch table: byte table 0x008A257D -> jump table 0x008A255C
        switch (entry->type00) {
        case 0: case 1: case 2: case 3:
            ok = child->CanDispatch(arg);               // 0x008A0240
            break;
        case 7:
            ok = child->CanUpdate(arg);                 // 0x008A06E0
            break;
        case 8:  ok = child->CheckEntryA(arg); break;
        case 9:  ok = child->CheckEntryB(arg); break;
        case 10: ok = child->CheckEntryC(arg); break;
        case 11: ok = child->CheckEntryD(arg); break;
        case 12: ok = child->CheckEntryE(arg); break;
        default:
            ok = true;
            break;
        }
        if (!ok)
            return false;
        ++offsets;
    }
    return true;
}
// 0x0089F480 - sums the recursive count of the second list: per entry type,
// either 0x0089F8A0(child) or 1 or nothing. this in ESI, ret 0.
// @lift 0089F480
// @this esi
// @class RootNode
// @branches 6
// @indirect 0
// @extra 0x0C
u32 RootNode::SumChildrenA()
{
    u32 sum = 0;
    if (field8C == 0)                                   // +0x8C
        return 0;
    if (field98 == 0)                                   // +0x98
        return 0;
    void **items = *(void ***)(field94 + 4);             // +0x94, array at +0x04
    s16 *offsets = (s16 *)&field0C;                      // +0x0C
    for (u32 i = 0; i < field98; ++i) {
        Entry *entry = (Entry *)items[i];
        RootNode *child = (RootNode *)(field8C + (s32)*offsets);
        // switch table: byte table 0x0089F4F5 -> jump table 0x0089F4E8
        switch (entry->type00) {
        case 0: case 1: case 2: case 3:
            sum += child->SumChildrenD();               // 0x0089F8A0
            break;
        case 7: case 8: case 9: case 10: case 11: case 12:
            ++sum;
            break;
        default:
            break;
        }
        ++offsets;
    }
    return sum;
}
// 0x0089F600 - like 0x0089F480: type 0-3 -> 0x0089F9A0(child), type 7-12 ->
// virtual slot 1 of the child, summed.
// @lift 0089F600
// @this esi
// @class RootNode
// @branches 6
// @indirect 1
// @extra 0x00, 0x0C
u32 RootNode::SumChildrenB()
{
    u32 sum = 0;
    if (field8C == 0)
        return 0;
    if (field98 == 0)
        return 0;
    void **items = *(void ***)(field94 + 4);
    s16 *offsets = (s16 *)&field0C;
    for (u32 i = 0; i < field98; ++i) {
        Entry *entry = (Entry *)items[i];
        RootNode *child = (RootNode *)(field8C + (s32)*offsets);
        // switch table: byte table 0x0089F67D -> jump table 0x0089F670
        switch (entry->type00) {
        case 0: case 1: case 2: case 3:
            sum += child->SumChildrenE();               // 0x0089F9A0
            break;
        case 7: case 8: case 9: case 10: case 11: case 12: {
            void *vt = child->vtable;                   // +0x00
            u32 (*slot1)(void *) = (u32 (*)(void *))((void **)vt)[1];
            sum += slot1(child);
            break;
        }
        default:
            break;
        }
        ++offsets;
    }
    return sum;
}
// 0x0089F6A0 - like 0x0089F480: type 0-3 -> 0x0089FAA0(child), type 7-12 ->
// virtual slot 2 of the child, summed.
// @lift 0089F6A0
// @this esi
// @class RootNode
// @branches 6
// @indirect 1
// @extra 0x00, 0x0C
u32 RootNode::SumChildrenC()
{
    u32 sum = 0;
    if (field8C == 0)
        return 0;
    if (field98 == 0)
        return 0;
    void **items = *(void ***)(field94 + 4);
    s16 *offsets = (s16 *)&field0C;
    for (u32 i = 0; i < field98; ++i) {
        Entry *entry = (Entry *)items[i];
        RootNode *child = (RootNode *)(field8C + (s32)*offsets);
        // switch table: byte table 0x0089F71D -> jump table 0x0089F710
        switch (entry->type00) {
        case 0: case 1: case 2: case 3:
            sum += child->SumChildrenF();               // 0x0089FAA0
            break;
        case 7: case 8: case 9: case 10: case 11: case 12: {
            void *vt = child->vtable;                   // +0x00
            u32 (*slot2)(void *) = (u32 (*)(void *))((void **)vt)[2];
            sum += slot2(child);
            break;
        }
        default:
            break;
        }
        ++offsets;
    }
    return sum;
}
// 0x0089D480 - sums over the first list (+0x04, count +0xCC bounded to 0x40):
// type 0-1 -> 0x0089F8A0, 7-12 -> 1, 22 -> 0x0089F480, 23 -> 0x0089F8A0,
// others -> 0x0089F8A0. this = [ebp+8], ret 4.
// @lift 0089D480
// @this esi   (esi = [ebp+8])
// @class RootNode
// @branches 11
// @indirect 0
// @extra 0x18
u32 RootNode::SumTreeA(RootNode *self)
{
    u32 sum = 0;
    if (self->fieldCC == 0)                             // +0xCC
        return 0;
    EntryList *list = self->field04;                    // +0x04
    u32 count = list->count10;                          // +0x10
    u32 limit = 0x40;
    if ((s32)(count - 0x40) < 0)
        limit = count;
    if (limit == 0)
        return 0;
    s16 *offsets = (s16 *)&self->field18;                // +0x18
    for (u32 i = 0; i < limit; ++i) {
        Entry *entry = (Entry *)list->items14[i];        // +0x14
        RootNode *child = (RootNode *)(self->fieldCC + (s32)*offsets);
        // switch table: byte table 0x0089D553 -> jump table 0x0089D534
        switch (entry->type00) {
        case 0: case 1:
            sum += child->SumChildrenD();               // 0x0089F8A0
            break;
        case 7: case 8: case 9: case 10: case 11: case 12:
            ++sum;
            break;
        case 22:
            sum += child->SumChildrenA();               // 0x0089F480
            break;
        case 23:
            sum += child->SumChildrenD();               // 0x0089F8A0
            break;
        case 38:
            sum += child->SumChildrenD() + 1;           // 0x0089F8A0 (lea edi,[edi+eax+1])
            break;
        default:
            break;
        }
        ++offsets;
    }
    return sum;
}
// 0x0089D6D0 - like 0x0089D480 over the same list: type 0-1 -> 0x0089F9A0,
// 7-12 -> virtual slot 1, 22 -> 0x0089F600.
// @lift 0089D6D0
// @this esi   (esi = [ebp+8])
// @class RootNode
// @branches 10
// @indirect 1
// @extra 0x00, 0x18
u32 RootNode::SumTreeB(RootNode *self)
{
    u32 sum = 0;
    if (self->fieldCC == 0)
        return 0;
    EntryList *list = self->field04;
    u32 count = list->count10;
    u32 limit = 0x40;
    if ((s32)(count - 0x40) < 0)
        limit = count;
    if (limit == 0)
        return 0;
    s16 *offsets = (s16 *)&self->field18;
    for (u32 i = 0; i < limit; ++i) {
        Entry *entry = (Entry *)list->items14[i];
        RootNode *child = (RootNode *)(self->fieldCC + (s32)*offsets);
        // switch table: byte table 0x0089D79F -> jump table 0x0089D784
        switch (entry->type00) {
        case 0: case 1:
            sum += child->SumChildrenE();               // 0x0089F9A0
            break;
        case 7: case 8: case 9: case 10: case 11: case 12: {
            void *vt = child->vtable;
            u32 (*slot1)(void *) = (u32 (*)(void *))((void **)vt)[1];
            sum += slot1(child);
            break;
        }
        case 22:
            sum += child->SumChildrenB();               // 0x0089F600
            break;
        case 38:
            sum += child->SumChildrenE();               // 0x0089F9A0
            break;
        default:
            break;
        }
        ++offsets;
    }
    return sum;
}
// 0x0089D7D0 - like 0x0089D480 over the same list: type 0-1 -> 0x0089FAA0,
// 7-12 -> virtual slot 2, 22 -> 0x0089F6A0, 23 -> increment.
// @lift 0089D7D0
// @this esi   (esi = [ebp+8])
// @class RootNode
// @branches 11
// @indirect 1
// @extra 0x00, 0x18
u32 RootNode::SumTreeC(RootNode *self)
{
    u32 sum = 0;
    if (self->fieldCC == 0)
        return 0;
    EntryList *list = self->field04;
    u32 count = list->count10;
    u32 limit = 0x40;
    if ((s32)(count - 0x40) < 0)
        limit = count;
    if (limit == 0)
        return 0;
    s16 *offsets = (s16 *)&self->field18;
    for (u32 i = 0; i < limit; ++i) {
        Entry *entry = (Entry *)list->items14[i];
        RootNode *child = (RootNode *)(self->fieldCC + (s32)*offsets);
        // switch table: byte table 0x0089D8A3 -> jump table 0x0089D884
        switch (entry->type00) {
        case 0: case 1:
            sum += child->SumChildrenF();               // 0x0089FAA0
            break;
        case 7: case 8: case 9: case 10: case 11: case 12: {
            void *vt = child->vtable;
            u32 (*slot2)(void *) = (u32 (*)(void *))((void **)vt)[2];
            sum += slot2(child);
            break;
        }
        case 22:
            sum += child->SumChildrenC();               // 0x0089F6A0
            break;
        case 23:
            ++sum;
            break;
        case 38:
            sum += child->SumChildrenF();               // 0x0089FAA0
            break;
        default:
            break;
        }
        ++offsets;
    }
    return sum;
}
// 0x0089F8A0 - recursive per-type sum over the first list. this in ECX, ret 0.
// @lift 0089F8A0
// @this esi   (esi = ecx at entry)
// @class RootNode
// @branches 11
// @indirect 0
// @extra 0x18
u32 RootNode::SumChildrenD()
{
    u32 sum = 0;
    if (fieldCC == 0)                                   // +0xCC
        return 0;
    EntryList *list = field04;                          // +0x04
    u32 count = list->count10;                          // +0x10
    u32 limit = 0x40;
    if ((s32)(count - 0x40) < 0)
        limit = count;
    if (limit == 0)
        return 0;
    s16 *offsets = (s16 *)&field18;                      // +0x18
    for (u32 i = 0; i < limit; ++i) {
        Entry *entry = (Entry *)list->items14[i];        // +0x14
        RootNode *child = (RootNode *)(fieldCC + (s32)*offsets);
        // switch table: byte table 0x0089F973 -> jump table 0x0089F954
        switch (entry->type00) {
        case 0: case 1:
            sum += child->SumChildrenD();               // 0x0089F8A0
            break;
        case 3:
            sum += child->SumChildrenD();               // 0x0089F8A0
            break;
        case 7: case 8: case 9: case 10: case 11: case 12:
            ++sum;
            break;
        case 22:
            sum += child->SumChildrenA();               // 0x0089F480
            break;
        case 23:
            sum += child->SumChildrenD();               // 0x0089F8A0
            break;
        case 38:
            sum += child->SumChildrenD() + 1;           // 0x0089F8A0 (lea edi,[edi+eax+1])
            break;
        default:
            break;
        }
        ++offsets;
    }
    return sum;
}
// 0x0089F9A0 - recursive per-type sum over the first list. this in ECX, ret 0.
// @lift 0089F9A0
// @this esi   (esi = ecx at entry)
// @class RootNode
// @branches 10
// @indirect 1
// @extra 0x00, 0x18
u32 RootNode::SumChildrenE()
{
    u32 sum = 0;
    if (fieldCC == 0)
        return 0;
    EntryList *list = field04;
    u32 count = list->count10;
    u32 limit = 0x40;
    if ((s32)(count - 0x40) < 0)
        limit = count;
    if (limit == 0)
        return 0;
    s16 *offsets = (s16 *)&field18;
    for (u32 i = 0; i < limit; ++i) {
        Entry *entry = (Entry *)list->items14[i];
        RootNode *child = (RootNode *)(fieldCC + (s32)*offsets);
        // switch table: byte table 0x0089FA6F -> jump table 0x0089FA54
        switch (entry->type00) {
        case 0: case 1:
            sum += child->SumChildrenE();               // 0x0089F9A0
            break;
        case 3:
            sum += child->SumChildrenE();               // 0x0089F9A0
            break;
        case 7: case 8: case 9: case 10: case 11: case 12: {
            void *vt = child->vtable;
            u32 (*slot1)(void *) = (u32 (*)(void *))((void **)vt)[1];
            sum += slot1(child);
            break;
        }
        case 22:
            sum += child->SumChildrenB();               // 0x0089F600
            break;
        case 38:
            sum += child->SumChildrenE() + 1;           // 0x0089F9A0 (lea edi,[edi+eax+1])
            break;
        default:
            break;
        }
        ++offsets;
    }
    return sum;
}
// 0x0089FAA0 - recursive per-type sum over the first list. this in ECX, ret 0.
// @lift 0089FAA0
// @this esi   (esi = ecx at entry)
// @class RootNode
// @branches 11
// @indirect 1
// @extra 0x00, 0x18
u32 RootNode::SumChildrenF()
{
    u32 sum = 0;
    if (fieldCC == 0)
        return 0;
    EntryList *list = field04;
    u32 count = list->count10;
    u32 limit = 0x40;
    if ((s32)(count - 0x40) < 0)
        limit = count;
    if (limit == 0)
        return 0;
    s16 *offsets = (s16 *)&field18;
    for (u32 i = 0; i < limit; ++i) {
        Entry *entry = (Entry *)list->items14[i];
        RootNode *child = (RootNode *)(fieldCC + (s32)*offsets);
        // switch table: byte table 0x0089FB73 -> jump table 0x0089FB54
        switch (entry->type00) {
        case 0: case 1:
            sum += child->SumChildrenF();               // 0x0089FAA0
            break;
        case 3:
            sum += child->SumChildrenF();               // 0x0089FAA0
            break;
        case 7: case 8: case 9: case 10: case 11: case 12: {
            void *vt = child->vtable;
            u32 (*slot2)(void *) = (u32 (*)(void *))((void **)vt)[2];
            sum += slot2(child);
            break;
        }
        case 22:
            sum += child->SumChildrenC();               // 0x0089F6A0
            break;
        case 23:
            ++sum;
            break;
        case 38:
            sum += child->SumChildrenF() + 1;           // 0x0089FAA0 (lea edi,[edi+eax+1])
            break;
        default:
            break;
        }
        ++offsets;
    }
    return sum;
}
// 0x0089E620 - allocates the four tables of a node of the 0x00A0xxxx family:
// +0xC0 count*0x164, +0xC4 count*0xE4, +0xC8 count*4, +0xD0 (+0x14)*count.
// Requires the tables (+0xD0 only when +0x14 is non-zero); calls 0x008A5270
// when +0x0C is set and +0xC0 exists. this in EDI, count on the stack (ret 4).
// @lift 0089E620
// @this edi
// @class RootNode
// @branches 17
// @indirect 4
// @delegatedGlobals 0xEC2B28, 0xEC2B50
bool RootNode::AllocateTablesE0(u32 count)
{
    fieldC0 = (u32)RootAlloc(count * 0x164);             // +0xC0
    fieldC4 = (u32)RootAlloc(count * 0xE4);              // +0xC4
    fieldC8 = (u32)RootAlloc(count * 4);                 // +0xC8
    fieldD0 = (u32)RootAlloc(field14 * count);           // +0xD0, +0x14
    if (flag0C != 0 && fieldC0 != 0)                      // +0x0C, +0xC0
        Sub8A5270();                                    // 0x008A5270
    if (field14 != 0) {                                  // +0x14
        if (fieldC0 == 0 || fieldC4 == 0 || fieldC8 == 0 || fieldD0 == 0)
            return false;
    } else {
        if (fieldC0 == 0 || fieldC4 == 0 || fieldC8 == 0)
            return false;
    }
    return true;
}
// 0x0089C750 - resets one render-node sub-object: releases the block at
// +0x14 through the [0x00EC2B68] pool, writes a fixed 20-float pattern into
// it, releases it again, then dispatches a descriptor through pool slot 13
// and stores the argument at +0x1C. this in EDI, arg on the stack (ret 4).
// @lift 0089C750
// @this edi
// @class RootNode
// @branches 2
// @indirect 4
// @extra 0x14, 0x18
void RootNode::ResetRenderBlock(u32 arg)
{
    u32 allocDesc[3] = {4, 0x14, 0x11};                  // [ebp-0x10..-0x08]
    void **pool = (void **)g_poolEC2B68;                 // [0x00EC2B68]
    void *vt = pool[0];
    void *(*alloc)(void *, u32 *) = (void *(*)(void *, u32 *))((void **)vt)[1];
    float *block = (float *)alloc(allocDesc, &field14);  // +0x14
    if (field14 != 0) {                                 // +0x14
        void (*free_)(void *) = (void (*)(void *))((void **)vt)[3];
        free_((void *)field14);
    } else {
        block = nullptr;
    }
    block[0] = 0.0f;
    block[1] = 0.0f;
    block[2] = 0.0f;
    block[3] = 0.0f;
    block[4] = 0.0f;
    block[5] = 1.0f;
    block[6] = 0.0f;
    block[7] = 0.0f;
    block[8] = 1.0f;
    block[9] = 0.0f;
    block[10] = 0.0f;
    block[12] = 0.0f;
    block[11] = 1.0f;
    block[13] = 0.0f;
    block[14] = 1.0f;
    block[15] = 1.0f;
    block[16] = 1.0f;
    block[17] = 0.0f;
    block[18] = 1.0f;
    block[19] = 1.0f;
    if (field14 != 0) {                                 // +0x14
        void (*slot4)(void *) = (void (*)(void *))((void **)vt)[4];
        slot4((void *)field14);
    }
    // Descriptor at [ebp-0x1C]: 1, 2, -1, -1, 1, 1 (the last one a byte).
    struct Desc { u32 a, b, c, d, e; u8 f; } desc = {1, 2, 0xFFFFFFFFu, 0xFFFFFFFFu, 1, 1};
    void (*slot13)(Desc *, u16 *) = (void (*)(Desc *, u16 *))((void **)vt)[13];
    slot13(&desc, &field18);                            // 0x00EC2B68 pool slot 13
    field1C = arg;                                      // +0x1C
}
// 0x0089CFA0 - factory of the 0xA165A4-family guest object: allocates 0x148
// bytes (+0x10 header) from the [0x00EC2B50] pool, constructs it (0x0089D040),
// initialises it (0x0089D1B0) from the three stack arguments - the float is
// read from arg1+4 - and destroys it again when the init fails. ret 0xC.
// @lift 0089CFA0
// @branches 3
// @indirect 2
GuestObject *CreateGuestObject(u32 arg1, u32 arg2, u32 arg3)
{
    void **object = (void **)g_blockPool;                // [0x00EC2B50]
    void *vt = object[0];
    void *(*alloc)(u32, u32) = (void *(*)(u32, u32))((void **)vt)[1];
    u32 *block = (u32 *)alloc(0x148 + 0x10, 0);
    if (block == nullptr)
        return nullptr;
    block[0] = 0x148;
    block[1] = 0;
    g_blockBytes += 0x148;                              // [0x00EC2B28]
    GuestObject *node = (GuestObject *)(block + 4);     // +0x10
    if (node == nullptr)
        return nullptr;
    node->InitState_A165A4();                           // 0x0089D040
    float value = *(float *)(arg1 + 4);
    if (GuestInit(node, arg2, arg3, value))              // 0x0089D1B0
        return node;
    node->DestroyTaskNodeChain();                       // 0x004C2720
    g_blockBytes -= *(u32 *)((u8 *)node - 0x10);         // [0x00EC2B28]
    void **pool = (void **)g_blockPool;                  // [0x00EC2B50]
    void *pvt = pool[0];
    void (*release)(u32, u32) = (void (*)(u32, u32))((void **)pvt)[2];
    release((u32)((u8 *)node - 0x10), 0);
    return nullptr;
}
// 0x0089D1B0 - initialiser of the 0xA165A4 guest object: sets the +0x0C flag,
// runs two virtual slots, asks the config's table for the per-object byte,
// allocates the object tables (0x0089E620), checks the child list
// (0x008A26D0), builds the display list entry (0x008A4050), fills the update
// node and two vfx node lists, then commits the entry counts. Returns false on
// the first failed step. this = EAX (esi), stack args (ret 0xC):
// [ebp+8] config, [ebp+0xC] info, [ebp+0x10] float value.
// @lift 0089D1B0
// @this esi   (esi = eax at entry)
// @class RootNode
// @branches 12
// @indirect 3
// @extra 0x00
bool GuestInit(GuestObject *node, u32 config, u32 info, float value)
{
    RootNode *self = (RootNode *)node;
    self->flag0C = 1;                                   // +0x0C
    Sub8A1390(config);                                  // 0x008A1390
    void *vt = self->vtable;                            // +0x00
    bool (*slot1)(void *) = (bool (*)(void *))((void **)vt)[1];
    if (slot1(self)) {
        void *(*slot2)(void *) = (void *(*)(void *))((void **)vt)[2];
        void *obj = slot2(self);
        void *ovt = *(void **)obj;
        bool (*oslot1)(void *, u32) = (bool (*)(void *, u32))((void **)ovt)[1];
        oslot1(obj, config);
    }
    if (!Sub89E050(self, config))                       // 0x0089E050
        return false;
    // Stack picture at 0x0089D219: [esp] = value, [esp+4] = &one, [esp+8] =
    // config; 0089D410 receives this in ESI.
    u32 one = 1;
    Sub89D410(config, &one, value);                     // 0x0089D410
    // Byte keyed by the info object's own address: table at +0x8C, add +0x9C.
    u8 key = *(u8 *)(info + *(u32 *)(info + 0x8C) + *(u32 *)(info + 0x9C));
    (void)self->field9C;                                // dead load at 0089D22D
    if (!Sub89E560(self, key))                          // 0x0089E560
        return false;
    if (!self->AllocateTablesE0(self->fieldB0))         // +0xB0, 0x0089E620
        return false;
    if (!self->CheckAll(info))                          // 0x008A26D0
        return false;
    u32 block = self->fieldC0;                           // +0xC0
    u32 entry = block + 0x13C;                           // [edi] = +0x13C
    // 0089D6D0 counts the child tree; the +1 and the EC2AF4 word become the
    // display-list arguments.
    u32 count = self->SumTreeB(self);                    // 0x0089D6D0
    u32 frame = g_renderPending;                            // [0x00EC2AF4]
    *(u32 *)(entry + 8) = frame;                         // [edi+8]
    if (!Sub8A4050(entry, count + 1, frame))             // 0x008A4050
        return false;
    UpdateNode update;                                  // local at [esp+0x1C]
    UpdateNodeConstruct(&update, block, value);         // 0x005E5DB0 (UpdateNode::Construct)
    *(u32 *)(block + 0xF8) = info;                       // +0xF8
    u32 key2 = *(u8 *)(info + *(u32 *)(info + 0x90) + *(u32 *)(info + 0x9C));
    *(float *)(block + 0xFC) = value;                    // +0xFC
    *(u8 *)(block + 0x100) = (key2 == 0) ? 1 : 0;        // +0x100
    Sub4C1F70(&update);                                 // 0x004C1F70
    u32 owner = *(u32 *)(block + 0xF8);                  // +0xF8
    u32 node2 = *(u32 *)(owner + 0x94) + *(u32 *)(owner + 0x9C);
    *(u32 *)(block + 0x134) = *(u32 *)(node2 + owner);   // +0x134
    *(u32 *)(block + 0x138) = 0;                         // +0x138
    Sub4C1F70(&update);                                 // 0x004C1F70
    self->SumTreeA(self);                               // 0x0089D480 (result dropped)
    bool allocated = self->AllocateChildren0x0C(self->fieldC0, self);  // 0x008A5370 (count = EAX)
    u32 tableIndex = allocated ? 1u : 0u;                // movzx ecx, al
    Sub89D580(self, tableIndex);                        // 0x0089D580
    u32 treeCount = self->SumTreeC(self);                // 0x0089D7D0
    Sub8A5450(block + 0x150, treeCount, g_renderPending);   // 0x008A5450
    // 005E8120 fills the +0xD8 flag and the entry count from the config.
    u8 flag = 0;
    // [esp+0x10] is read right after the call; the callee writes it through
    // the aliased stack pointer - the exact argument aliasing is inferred.
    u32 entryCount = 0;
    Sub5E8120(config, entry, &flag);                     // 0x005E8120
    self->fieldD8 = flag;                               // +0xD8
    if ((s32)entryCount > 0) {
        Sub4C4210(self, 0, 1);                           // 0x004C4210
        Sub4C4410(self, 0, 1, 0);                        // 0x004C4410
    }
    Sub5E7D60(&update);                                 // 0x005E7D60
    u32 child = *(u32 *)(info + 0x78 + *(u32 *)(info + 0x9C) + info);
    if (child != 0 && *(u32 *)(block + 0x13C) != 0) {    // +0x13C
        RootNode *render = *(RootNode **)(block + 0x140); // +0x140
        render->ResetRenderBlock(child);                // 0x0089C750
    }
    u32 n = *(u32 *)(info + 0x84 + *(u32 *)(info + 0x9C) + info);
    if (n != 0) {
        UpdateInfoBase local;                           // local at [esp+0x30]
        UpdateInfoInit(&local);                         // 0x004BF2E0 (UpdateInfoBase::Init)
        for (u32 i = n; i != 0; --i)
            Sub4C2680(self, &local);                    // 0x004C2680
        UpdateInfoClear(&local);                        // 0x004BF2D0 (UpdateInfoBase::Construct)
    }
    return true;
}
// 0x00702100 - copies a 0x164-byte record: a leading dword, ten 0x1C-byte
// string sub-objects at +0x04, the scalars at +0x11C/+0x120, one string at
// +0x124, the scalars at +0x140/+0x144 and one string at +0x148. The source
// arrives in EAX (edi), the destination in ESI; the destination is returned.
// The string copies go through the STL helper 0x004047D0 (dst in ECX; the
// source and the constants 0 / -1 on the stack).
// @lift 00702100
// @this esi
// @class CopyTarget
// @branches 0
// @indirect 0
// @extra 0x00, 0x04, 0x124, 0x148
u32 CopyTarget::CopyFrom(CopyTarget *src)
{
    field00 = src->field00;                             // +0x00
    for (u32 i = 0; i < 10; ++i)                         // +0x04 .. +0x100, stride 0x1C
        StringAssignNpos(strings04 + i * 0x1C, src->strings04 + i * 0x1C, 0, 0xFFFFFFFFu);
    field11C = src->field11C;                            // +0x11C
    field120 = src->field120;                            // +0x120
    StringAssignNpos(tail124, src->tail124, 0, 0xFFFFFFFFu);  // +0x124
    field140 = src->field140;                            // +0x140
    field144 = src->field144;                            // +0x144
    StringAssignNpos(tail148, src->tail148, 0, 0xFFFFFFFFu);  // +0x148
    return (u32)this;
}
// 0x008A0240 - gate chain: 0x008A2840(this, +0x9C), then 0x008A2FF0(+0xB0),
// then 0x008A26D0(this, arg); true only if all three return non-zero.
// @lift 008A0240
// @this edi   (edi = ecx at entry)
// @class RootNode
// @branches 3
// @indirect 0
bool RootNode::CanDispatch(u32 arg)
{
    if (!Sub8A2840(this, field9C))                       // +0x9C (EAX at the call)
        return false;
    if (!Sub8A2FF0(fieldB0))                             // +0xB0
        return false;
    if (!Sub8A26D0(this, arg))                           // 0x008A26D0
        return false;
    return true;
}
// 0x008A0610 - same chain as 0x008A0240 but the last gate is 0x008A2E80
// (called with ECX = this). this arrives in EAX.
// @lift 008A0610
// @this edi   (edi = eax at entry)
// @class RootNode
// @branches 3
// @indirect 0
bool RootNode::CanDispatchAlt(u32 arg)
{
    if (!Sub8A2840(this, field9C))                       // +0x9C (EAX at the call)
        return false;
    if (!Sub8A2FF0(fieldB0))                             // +0xB0
        return false;
    if (!Sub8A2E80(this, arg))                           // 0x008A2E80 (ECX = this)
        return false;
    return true;
}
// 0x008A06E0 - gate chain: allocate a block for +0x30, check 0x008A15E0
// (+0x38, +0x08), then dispatch vtable slot 6 (offset +0x18) with this in ECX
// and arg on the stack; true only if every step succeeds.
// @lift 008A06E0
// @this edi   (edi = eax at entry)
// @class RootNode
// @branches 3
// @indirect 1
// @extra 0x00
bool RootNode::CanUpdate(u32 arg)
{
    if (!AllocateBlock(field30, (SlotOwner *)this))      // +0x30, 0x008A1580
        return false;
    if (!Sub8A15E0(field38, field08))                    // +0x38, +0x08
        return false;
    void *vt = vtable;                                  // +0x00
    bool (*slot6)(void *, u32) = (bool (*)(void *, u32))((void **)vt)[6];
    if (!slot6(this, arg))                              // vtable +0x18
        return false;
    return true;
}
// 0x008A1580 - allocates count*0x60 bytes from the pool at [0x00EC2B50]
// (vtable slot 1, called with size+0x10 and 0), stamps the block header,
// accumulates the size at [0x00EC2B28] and links block+0x10 into owner+0x2C.
// The count arrives in EAX, the owner on the stack. Returns whether the link
// is non-null (always true on the success path).
// @lift 008A1580
// @this eax
// @class RootNode
// @branches 2
// @indirect 1
// @delegated 0x04
bool RootNode::AllocateBlock(u32 count, SlotOwner *owner)
{
    u32 bytes = count * 0x60;                            // lea + shl 5
    if ((s32)bytes <= 0) {
        owner->link2C = 0;                              // +0x2C
        return false;
    }
    void **object = (void **)g_blockPool;                // [0x00EC2B50]
    void *vt = object[0];
    void *(*alloc)(u32, u32) = (void *(*)(u32, u32))((void **)vt)[1];
    u32 *block = (u32 *)alloc(bytes + 0x10, 0);
    if (block == nullptr) {
        owner->link2C = 0;                              // +0x2C
        return false;
    }
    block[0] = bytes;
    block[1] = 0;
    g_blockBytes += bytes;                              // [0x00EC2B28]
    u32 *payload = block + 4;                            // +0x10
    owner->link2C = (u32)payload;                       // +0x2C
    return payload != nullptr;
}
// 0x004BEAB0 - allocates size+0x10 bytes from the pool (vtable slot 1, called
// with the size and 0), stamps the block header, accumulates the size at
// [0x00EC2B28] and returns block+0x10. this arrives in EAX, the size in ESI.
// @lift 004BEAB0
// @this eax
// @branches 2
// @indirect 1
// @delegated 0x04
u32 *BlockPool::Allocate(u32 size)
{
    if ((s32)size <= 0)
        return nullptr;
    void **vtable = *(void ***)this;                     // +0x00
    void *entry = vtable[0];
    void *(*alloc)(u32, u32) = (void *(*)(u32, u32))((void **)entry)[1];
    u32 *block = (u32 *)alloc(size + 0x10, 0);
    if (block == nullptr)
        return nullptr;
    block[0] = size;
    block[1] = 0;
    g_blockBytes += size;                               // [0x00EC2B28]
    return block + 4;
}
// 0x0089D040 - constructor tail of the 0x00A165A4 render object: base init
// 0x0089D0F0, vtable, then the 16-float state block at +0x108..+0x144
// (1.0 at indices 0, 5, 10, 15; 0.0 elsewhere). this arrives in ESI.
// @lift 0089D040
// @this esi
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00
void GuestObject::InitState_A165A4()
{
    Init_TaskNode();                                    // 0x0089D0F0
    vtable = (void *)0x00A165A4;                         // +0x00
    float *state = (float *)((u8 *)this + 0x108);        // +0x108..+0x144
    state[0] = 1.0f;
    state[1] = 0.0f;
    state[2] = 0.0f;
    state[3] = 0.0f;
    state[4] = 0.0f;
    state[6] = 0.0f;
    state[7] = 0.0f;
    state[8] = 0.0f;
    state[9] = 0.0f;
    state[11] = 0.0f;
    state[12] = 0.0f;
    state[13] = 0.0f;
    state[14] = 0.0f;
    state[5] = 1.0f;
    state[10] = 1.0f;
    state[15] = 1.0f;
}
// 0x0089D0C0 - deleting destructor wrapper: 0x004C2B10 then the optional free.
// @lift 0089D0C0
// @this esi   (esi = ecx at entry)
// @branches 1
// @indirect 1
void GuestObject::DestroyState(bool deleting)
{
    CleanupTaskNodeAlt();                               // 0x004C2B10
    if (deleting & 1) {
        --g_liveBlockCount;                             // 0x00EAF02C
        g_free(this);                                   // [0x00943480]
    }
}
// 0x005E5DB0 - builds the small update node: the float argument goes to
// +0x18, the anchor pair is wired (+0x0C -> +0x04, +0x08 -> +0x0C), and the
// owner argument is stored at +0x14 with the count at +0x10 cleared. Both
// arguments come from the stack (ret 8), the object arrives in EAX.
// @lift 005E5DB0
// @this eax
// @class UpdateNode
// @branches 0
// @indirect 0
// @extra 0x00, 0x04, 0x0C, 0x18
void UpdateNode::Construct(u32 owner, float value)
{
    field18f = value;                                   // +0x18
    u32 *anchor = &field04;                              // +0x04 (LEA)
    u32 *link = &field0C;                                // +0x0C (LEA)
    *anchor = 0;
    *link = (u32)anchor;
    field08 = (u32)link;                                // +0x08
    field10 = 0;                                        // +0x10
    field00 = 0;                                        // +0x00
    field14 = owner;                                    // +0x14
}
}
