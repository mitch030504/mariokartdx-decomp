// clLineManager.cpp - see include/mkdx/core/clLineManager.h.
#include <cstring>
#include "mkdx/core/clLineManager.h"
namespace mkdx {
// 0x004315E0 - fills the object: vtable 0x009A0180, +0x04 cleared, +0x08 and
// +0x0C set to -1 and every float parameter zeroed. Object in EAX.
// @lift 004315E0
// @this eax
// @class clLineManager
// @branches 0
// @indirect 0
// @extra 0x00 (vtable store without an explicit offset) 0x10 0x14 0x18 0x1C 0x20 0x24 0x28 0x2C 0x30 0x34 0x38 0x3C 0x40 0x44 0x48 0x4C 0x50 0x54 0x58 0x5C (float stores are not counted)
void clLineManager::InitFields()
{
    vtable = (void *)0x009A0180;        // +0x00
    array = nullptr;                   // +0x04
    field08 = -1;                      // +0x08
    field0C = -1;                      // +0x0C
    // every float parameter +0x10..+0x5C is zeroed
    for (float *p = &field10; p <= &field5C; p++)
        *p = 0.0f;
}
// 0x004316A0 - finalizer: installs the vtable, releases the slot array when
// present, then resets the scalar and float parameters. Object in ECX.
// @lift 004316A0
// @this esi   (esi = ecx at entry)
// @class clLineManager
// @branches 1
// @indirect 0
// @extra 0x00 0x04 (vtable store without an offset; +0x04 is only compared) 0x10 0x14 0x18 0x1C 0x20 0x24 0x28 0x2C 0x30 0x34 0x38 0x3C 0x40 0x44 0x48 0x4C 0x50 0x54 0x58 0x5C (float stores are not counted)
void clLineManager::Finalize()
{
    vtable = (void *)0x009A0180;        // +0x00
    if (array != nullptr)              // +0x04
        ReleaseArrayContents();        // 0x004318B0 (edi = &array)
    field08 = -1;                      // +0x08
    field0C = -1;                      // +0x0C
    // every float parameter +0x10..+0x5C is zeroed
    for (float *p = &field10; p <= &field5C; p++)
        *p = 0.0f;
}
// 0x00431670 - deleting destructor: finalizes, then frees the object when the
// deleting flag is set. Returns the object.
// @lift 00431670
// @this ecx
// @class clLineManager
// @branches 1
// @indirect 1
void *clLineManager::Release(bool deleting)
{
    Finalize();                        // 0x004316A0
    if ((deleting & 1) != 0) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00431890 - releases the slot array when the +0x04 pointer is set.
// @lift 00431890
// @this ecx
// @class clLineManager
// @branches 1
// @indirect 0
void clLineManager::ReleaseArrayIfSet()
{
    if (array != nullptr)              // +0x04
        ReleaseArrayContents();        // 0x004318B0 (edi = &array)
}
// 0x004318B0 - frees every non-null slot of the array and the array itself,
// then clears the owner pointer. The slot pointer arrives in EDI
// (&owner->array).
// @lift 004318B0
// @this edi
// @class clLineManager
// @branches 4
// @indirect 2
// @extra 0x04 (the array pointer is reached as `[edi]`, i.e. owner + 0x04)
void clLineManager::ReleaseArrayContents()
{
    LineRecordArray *records = array;   // +0x04
    if (records->count > 0) {            // +0x2A8, signed
        for (s32 i = 0; i < records->count; i++) {
            void *element = *(void **)((u8 *)records + i * 0x44);
            if (element != nullptr) {
                --g_liveBlockCount;
                g_free(element);
                *(void **)((u8 *)records + i * 0x44) = nullptr;
            }
        }
    }
    if (records != nullptr) {
        --g_liveBlockCount;
        g_free(records);
        array = nullptr;                // +0x04
    }
}
// 0x00431710 - "can begin" predicate: builds a string from the name, looks it
// up in the registry, and requires an enabled record whose name starts with
// "LINE" and whose remaining count is zero. Object in ECX.
// @lift 00431710
// @this ecx
// @class clLineManager
// @branches 10
// @indirect 0
// @delegated 0x04 0x08 0x10 (record fields) 0x14 (capacity of the temporary string)
bool clLineManager::CanBegin(const char *name)
{
    GuestString temp = {};             // capacity at +0x14
    temp.capacity = 0xF;
    StringAssign(&temp, name, strlen(name));        // 0x00404BA0
    clLineManager *manager = g_lineManager;        // 0x00EC29D0
    LineRecord *record = (LineRecord *)manager->FindRecord(&temp); // 0x00460400
    if (record == nullptr)
        return false;
    if (record->field04 == nullptr)                 // +0x04
        return false;
    if (record->field08 <= 0)                       // +0x08, signed
        return false;
    if (record->flag10 == 0)                        // +0x10
        return false;
    const char *text = (const char *)record->field04;
    if (text[0] != 'L' || text[1] != 'I' || text[2] != 'N' || text[3] != 'E')
        return false;
    if (*(u32 *)(text + 4) - 1 != 0)
        return false;
    return BeginRecord();                          // 0x00432260
}
// 0x004317C0 - resets the manager: installs the -1 sentinels and zeroes every
// float parameter, then walks the slot array. For each live element of a slot
// it either raises the slot's +0x3C flag (element id 0x0B) or clears the
// element-table entry indexed by a running cross-slot counter. Object in ECX.
// @lift 004317C0
// @this ecx
// @class clLineManager
// @branches 7
// @indirect 0
// @extra 0x10 0x5C (float stores are not counted by the checker)
void clLineManager::ResetSlots()
{
    field08 = -1;                      // +0x08
    field0C = -1;                      // +0x0C
    for (float *p = &field10; p <= &field5C; p++)
        *p = 0.0f;                     // +0x10..+0x5C

    LineRecordArray *records = array;  // +0x04
    if (records->count <= 0)            // +0x2A8, signed
        return;

    s32 slotBase = 0;                  // [ebp-8]: +0x11 per slot
    for (s32 i = 0; i < records->count; i++) {   // [ebp-0xC]
        LineSlot *slot = (LineSlot *)((u8 *)records + i * 0x44);
        if (slot->count > 0) {          // +0x04, signed
            for (s32 j = 0; j < slot->count; j++) {
                u16 id = *(u16 *)((u8 *)slot->elements + j * 0x28 + 0x24);
                if ((s32)id > 0) {
                    if (id > 0x0A) {
                        if (id == 0x0B)
                            slot->flag3C = 1;              // +0x3C
                    } else {
                        *(s32 *)((u8 *)records + 0x0C + (slotBase + id) * 4) = 0;
                    }
                }
            }
        }
        slotBase += 0x11;
    }
}
// 0x0068DFD0 - looks three names up in the line-manager registry and stores
// the records at out+0x0C/+0x10/+0x14. First name arrives in EDX, the other
// two on the stack, out in EDI; ret 8.
// @lift 0068DFD0
// @this edi
// @class LineTriple
// @branches 3
// @indirect 0
void LineLookupTriple(const char *a, const char *b, const char *c, LineTriple *out)
{
    clLineManager *manager = g_lineManager;        // 0x00EC29D0

    GuestString ta = {};               // [esp]: size at +0x10, capacity at +0x14
    ta.capacity = 0xF;
    StringAssign(&ta, a, strlen(a));                // 0x00404BA0
    out->rec0 = manager->FindRecord(&ta);           // +0x0C, 0x00460400

    GuestString tb = {};
    tb.capacity = 0xF;
    StringAssign(&tb, b, strlen(b));
    out->rec1 = manager->FindRecord(&tb);           // +0x10

    GuestString tc = {};
    tc.capacity = 0xF;
    StringAssign(&tc, c, strlen(c));
    out->rec2 = manager->FindRecord(&tc);           // +0x14
}
// 0x00432260 - rebuilds the slot array from a "LINE" record: validates the
// record, allocates the 0x2AC-byte array, counts per slot how many entries
// name it, allocates each slot's element array, then copies every entry's
// transform into its slot and accumulates the slot's +0x08 float.
// this in EDX, record in ECX; returns true on success.
// @lift 00432260
// @this edx
// @class clLineManager
// @branches 22
// @indirect 2
// @extra 0x04 (the slot array is reached through ESI, not EDX)
bool clLineManager::BeginRecord(LineRecord *record)
{
    if (record == nullptr)
        return false;
    LineNameBlock *name = (LineNameBlock *)record->field04;   // +0x04
    if (name == nullptr)
        return false;
    if (record->remain08 <= 0)                                  // +0x08, signed
        return false;
    if (record->flag10 == 0)                                   // +0x10
        return false;
    if (name->magic[0] != 'L' || name->magic[1] != 'I' ||
        name->magic[2] != 'N' || name->magic[3] != 'E' ||
        name->version != 1)
        return false;

    VFunc3();                          // virtual slot 3 (dispatch through [this])

    array = (LineRecordArray *)OperatorNew(0x2AC);            // 0x00830CA0
    Memset(array, 0, 0x2AC);                                   // 0x008C6F7E
    if (array == nullptr)
        return false;
    if (record->remain08 <= 0)
        return false;

    array->count = 0;                                         // +0x2A8

    for (s32 slotIndex = 0; slotIndex < 0x0A; slotIndex++) {
        LineSlot *slot = (LineSlot *)((u8 *)array + 8 + slotIndex * 0x44);
        s32 matches = 0;
        if (name->entryCount > 0) {                            // +0x0C
            for (s32 k = 0; k < name->entryCount; k++) {
                u16 id = *(u16 *)(name->entries + k * 0x28 + 0x26);
                if (id == slotIndex)
                    matches++;
            }
        }
        slot->count = matches;                                // +0x04
        slot->accum08 = 0.0f;                                  // +0x08
        if (matches > 0) {
            slot->elements = OperatorNew(matches * 0x28);     // +0x00
            array->count++;
            if (array->count > 0x0A)
                array->count = 0x0A;
        }
    }

    s32 used2[10] = {};                // [ebp-0x2C] again
    if (name->entryCount <= 0)
        return true;
    for (s32 e = 0; e < name->entryCount; e++) {
        LineEntry entry = {};
        g_copyLineEntry(&entry, 0x28, name->entries + e * 0x28);  // [0x009434F8]

        s32 slotNo = entry.f26;
        LineSlot *slot = (LineSlot *)((u8 *)array + slotNo * 0x44);
        LineElement *dst = (LineElement *)slot->elements + used2[slotNo];

        float value = entry.f00;
        void *owner = g_lineRecordOwner;                       // 0x00EAEE84
        if (owner != nullptr) {
            void *sub = *(void **)((u8 *)owner + 0x38);
            if (sub != nullptr && *(u8 *)((u8 *)sub + 0x2541) != 0)
                value = -value;
        }
        dst->f00 = value;
        dst->f04 = entry.f04;
        dst->f08 = entry.f08;
        dst->f0C = entry.f0C;
        dst->f10 = entry.f10;
        dst->f14 = entry.f14;
        dst->f18 = entry.f18;
        dst->f1C = entry.f1C;
        dst->f20 = entry.f20;
        dst->f24 = entry.f24;
        dst->f26 = (u16)slotNo;
        slot->accum08 += entry.f20;                           // +0x08
        used2[slotNo]++;
    }
    return true;
}
// 0x00460400 - record lookup with insertion: lower-bounds the name in the
// manager's node tree, compares the key, and either returns the node's value
// (+0x28) or allocates and inserts a default node. The temporary name string
// is freed on every exit path. Object in ECX; the name is passed by value
// (ret 0x1C = this + 0x18 string bytes).
// @lift 00460400
// @this ecx
// @class clLineManager
// @branches 16
// @indirect 5
// @extra 0x04 (the tree head is reached through EDI, not ECX)
// NOTE: the symbol map calls this "destroy", but the body lower-bounds,
// allocates a 0x2C node, copies the key and inserts - a lookup/insert, not a
// teardown. The tree head is read from [this+4] here while 0x00432260 uses
// [this+4] as the slot array; the evidence does not reconcile the two views.
void *clLineManager::FindRecord(GuestString *name)
{
    LineMapNode *head = (LineMapNode *)array;          // +0x04 (tree head here)
    LineMapNode *node = MapLowerBound(this, name);      // 0x00460BD0
    LineMapNode *where;

    if (node != head) {
        const char *nodeText = node->key.capacity < 0x10
                                   ? node->key.data.sso
                                   : node->key.data.heap;
        size_t nodeLen = node->key.size;                // +0x1C
        size_t n = name->size < nodeLen ? name->size : nodeLen;
        const char *text = name->capacity < 0x10
                               ? name->data.sso
                               : name->data.heap;
        int cmp = StringCompareN(nodeText, text, n);    // 0x00429D30
        if (cmp == 0) {
            if (name->size < nodeLen)
                cmp = -1;
            else if (name->size > nodeLen)
                cmp = 1;
        }
        where = cmp < 0 ? head : node;
    } else {
        where = head;
    }

    if (where == head) {
        LineMapNode *nn = (LineMapNode *)OperatorNew(0x2C);   // 0x00830CA0
        if (nn != nullptr) {
            // default key/value construction, exactly the stores the lift makes
            nn->left = nullptr;
            nn->parent = nullptr;
            nn->right = nullptr;
            *(u32 *)((u8 *)nn + 0x14) = 0;
            *(u32 *)((u8 *)nn + 0x18) = 0;
            nn->key.size = 0;                          // +0x1C
            nn->key.capacity = 0;                      // +0x20
            ((u8 *)nn)[0x10] = 0;
            nn->value = nullptr;                       // +0x28
        }

        const char *text = name->capacity < 0x10
                               ? name->data.sso
                               : name->data.heap;
        void *ok = CrtFileHelper(text);                 // 0x00849420 (arg in EAX)
        if (ok != nullptr) {
            GuestString tmp = {};                      // [ebp-0x34]
            tmp.capacity = 0xF;
            StringCopyCtor(&tmp, name);                 // 0x004047D0
            void *key = MapKeyAlloc(this, &tmp);        // 0x00461390
            LineMapNode *inserted = nullptr;            // [ebp-0x40]
            MapInsertNode(this, &inserted, key);        // 0x00461080
            if (tmp.capacity >= 0x10) {
                --g_liveBlockCount;
                g_free(tmp.data.heap);
            }
            if (name->capacity >= 0x10) {
                --g_liveBlockCount;
                g_free(name->data.heap);
            }
            return nn;
        }
        if (nn != nullptr) {
            WorkerThreadTeardown(nn);                   // 0x008494D0
            --g_liveBlockCount;
            g_free(nn);
        }
        if (name->capacity >= 0x10) {
            --g_liveBlockCount;
            g_free(name->data.heap);
        }
        return nullptr;
    }

    void *result = where->value;                       // +0x28
    if (name->capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(name->data.heap);
    }
    return result;
}
}
