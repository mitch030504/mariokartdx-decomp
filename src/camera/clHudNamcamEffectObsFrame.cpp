// ---------------------------------------------------------------------------
// clHudNamcamEffectObsFrame.cpp - observation-frame effect.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamEffectObsFrame.h"
namespace mkdx {
// 0x006ABFD0 - scalar deleting destructor (slot 0 body with the dtor
// inlined). Clears the frame parameter, then frees the object when the delete
// flag bit 0 is set.
// @lift 006ABFD0
// @this esi
// @class clHudNamcamEffectObsFrame
// @branches 1
// @indirect 2   (parameter write slot 5, free through [0x943480])
clHudNamcamEffectObsFrame *clHudNamcamEffectObsFrame::Release(bool deleteThis)
{
    manager->sub58.SetParameter(g_namcamEffectId, 0); // +0xC, slot 5
    if (deleteThis & 1) {
        --g_liveBlockCount;                // 0x00EAF02C
        g_free(this);                      // [0x00943480]
    }
    return this;
}
// 0x006AC060 - store the owning HUD host and submit the effect to the draw
// list with mode 5.
// @lift 006AC060
// @this ecx
// @class clHudNamcamEffectObsFrame
// @branches 0
// @indirect 0
void clHudNamcamEffectObsFrame::Setup(void *owner)
{
    manager = static_cast<NamCamHudHost *>(owner);   // +0x0C
    SubmitHudEffect(5, *reinterpret_cast<void **>(static_cast<u8 *>(owner) + 8));
}
// 0x006AC080 - vtable slot 2. Draws the effect node when the HUD host is
// enabled and pushes the node's parameters into the host sub-object.
// @lift 006AC080
// @this edi
// @class clHudNamcamEffectObsFrame
// @branches 4
// @indirect 2   (two parameter writes through the host sub-object)
void clHudNamcamEffectObsFrame::Activate(void *node)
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
    manager->sub58.SetParameter(g_namcamEffectId, 1);
    void *child10 = *reinterpret_cast<void **>(bytes + 0x10);
    if (child10 != nullptr)
        AppendDrawRecordB(reinterpret_cast<void *>(0x9DA664), child10);
    else
        AppendDrawRecordC(*reinterpret_cast<void **>(
                              reinterpret_cast<u8 *>(manager) + 8),
                          reinterpret_cast<void *>(0x9DA664));
    state = 1;                             // +0x04
}
// 0x006AC130 - vtable slot 4.
// @lift 006AC130
// @this esi
// @class clHudNamcamEffectObsFrame
// @branches 0
// @indirect 1
void clHudNamcamEffectObsFrame::Finish()
{
    manager->sub58.SetParameter(g_namcamEffectId, 0);
    state = 3;                             // +0x04
}
// 0x006AC160 - vtable slot 6. Polls the frame status and forwards it to the
// host; returns whether the effect reported done.
// @lift 006AC160
// @this esi
// @class clHudNamcamEffectObsFrame
// @branches 3
// @indirect 3
// @delegated 0x58 (host sub-object reached through +0x0C, inlined)
bool clHudNamcamEffectObsFrame::QueryStatus()
{
    int status = manager->sub58.GetStatus(g_namcamEffectId);
    if (status != 2 && status != 4)
        return false;
    if (sub_state == 2) {                  // +0x08
        manager->sub58.SetParameter(g_namcamEffectId, 2);
        return true;
    }
    manager->sub58.SetParameter(g_namcamEffectId, 1);
    return false;
}
// 0x006AC1C0 - vtable slot 7.
// @lift 006AC1C0
// @this esi
// @class clHudNamcamEffectObsFrame
// @branches 2
// @indirect 2
bool clHudNamcamEffectObsFrame::IsDone()
{
    int status = manager->sub58.GetStatus(0xBFA4EA0);
    if (status != 2 && status != 4)
        return false;
    manager->sub58.SetParameter(g_namcamEffectId, 0);
    return true;
}
// 0x006AC390 - shared base slot 3 (belongs to this group by VA range).
// @lift 006AC390
// @this ecx
// @class clHudNamcamEffectBase
// @branches 1
// @indirect 0
void clHudNamcamEffectBase::UpdateState()
{
    if (state == 1)                        // +0x04
        sub_state = 2;                     // +0x08
}
}
