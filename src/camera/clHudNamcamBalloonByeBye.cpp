// ---------------------------------------------------------------------------
// clHudNamcamBalloonByeBye.cpp - the small balloon slots of the bye-bye
// balloon. The projection helper (0x006AB980) and the transform dispatch
// (0x006ABCD0) are left to a later pass.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamBalloonByeBye.h"
namespace mkdx {
// 0x006ABB50 - initialise the balloon from the HUD host and two targets,
// submit it to the draw list, then run its activation slot.
// Original ABI: this in ECX; owner, targetA, targetB on the stack.
// @lift 006ABB50
// @this edi   (edi = ecx at entry)
// @class clHudNamcamBalloonByeBye
// @branches 0
// @indirect 1   (activation slot 3)
void clHudNamcamBalloonByeBye::Init(NamCamHudHost *owner, void *targetA,
                                    void *targetB)
{
    p_target_a = static_cast<NamCamHudHost *>(targetA); // +0x04
    p_owner = owner;                       // +0x14
    p_target_b = static_cast<NamCamHudHost *>(targetB); // +0x08
    SubmitHudEffect(0, *reinterpret_cast<void **>(
                          reinterpret_cast<u8 *>(owner) + 8));
    Activate();                            // vtable slot 3
}
// 0x006ABB90 - vtable slot 3. Push the balloon's parameter pair into the HUD
// sub-object and start the timer.
// @lift 006ABB90
// @this esi
// @class clHudNamcamBalloonByeBye
// @branches 1
// @indirect 2
void clHudNamcamBalloonByeBye::Activate()
{
    if (p_owner->flag74 == 0)               // host +0x74
        return;
    p_owner->sub58.SetParameter(0xAA6E1422, g_namcamByeByeIds[balloon_index]);
    p_owner->sub58.SetParameter(0xCBA763A2, 1);
    timer = g_namcamBalloonTime;            // +0x18
    state = 1;                             // +0x0C
}
// 0x006ABBF0 - vtable slot 5. Feed the parameter id for `index` to the host
// and remember the index.
// Original ABI: this in ECX, index on the stack (`ret 4`).
// @lift 006ABBF0
// @this esi
// @class clHudNamcamBalloonByeBye
// @branches 0
// @indirect 1
void clHudNamcamBalloonByeBye::SetIndex(int index)
{
    p_owner->sub58.SetParameter(0xAA6E1422, g_namcamByeByeIds[index]);
    balloon_index = index;                 // +0x10
}
// 0x006ABE60 - push state 2 for the balloon's second parameter.
// @lift 006ABE60
// @this ecx
// @class clHudNamcamBalloonByeBye
// @branches 0
// @indirect 1
// @delegated 0x58 (host sub-object reached through +0x14, inlined)
void clHudNamcamBalloonByeBye::SetState2()
{
    p_owner->sub58.SetParameter(0xCBA763A2, 2);
}
// 0x006ABE80 - vtable slot 6. True while the host status is not 2 or 4.
// @lift 006ABE80
// @this ecx
// @class clHudNamcamBalloonByeBye
// @branches 2
// @indirect 1
// @delegated 0x58 (host sub-object reached through +0x14, inlined)
bool clHudNamcamBalloonByeBye::IsNotDone()
{
    int status = p_owner->sub58.GetStatus(0xCBA763A2);
    return !(status == 2 || status == 4);
}
// 0x006ABEB0 - compute the balloon transform, then dispatch the result
// through the object's vtable slot 6.
// @lift 006ABEB0
// @this esi
// @class clHudNamcamBalloonByeBye
// @branches 1
// @indirect 1   (the transform helper call is direct; the final dispatch is not)
void clHudNamcamBalloonByeBye::PollNode()
{
    f32 position[2] = {0.0f, 0.0f};
    f32 scale = 0.0f;
    if (UpdateByeByeTransform(this, position, &scale, nullptr)) { // 0x006AB980
        // slot 6 of this receives the computed transform
        this->Slot6();
    }
}
}
