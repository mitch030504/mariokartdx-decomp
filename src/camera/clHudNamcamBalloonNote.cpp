// ---------------------------------------------------------------------------
// clHudNamcamBalloonNote.cpp - activation and index setter.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamBalloonNote.h"
namespace mkdx {
// 0x006ABC30 - vtable slot 3. If the host's +0x74 gate is set, push the
// balloon's two opaque parameter ids into the host sub-object (+0x58, slot 5)
// and start the balloon timer.
// @lift 006ABC30
// @this esi
// @class clHudNamcamBalloonNote
// @branches 1
// @indirect 2   (two calls through the host sub-object vtable)
void clHudNamcamBalloonNote::Activate()
{
    if (p_owner->flag74 == 0)                // host +0x74
        return;
    p_owner->sub58.SetParameter(0xAA6E1422, g_namcamNoteIds[balloon_index]); // +0x10
    p_owner->sub58.SetParameter(0xCBA763A2, 1);
    timer = g_namcamBalloonTime;            // +0x18
    state = 1;                             // +0x0C
}
// 0x006ABC90 - vtable slot 5. Feed the parameter id for `index` to the host
// and remember the index.
// Original ABI: this in ECX, index on the stack (`ret 4`).
// @lift 006ABC90
// @this esi
// @class clHudNamcamBalloonNote
// @branches 0
// @indirect 1
void clHudNamcamBalloonNote::SetIndex(int index)
{
    p_owner->sub58.SetParameter(0xAA6E1422, g_namcamNoteIds[index]);
    balloon_index = index;                 // +0x10
}
}
