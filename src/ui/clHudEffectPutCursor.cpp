// ---------------------------------------------------------------------------
// clHudEffectPutCursor.cpp - put-cursor effect slots from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clHudEffectBase.h"
namespace mkdx {
// Double constant added to the cursor angle.
extern const double kCursorAngleBias; // 0x00A178D0
// 0x006A2470 - vtable slot 2: commits 8 pool pages on +0x1C and clears +0x10.
// @lift 006A2470
// @this edi   (edi = ecx at entry)
// @class clHudEffectPutCursor
// @branches 0
// @indirect 0
void clHudEffectPutCursor::Slot2()
{
    pool_commit_range(field1C, 8);                     // 0x00885CC0; +0x1C, id in ECX
    field10 = 0;                                       // +0x10
}
// 0x006A2490 - vtable slot (ret 4): when the effect is active and the scene
// object exists, transforms the cursor position into the target object.
// @lift 006A2490
// @this edi   (edi = ecx at entry)
// @class clHudEffectPutCursor
// @branches 6
// @indirect 3
void clHudEffectPutCursor::UpdateCursor(float dt)
{
    (void)dt;
    if (field88 == 0)                                  // +0x88
        return;
    void *scene = g_sceneObject;                       // 0x00EAEE90
    if (scene == nullptr)
        return;
    void **sceneVt = *reinterpret_cast<void ***>(scene);
    void *sceneObj = reinterpret_cast<void *(*)(void *)>(sceneVt[0x20 / 4])(scene);
    if (sceneObj == nullptr)
        return;
    void *manager = get_field_0x30_006727B0();          // 0x006727B0
    if (manager == nullptr)
        return;
    void *owner = *reinterpret_cast<void **>(
        static_cast<uint8_t *>(manager) + 0x50);        // +0x50
    void *registry = g_cursorRegistry;                  // 0x00EAEE9C
    void **regVt = *reinterpret_cast<void ***>(registry);
    bool allowed = reinterpret_cast<bool (*)(void *, void *)>(
        regVt[0x30 / 4])(registry, owner) != 0;         // [registry vtable+0x30]
    if (!allowed)
        return;
    void **managerVt = *reinterpret_cast<void ***>(manager);
    void *result = reinterpret_cast<void *(*)(void *)>(
        managerVt[0x17C / 4])(manager);                 // [manager vtable+0x17C]
    if (result == nullptr)
        return;
    field10 = 1;                                       // +0x10
    float in[3] = {
        *reinterpret_cast<float *>(static_cast<uint8_t *>(result) + 0x78),
        *reinterpret_cast<float *>(static_cast<uint8_t *>(result) + 0x7C),
        *reinterpret_cast<float *>(static_cast<uint8_t *>(result) + 0x80),
    };
    float out[3];
    vec3_transform_perspective_wrapper(in, out);        // 0x0076D2D0, out in ESI
    out[1] += static_cast<float>(kCursorAngleBias);     // 0x00A178D0 (double)
    void *cursor = *reinterpret_cast<void **>(
        static_cast<uint8_t *>(field1C) + 0x7C);        // +0x1C -> +0x7C
    void *target = *reinterpret_cast<void **>(
        static_cast<uint8_t *>(cursor) + 0x08);         // +0x08
    *reinterpret_cast<uint8_t *>(static_cast<uint8_t *>(target) + 0x3D) = 0;
    *reinterpret_cast<float *>(static_cast<uint8_t *>(target) + 0x14) = out[0];
    *reinterpret_cast<float *>(static_cast<uint8_t *>(target) + 0x18) = out[1];
}
}
