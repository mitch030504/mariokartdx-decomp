// ---------------------------------------------------------------------------
// clNamCamSelectAnimation_cont.cpp - continuation pass of the select animation.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clNamCamSelectAnimation.h"
#include "mkdx/camera/clQRReadScene.h"          // ParamMap
#include "mkdx/camera/Common.h"
#include "mkdx/camera/externals_cont.h"
namespace mkdx {
// 0x007A9440 - teardown: when +0x99 is set call 0x007A8F60; when +0x98 is set
// reset the two animation streams, flip three bytes of the scene-manager
// object at 0x00EAEE6C+0x14 and clear +0x98 (setting a pending flag at +0x480
// and clearing the float at +0x47C when the +0x481 byte was clear).
// @lift 007A9440
// @this esi
// @class clNamCamSelectAnimation
// @branches 3
// @indirect 0
void clNamCamSelectAnimation::Teardown()
{
    if (field_99)                          // +0x99
        Sub_007A8F60();                    // 0x007A8F60
    if (!field_98)                         // +0x98
        return;
    Sub_007A8CF0(0);                       // 0x007A8CF0 (this in ECX, 0 in EAX)
    Sub_007A8E70(1);                       // 0x007A8E70 (this in ECX, 1 in EAX)
    u8 *object = *(u8 **)((char *)(uintptr_t)g_sceneManager + 0x14); // 0x00EAEE6C
    object[0xEC2] = 1;
    object[0xEBD] = 1;
    if (object[0x481]) {
        object[0x481] = 0;
        field_98 = 0;                      // +0x98
        return;
    }
    object[0x480] = 1;
    *(f32 *)(object + 0x47C) = 0.0f;
    field_98 = 0;                          // +0x98
}
// 0x007A8C50 - start the text sequence: reset +0x04, set +0x08, push two
// parameters into the map at (+0x84)-object+0x58, call 0x007A90B0 and then
// push one id per entry of the 0x38-byte table at 0x00A9E1EC (entry offset
// 0xD - (+0x94) entries counted from the object at +0x94).
// @lift 007A8C50
// @this edi
// @class clNamCamSelectAnimation
// @branches 2
// @indirect 3
void clNamCamSelectAnimation::StartTextSequence()
{
    field_04 = 0.0f;                       // +0x04
    field_08 = 1;                          // +0x08
    ParamMap *map = (ParamMap *)((char *)(uintptr_t)field_84 + 0x58); // +0x84
    map->SetParameter(0x4C5CE1DE, 0);
    map->SetParameter(0x776B57C5, 1);
    Sub_007A90B0();                        // 0x007A90B0
    int count = (int)field_94;              // +0x94
    if (count <= 0)
        return;
    const u8 *entry = (const u8 *)(0x00A9E1EC + (u32)(0xD - count) * 0x38);
    for (int i = 0; i < count; ++i) {
        ParamMap *slot = (ParamMap *)((char *)(uintptr_t)field_84 + 0x58); // +0x84
        slot->SetParameter(*(const u32 *)entry, 1);
        entry += 0x38;
    }
}
}
