// resource_cont2.cpp - see include/mkdx/core/resource_cont2.h.
#include <cstring>
#include "mkdx/core/resource_cont2.h"
#include "mkdx/core/clLineManager.h"   // g_lineManager (0x00EC29D0)
namespace mkdx {
// 0x00433E10 - builds the path string for the record's +0x44 field, loads it
// into the container at +0x48 and, on success, copies the loaded header into
// the record:
//   * path = data base path + *(+0x44) (0x00806010 fills the string);
//   * the path is copied into a by-value std::string and handed to
//     0x004601E0 together with the registry singleton and record+0x48;
//   * on success and non-null +0x44: +0x2C..+0x40 = six dwords of the loaded
//     header, +0x48 -= 0x18, return true.
// SEH frame and /GS cookie epilogue are compiler scaffolding (not
// reconstructed).
// @lift 00433E10
// @this esi   (esi = the record; `name` in ECX)
// @class ItemCategoryRecord
// @branches 7
// @indirect 2
// @extra 0x00 0x04 0x08 0x10 0x14 0x18 (the loaded header is read through the
//        +0x44 pointer in EAX, not through ESI)
bool LoadItemCategoryRecord(const char *name, ItemCategoryRecord *record)
{
    void *registry = g_lineManager;                // 0x00EC29D0 (name of the singleton)

    GuestString key = {};
    key.capacity = 0xF;
    StringAssign(&key, name, strlen(name));         // 0x00404BA0

    GuestString path = {};
    path.capacity = 0xF;
    // Real convention of 0x00806010: ECX = &path, EAX = record + 0x44.
    ((FilePathOpener *)&path)->Open();              // 0x00806010

    const char *cstr = path.capacity >= 0x10 ? path.data.heap : path.data.sso;
    GuestString temp = {};
    temp.capacity = 0xF;
    StringAssign(&temp, cstr, strlen(cstr));        // 0x00404BA0

    u8 ok = RecordContainerLoad((u8 *)record + 0x48, registry, &temp);  // 0x004601E0

    // Destruction of the two caller-owned strings (the by-value `temp`
    // argument is destroyed by the callee).
    if (path.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(path.data.heap);
    }
    path.capacity = 0xF;
    path.size = 0;
    path.data.sso[0] = 0;
    if (key.capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(key.data.heap);
    }
    key.capacity = 0xF;
    key.size = 0;
    key.data.sso[0] = 0;

    if (ok == 0 || record->field44 == nullptr)
        return false;
    ItemCategoryRecord *src = (ItemCategoryRecord *)record->field44;
    record->field2C = src->field00;                 // +0x2C
    record->field30 = src->field04;                 // +0x30
    record->field34 = src->field08;                 // +0x34
    record->field38 = src->field10;                 // +0x38
    record->field3C = src->field14;                 // +0x3C
    record->field48 -= 0x18;                        // +0x48
    record->field40 = src->field18;                 // +0x40
    return true;
}
}
