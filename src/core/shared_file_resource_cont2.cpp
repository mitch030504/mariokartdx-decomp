// shared_file_resource_cont2.cpp - see
// include/mkdx/core/shared_file_resource_cont2.h.
#include <cstring>
#include "mkdx/core/shared_file_resource_cont2.h"
namespace mkdx {
// 0x0084AD00 - registry acquire. Enters the lock at +0x18, builds a
// std::string key from `name`, looks it up in the registry at +0x14 and:
//   * live entry (+0x30 == 6): raises the +0x2C use count (clamped to 1 with a
//     +0x10 counter fix-up) and stores the +0x28 payload into *out;
//   * other entry: leaves the lock and returns false;
//   * no entry: allocates a 0x34-byte entry (vtable 0x00A11D9C), initialises
//     it through vtable slots +0x1C / +0x10, inserts it and fills *out.
// Returns true when *out was filled. Every path that took the lock releases
// it. The symbol map calls this a "vtable init"; the body is the acquire.
//
// The SEH frame and the /GS cookie epilogue are compiler scaffolding and are
// not reconstructed.
// @lift 0084AD00
// @this edi   (edi = ecx at entry; `name` in EDX, `out` at [ebp+8])
// @class clSharedFileResourceFull
// @branches 14
// @indirect 8
// @delegated 0x04 0x08 (the inserted entry object, reached after edi is reloaded)
// @extra 0x14 (the registry container is only taken by lea)
bool clSharedFileResourceFull::Acquire(const char *name, void **out)
{
    g_iat9431C0(field18, -1);                        // [0x009431C0]

    GuestString key = {};
    key.capacity = 0xF;
    StringAssign(&key, name, strlen(name));          // 0x00404BA0

    SharedFileEntry *node = SharedFileMapLowerBound(this, &key);  // 0x0084ABA0
    SharedFileEntry *end = (SharedFileEntry *)(uintptr_t)field04End;
    SharedFileEntry *chosen;
    if (node == end) {
        chosen = end;
    } else {
        const char *nodeKey = node->key.capacity >= 0x10
                                  ? node->key.data.heap
                                  : node->key.data.sso;
        const char *tempKey = key.capacity >= 0x10
                                  ? key.data.heap
                                  : key.data.sso;
        u32 count = key.size < node->key.size ? key.size : node->key.size;
        s32 cmp = GuestStringCompare(nodeKey, tempKey, count);  // 0x00429D30
        bool less;
        if (cmp != 0)
            less = cmp < 0;
        else
            less = key.size < node->key.size;
        chosen = less ? end : node;
    }

    // Temporary key destruction.
    if (key.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(key.data.heap);
    }
    key.capacity = 0xF;
    key.size = 0;
    key.data.sso[0] = 0;

    if (chosen != end) {
        if (chosen->state30 == 6) {
            chosen->useCount2C += 1;
            if (!(chosen->useCount2C > 0)) {         // signed > check
                chosen->useCount2C = 1;
                field10 -= 1;                       // +0x10
            }
            *out = (void *)(uintptr_t)chosen->payload28;
        } else {
            g_iat943180(field18);                   // [0x00943180]
            return false;
        }
    } else {
        SharedFileEntry *entry = (SharedFileEntry *)OperatorNew(0x34);  // 0x00830CA0
        if (entry != nullptr) {
            entry->vtable = (void *)0x00A11D9C;
            entry->entryFlag04 = 0;
            entry->entryKind08 = 0;
            *(u32 *)&entry->key.data.sso[0] = 0;    // +0x0C
            *(u32 *)&entry->key.data.sso[4] = 0;    // +0x10
            *(u32 *)&entry->key.data.sso[0xC] = 0;  // +0x18
            entry->key.size = 0;                   // +0x1C
            entry->key.capacity = 0;                // +0x20
            entry->field24 = 0;
            entry->payload28 = 0;
            entry->state30 = 0;
            // +0x14 and +0x2C are left uninitialised by the original (preserved).
        } else {
            entry = nullptr;
        }
        void **vt = *(void ***)entry;
        ((void (*)(void *, int))vt[7])(entry, -1);                  // vtable +0x1C
        u8 ok = ((u8 (*)(void *, const char *, int))vt[4])(entry, name, 1);  // +0x10
        if (ok == 0) {
            ((void (*)(void *, int))vt[0])(entry, 1);               // vtable +0x00
            g_iat943180(field18);                   // [0x00943180]
            return false;
        }
        StringHelper404CA0(&key, 0xF);              // 0x00404CA0
        SharedFileEntry *inserted = (SharedFileEntry *)SharedFileMapInsert((SharedFileEntry *)&key);  // 0x0084B640
        StdStringDtor(&key);                       // 0x00404710
        inserted->entryFlag04 = 1;
        inserted->entryKind08 = 6;
        *out = entry;
    }

    g_iat943180(field18);                           // [0x00943180]
    return true;
}
}
