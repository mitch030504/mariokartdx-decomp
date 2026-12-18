// resource.cpp - see include/mkdx/core/resource.h.
#include <cstring>
#include "mkdx/core/resource.h"
#include "mkdx/core/clLineManager.h"
namespace mkdx {
// 0x004032B0 - readiness test: calls the +0x20 slot of the object at +0x58
// (with ECX = &field58 and the stack argument) and reports ready unless the
// result is 2 or 4.
// @lift 004032B0
// @this ecx
// @class ResourceHost
// @branches 2
// @indirect 1
bool ResourceHost::IsReady(void *arg)
{
    void *target = field58;                              // +0x58
    u8 (*slot)(void *, void *) = *(u8 (**)(void *, void *))((u8 *)target + 0x20);
    u8 state = slot(&field58, arg);
    return state != 2 && state != 4;
}
// 0x007395D0 - releases the block: calls the vtable slot 0 of the five owned
// slots at +0x04, frees the refcounted entry at +0x00 (and its +0x14 buffer),
// then clears the +0x1C array of +0x24 elements. The block arrives in EDI.
// @lift 007395D0
// @this edi
// @class ResourceBlock
// @branches 6
// @indirect 3
// @extra 0x00 (the entry store is `[edi] = ...`, with no explicit +0 offset)
void ResourceBlock::Release()
{
    void **slot = (void **)((u8 *)this + 4);
    for (int i = 0; i < 5; i++, slot++) {
        void *object = *slot;
        if (object != nullptr) {
            void **vtable = *(void ***)object;
            ((void (*)(void *, int))vtable[0])(object, 1);
            *slot = nullptr;
        }
    }
    void *entry = field00;                               // +0x00
    if (entry != nullptr) {
        void *buffer = *(void **)((u8 *)entry + 0x14);
        if (buffer != nullptr) {
            --g_liveBlockCount;
            g_free(buffer);
            *(void **)((u8 *)entry + 0x14) = nullptr;
        }
        --g_liveBlockCount;
        *(void **)((u8 *)entry + 0x1C) = nullptr;
        g_free(entry);
        field00 = nullptr;
    }
    u32 index = 0;
    if (field24 == 0)                                    // +0x24
        return;
    do {
        ((u32 *)field1C)[index] = 0;                      // +0x1C
        index++;
    } while (index < field24);
}
// 0x00806010 - opens a file through the runtime data base path: builds the
// std::string from g_data_base_path and calls the save-system helper with the
// string in ECX and the EDI argument in EAX. Returns the object (ECX).
// @lift 00806010
// @this ecx
// @class FilePathOpener
// @branches 2
// @indirect 1
void *FilePathOpener::Open()
{
    GuestString path = {};     // default std::string (buffer[0] = 0)
    path.capacity = 0xF;
    const char *base = g_data_base_path;                  // 0x00EAF130
    StringAssign(&path, base, strlen(base));              // 0x00404BA0
    ClFileSaveSystemHelper485DD0((void *)this, &path);    // 0x00485DD0, EDI in EAX
    if (path.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(path.data.heap);
    }
    return this;
}
// 0x00433E10 - looks an asset name up in the line-manager table and, when it
// is present, copies the six header dwords of the loaded block (+0x44) into
// +0x2C..+0x40 and shrinks +0x48 by 0x18. Object in ESI; the name string
// arrives in ECX.
// @lift 00433E10
// @this esi
// @class AssetLookup
// @branches 7
// @indirect 2
bool AssetLookup::LookupOrOpen(const char *name)
{
    clLineManager *manager = g_lineManager;        // 0x00EC29D0

    GuestString temp = {};                         // [ebp-0x2C]
    temp.capacity = 0xF;
    StringAssign(&temp, name, strlen(name));        // 0x00404BA0

    GuestString path = {};                         // [ebp-0x48]
    path.capacity = 0xF;
    path.size = 0;
    path.data.sso[0] = 0;
    BuildAssetPath(&path, (const char *)field44);   // 0x00806010, +0x44

    const char *pathText = path.capacity < 0x10 ? path.data.sso : path.data.heap;
    GuestString key = {};
    key.capacity = 0xF;
    StringAssign(&key, pathText, strlen(pathText)); // 0x00404BA0

    u8 found = MapFindString((u8 *)this + 0x48, manager, &key);  // 0x004601E0

    if (key.capacity >= 0x10) {
        --g_liveBlockCount;                        // 0x00EAF02C
        g_free(key.data.heap);                     // 0x00943480
    }
    if (path.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(path.data.heap);
    }

    if (found != 0 && field44 != nullptr) {         // +0x44
        void **src = (void **)field44;
        field2C = src[0];                          // +0x2C
        field30 = src[1];                          // +0x30
        field34 = src[2];                          // +0x34
        field38 = src[3];                          // +0x38
        field3C = src[4];                          // +0x3C
        field40 = src[5];                          // +0x40
        field48 -= 0x18;                           // +0x48
        return true;
    }
    return false;
}
}
#include "mkdx/core/clLineManager.h"
