// ---------------------------------------------------------------------------
// clHudNamcamActionPaint.cpp - paint-splash action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionPaint.h"
namespace mkdx {
// 0x006AAC90 - vtable slot 2.
// @lift 006AAC90
// @this esi
// @class clHudNamcamActionPaint
// @branches 0
// @indirect 2
void clHudNamcamActionPaint::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    hud_manager->sub58.SetParameter(g_paintPlayerIdsA[playerNo * 2], 0xA);
    hud_manager->sub58.SetParameter(g_paintPlayerIdsB[playerNo * 2], 1);
    state = 1;                             // +0x18
}
// 0x006AACE0 - vtable slot 3.
// @lift 006AACE0
// @this esi
// @class clHudNamcamActionPaint
// @branches 1
// @indirect 1
void clHudNamcamActionPaint::Step()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_paintPlayerIdsB[player_no * 2], 2);
    state = 2;                             // +0x18
}
// 0x006AAD10 - vtable slot 4.
// @lift 006AAD10
// @this esi
// @class clHudNamcamActionPaint
// @branches 0
// @indirect 1
void clHudNamcamActionPaint::Finish()
{
    hud_manager->sub58.SetParameter(g_paintPlayerIdsB[player_no * 2], 0);
    state = 3;                             // +0x18
}
// 0x006AAD40 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AAD40
// @this ecx
// @class clHudNamcamActionPaint
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionPaint::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_paintPlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
