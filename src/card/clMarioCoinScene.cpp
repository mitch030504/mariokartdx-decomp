// ---------------------------------------------------------------------------
// clMarioCoinScene.cpp - see clMarioCoinScene.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clMarioCoinScene.h"
// 0x007E76C0 - MSVC scalar deleting destructor.
// @lift 007E76C0
// @this esi   (esi = ecx at entry)
// @class clMarioCoinScene
// @branches 1
// @indirect 1
void *clMarioCoinScene::Release(bool deleteThis)
{
    this->~clMarioCoinScene();         // 0x007E76F0
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x007E7680 - vtable slot 6: lazily assign the default name and return the
// string data (heap block when the capacity left SSO, buffer otherwise).
// @lift 007E7680
// @this edi   (edi = ecx at entry)
// @class clMarioCoinScene
// @branches 2
// @indirect 0
// @extra 0xA4 (the buffer address is taken with lea, not read as a field)
const char *clMarioCoinScene::GetString()
{
    if (string_size == 0)
        AssignString(string_buffer,
                     "F:\\workspace\\rom\\branches\\jpn\\update8\\Source\\Menu/Scene/clMarioCoinScene.h"); // 0x00A08580, string in ESI
    if (string_capacity >= 0x10)
        return *reinterpret_cast<const char **>(string_buffer);
    return reinterpret_cast<const char *>(string_buffer);
}
// 0x007E76F0 - destructor body: tear down the embedded animation (its vtable,
// parameter map and subobject), free the string heap block, reset the string
// and run the menu-scene base destructor.
// @lift 007E76F0
// @this esi   (esi = [ebp+8]: the object is passed on the stack)
// @class clMarioCoinScene
// @branches 1
// @indirect 1   (the `call [0x943480]` free-function pointer)
// @extra 0x00,0xC0 (the vtable store has no explicit offset; the animation address is lea-only)
clMarioCoinScene::~clMarioCoinScene()
{
    vtable = 0x00A085D4;

    animation.vtable = 0x009DAB14;
    DestroyParamMap(&animation.m_param_map);              // 0x0060D900, ECX = +0x84
    DestroyAnimationSub(reinterpret_cast<uint8_t *>(&animation) + 0xC); // 0x00402CD0

    if (string_capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(string_buffer);
    }
    string_capacity = 0xF;
    string_size = 0;
    string_buffer[0] = 0;

    this->clMenuSceneBase::~clMenuSceneBase(); // 0x007E8F40
}
// 0x007E7900 - vtable slot 7: advance the embedded animation.
// @lift 007E7900
// @this ecx
// @class clMarioCoinScene
// @branches 0
// @indirect 0
// @extra 0xC0 (the animation address is taken with lea)
void clMarioCoinScene::AdvanceAnimation()
{
    animation.Advance(); // 0x007A3FA0
}
// 0x007E7910 - vtable slot 8: run the embedded animation's state cleanup.
// @lift 007E7910
// @this ecx
// @class clMarioCoinScene
// @branches 0
// @indirect 0
// @extra 0xC0 (the animation address is taken with lea)
void clMarioCoinScene::CleanupAnimation()
{
    animation.CleanupState(); // 0x007A4050
}
// 0x007E7980 - vtable slot 9: true unless the boot flags exist and their
// +0x1A byte is clear.
// @lift 007E7980
// @this none
// @class clMarioCoinScene
// @branches 2
// @indirect 0
bool clMarioCoinScene::CheckBootFlag()
{
    if (g_bootFlags == 0)
        return true;
    if (g_bootFlags[0x1A] != 0)
        return true;
    return false;
}
// 0x007E79A0 - vtable slot 18: push a float parameter into the embedded
// animation (slot 3), then run its slot 2 (`ret 4`).
// @lift 007E79A0
// @this ecx
// @class clMarioCoinScene
// @branches 0
// @indirect 2
void clMarioCoinScene::SetParam(float value)
{
    void **animVtable = *reinterpret_cast<void ***>(&animation);
    ((void (*)(clMarioCoinAnimation *, float)) animVtable[3])(&animation, value);
    ((void (*)(clMarioCoinAnimation *)) animVtable[2])(&animation);
}
// 0x007E7920 - vtable slot 11: shown when the shared menu resource is fully
// populated, the scene query agrees, and the animation's slot 2 says so.
// @lift 007E7920
// @this esi   (esi = ecx at entry)
// @class clMarioCoinScene
// @branches 6
// @indirect 0   (the tail `jmp edx` is a dispatch_jmp, not counted by the checker)
// @extra 0x38,0xC0 (the accesses use c->esi directly, which the extractor does not normalize)
bool clMarioCoinScene::IsShown()
{
    if (g_menuResource == 0)
        return false;
    if (*reinterpret_cast<uint32_t *>(g_menuResource + 0x04) == 0)
        return false;
    if (*reinterpret_cast<uint32_t *>(g_menuResource + 0x104) == 0)
        return false;
    if (*reinterpret_cast<uint32_t *>(g_menuResource + 0x108) == 0)
        return false;
    if (*reinterpret_cast<uint32_t *>(g_menuResource + 0x10C) == 0)
        return false;
    if (!QueryMenuSceneFlag(this, reinterpret_cast<void *>(menu_node))) // 0x007FB6C0
        return false;

    void **animVtable = *reinterpret_cast<void ***>(&animation);
    return ((bool (*)(clMarioCoinAnimation *)) animVtable[2])(&animation);
}
// 0x007A3FA0 - animation advance: notify the interface bus twice, reset the
// animation clock, arm the scene transition and start the audio handle.
// @lift 007A3FA0
// @this edi
// @class clMarioCoinAnimation
// @branches 1
// @indirect 3   (two interface slots and the scene submenu slot)
// @extra 0x04 (float store; the field extractor only counts integer rd/wr)
void clMarioCoinAnimation::Advance()
{
    void **ifaceVtable = *reinterpret_cast<void ***>(&interface_64);
    ((void (*)(uint32_t *, uint32_t, int)) ifaceVtable[5])(&interface_64, 0x4AC00C3, 1);
    ((void (*)(uint32_t *, uint32_t, int)) ifaceVtable[5])(&interface_64, 0x7E601DB, 1);

    m_time = 0.0f;
    field_8C = 1;
    m_advance_time = 1;

    uint32_t submenu = g_sceneManager->menu->submenu; // +0x580 of the scene
    void **submenuVtable = *reinterpret_cast<void ***>(&submenu);
    ((void (*)(uint32_t *, uint32_t, int)) submenuVtable[5])(
        reinterpret_cast<uint32_t *>(g_sceneManager->menu) + 0x580 / 4,
        0x16EF4ED9, 3);

    NotifyStateBegin(reinterpret_cast<void *>(reinterpret_cast<uint8_t *>(g_sceneManager->menu) + 0x51C)); // 0x007B5690

    if (g_audioHandle != 0)
        CHandleInit(reinterpret_cast<void *>(g_audioHandle), 0x6DC); // 0x004B75D0, 2 args

    g_arcadeSys[0x16C] = 1;
}
// 0x007B8800 - reset the 256-entry (8-byte) table at +8 and the two leading
// dwords.
// @lift 007B8800
// @this eax   (the object is in EAX at entry)
// @class clMarioCoinScene
// @branches 1
// @indirect 0
// @extra 0x00 (the vtable store has no explicit +0 offset)
void clMarioCoinScene::ResetTable()
{
    uint8_t *entry = reinterpret_cast<uint8_t *>(this) + 8;
    for (int i = 0; i < 0x100; ++i) {
        *reinterpret_cast<uint32_t *>(entry) = 0xFFFFFFFF;
        *reinterpret_cast<uint32_t *>(entry + 4) = 0;
        entry += 8;
    }
    vtable = 0;
    task_type = 0;
}
// 0x007BBE80 - find the row (0..2) of the 3x5 descriptor table at +8 whose
// entry list contains `value`; 7 when absent.
// @lift 007BBE80
// @this ecx
// @class clMarioCoinScene
// @branches 5
// @indirect 0
int clMarioCoinScene::FindRow(uint32_t value)
{
    uint8_t *rowBase = reinterpret_cast<uint8_t *>(this) + 8;
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 5; ++col) {
            int32_t count = *reinterpret_cast<int32_t *>(rowBase + col * 4);
            if (count <= 0)
                continue;
            uint32_t *entry =
                *reinterpret_cast<uint32_t **>(rowBase + col * 4 + 0x78);
            for (int i = 0; i < count; ++i) {
                if (entry[i * 2] == value)
                    return row;
            }
        }
        rowBase += 0x14;
    }
    return 7;
}
// 0x007BBEF0 - same search as FindRow, but the value is the stack argument and
// an absent entry yields -1.
// @lift 007BBEF0
// @this eax   (the object is in EAX at entry)
// @class clMarioCoinScene
// @branches 5
// @indirect 0
int clMarioCoinScene::FindRowOrMinus1(uint32_t value)
{
    uint8_t *rowBase = reinterpret_cast<uint8_t *>(this) + 8;
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 5; ++col) {
            int32_t count = *reinterpret_cast<int32_t *>(rowBase + col * 4);
            if (count <= 0)
                continue;
            uint32_t *entry =
                *reinterpret_cast<uint32_t **>(rowBase + col * 4 + 0x78);
            for (int i = 0; i < count; ++i) {
                if (entry[i * 2] == value)
                    return row;
            }
        }
        rowBase += 0x14;
    }
    return -1;
}
// 0x007BBF60 - true when some table entry is present, non-empty and marked
// live in the shared object's +0x760 byte array.
// @lift 007BBF60
// @this ecx
// @class clMarioCoinScene
// @branches 8
// @indirect 0
bool clMarioCoinScene::HasLiveEntry()
{
    if (g_objectEAEE5C == 0)
        return false;
    uint8_t *rowBase = reinterpret_cast<uint8_t *>(this) + 8;
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 5; ++col) {
            int32_t count = *reinterpret_cast<int32_t *>(rowBase + col * 4);
            if (count <= 0)
                continue;
            uint32_t *entry =
                *reinterpret_cast<uint32_t **>(rowBase + col * 4 + 0x78);
            for (int i = 0; i < count; ++i, entry += 2) {
                if (entry[0] == 0xFFFFFFFF)
                    continue;
                if (static_cast<int32_t>(entry[1]) <= 0)
                    continue;
                if (g_objectEAEE5C[entry[0] * 8 + 0x760] != 0)
                    return true;
            }
        }
        rowBase += 0x14;
    }
    return false;
}
// 0x007E48D0 - register one coin entry: type 0-2 bumps the per-index counter,
// type 3/4/5 marks the matching slot arrays. Arguments: EAX = index,
// EDX = type, [ebp+8] = base index (types 4/5).
// @lift 007E48D0
// @this none
// @class clMarioCoinScene
// @branches 6
// @indirect 0
void RegisterCoinEntry(int index, int type, uint32_t base)
{
    uint8_t *obj = g_objectEAEE5C;

    if (type == 0 || type == 1 || type == 2) {
        *reinterpret_cast<uint32_t *>(obj + index * 8 + 0x760) += 1;
        obj[index * 8 + 0x764] = 1;
        RaceStatePlayerListInsert(&index, obj + 0x273C); // 0x0047B310
    } else if (type == 3) {
        *reinterpret_cast<uint16_t *>(obj + index * 2 + 0x670) = 0x101;
        RaceStatePlayerListInsert(&index, obj + 0x2728); // 0x0047B310
    } else if (type == 4) {
        uint32_t offset = base + index * 2;
        uint32_t slot = index + offset;
        *reinterpret_cast<uint16_t *>(obj + slot * 2 + 0x6AC) = 0x101;
        RaceStatePlayerListInsert(&index, obj + 0x2728); // 0x0047B310
        *reinterpret_cast<uint32_t *>(obj + 0x2738) = base;
    } else if (type == 5) {
        *reinterpret_cast<uint16_t *>(obj + index * 2 + 0x5A8) = 0x101;
        RaceStatePlayerListInsert(&index, obj + 0x2714); // 0x0047B310
    }
}
// 0x007A40F0 - animation update: run the handler for field_8C, then (when
// flag_C4 is set) push field_98 to the interface and report when its tens or
// hundreds digit changed. The magic-multiply sequences are the lift's signed
// /10 and /100.
// @lift 007A40F0
// @this esi
// @class clMarioCoinAnimation
// @branches 4
// @indirect 5
void clMarioCoinAnimation::Update()
{
    if (flag_80 == 0)
        return;

    uint32_t index = field_8C;
    ++counter_C8;
    g_animHandlerTable[index](this);

    if (flag_C4 == 0)
        return;

    int32_t oldValue = field_98;
    void **ifaceVtable = *reinterpret_cast<void ***>(&interface_64);
    ((void (*)(uint32_t *, uint32_t, int32_t)) ifaceVtable[0x14 / 4])(
        &interface_64, 0x497FBE85, field_98);
    ((void (*)(uint32_t *, uint32_t, int)) ifaceVtable[0x14 / 4])(
        &interface_64, 0xA5C0CC05, 1);

    if (oldValue / 10 != field_98 / 10)
        ((void (*)(uint32_t *, uint32_t, int)) ifaceVtable[0x14 / 4])(
            &interface_64, 0x3CC99DBF, 1);
    if (oldValue / 100 != field_98 / 100)
        ((void (*)(uint32_t *, uint32_t, int)) ifaceVtable[0x14 / 4])(
            &interface_64, 0x4BCEAD29, 1);

    flag_C4 = 0;
}
