// ---------------------------------------------------------------------------
// clHudEffects.cpp - HUD manager prefix and the pun-mike message effect.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clHudEffects.h"
namespace mkdx {
// 0x006AD120: releases the clHudManager sub-object at +0xDF0.
void ReleaseHudSubObject(void *subObject);
// 0x00885CC0: pool commit over a range (object, count).
void PoolCommitRange(void *object, int count);
// @lift 006A5D60
// @this esi
// @class clHudManager
// @branches 1
// @indirect 0
void clHudManager::ReleaseSubObject()
{
    if (subObject_DF0) {
        ReleaseHudSubObject(subObject_DF0);
        mode_7C = 4;
    }
}
// @lift 006A2310
// @this edi
// @class clHudEffectPunMikeMessage
// @branches 2
// @indirect 1
void clHudEffectPunMikeMessage::Slot2()
{
    PoolCommitRange(subObject_1C, 4);
    if (field_8C != 5 && field_8C != 0) {
        uint8_t *slot = reinterpret_cast<uint8_t *>(&handle_6C);
        void *object = *reinterpret_cast<void **>(slot);
        void **vtable = *reinterpret_cast<void ***>(object);
        using Fn = void (*)(void *, uint32_t, int);
        reinterpret_cast<Fn>(vtable[5])(slot, 0x6DA2C98F, 5);
    }
    field_8C = 0;
    field_10 = 0;
}
// @lift 006A2360
// @this esi
// @class clHudEffectPunMikeMessage
// @branches 3
// @indirect 1
clHudEffectPunMikeMessage::~clHudEffectPunMikeMessage()
{
    // Deleting-destructor body (slot 0); the free step is not in this body.
    if (flag_88) {
        uint8_t *slot = reinterpret_cast<uint8_t *>(&handle_6C);
        void *object = *reinterpret_cast<void **>(slot);
        void **vtable = *reinterpret_cast<void ***>(object);
        using Fn = uint32_t (*)(void *, uint32_t);
        uint32_t result = reinterpret_cast<Fn>(vtable[8])(slot, 0x6DA2C98F);
        if (static_cast<uint8_t>(result) == 2 || static_cast<uint8_t>(result) == 4)
            field_10 = 0;
        else
            field_10 = 1;
    }
}
}
