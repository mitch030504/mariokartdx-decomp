// ---------------------------------------------------------------------------
// clHudNamcamActionPie.cpp - pie-in-the-face action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionPie.h"
namespace mkdx {
// 0x006AAF00 - vtable slot 2.
// @lift 006AAF00
// @this esi
// @class clHudNamcamActionPie
// @branches 0
// @indirect 2
void clHudNamcamActionPie::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    hud_manager->sub58.SetParameter(g_piePlayerIdsA[playerNo * 2], 5);
    hud_manager->sub58.SetParameter(g_piePlayerIdsB[playerNo * 2], 1);
    state = 1;                             // +0x18
}
// 0x006AAF50 - vtable slot 3.
// @lift 006AAF50
// @this esi
// @class clHudNamcamActionPie
// @branches 1
// @indirect 1
void clHudNamcamActionPie::Step()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_piePlayerIdsB[player_no * 2], 2);
    state = 2;                             // +0x18
}
// 0x006AAF80 - vtable slot 4.
// @lift 006AAF80
// @this esi
// @class clHudNamcamActionPie
// @branches 0
// @indirect 1
void clHudNamcamActionPie::Finish()
{
    hud_manager->sub58.SetParameter(g_piePlayerIdsB[player_no * 2], 0);
    state = 3;                             // +0x18
}
// 0x006AAFB0 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AAFB0
// @this ecx
// @class clHudNamcamActionPie
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionPie::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_piePlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
