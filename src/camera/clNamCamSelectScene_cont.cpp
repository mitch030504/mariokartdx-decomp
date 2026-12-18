// ---------------------------------------------------------------------------
// clNamCamSelectScene_cont.cpp - continuation pass of the NamCam select scene.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#include "mkdx/camera/clNamCamSelectScene.h"
#include "mkdx/camera/clQRReadScene.h"          // ParamMap, MenuAnimation
#include "mkdx/camera/clNamCamSelectAnimation.h"
#include "mkdx/camera/clNamCamFrameAnimation.h"   // PlaySoundById
namespace mkdx {
// 0x0077CB40 - write the three slot parameters into the map at +0x64:
// 0x376F844D = 1, 0xC0CED4A6 = 1, 0x6873E7D8 = the dword at +0x2B0; then set
// the state at +0x8C to 0x15.
// @lift 0077CB40
// @this edi
// @class clNamCamSelectScene
// @branches 0
// @indirect 3
void clNamCamSelectScene::ConfigureSlotParams()
{
    ParamMap *map = (ParamMap *)(uintptr_t)field_64;  // +0x64
    map->SetParameter(0x376F844D, 1);
    map->SetParameter(0xC0CED4A6, 1);
    map->SetParameter(0x6873E7D8, (int)field_2b0);    // +0x2B0
    field_8c = 0x15;                                   // +0x8C
}
// 0x006D59E0 - one-shot slot update: if not yet started mark +0xE0 and either
// notify the pending sub-object at +0xE4 (storing the slot result ORed with
// 0xFF at its +0x17C) or call vtable slot 0x124/4 with the caller's argument.
// @lift 006D59E0
// @this esi
// @class clNamCamSelectScene
// @branches 3
// @indirect 2
// @delegated 0x17C (esi is reloaded from the pointer at +0xE4; this is the sub-object's field, not a scene field)
void clNamCamSelectScene::UpdateSlotOnce(int arg)
{
    if (flag_e0)                          // +0xE0
        return;
    bool hasPending = ptr_e4 != 0;         // +0xE4
    void **vtable = *(void ***)this;
    flag_e0 = 1;                          // +0xE0
    if (hasPending) {
        int result = ((int (*)(void *))vtable[0x148 / 4])(this); // [vtable+0x148]
        struct PendingSub {
            u8 pad[0x17C];
            u32 field_17c;                // +0x17C
        };
        PendingSub *sub = (PendingSub *)ptr_e4; // +0xE4
        if (!sub)
            return;
        sub->field_17c = (u32)(result | 0xFF);   // +0x17C (delegated)
        return;
    }
    ((void (*)(void *, int))vtable[0x124 / 4])(this, arg); // [vtable+0x124]
}
// 0x0042A6F0 - look `id` up in the 0xC-byte record table 0x0099B9E0 (ends at
// 0x0099BC38), store the record's second dword at +0x18 and push the record's
// float as a four-float rectangle to the object behind +0x1C (vtable slot
// 0x6C at 0x10634 into the sub-object). No match keeps value 1.0f and 0.
// @lift 0042A6F0
// @this esi
// @class clNamCamSelectScene
// @branches 2
// @indirect 1
void clNamCamSelectScene::SetRectFromTable(int id)
{
    f32 value = 1.0f;
    u32 recordValue = 0;
    const u8 *record = (const u8 *)0x0099B9E0;   // 0xC-byte records
    int index = 0;
    while (*(const u32 *)record != (u32)id) {
        record += 0xC;
        ++index;
        if ((intptr_t)record >= (intptr_t)0x0099BC38)
            goto done;
    }
    value = *(const f32 *)(0x0099B9E8 + index * 0xC);   // record + 8
    recordValue = *(const u32 *)(0x0099B9E4 + index * 0xC); // record + 4
done:
    field_18 = recordValue;               // +0x18
    u32 owner = *(u32 *)((char *)(uintptr_t)field_1c + 0x10634); // +0x1C
    struct Rect {
        f32 a, b, c, d;
    } rect;
    rect.a = value;
    rect.b = value;
    rect.c = value;
    rect.d = value;
    void **vtable = *(void ***)(uintptr_t)owner;
    ((void (*)(void *, Rect *))vtable[0x6C / 4])((void *)(uintptr_t)owner, &rect); // [vtable+0x6C]
}
// 0x0077CBE0 - per-frame entry state: when the first threshold is passed push
// 0x376F844D = 0 and 0xC0CED4A6 = 3 into +0x64 and set +0x8C = 0x17; when the
// +0x2BC flag is clear and the second threshold is passed set it and play
// sound 0x741 through the singleton at 0x00EC2A34.
// @lift 0077CBE0
// @this edi
// @class clNamCamSelectScene
// @branches 4
// @indirect 2
// @delegated 0x14 (the map is reached through the pointer at +0x64)
void clNamCamSelectScene::UpdateEntryState()
{
    if (*(const f32 *)0x00990F78 > field_04) {         // +0x04
        ParamMap *map = (ParamMap *)(uintptr_t)field_64; // +0x64
        map->SetParameter(0x376F844D, 0);
        map->SetParameter(0xC0CED4A6, 3);
        field_8c = 0x17;                              // +0x8C
    }
    if (field_2bc == 0 && *(const f32 *)0x009916A8 > field_04) { // +0x2BC, +0x04
        field_2bc = 1;                                // +0x2BC
        if (g_soundOwner)                             // 0x00EC2A34
            PlaySoundById(g_soundOwner, 0x741);
    }
}
// 0x007EE090 - readiness: true when the camera manager is not streaming (or its
// stream reports +0x2E), both embedded animations at +0xEC/+0x1BC are ready and
// the optional object at +0xC0 is ready.
// @lift 007EE090
// @this esi
// @class clNamCamSelectScene
// @branches 7
// @indirect 3
// @extra 0xEC 0x1BC (both embedded animations are passed by address with lea)
bool clNamCamSelectScene::IsReadyToAdvance()
{
    u8 streaming = 1;
    if (g_cameraManager && *(u8 *)(uintptr_t)(g_cameraManager + 4)) { // 0x00EC29EC, +0x04
        u32 stream = *(u32 *)(uintptr_t)g_cameraManager;              // +0x00
        streaming = stream ? *(u8 *)(uintptr_t)(stream + 0x2E) : 0;   // stream +0x2E
    }
    if (!((MenuAnimation *)&field_ec)->QueryReady())    // +0xEC
        return false;
    if (!((MenuAnimation *)&field_1bc)->QueryReady())   // +0x1BC
        return false;
    if (!streaming)
        return false;
    if (field_c0) {                                    // +0xC0
        void *object = (void *)(uintptr_t)field_c0;
        if (!((MenuAnimation *)object)->QueryReady())
            return false;
    }
    return true;
}
}
