// ---------------------------------------------------------------------------
// clHudEffectMissileSight.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clHudEffectMissileSight.h"
namespace mkdx {
// 0x006A1F60 - resets the +0x1C sub-object (mode 7) and clears the +0x10 flag.
// @lift 006A1F60
// @this edi
// @class clHudEffectMissileSight
// @branches 0
// @indirect 0
void clHudEffectMissileSight::Reset()
{
    fn_00885CC0(sub1C, 7);             // 0x00885CC0, ecx = 7, esi = sub1C
    b10 = 0;                          // +0x10
}
// 0x006A1F80 - per-frame update: when the +0x88 flag is set and the
// [0x00EAEE90] service exists, asks its vtable slot 8 for an object, projects
// that object's +0x20 vector, scales it by the [0x00A17B20] factor and (if
// [0x00EAEE88] is non-zero) writes the scaled y/z into the +0x14/+0x18 slots of
// the target reached through +0x1C. The intermediate 0x40F9C0/0x76D2D0 calls
// are guest math helpers; their exact ABI is recorded by the argument notes.
// @lift 006A1F80
// @this edi
// @class clHudEffectMissileSight
// @branches 4
// @indirect 1
void clHudEffectMissileSight::Update()
{
    if (b88 == 0)                     // +0x88
        return;
    HudService *service = static_cast<HudService *>(g_eaee90);  // 0x00EAEE90
    if (service == nullptr)
        return;
    void *object = service->Slot8();   // vtable +0x20
    if (object == nullptr)
        return;

    b10 = 0;                          // +0x10
    ProjectionSource *source =
        static_cast<ProjectionSource *>(fn_00658EB0(object));  // 0x00658EB0
    Vec3 vec = source->v20;            // +0x20/+0x24/+0x28
    fn_0040FA40(&vec);                // 0x0040FA40 (returns a float in st0, dropped)
    vec.x = static_cast<float>(vec.x * g_a17b20);  // 0x00A17B20
    vec.y = static_cast<float>(vec.y * g_a17b20);
    vec.z = static_cast<float>(vec.z * g_a17b20);

    if (g_eaee88 == 0)                 // 0x00EAEE88
        return;

    float tmpA[3] = {};               // [ebp-0x18]
    float *modeOut = static_cast<float *>(fn_0065E510(1, tmpA));  // 0x0065E510
    fn_0040F9C0(&vec, tmpA, modeOut);  // 0x0040F9C0 (ECX=&vec, EAX=&tmpA, arg=modeOut)
    fn_0076D2D0(tmpA, &vec.y);         // 0x0076D2D0 (ECX=&tmpA, ESI=&vec.y)

    void *owner = *reinterpret_cast<void **>(static_cast<uint8_t *>(sub1C) + 0x7C);
    HudProjectionTarget *target = *reinterpret_cast<HudProjectionTarget **>(
        static_cast<uint8_t *>(owner) + 0x10);
    target->f14 = vec.y;              // +0x14
    target->b3D = 0;                  // +0x3D
    target->f18 = vec.z;              // +0x18
    b10 = 1;                         // +0x10
}
}
