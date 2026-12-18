// ---------------------------------------------------------------------------
// clHudNamcamActionScribbleMustache.cpp - NamCam scribble/mustache action
//
// The owner object at +0x10 is a sound/HUD effect host; a subobject at
// owner+0x58 is called through its vtable (slot +0x14 for effect requests,
// slot +0x20 for the state query). Two parallel dword tables at 0x00A9AB48 /
// 0x00A9AB4C map the effect index to the ids passed to the host.
// ---------------------------------------------------------------------------
#include "mkdx/audio/clHudNamcamActionScribbleMustache.h"
namespace mkdx {
// 0x006AB370 - start the action: store owner and index, request the matching
// effect ids, then enter state 1. `ret 8` (two arguments).
// @lift 006AB370
// @this esi   (esi = ecx at entry)
// @class clHudNamcamActionScribbleMustache
// @branches 1
// @indirect 3
void clHudNamcamActionScribbleMustache::Init(void *owner, uint32_t index)
{
    field10 = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(owner));
    field14 = index;

    void *host = reinterpret_cast<void *>(static_cast<uintptr_t>(field10) + 0x58);
    if (field14 == 0) {
        CallVirtual2(host, 0x14, 0x64403C82, 3);
        CallVirtual2(host, 0x14, 0xF5A8730E, 1);
    } else {
        const uint32_t *tableA = reinterpret_cast<const uint32_t *>(0x00A9AB48);
        const uint32_t *tableB = reinterpret_cast<const uint32_t *>(0x00A9AB4C);
        CallVirtual2(host, 0x14, tableA[field14], 6);
        CallVirtual2(host, 0x14, tableB[field14], 1);
    }
    field18 = 1;
}
// 0x006AB3E0 - one state-machine step when running (state 1): request the
// second effect id for the current index, then move to state 2.
// @lift 006AB3E0
// @this esi   (esi = ecx at entry)
// @class clHudNamcamActionScribbleMustache
// @branches 2
// @indirect 2
void clHudNamcamActionScribbleMustache::Update()
{
    if (field18 != 1)
        return;

    void *host = reinterpret_cast<void *>(static_cast<uintptr_t>(field10) + 0x58);
    if (field14 == 0)
        CallVirtual2(host, 0x14, 0xF5A8730E, 2);
    else {
        const uint32_t *tableB = reinterpret_cast<const uint32_t *>(0x00A9AB4C);
        CallVirtual2(host, 0x14, tableB[field14], 2);
    }
    field18 = 2;
}
// 0x006AB430 - second state-machine step (also when state 1): request the
// effect id again with argument 2, then move to state 3.
// @lift 006AB430
// @this esi   (esi = ecx at entry)
// @class clHudNamcamActionScribbleMustache
// @branches 2
// @indirect 3
void clHudNamcamActionScribbleMustache::UpdateNext()
{
    if (field18 != 1)
        return;

    void *host = reinterpret_cast<void *>(static_cast<uintptr_t>(field10) + 0x58);
    if (field14 == 0)
        CallVirtual2(host, 0x14, 0xF5A8730E, 2);
    else {
        const uint32_t *tableB = reinterpret_cast<const uint32_t *>(0x00A9AB4C);
        CallVirtual2(host, 0x14, tableB[field14], 2);
    }
    field18 = 3;
}
// 0x006AB490 - vtable slot 5: done when the host reports state 2 or 4.
// @lift 006AB490
// @this ecx
// @class clHudNamcamActionScribbleMustache
// @branches 2
// @indirect 1
// @delegated 0x58 (offset inside the host object, reached after ECX is reloaded with field10+0x58)
bool clHudNamcamActionScribbleMustache::IsDone()
{
    void *host = reinterpret_cast<void *>(static_cast<uintptr_t>(field10) + 0x58);
    const uint32_t *tableB = reinterpret_cast<const uint32_t *>(0x00A9AB4C);
    uint32_t result = CallVirtual1(host, 0x20, tableB[field14]);
    uint8_t state = static_cast<uint8_t>(result);
    return state == 2 || state == 4;
}
}
