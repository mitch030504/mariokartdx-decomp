// Base.cpp - see include/mkdx/core/Base.h.
//
// Group Base of the B09-core partition. The family repeats one guest idiom:
// objects own heap blocks; releasing a block means
//   header = block - 0x10;  g_heapBytes -= header->size;
//   g_heapAllocator->vtable->free(header, 0);
// and destructors clear the field afterwards. The four A16xx init functions
// of one vtable are byte-identical apart from the vtable constant, so their
// common field writes live in one helper and the annotation lists the
// offsets it writes (@delegated).
#include "mkdx/core/Base.h"
namespace mkdx {
u32 g_heapBytes;
void *g_heapAllocator;
void *g_heapTable;
s32 g_renderPending;
// The heap release protocol, as inlined at 0x0089E770 and ~30 others.
void HeapRelease(void *block)
{
    if (block == nullptr)
        return;
    u8 *header = (u8 *)block - 0x10;
    g_heapBytes -= *(u32 *)header;
    void **vtable = *(void ***)g_heapAllocator;
    void (*freeBlock)(void *, int) = (void (*)(void *, int))vtable[2];
    freeBlock(header, 0);
}
// Release one heap-owned field (the caller clears it exactly where the lift
// does).
static void HeapReleasePtr(u32 field)
{
    if (field == 0)
        return;
    HeapRelease((void *)field);
}
// Release through the second allocator singleton at vtable slot `slot`.
static void HeapReleaseSlot(u32 field, u32 slot)
{
    if (field == 0)
        return;
    void **vtable = *(void ***)g_heapTable;
    void (*release)(void *) = *(void (**)(void *))((u8 *)vtable + slot);
    release((void *)field);
}
// Common body of the A165C4 / A16884 / A168B8 / A168EC initialisers
// (0x0089FEA0 family): clear the object, reset the matrix entries and install
// the four seed constants.
static void InitRenderFieldsV1(GuestObject *o)
{
    o->fieldD4f = 0.0f;
    o->fieldDCf = 0.0f;
    o->field04 = 0;
    o->field08 = 0;
    o->field0Cb = 0;
    o->field10 = 0;
    o->field14 = 0;
    o->field98 = 0;
    o->field9C = 0;
    o->fieldA0 = 0;
    o->fieldA4 = 0;
    o->fieldA8 = 0;
    o->fieldAC = 0;
    o->fieldB0 = 0;
    o->fieldB4 = 0;
    o->fieldB8 = 0;
    o->fieldBC = 0;
    o->fieldC0 = 0;
    o->fieldC4 = 0;
    o->fieldC8 = 0;
    o->fieldCC = 0;
    o->fieldD0 = 0;
    o->fieldD8w = 0;
    o->fieldE0 = 0xFFFFFFFF;
    o->fieldF4 = 1;
    o->fieldE4 = 0x75BCD15;
    o->fieldE8 = 0x159A55E5;
    o->fieldEC = 0x1F123BB5;
    o->fieldF0 = 0x5491333;
}
// Common body of the A1660C / A1667C / A167CC initialisers (0x008A0660
// family).
static void InitRenderFieldsV2(GuestObject *o)
{
    o->field54f = 0.0f;
    o->field04 = 0;
    o->field08 = 0;
    o->field14 = 0;
    o->field18 = 0;
    o->field1Cb = 0;
    o->field20 = 0;
    o->field24 = 0;
    o->field28 = 0;
    o->field2C = 0;
    o->field30 = 0;
    o->field34 = 0;
    o->field38 = 0;
    o->field3C = 0;
    o->field40 = 0;
    o->field44 = 0xA;
    o->field48 = 0;
    o->field4C = 0;
    o->field50 = 0;
    o->field68 = 1;
    o->field58 = 0x75BCD15;
    o->field5C = 0x159A55E5;
    o->field60 = 0x1F123BB5;
    o->field64 = 0x5491333;
    o->field7Cf = 0.0f;
    o->field84f = 0.0f;
    o->field70 = 0;
    o->field74 = 0;
    o->field78 = 0;
    o->field80 = 0;
}
// ---------------------------------------------------------------------------
// Task-node family (vtable 0x009B41F8): a node registered in the task lists,
// owning a set of heap buffers at 0xC0..0xD0.
// ---------------------------------------------------------------------------
// 0x004C20B0 - resets the vtable and, when a buffer owner is present,
// releases it through the three helpers, then clears both fields.
// @lift 004C20B0
// @this esi
// @class GuestObject
// @branches 1
// @indirect 0
// @extra 0x00
void GuestObject::CleanupTaskNode()
{
    vtable = (void *)0x009B41F8;                 // +0x00
    if (field04 != 0) {                         // +0x04
        ReleasePool(this);
        this->ReleaseTaskNodeBuffers();
        this->ReleaseTaskFields();
        field04 = 0;
        field08 = 0;                            // +0x08
    }
}
// 0x004C2250 - deleting destructor (ret 4): the cleanup above, then the
// optional free of the object itself.
// @lift 004C2250
// @this esi
// @class GuestObject
// @branches 2
// @indirect 1
// @extra 0x00
void GuestObject::DestroyTaskNode(bool deleting)
{
    vtable = (void *)0x009B41F8;                 // +0x00
    if (field04 != 0) {                         // +0x04
        ReleasePool(this);
        this->ReleaseTaskNodeBuffers();
        this->ReleaseTaskFields();
        field04 = 0;
        field08 = 0;                            // +0x08
    }
    if (deleting & 1) {
        --g_liveBlockCount;                     // 0x00EAF02C
        g_free(this);                           // [0x00943480]
    }
}
// 0x004C2720 - destroys the buffer owner at 0xC0, then runs the same
// release-and-reset idiom twice on the object itself.
// @lift 004C2720
// @this edi
// @class GuestObject
// @branches 2
// @indirect 0
// @extra 0x00
void GuestObject::DestroyTaskNodeChain()
{
    ReleaseRenderObject((GuestObject *)fieldC0);           // +0xC0
    if (field04 != 0) {                         // +0x04
        ReleasePool(this);
        this->ReleaseTaskNodeBuffers();
        this->ReleaseTaskFields();
        field04 = 0;
        field08 = 0;                            // +0x08
    }
    vtable = (void *)0x009B41F8;                 // +0x00
    if (field04 != 0) {
        ReleasePool(this);
        this->ReleaseTaskNodeBuffers();
        this->ReleaseTaskFields();
        field04 = 0;
        field08 = 0;
    }
}
// 0x004C28E0 - releases the four heap buffers.
// @lift 004C28E0
// @this esi
// @class GuestObject
// @branches 4
// @indirect 4
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::ReleaseTaskNodeBuffers()
{
    HeapReleasePtr(fieldC0);                    // +0xC0
    HeapReleasePtr(fieldC4);                    // +0xC4
    HeapReleasePtr(fieldC8);                    // +0xC8
    HeapReleasePtr(fieldD0);                    // +0xD0
    fieldC0 = 0;
    fieldC4 = 0;
    fieldC8 = 0;
    fieldD0 = 0;
}
// 0x004C2B10 - the 0x004C20B0 cleanup with the object passed in EAX.
// @lift 004C2B10
// @this esi   (esi = eax at entry)
// @class GuestObject
// @branches 1
// @indirect 0
// @extra 0x00
void GuestObject::CleanupTaskNodeAlt()
{
    vtable = (void *)0x009B41F8;                 // +0x00
    if (field04 != 0) {                         // +0x04
        ReleasePool(this);
        this->ReleaseTaskNodeBuffers();
        this->ReleaseTaskFields();
        field04 = 0;
        field08 = 0;                            // +0x08
    }
}
// 0x005E84F0 - walks the intrusive list [begin, end) and destroys every node:
// releases the render object's buffer, its render handle, the node's own
// buffer, the vtable, and the allocation the node lives in. `flag` is handed
// back in AL.
// @lift 005E84F0
// @this esi   (nodes of the list; the arguments are on the stack)
// @class GuestObject
// @branches 7
// @indirect 2
// @delegated 0xFFFFFFF0
// @extra 0x00, 0x108, 0x13C, 0x150
// @delegatedGlobals 0xEC2AF4, 0xEC2B28, 0xEC2B50
bool DestroyTaskNodeList(GuestObject *begin, GuestObject *end, bool flag)
{
    while (begin != end) {
        GuestObject *node = begin;
        if (node->field08 != 0) {                        // +0x08
            GuestObject *render = (GuestObject *)node->fieldC0;  // +0xC0
            HeapReleasePtr(render->field108);             // through the render object (not cleared)
            if (g_renderPending > 0) {                   // 0x00EC2AF4
                // the count is not pushed: the callee reads it from EAX,
                // which still holds the pending-work counter here
                ReleaseArray2((GuestObject *)render->field150, g_renderPending);
            }
            ReleaseArrayEx((GuestObject *)render->field13C, g_renderPending);
            if (node->field04 != 0) {                    // +0x04
                ReleasePool(node);
                node->ReleaseTaskNodeBuffers();
                node->ReleaseTaskFields();
                node->field04 = 0;
                node->field08 = 0;
            }
            node->vtable = (void *)0x009B41F8;
            if (node->field04 != 0) {
                ReleasePool(node);
                node->ReleaseTaskNodeBuffers();
                node->ReleaseTaskFields();
                node->field04 = 0;
                node->field08 = 0;
            }
            HeapRelease((u8 *)node - 0x10);
        }
        begin = (GuestObject *)begin->field00;           // +0x00 next
    }
    return flag;
}
// 0x00724840 - flushes the render node: resets the pending code, asks the
// buffer owner to release its data and dispatches the flush through the
// handler's slot +0x14.
// @lift 00724840
// @this edi
// @class GuestObject
// @branches 2
// @indirect 1
void GuestObject::FlushRenderNode()
{
    if (field114 == 0)                          // +0x114
        return;
    Sub885CC0((GuestObject *)field84, 0);        // +0x84
    fieldF4 = 0;                                // +0xF4
    u32 code = fieldF8 != 0 ? 0xF9D332D1 : 0xF78F9B6;   // +0xF8
    void *handler = (void *)fieldD4;             // +0xD4
    void (*flush)(void *, int, u32) =
        *(void (**)(void *, int, u32))((u8 *)handler + 0x14);
    flush(&fieldD4, 1, code);
}
// ---------------------------------------------------------------------------
// Render core (0x0089C840 family): a layout cleared to zero, then a few
// matrix entries reset and the seeds installed.
// ---------------------------------------------------------------------------
// 0x0089C840 - clears the object; the float fields at 0x7C..0x98 are the
// matrix/scale entries (1.0 for 0x88 and 0x98, 0.0 elsewhere).
// @lift 0089C840
// @this eax
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00, 0x7C, 0x80, 0x84, 0x88, 0x8C, 0x90, 0x94, 0x98
void GuestObject::InitRenderCoreA()
{
    field00 = 0;                               // +0x00
    field04 = 0;                               // +0x04
    field08 = 0;                               // +0x08
    field0C = 0;                               // +0x0C
    field10 = 0;                               // +0x10
    field14 = 0;                               // +0x14
    field18 = 0;                               // +0x18
    field1C = 0;                               // +0x1C
    field20 = 0;                               // +0x20
    field24 = 0;                               // +0x24
    field74 = 0;                               // +0x74
    field78 = 0;                               // +0x78
    field7Cf = 0.0f;                           // +0x7C
    field28 = 0;                               // +0x28
    field80f = 0.0f;                           // +0x80
    field2C = 0;                               // +0x2C
    field84f = 0.0f;                           // +0x84
    field30 = 0;                               // +0x30
    field34 = 0;                               // +0x34
    field88f = 1.0f;                           // +0x88
    field38 = 0;                               // +0x38
    field98f = 1.0f;                           // +0x98
    field3C = 0;                               // +0x3C
    field40 = 0;                               // +0x40
    field44 = 0;                               // +0x44
    field8Cf = 0.0f;                           // +0x8C
    field48 = 0;                               // +0x48
    field90f = 0.0f;                           // +0x90
    field4C = 0;                               // +0x4C
    field94f = 0.0f;                           // +0x94
    field50 = 0;                               // +0x50
    field54 = 0;                               // +0x54
    field58 = 0;                               // +0x58
    field5C = 0;                               // +0x5C
    field60 = 0;                               // +0x60
    field64 = 0;                               // +0x64
    field68 = 0;                               // +0x68
    field6C = 0;                               // +0x6C
    field70 = 0;                               // +0x70
}
// 0x0089CAD0 - releases the nineteen render handles through the second
// allocator's vtable (slot +8, +0x28 or +0x38 per handle), then clears them.
// @lift 0089CAD0
// @this esi
// @class GuestObject
// @branches 19
// @indirect 19
// @delegatedGlobals 0xEC2B68
void GuestObject::ReleaseRenderHandles()
{
    HeapReleaseSlot(field28, 0x08);             // +0x28
    HeapReleaseSlot(field2C, 0x28);             // +0x2C
    HeapReleaseSlot(field30, 0x38);             // +0x30
    HeapReleaseSlot(field34, 0x38);             // +0x34
    HeapReleaseSlot(field38, 0x38);             // +0x38
    HeapReleaseSlot(field3C, 0x38);             // +0x3C
    HeapReleaseSlot(field40, 0x38);             // +0x40
    HeapReleaseSlot(field44, 0x38);             // +0x44
    HeapReleaseSlot(field48, 0x38);             // +0x48
    HeapReleaseSlot(field4C, 0x28);             // +0x4C
    HeapReleaseSlot(field50, 0x28);             // +0x50
    HeapReleaseSlot(field54, 0x28);             // +0x54
    HeapReleaseSlot(field58, 0x28);             // +0x58
    HeapReleaseSlot(field5C, 0x28);             // +0x5C
    HeapReleaseSlot(field60, 0x28);             // +0x60
    HeapReleaseSlot(field64, 0x38);             // +0x64
    HeapReleaseSlot(field68, 0x28);             // +0x68
    HeapReleaseSlot(field6C, 0x28);             // +0x6C
    HeapReleaseSlot(field70, 0x28);             // +0x70
    field28 = 0; field2C = 0; field30 = 0; field34 = 0; field38 = 0;
    field3C = 0; field40 = 0; field44 = 0; field48 = 0; field4C = 0;
    field50 = 0; field54 = 0; field58 = 0; field5C = 0; field60 = 0;
    field64 = 0; field68 = 0; field6C = 0; field70 = 0;
}
// 0x0089CF20 - releases an array of `count` heap pointers (stride 0x10,
// first pointer at +4) and the allocation the array lives in.
// @lift 0089CF20
// @this ebx   (ebx = [ebp+8]: the array; count arrives in EAX)
// @class GuestObject
// @branches 5
// @indirect 2
// @delegated 0xFFFFFFF0
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void ReleaseBlockArray(GuestObject *array, int count)
{
    if (array == nullptr)
        return;
    for (int i = 0; i < count; ++i) {
        u32 *slot = (u32 *)((u8 *)array + 4 + i * 0x10);
        if (*slot != 0) {
            HeapRelease((void *)*slot);
            *slot = 0;
        }
    }
    HeapRelease((u8 *)array - 0x10);
}
// 0x0089D0F0 - initialises the task-node base object (vtable 0x009B41F8).
// @lift 0089D0F0
// @this eax
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00, 0xD4, 0xDC
void GuestObject::Init_TaskNode()
{
    fieldD4f = 0.0f;                           // +0xD4
    vtable = (void *)0x009B41F8;                // +0x00
    fieldDCf = 0.0f;                           // +0xDC
    field04 = 0;                               // +0x04
    field08 = 0;                               // +0x08
    field0Cb = 0;                              // +0x0C
    field10 = 0;                               // +0x10
    field14 = 0;                               // +0x14
    field98 = 0;                               // +0x98
    field9C = 0;                               // +0x9C
    fieldA0 = 0;                               // +0xA0
    fieldA4 = 0;                               // +0xA4
    fieldA8 = 0;                               // +0xA8
    fieldAC = 0;                               // +0xAC
    fieldB0 = 0;                               // +0xB0
    fieldB4 = 0;                               // +0xB4
    fieldB8 = 0;                               // +0xB8
    fieldBC = 0;                               // +0xBC
    fieldC0 = 0;                               // +0xC0
    fieldC4 = 0;                               // +0xC4
    fieldC8 = 0;                               // +0xC8
    fieldCC = 0;                               // +0xCC
    fieldD0 = 0;                               // +0xD0
    fieldD8w = 0;                              // +0xD8
    fieldE0 = 0xFFFFFFFF;                      // +0xE0
    fieldF4 = 1;                               // +0xF4
    fieldE4 = 0x75BCD15;                       // +0xE4
    fieldE8 = 0x159A55E5;                      // +0xE8
    fieldEC = 0x1F123BB5;                      // +0xEC
    fieldF0 = 0x5491333;                       // +0xF0
}
// 0x0089DAB0 - vtable slot 2: returns the handle at 0xCC.
// @lift 0089DAB0
// @this ecx
// @class GuestObject
// @branches 0
// @indirect 0
u32 GuestObject::GetFieldCC()
{
    return fieldCC;                            // +0xCC
}
// 0x0089DBF0 - byte offset of element `*index` inside a ring buffer:
// 0x10C + 0x114 when it fits (the write cursor plus the element size must not
// pass 0x110), else 0.
// @lift 0089DBF0
// @this none   (the object is [ebp+8]; ret 0x10 pops one argument more)
// @class GuestObject
// @branches 1
// @indirect 0
u32 BufferOffsetFor(GuestObject *self, u32 *index, u32 stride)
{
    u32 offset = *index * stride;
    if (offset + self->field114 > self->field110)   // +0x114, +0x110
        return 0;
    return self->field10C + self->field114;         // +0x10C
}
// ---------------------------------------------------------------------------
// The A16xx family: one initialiser and one release helper per guest vtable.
// The vtable constant is the class identity; the layout is shared.
// ---------------------------------------------------------------------------
// 0x0089DFC0 - deleting destructor for the A165C4 class.
// @lift 0089DFC0
// @this esi
// @class GuestObject
// @branches 2
// @indirect 1
// @extra 0x00
void GuestObject::Destroy_A165C4(bool deleting)
{
    vtable = (void *)0x00A165C4;                 // +0x00
    if (field04 != 0) {                         // +0x04
        ReleasePool(this);
        this->ReleaseTaskNodeBuffers();
        this->ReleaseTaskFields();
        field04 = 0;
        field08 = 0;                            // +0x08
    }    if (deleting & 1) {
        --g_liveBlockCount;                     // 0x00EAF02C
        g_free(this);                           // [0x00943480]
    }
}
// 0x0089E770 - releases the heap fields of the A1660C class.
// @lift 0089E770
// @this esi
// @class GuestObject
// @branches 3
// @indirect 3
// @extra 0x00
// @delegated 0xFFFFFFF0
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::Destroy_A1660C()
{
    vtable = (void *)0x00A1660C;                 // +0x00
    this->Release_A1660C();
    if (field2C != 0) {                         // +0x2C
        HeapRelease((void *)field2C);
        field2C = 0;
    }
    if (field70 != 0)                          // +0x70
        HeapRelease((void *)field70);
    if (field78 != 0)                          // +0x78
        HeapRelease((void *)field78);
}
// 0x0089E9F0 - the same release for the A1667C class.
// @lift 0089E9F0
// @this esi
// @class GuestObject
// @branches 3
// @indirect 3
// @extra 0x00
// @delegated 0xFFFFFFF0
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::Destroy_A1667C()
{
    vtable = (void *)0x00A1667C;                 // +0x00
    this->Release_A1660C();
    if (field2C != 0) {                         // +0x2C
        HeapRelease((void *)field2C);
        field2C = 0;
    }
    if (field70 != 0)                          // +0x70
        HeapRelease((void *)field70);
    if (field78 != 0)                          // +0x78
        HeapRelease((void *)field78);
}
// 0x0089EC20 - releases the heap fields of the A166EC class.
// @lift 0089EC20
// @this esi
// @class GuestObject
// @branches 3
// @indirect 3
// @extra 0x00
// @delegated 0xFFFFFFF0
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::Destroy_A166EC()
{
    vtable = (void *)0x00A166EC;                 // +0x00
    this->Release_A166EC();
    if (field28 != 0) {                         // +0x28
        HeapRelease((void *)field28);
        field28 = 0;
    }
    if (field6C != 0)                          // +0x6C
        HeapRelease((void *)field6C);
    if (field74 != 0)                          // +0x74
        HeapRelease((void *)field74);
}
// 0x0089EE50 - releases the render handles of the A1675C class; the two
// ReleaseRenderHandles calls work on the sub-object at +0xC (the adjusted ESI),
// so their 0x74/0x78 are this object's 0x80/0x84.
// @lift 0089EE50
// @this esi
// @class GuestObject
// @branches 3
// @indirect 3
// @extra 0x00
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::Destroy_A1675C()
{
    vtable = (void *)0x00A1675C;                 // +0x00
    this->Release_A1675C();
    if (fieldC0 != 0) {                         // +0xC0
        HeapRelease((void *)fieldC0);
        fieldC0 = 0;
    }
    if (field104 != 0) {                        // +0x104
        HeapRelease((void *)field104);
    }
    if (field10C != 0) {                        // +0x10C
        HeapRelease((void *)field10C);
    }
    GuestObject *view = (GuestObject *)((u8 *)this + 0x0C);
    ReleaseBlockArray((GuestObject *)field80, (int)field84);   // +0x80, +0x84
    view->field74 = 0;                          // +0x74 == this +0x80
    view->ReleaseRenderHandles();
    ReleaseBlockArray((GuestObject *)view->field74, (int)view->field78);
    view->field74 = 0;
    view->ReleaseRenderHandles();
}
// 0x0089F000 - releases the heap fields of the A167CC class.
// @lift 0089F000
// @this esi
// @class GuestObject
// @branches 3
// @indirect 3
// @extra 0x00
// @delegated 0xFFFFFFF0
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::Destroy_A167CC()
{
    vtable = (void *)0x00A167CC;                 // +0x00
    this->Release_A1660C();
    if (field2C != 0) {                         // +0x2C
        HeapRelease((void *)field2C);
        field2C = 0;
    }
    if (field70 != 0)                          // +0x70
        HeapRelease((void *)field70);
    if (field78 != 0)                          // +0x78
        HeapRelease((void *)field78);
}
// 0x0089F240 - releases the heap fields of the A1683C class.
// @lift 0089F240
// @this esi
// @class GuestObject
// @branches 3
// @indirect 3
// @extra 0x00
// @delegated 0xFFFFFFF0
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::Destroy_A1683C()
{
    vtable = (void *)0x00A1683C;                 // +0x00
    this->Release_A1683C();
    if (field38 != 0) {                         // +0x38
        HeapRelease((void *)field38);
        field38 = 0;
    }
    if (field7C != 0)                          // +0x7C
        HeapRelease((void *)field7C);
    if (field84 != 0)                          // +0x84
        HeapRelease((void *)field84);
}
// 0x0089FC90 - deleting destructor for the A168B8 class.
// @lift 0089FC90
// @this esi
// @class GuestObject
// @branches 2
// @indirect 1
// @extra 0x00
void GuestObject::Destroy_A168B8(bool deleting)
{
    vtable = (void *)0x00A168B8;                 // +0x00
    if (field04 != 0) {                         // +0x04
        ReleasePool(this);
        this->ReleaseTaskNodeBuffers();
        this->ReleaseTaskFields();
        field04 = 0;
        field08 = 0;                            // +0x08
    }    if (deleting & 1) {
        --g_liveBlockCount;                     // 0x00EAF02C
        g_free(this);                           // [0x00943480]
    }
}
// 0x0089FCF0 - deleting destructor for the A168EC class.
// @lift 0089FCF0
// @this esi
// @class GuestObject
// @branches 2
// @indirect 1
// @extra 0x00
void GuestObject::Destroy_A168EC(bool deleting)
{
    vtable = (void *)0x00A168EC;                 // +0x00
    if (field04 != 0) {                         // +0x04
        ReleasePool(this);
        this->ReleaseTaskNodeBuffers();
        this->ReleaseTaskFields();
        field04 = 0;
        field08 = 0;                            // +0x08
    }    if (deleting & 1) {
        --g_liveBlockCount;                     // 0x00EAF02C
        g_free(this);                           // [0x00943480]
    }
}
// 0x0089FDB0 - deleting destructor for the A16884 class.
// @lift 0089FDB0
// @this esi
// @class GuestObject
// @branches 2
// @indirect 1
// @extra 0x00
void GuestObject::Destroy_A16884(bool deleting)
{
    vtable = (void *)0x00A16884;                 // +0x00
    if (field04 != 0) {                         // +0x04
        ReleasePool(this);
        this->ReleaseTaskNodeBuffers();
        this->ReleaseTaskFields();
        field04 = 0;
        field08 = 0;                            // +0x08
    }    if (deleting & 1) {
        --g_liveBlockCount;                     // 0x00EAF02C
        g_free(this);                           // [0x00943480]
    }
}
// 0x0089FEA0 - A165C4 initialiser.
// @lift 0089FEA0
// @this eax
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00
// @delegated 0x04, 0x08, 0x0C, 0x10, 0x14, 0x98, 0x9C, 0xA0, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4, 0xC8, 0xCC, 0xD0, 0xD8, 0xE0, 0xE4, 0xE8, 0xEC, 0xF0, 0xF4
void GuestObject::Init_A165C4()
{
    vtable = (void *)0x00A165C4;                 // +0x00
    InitRenderFieldsV1(this);
}
// 0x008A00A0 - A16884 initialiser.
// @lift 008A00A0
// @this eax
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00
// @delegated 0x04, 0x08, 0x0C, 0x10, 0x14, 0x98, 0x9C, 0xA0, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4, 0xC8, 0xCC, 0xD0, 0xD8, 0xE0, 0xE4, 0xE8, 0xEC, 0xF0, 0xF4
void GuestObject::Init_A16884()
{
    vtable = (void *)0x00A16884;                 // +0x00
    InitRenderFieldsV1(this);
}
// 0x008A0290 - A168B8 initialiser.
// @lift 008A0290
// @this eax
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00
// @delegated 0x04, 0x08, 0x0C, 0x10, 0x14, 0x98, 0x9C, 0xA0, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4, 0xC8, 0xCC, 0xD0, 0xD8, 0xE0, 0xE4, 0xE8, 0xEC, 0xF0, 0xF4
void GuestObject::Init_A168B8()
{
    vtable = (void *)0x00A168B8;                 // +0x00
    InitRenderFieldsV1(this);
}
// 0x008A0430 - A168EC initialiser.
// @lift 008A0430
// @this eax
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00
// @delegated 0x04, 0x08, 0x0C, 0x10, 0x14, 0x98, 0x9C, 0xA0, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4, 0xC8, 0xCC, 0xD0, 0xD8, 0xE0, 0xE4, 0xE8, 0xEC, 0xF0, 0xF4
void GuestObject::Init_A168EC()
{
    vtable = (void *)0x00A168EC;                 // +0x00
    InitRenderFieldsV1(this);
}
// 0x008A0660 - A1660C initialiser.
// @lift 008A0660
// @this eax
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00
// @delegated 0x04, 0x08, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x70, 0x74, 0x78, 0x80
void GuestObject::Init_A1660C()
{
    vtable = (void *)0x00A1660C;                 // +0x00
    InitRenderFieldsV2(this);
}
// 0x008A0730 - A1667C initialiser.
// @lift 008A0730
// @this eax
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00
// @delegated 0x04, 0x08, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x70, 0x74, 0x78, 0x80
void GuestObject::Init_A1667C()
{
    vtable = (void *)0x00A1667C;                 // +0x00
    InitRenderFieldsV2(this);
}
// 0x008A0E20 - A167CC initialiser.
// @lift 008A0E20
// @this eax
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00
// @delegated 0x04, 0x08, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x70, 0x74, 0x78, 0x80
void GuestObject::Init_A167CC()
{
    vtable = (void *)0x00A167CC;                 // +0x00
    InitRenderFieldsV2(this);
}
// 0x008A0980 - A166EC initialiser.
// @lift 008A0980
// @this eax
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00, 0x50, 0x78, 0x80
void GuestObject::Init_A166EC()
{
    field50f = 0.0f;                           // +0x50
    vtable = (void *)0x00A166EC;                // +0x00
    field04 = 0;                               // +0x04
    field08 = 0;                               // +0x08
    field10 = 0;                               // +0x10
    field14 = 0;                               // +0x14
    field18 = 0;                               // +0x18
    field1C = 0;                               // +0x1C
    field20 = 0;                               // +0x20
    field24 = 0;                               // +0x24
    field28 = 0;                               // +0x28
    field2C = 0;                               // +0x2C
    field30 = 0;                               // +0x30
    field34 = 0;                               // +0x34
    field38 = 0;                               // +0x38
    field3C = 0;                               // +0x3C
    field40 = 0xA;                             // +0x40
    field44 = 0;                               // +0x44
    field48 = 0;                               // +0x48
    field4C = 0;                               // +0x4C
    field64 = 1;                               // +0x64
    field54 = 0x75BCD15;                       // +0x54
    field58 = 0x159A55E5;                      // +0x58
    field5C = 0x1F123BB5;                      // +0x5C
    field60 = 0x5491333;                       // +0x60
    field78f = 0.0f;                           // +0x78
    field80f = 0.0f;                           // +0x80
    field6C = 0;                               // +0x6C
    field70 = 0;                               // +0x70
    field74 = 0;                               // +0x74
    field7C = 0;                               // +0x7C
}
// 0x008A0EF0 - A1683C initialiser.
// @lift 008A0EF0
// @this eax
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00, 0x0C, 0x60, 0x88, 0x90
void GuestObject::Init_A1683C()
{
    vtable = (void *)0x00A1683C;                // +0x00
    field04 = 0;                               // +0x04
    field08 = 0;                               // +0x08
    field0Cf = 0.0f;                           // +0x0C
    field10 = 0;                               // +0x10
    field60f = 0.0f;                           // +0x60
    field20 = 0;                               // +0x20
    field24 = 0;                               // +0x24
    field28 = 0;                               // +0x28 (byte store)
    field2C = 0;                               // +0x2C
    field30 = 0;                               // +0x30
    field34 = 0;                               // +0x34
    field38 = 0;                               // +0x38
    field3C = 0;                               // +0x3C
    field40 = 0;                               // +0x40
    field44 = 0;                               // +0x44
    field48 = 0;                               // +0x48
    field4C = 0;                               // +0x4C
    field50 = 0xA;                             // +0x50
    field54 = 0;                               // +0x54
    field58 = 0;                               // +0x58
    field5C = 0;                               // +0x5C
    field74 = 1;                               // +0x74
    field64 = 0x75BCD15;                       // +0x64
    field68 = 0x159A55E5;                      // +0x68
    field6C = 0x1F123BB5;                      // +0x6C
    field70 = 0x5491333;                       // +0x70
    field88f = 0.0f;                           // +0x88
    field90f = 0.0f;                           // +0x90
    field7C = 0;                               // +0x7C
    field80 = 0;                               // +0x80
    field84 = 0;                               // +0x84
    field8C = 0;                               // +0x8C
}
// 0x008A0BD0 - A1675C constructor: installs the vtable, initialises the
// embedded render core at +0xC and seeds the handle table.
// @lift 008A0BD0
// @this esi
// @class GuestObject
// @branches 0
// @indirect 0
// @extra 0x00, 0xE8, 0x110, 0x118
void GuestObject::Init_A1675C()
{
    GuestObject *core = (GuestObject *)((u8 *)this + 0x0C);
    vtable = (void *)0x00A1675C;                // +0x00
    field04 = 0;                               // +0x04
    field08 = 0;                               // +0x08
    core->InitRenderCoreA();
    fieldE8f = 0.0f;                           // +0xE8
    fieldA8 = 0;                               // +0xA8
    fieldAC = 0;                               // +0xAC
    fieldB0 = 0;                               // +0xB0
    fieldB4 = 0;                               // +0xB4
    fieldB8 = 0;                               // +0xB8
    fieldBC = 0;                               // +0xBC
    fieldC0 = 0;                               // +0xC0
    fieldC4 = 0;                               // +0xC4
    fieldC8 = 0;                               // +0xC8
    fieldCC = 0;                               // +0xCC
    fieldD0 = 0;                               // +0xD0
    fieldD4 = 0;                               // +0xD4
    fieldDC = 0;                               // +0xDC
    fieldE0 = 0;                               // +0xE0
    fieldE4 = 0;                               // +0xE4
    fieldD8 = 0xA;                             // +0xD8
    fieldFC = 1;                               // +0xFC
    fieldEC = 0x75BCD15;                       // +0xEC
    fieldF0 = 0x159A55E5;                      // +0xF0
    fieldF4 = 0x1F123BB5;                      // +0xF4
    fieldF8 = 0x5491333;                       // +0xF8
    field110f = 0.0f;                         // +0x110
    field104 = 0;                             // +0x104
    field118f = 0.0f;                         // +0x118
    field108 = 0;                             // +0x108
    field10C = 0;                             // +0x10C
    field114 = 0;                             // +0x114
}
// ---------------------------------------------------------------------------
// Per-vtable release helpers and the pool/array helpers.
// ---------------------------------------------------------------------------
// 0x008A08C0 - releases the heap fields of the A1660C layout.
// @lift 008A08C0
// @this esi
// @class GuestObject
// @branches 5
// @indirect 5
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::Release_A1660C()
{
    if (field20 != 0) HeapRelease((void *)field20);    // +0x20
    if (field48 != 0) HeapRelease((void *)field48);    // +0x48
    if (field4C != 0) HeapRelease((void *)field4C);    // +0x4C
    if (field24 != 0) HeapRelease((void *)field24);    // +0x24
    if (field50 != 0) HeapRelease((void *)field50);    // +0x50
    field20 = 0; field48 = 0; field4C = 0; field24 = 0; field50 = 0;
}
// 0x008A0B10 - releases the heap fields of the A166EC layout.
// @lift 008A0B10
// @this esi
// @class GuestObject
// @branches 5
// @indirect 5
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::Release_A166EC()
{
    if (field1C != 0) HeapRelease((void *)field1C);    // +0x1C
    if (field44 != 0) HeapRelease((void *)field44);    // +0x44
    if (field48 != 0) HeapRelease((void *)field48);    // +0x48
    if (field20 != 0) HeapRelease((void *)field20);    // +0x20
    if (field4C != 0) HeapRelease((void *)field4C);    // +0x4C
    field1C = 0; field44 = 0; field48 = 0; field20 = 0; field4C = 0;
}
// 0x008A0D40 - releases the heap fields of the A1675C layout.
// @lift 008A0D40
// @this esi
// @class GuestObject
// @branches 5
// @indirect 5
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::Release_A1675C()
{
    if (fieldB4 != 0) HeapRelease((void *)fieldB4);    // +0xB4
    if (fieldDC != 0) HeapRelease((void *)fieldDC);    // +0xDC
    if (fieldE0 != 0) HeapRelease((void *)fieldE0);    // +0xE0
    if (fieldB8 != 0) HeapRelease((void *)fieldB8);    // +0xB8
    if (fieldE4 != 0) HeapRelease((void *)fieldE4);    // +0xE4
    fieldB4 = 0; fieldDC = 0; fieldE0 = 0; fieldB8 = 0; fieldE4 = 0;
}
// 0x008A1090 - releases the heap fields of the A1683C layout.
// @lift 008A1090
// @this esi
// @class GuestObject
// @branches 5
// @indirect 5
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::Release_A1683C()
{
    if (field2C != 0) HeapRelease((void *)field2C);    // +0x2C
    if (field54 != 0) HeapRelease((void *)field54);    // +0x54
    if (field58 != 0) HeapRelease((void *)field58);    // +0x58
    if (field30 != 0) HeapRelease((void *)field30);    // +0x30
    if (field5C != 0) HeapRelease((void *)field5C);    // +0x5C
    field2C = 0; field54 = 0; field58 = 0; field30 = 0; field5C = 0;
}
// 0x008A2900 - releases the two buffers of the task-node base.
// @lift 008A2900
// @this esi
// @class GuestObject
// @branches 2
// @indirect 2
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void GuestObject::ReleaseTaskFields()
{
    if (fieldAC != 0) HeapRelease((void *)fieldAC);    // +0xAC
    if (fieldA8 != 0) HeapRelease((void *)fieldA8);    // +0xA8
    fieldA8 = 0;
    fieldAC = 0;
}
// 0x008A3140 - releases a pool: for every index entry of the descriptor
// table at +0x4 it dispatches on a kind byte and releases (or destroys) the
// element at `fieldCC + index`, then releases fieldCC itself.
// @lift 008A3140
// @this ebx   (ebx = [ebp+8]: the pool owner)
// @class GuestObject
// @branches 9
// @indirect 2
// @extra 0x10, 0x14 (descriptor table fields, read through the local at [ebp-8])
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void ReleasePool(GuestObject *self)
{
    if (self->fieldCC != 0) {                       // +0xCC
        GuestObject *table = (GuestObject *)self->field04;    // +0x04
        u32 count = table->field10;
        s32 limit = (s32)count - 0x40;
        if (limit < 0)
            limit = (s32)count;
        s16 *index = (s16 *)((u8 *)self + 0x18);
        for (int i = 0; i < limit; ++i, ++index) {
            u8 *element = (u8 *)self->fieldCC + *index;
            void *entry = ((void **)table->field14)[i];    // +0x14 of table
            u8 kind = *(u8 *)((u8 *)*(void **)entry + 0x8A321F);
            switch (kind) {
            case 0:
                if (*(u32 *)element != 0) {
                    Sub4D0BF0();
                    *(u32 *)element = 0;
                    *(u32 *)(element + 4) = 0;
                }
                break;
            case 1: {
                typedef void (*ReleaseFn)(void *, int);
                void *object = *(void **)element;
                ((ReleaseFn)*(void **)object)(element, 0);
                break;
            }
            default:
                break;
            }
        }
    }
    if (self->fieldCC != 0)                        // +0xCC
        HeapRelease((void *)self->fieldCC);
    self->fieldCC = 0;
}
// 0x008A4110 - releases `count` heap pointers (stride 0x20, first at +4) and
// the allocation the array lives in.
// @lift 008A4110
// @this ebx   (ebx = [ebp+8]: the array; count arrives in EAX)
// @class GuestObject
// @branches 5
// @indirect 2
// @delegated 0xFFFFFFF0
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void ReleaseArrayEx(GuestObject *array, int count)
{
    if (array == nullptr)
        return;
    for (int i = 0; i < count; ++i) {
        u32 *slot = (u32 *)((u8 *)array + 4 + i * 0x20);
        if (*slot != 0) {
            HeapRelease((void *)*slot);
            *slot = 0;
        }
    }
    HeapRelease((u8 *)array - 0x10);
}
// 0x008A5310 - releases one render object's resources.
// @lift 008A5310
// @this esi
// @class GuestObject
// @branches 2
// @indirect 1
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void ReleaseRenderObject(GuestObject *self)
{
    if (self->field108 != 0) {                      // +0x108
        HeapRelease((void *)self->field108);
    }
    if (g_renderPending > 0) {                      // 0x00EC2AF4
        ReleaseArray2((GuestObject *)self->field150, g_renderPending);
    }
    ReleaseArrayEx((GuestObject *)self->field13C, g_renderPending);
}
// 0x008A53E0 - releases `count` heap pointers (stride 0xC, first at +4) and
// the allocation the array lives in.
// @lift 008A53E0
// @this ebx   (ebx = [ebp+8]: the array; count arrives in EAX)
// @class GuestObject
// @branches 5
// @indirect 2
// @delegated 0xFFFFFFF0
// @delegatedGlobals 0xEC2B28, 0xEC2B50
void ReleaseArray2(GuestObject *array, int count)
{
    if (array == nullptr)
        return;
    for (int i = 0; i < count; ++i) {
        u32 *slot = (u32 *)((u8 *)array + 4 + i * 0x0C);
        if (*slot != 0) {
            HeapRelease((void *)*slot);
            *slot = 0;
        }
    }
    HeapRelease((u8 *)array - 0x10);
}
}
