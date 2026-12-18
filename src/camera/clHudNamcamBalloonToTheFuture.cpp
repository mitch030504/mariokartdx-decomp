// ---------------------------------------------------------------------------
// clHudNamcamBalloonToTheFuture.cpp - activation and index setter. The
// factory (0x006B41E0) is left to a later pass.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamBalloonToTheFuture.h"
namespace mkdx {
// 0x006ABD60 - vtable slot 3. Push the balloon's parameter pair into the HUD
// sub-object and start the timer.
// @lift 006ABD60
// @this esi
// @class clHudNamcamBalloonToTheFuture
// @branches 1
// @indirect 2
void clHudNamcamBalloonToTheFuture::Activate()
{
    if (p_owner->flag74 == 0)               // host +0x74
        return;
    p_owner->sub58.SetParameter(0xAA6E1422, g_namcamFutureIds[balloon_index]);
    p_owner->sub58.SetParameter(0xCBA763A2, 1);
    timer = g_namcamBalloonTime;            // +0x18
    state = 1;                             // +0x0C
}
// 0x006ABDC0 - vtable slot 5. Feed the parameter id for `index` to the host
// and remember the index.
// Original ABI: this in ECX, index on the stack (`ret 4`).
// @lift 006ABDC0
// @this esi
// @class clHudNamcamBalloonToTheFuture
// @branches 0
// @indirect 1
void clHudNamcamBalloonToTheFuture::SetIndex(int index)
{
    p_owner->sub58.SetParameter(0xAA6E1422, g_namcamFutureIds[index]);
    balloon_index = index;                 // +0x10
}
}
