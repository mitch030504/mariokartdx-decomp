// shared_file_resource.cpp - see include/mkdx/core/shared_file_resource.h.
#include "mkdx/core/shared_file_resource.h"
namespace mkdx {
// 0x00868BC0 - deleting destructor: tears the +0x08 sub-object down through
// 0x008494D0, installs the 0x0099CFBC vtable, then frees the object when the
// deleting flag is set. Returns the object.
// @lift 00868BC0
// @this edi   (edi = ecx at entry)
// @class clSharedFileResource
// @branches 1
// @indirect 1
// @extra 0x00 0x08 (vtable store without an explicit offset; sub-object via lea)
void *clSharedFileResource::Release(bool deleting)
{
    WorkerThreadTeardown(&field08);         // 0x008494D0, argument is this+8
    vtable = (void *)0x0099CFBC;            // +0x00
    if ((deleting & 1) != 0) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00868C00 - flag test: returns whether the +0x04 byte is still clear.
// @lift 00868C00
// @this ecx
// @class clSharedFileResource
// @branches 0
// @indirect 0
bool clSharedFileResource::IsFlagClear()
{
    return field04 == 0;                   // +0x04
}
// 0x00868B10 - forwards to the +0x10 slot of the vtable with (this, argument,
// 1) as the arguments.
// @lift 00868B10
// @this ecx
// @class clSharedFileResource
// @branches 0
// @indirect 1
// @extra 0x00 (the vtable load is `[ecx]`, with no explicit +0 offset)
void clSharedFileResource::Forward3(void *arg)
{
    void (*slot)(void *, void *, int) =
        *(void (**)(void *, void *, int))((u8 *)vtable + 0x10);
    slot(this, arg, 1);
}
// 0x00868C10 - mode check: in callback mode forwards (arg, 0x00868C60) to
// 0x00849560 and returns whether it succeeded; otherwise probes the file with
// 0x00849420 and raises the +0x04 flag when that succeeds.
// @lift 00868C10
// @this edi   (edi = ecx at entry)
// @class clSharedFileResource
// @branches 2
// @indirect 0
bool clSharedFileResource::Check4(void *arg, u8 mode)
{
    if (mode != 0) {
        return BinProcesserVtableInit(arg, (void *)0x00868C60) != nullptr; // 0x00849560
    }
    bool opened = CrtFileHelper() != nullptr;   // 0x00849420
    if (opened)
        field04 = 1;                       // +0x04
    return opened;
}
namespace {
// Length of a NUL-terminated string (the guest inlines it as a scan loop).
u32 StrLen(const char *text)
{
    const char *end = text;
    while (*end != 0) {
        end++;
    }
    return (u32)(end - text);
}
}  // namespace
// ---------------------------------------------------------------------------
// 0x0084AD00 - clSharedFileResource::Acquire.
//
// Locks the mutex at +0x18, builds the key string from `name`, looks it up in
// the shared map at +0x14, and either bumps the entry reference count or
// creates the object (vtable 0x00A11D9C), initialises it through its vtable
// slots 7/4/0 and inserts a {resource, 1, 6} entry. The result is stored
// through the stack argument. Returns false when an existing entry is not in
// state 6 or when the new object refuses the name.
//
// `this` arrives in ECX (moved to EDI), `name` in EDX, the out pointer on the
// stack; ret 4. The SEH frame and the /GS cookie are compiler scaffolding and
// are not reconstructed.
// ---------------------------------------------------------------------------
// @lift 0084AD00
// @this edi (clSharedFileResource in ECX at entry, moved to EDI)
// @class clSharedFileResource
// @check manual
// @note the [edi+0x8] store at 0x0084AEFF targets the inserted entry record, not `this`, so the mechanical field check cannot see it
// @branches 14
// @indirect 8
bool clSharedFileResource::Acquire(const char *name, void **out)
{
    // 0x0084AD2B-0x0084AD44: take the guarding mutex for the whole lookup.
    WaitForSingleObject(mutex18, 0xFFFFFFFF);           // 0x009431C0

    // 0x0084AD4F-0x0084AD72: key = name, as an SSO std::string.
    char keyStorage[0x10];
    u32 keySize = 0;
    u32 keyCapacity = 0xF;                              // +0x18 in the frame
    keyStorage[0] = 0;
    StringAssign(keyStorage, name, StrLen(name));       // 0x00404BA0

    // 0x0084AD81: lookup on the map at +0x14.
    SharedResourceMapNode *candidate =
        (SharedResourceMapNode *)FindNodeByKey(keyStorage);  // 0x0084ABA0
    SharedResourceMapNode *node = candidate;

    // 0x0084AD8C-0x0084ADEA: inline key comparison of the map lookup -
    // size first, then StringCompareN over the shorter size.
    if ((void *)candidate != (void *)(uintptr_t)field04) { // field04 is a byte flag in the current model
        u32 nodeSize = *(u32 *)(candidate->keyString + 0x10);
        const char *nodeText = (*(u32 *)(candidate->keyString + 0x14) < 0x10)
                                   ? (const char *)candidate->keyString
                                   : *(const char **)candidate->keyString;
        const char *keyText = (keyCapacity < 0x10) ? keyStorage
                                                   : *(const char **)keyStorage;
        u32 n = (keySize < nodeSize) ? keySize : nodeSize;
        int cmp = StringCompareN(nodeText, keyText, n);  // 0x00429D30
        if (cmp == 0) {
            if (keySize < nodeSize) {
                cmp = -1;
            } else {
                cmp = (keySize != nodeSize) ? 1 : 0;
            }
        }
        // 0x0084ADE0: setl - a candidate sorting before the key is rejected.
        if (cmp < 0) {
            node = (SharedResourceMapNode *)field04;
        }
    }

    // 0x0084ADF4-0x0084AE1A: release the key string.
    if (keyCapacity >= 0x10) {
        g_liveBlockCount--;
        g_free(*(void **)keyStorage);                    // 0x00943480
    }
    keyCapacity = 0xF;
    keySize = 0;
    keyStorage[0] = 0;

    // 0x0084AE1D: existing entry?
    if ((void *)node != (void *)(uintptr_t)field04) { // field04 is a byte flag in the current model
        // 0x0084AE22: only a ready entry (state 6) can be shared.
        if (node->entry.state != 6) {
            ReleaseMutex(mutex18);                       // 0x00943180
            return false;
        }
        // 0x0084AE3C-0x0084AE4F: bump the reference count; a count that
        // was zero is clamped to one and the live-entry counter drops.
        node->entry.refCount++;
        if (node->entry.refCount <= 1) {
            node->entry.refCount = 1;
            field10--;                                  // +0x10
        }
        *out = node->entry.resource;
        ReleaseMutex(mutex18);
        return true;
    }

    // 0x0084AE5C: no entry - allocate and initialise the shared object.
    clSharedFileResource *fresh =
        (clSharedFileResource *)OperatorNew(0x34);      // 0x00830CA0
    if (fresh != 0) {
        fresh->vtable = (void *)0x00A11D9C;
        fresh->field04 = 0;
        fresh->field08 = 0;
        // The remaining stores zero +8/+0xC/+0x10/+0x18/+0x1C/+0x20/+0x24/
        // +0x28/+0x30 of the 0x34-byte block.
    }
    // NOTE: the guest does not check the allocation result before calling
    // through the vtable; preserved.

    // 0x0084AE94-0x0084AECC: initialise through the vtable. Slot 7 takes -1,
    // slot 4 takes (name, 1), slot 0 is the deleting destructor on refusal.
    fresh->VSlot7(-1);
    if (!fresh->Check4((void *)name, 1)) {
        fresh->Release(true);
        ReleaseMutex(mutex18);
        return false;
    }

    // 0x0084AED0-0x0084AF06: insert the entry {resource, 1, 6}.
    StdStringAssignHelper(keyStorage, name);             // 0x00404CA0
    SharedResourceEntry *entry =
        (SharedResourceEntry *)InsertNodeForKey(keyStorage);  // 0x0084B640
    StdStringDtor(keyStorage);                           // 0x00404710
    entry->resource = fresh;
    entry->refCount = 1;
    entry->state = 6;
    *out = fresh;

    ReleaseMutex(mutex18);                               // 0x0084AF0F
    return true;
}
}
