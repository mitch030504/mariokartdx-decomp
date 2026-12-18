// ---------------------------------------------------------------------------
// clHudNamcamEffectObsSeal.cpp - observation-seal effect and its factory.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamEffectObsSeal.h"
#include "mkdx/camera/clHudNamcamEffectObsFrame.h"
namespace mkdx {
// 0x006AC210 - scalar deleting destructor (slot 0 body with the dtor
// inlined). Clears the parameter of the selected effect, then frees the object
// when the delete flag bit 0 is set.
// @lift 006AC210
// @this esi
// @class clHudNamcamEffectObsSeal
// @branches 1
// @indirect 2   (parameter write slot 5, free through [0x943480])
clHudNamcamEffectObsSeal *clHudNamcamEffectObsSeal::Release(bool deleteThis)
{
    manager->sub58.SetParameter(g_namcamEffectIds[effectIndex], 0);
    if (deleteThis & 1) {
        --g_liveBlockCount;                // 0x00EAF02C
        g_free(this);                      // [0x00943480]
    }
    return this;
}
// 0x006AC2A0 - store the owning HUD host and submit the effect to the draw
// list with mode 2.
// @lift 006AC2A0
// @this ecx
// @class clHudNamcamEffectObsSeal
// @branches 0
// @indirect 0
void clHudNamcamEffectObsSeal::Setup(void *owner)
{
    manager = static_cast<NamCamHudHost *>(owner);   // +0x0C
    SubmitHudEffect(2, *reinterpret_cast<void **>(static_cast<u8 *>(owner) + 8));
}
// 0x006AC2C0 - vtable slot 2. Draws the node, selects the effect index from
// the node's first dword and starts it.
// @lift 006AC2C0
// @this edi
// @class clHudNamcamEffectObsSeal
// @branches 6
// @indirect 2   (two parameter writes through the host sub-object)
void clHudNamcamEffectObsSeal::Activate(void *node)
{
    if (manager->flag74 == 0)               // host +0x74
        return;
    if (node == nullptr)
        return;
    u8 *bytes = static_cast<u8 *>(node);
    void *child0C = *reinterpret_cast<void **>(bytes + 0x0C);
    if (child0C != nullptr)
        AppendDrawRecordA(reinterpret_cast<void *>(0x9DA648));
    else
        AppendDrawRecordB(reinterpret_cast<void *>(0x9DA648),
                          *reinterpret_cast<void **>(bytes + 0x08));
    manager->sub58.SetParameter(0x62FE7BF9, *reinterpret_cast<u32 *>(bytes + 0x04));
    void *child10 = *reinterpret_cast<void **>(bytes + 0x10);
    if (child10 != nullptr)
        AppendDrawRecordB(reinterpret_cast<void *>(0x9DA664), child10);
    else
        AppendDrawRecordC(*reinterpret_cast<void **>(
                              reinterpret_cast<u8 *>(manager) + 8),
                          reinterpret_cast<void *>(0x9DA664));

    // Map the node kind (first dword) to one of three effect slots.
    s32 kind = *reinterpret_cast<s32 *>(bytes);
    if (kind > 2) {
        if (kind > 4)
            effectIndex = 2;               // +0x10
        else
            effectIndex = 1;               // +0x10
    } else {
        effectIndex = 0;                   // +0x10
    }
    manager->sub58.SetParameter(g_namcamEffectIds[effectIndex], 1);
    state = 1;                             // +0x04
}
// 0x006AC3A0 - vtable slot 4.
// @lift 006AC3A0
// @this esi
// @class clHudNamcamEffectObsSeal
// @branches 0
// @indirect 1
void clHudNamcamEffectObsSeal::Finish()
{
    manager->sub58.SetParameter(g_namcamEffectIds[effectIndex], 0);
    state = 3;                             // +0x04
}
// 0x006AC3D0 - vtable slot 6.
// @lift 006AC3D0
// @this ecx
// @class clHudNamcamEffectObsSeal
// @branches 1
// @indirect 1
// @delegated 0x58 (host sub-object reached through +0x0C, inlined)
bool clHudNamcamEffectObsSeal::QueryStatus()
{
    if (sub_state != 2)                    // +0x08
        return false;
    manager->sub58.SetParameter(g_namcamEffectIds[effectIndex], 2);
    return true;
}
// 0x006AC400 - vtable slot 7.
// @lift 006AC400
// @this esi
// @class clHudNamcamEffectObsSeal
// @branches 2
// @indirect 2
bool clHudNamcamEffectObsSeal::IsDone()
{
    int status = manager->sub58.GetStatus(g_namcamEffectIds[effectIndex]);
    if (status != 2 && status != 4)
        return false;
    manager->sub58.SetParameter(g_namcamEffectIds[effectIndex], 0);
    return true;
}
// 0x006B4650 - factory. `selector` arrives in EDI (not on the stack):
// selector 2 builds the 0x10-byte frame effect, selector 3 the 0x14-byte seal
// effect. The previous effect at owner+4 is released first.
// @lift 006B4650
// @this none
// @branches 7
// @indirect 3   (old effect slot 0, new effect slots 1 and 2)
bool CreateHudEffect(HudEffectOwner *owner, int selector, int arg1, int arg2)
{
    clHudNamcamEffectBase *effect = nullptr;

    if (selector == 0)
        goto store;

    if (owner->effect != nullptr) {         // owner +0x04
        Releasable *old = reinterpret_cast<Releasable *>(owner->effect);
        old->Release(true);                // vtable slot 0
        owner->effect = nullptr;           // owner +0x04
    }

    if (selector == 2) {
        u8 *memory = static_cast<u8 *>(OperatorNew(0x10)); // 0x00830CA0
        if (memory != nullptr) {
            clHudNamcamEffectObsFrame *frame =
                reinterpret_cast<clHudNamcamEffectObsFrame *>(memory);
            // vtable 0x009DA684 installed inlined by the original
            frame->state = 0;              // +0x04
            frame->sub_state = 0;          // +0x08
            frame->manager = nullptr;      // +0x0C
            effect = frame;
        }
    } else if (selector == 3) {
        u8 *memory = static_cast<u8 *>(OperatorNew(0x14)); // 0x00830CA0
        if (memory != nullptr) {
            clHudNamcamEffectObsSeal *seal =
                reinterpret_cast<clHudNamcamEffectObsSeal *>(memory);
            // vtable 0x009DA6AC installed inlined by the original
            seal->effectIndex = 0;         // +0x10
            seal->state = 0;               // +0x04
            seal->sub_state = 0;           // +0x08
            seal->manager = nullptr;       // +0x0C
            effect = seal;
        }
    } else {
        goto store;
    }

    effect->Slot1();                       // vtable +0x04 (arg from stack)
    effect->Slot2();                       // vtable +0x08 (arg from stack)
    (void)arg1;
    (void)arg2;

store:
    owner->effect = effect;                // owner +0x04
    return true;
}
}
