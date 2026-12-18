// ---------------------------------------------------------------------------
// scene_graph_manager.cpp - manager-side bodies of the scene-graph group.
// ---------------------------------------------------------------------------
#include "mkdx/render/scene_graph_manager.h"
#include "mkdx/render/scene_graph_cont.h"
#include "mkdx/render/scene_graph_lines.h"
namespace render {
// Out-of-group helpers (see tools/externals-fragment.tsv).
u32 ProjectSampleRange(LineRangeSource *source, const f32 *context, s32 rangeArg,
                       s32 rangeStart, s32 rangeEnd, s32 entryIndex); // 0x00431990
void *BuildRangeStruct(void *out, s32 a, s32 b, s32 c);              // 0x00430150
void ResetCenterline(CenterlineWork *work, f32 value);               // 0x00430460
void *GetListChild(void *list, s32 index);                           // vtable slot 6
void *OperatorNew(u32 size);                                         // 0x00830CA0
void ArrayUnwind(void *elements, u32 count, u32 size, void *first, void *type); // 0x008C69E3
void ArrayConstruct(void *elements, u32 size, u32 count, void *ctor, void *type); // 0x008C6920
MaskedList *ConstructMaskedList(void *storage);                     // 0x00432EB0
void RebuildElementArray(Registry *self);                           // 0x00430B90
// MSVC type descriptor of the 0x14-byte element (not a named global).
static void *const kRegistryElementType = reinterpret_cast<void *>(0x00625D90);
static void *const kRegistryElementCtor = reinterpret_cast<void *>(0x00431230);
// ---------------------------------------------------------------------------
// 0x00405B40 - per-frame line geometry update. Clears the +0x18 flag, then
// (when the owner, its +0x4C source and the +0x5C item are all live) projects
// the item's handle over the [-10,10] range and stores the accepted range.
// @lift 00405B40
// @this esi
// @class LineGeometryUpdate
// @branches 6
// @indirect 0
// ---------------------------------------------------------------------------
void UpdateLineGeometry(LineGeometryUpdate *self, void *context)
{
    self->field18 = 0;                        // [esi+0x18]
    LineGeometryManager *owner = g_lineGeometryOwner;
    if (owner == nullptr)                     // [0xEAEE80]
        return;
    LineGeometrySource *source = owner->source; // +0x4C
    if (source == nullptr)
        return;
    LineGeometryItem *item = source->item;    // +0x5C
    if (item->field10 == 0)                   // [edi+0x10]
        return;
    if (item->field04 == 0)                   // [edi+4]
        return;
    u32 handle = item->handle;                // [edi]
    u32 previous = self->field14;             // [esi+0x14]
    if (handle != 0)
        handle = ProjectSampleRange(reinterpret_cast<LineRangeSource *>(handle),
                                    static_cast<const f32 *>(context),
                                    static_cast<s32>(previous), -10, 10, 0); // 0x00431990
    self->field14 = handle;                   // [esi+0x14]
    if (handle == 0xFFFFFFFF)                 // cmp eax,-1
        return;
    // The range check runs with the handle in ECX and the item in EAX; its
    // result (AL) is the +0x18 flag.
    SceneRangeCheck check;
    check.vtable = reinterpret_cast<void *>(handle);
    self->field18 = check.AcceptsPosition(static_cast<s32>(reinterpret_cast<uintptr_t>(item)))
                        ? 1 : 0;          // 0x00431560
}
// ---------------------------------------------------------------------------
// 0x004302C0 - rebuild the masked list: release the old list (vtable slot 0
// with argument 1) and the old array, allocate and construct a 0xCC-byte
// object, let it accept the source (slot 1) and on success rebuild the
// element array. Returns true when the new list accepted the source.
// @lift 004302C0
// @this esi
// @class Registry
// @branches 7
// @indirect 4
// @extra 0x0
// @delegatedGlobals 0x0625D90 0x943480 0xEAF02C
// ---------------------------------------------------------------------------
bool RebuildMaskedList(Registry *self, RegistrySource *source)
{
    if (source == nullptr)                    // test ebx,ebx
        return false;

    MaskedList *masked = self->maskedList;     // [esi]
    if (masked != nullptr) {
        masked->vtable->release(masked, 1);    // mov eax,[ecx]; mov edx,[eax]; push 1; call edx
        self->maskedList = nullptr;
    }

    u8 *oldArray = self->array;               // [esi+4]
    if (oldArray != nullptr) {
        u32 header = *reinterpret_cast<u32 *>(oldArray - 4); // [eax-4]
        ArrayUnwind(oldArray, header, 0x14, oldArray, kRegistryElementType); // 0x008C69E3
        --g_allocatedObjectCount;             // dec [0xEAF02C]
        reinterpret_cast<void (*)(void *)>(
            *reinterpret_cast<void **>(0x00943480))(oldArray - 4); // call [0x943480]
        self->array = nullptr;
    }

    MaskedList *created = nullptr;
    void *storage = OperatorNew(0xCC);         // 0x00830CA0
    if (storage != nullptr)
        created = ConstructMaskedList(storage); // 0x00432EB0
    self->maskedList = created;               // [esi]
    if (created == nullptr)                   // je 0x430358
        return false;
    if (created->vtable->accept(created, source)) { // eax=[edx+4]; push ebx; call eax
        RebuildElementArray(self);            // push esi; 0x00430B90
        return true;                          // mov al,1
    }
    created->vtable->release(created, 1);      // release path
    self->maskedList = nullptr;
    return false;                             // xor al,al
}
// ---------------------------------------------------------------------------
// 0x00430370 - refresh the centreline work object. For each of the 8 children
// of the 0x00EAEE90 list: project the work handle over the range, store the
// result at child+0x328, build a work vector, measure the last line entry,
// then reset the work fields and call 0x00430460. [ebp+8] is the work object.
// @lift 00430370
// @this stack
// @branches 4
// @indirect 1
// @delegatedGlobals 0xEAEE90
// ---------------------------------------------------------------------------
void RefreshCenterlineWork(CenterlineWork *work)
{
    if (work->field00 == nullptr)              // cmp dword ptr [ebx], 0
        return;
    LineManagerList *list = g_lineManagerList; // [0xEAEE90]
    for (s32 i = 0; i < 8; ++i) {              // cmp eax,8 / jl
        LineManagerChild *child =
            static_cast<LineManagerChild *>(GetListChild(list, i)); // call [eax+0x18]
        if (child == nullptr)                 // test esi,esi
            continue;
        void *context = child->context;        // [esi+0xCC]
        (void)context;
        // Build a range struct on the stack, then project it. The three
        // pushed values are left on the stack by 0x00430150 (ret 0 inferred).
        s32 range[5];
        BuildRangeStruct(range, 1, -1, -1);    // 0x00430150
        u32 active = ProjectSampleRange(
            static_cast<LineRangeSource *>(work->field00),
            static_cast<const f32 *>(static_cast<void *>(range)), -1, -1, 1, 0); // 0x00431990
        child->field328 = active;              // [esi+0x328]

        void *vector = BuildRangeStruct(range, 0, 0, 0); // 0x00430150
        LineTable *table = *reinterpret_cast<LineTable **>(
            static_cast<u8 *>(work->field00) + 4);       // [[ebx]+4]
        s32 index = 0;
        if (table->count > 0)                  // jg
            index = table->count - 1;
        LineEntry *entry = &table->entries[index]; // + index*0x44
        MeasureLine(reinterpret_cast<LineFilter *>(work->field00),
                    static_cast<const f32 *>(vector), index, entry); // 0x00432AF0
    }
    work->field10 = 0.0f;                       // [ebx+0x10]
    work->field0C = 0;                         // [ebx+0xC]
    work->field14 = 0;                         // [ebx+0x14]
    ResetCenterline(work, 0.0f);               // 0x00430460
}
}
