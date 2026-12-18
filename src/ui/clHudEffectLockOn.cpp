// ---------------------------------------------------------------------------
// clHudEffectLockOn.cpp - lock-on effect slots from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clHudEffectBase.h"
namespace mkdx {
// 0x0065E510 - helper: picks one of two angle constants by index, scales it by
// +0xBD4 and transforms the vector (0, scaled, flag ? 30 : 0) through the
// matrix at +0x5E8. The caller sees the result in EDX.
// @lift 0065E510
// @this eax   (the receiver is [ebp+8]; ecx is the index)
// @class clHudEffectLockOn
// @branches 1
// @indirect 0
// @extra 0x5E8
uint32_t LockOn_ScaleAngle(clHudEffectLockOn *self, uint32_t index)
{
    const float angles[2] = { 0.75f, 0.5f };           // 0x00A177CC, 0x0098BCBC
    float scaled = angles[index] * self->fieldBD4;      // +0xBD4
    float vec[3];
    vec[0] = 0.0f;
    vec[1] = scaled;
    vec[2] = self->field46D != 0 ? 30.0f : 0.0f;        // +0x46D, 0x0098CF10
    return vec3_transform_perspective(&self->field5E8, vec); // 0x00837BC0
}
// 0x006A13C0 - scalar deleting destructor (slot 0) for clHudEffectLockOn.
// @lift 006A13C0
// @this esi   (esi = ecx at entry)
// @class clHudEffectLockOn
// @branches 1
// @indirect 1
clHudEffectLockOn *clHudEffectLockOn::Release(bool deleteThis)
{
    this->~clHudEffectLockOn();                        // 0x006A13F0
    if (deleteThis & 1) {
        --g_liveBlockCount;                            // 0x00EAF02C
        ::operator delete(this);                       // [0x00943480]
    }
    return this;
}
// 0x006A13F0 - destructor body: reinstall 0x009DA068, release the +0x9C
// resource when set, then restore the base vtable and destroy +0x14.
// @lift 006A13F0
// @this edi   (edi = [ebp+8])
// @class clHudEffectLockOn
// @branches 5
// @indirect 1
// @extra 0x14
clHudEffectLockOn::~clHudEffectLockOn()
{
    if (field9C >= 0) {                                // +0x9C
        if (g_raceSettings != nullptr) {                // 0x00EC2A34
            // entry at raceSettings + index*0x14 + 0x6E0
            uint8_t *entry = static_cast<uint8_t *>(g_raceSettings)
                + field9C * 0x14;
            void *owner = *reinterpret_cast<void **>(entry + 0x6E0);
            if (owner != nullptr) {
                void **vt = *reinterpret_cast<void ***>(owner);
                bool busy = reinterpret_cast<bool (*)(void *)>(vt[2])(owner) != 0;
                if (!busy && nus3_request_validate(entry + 0x6DC) != 0) // 0x008F0B00
                    nus3_sound_object_update(0);       // 0x008F0EE0
            }
        }
        field9C = -1;                                  // +0x9C
    }
    base_object_dtor(&field14);                        // 0x00402CD0; +0x14
}
// 0x006A14B0 - vtable slot 2: commits 6 pool pages and clears +0x10.
// @lift 006A14B0
// @this edi   (edi = ecx at entry)
// @class clHudEffectLockOn
// @branches 0
// @indirect 0
void clHudEffectLockOn::Slot2()
{
    pool_commit_range(field1C, 6);                     // 0x00885CC0; +0x1C, id in ECX
    field10 = 0;                                       // +0x10
}
}
