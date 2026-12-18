// ---------------------------------------------------------------------------
// clHudNamcamActionTransper.cpp - transparency action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionTransper.h"
namespace mkdx {
// 0x006AB7D0 - vtable slot 2.
// @lift 006AB7D0
// @this esi
// @class clHudNamcamActionTransper
// @branches 0
// @indirect 2
void clHudNamcamActionTransper::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    hud_manager->sub58.SetParameter(g_transperPlayerIdsA[playerNo * 2], 2);
    hud_manager->sub58.SetParameter(g_transperPlayerIdsB[playerNo * 2], 1);
    state = 1;                             // +0x18
}
// 0x006AB820 - vtable slot 3.
// @lift 006AB820
// @this esi
// @class clHudNamcamActionTransper
// @branches 1
// @indirect 1
void clHudNamcamActionTransper::Step()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_transperPlayerIdsB[player_no * 2], 2);
    state = 2;                             // +0x18
}
// 0x006AB850 - vtable slot 4.
// @lift 006AB850
// @this esi
// @class clHudNamcamActionTransper
// @branches 1
// @indirect 1
void clHudNamcamActionTransper::Finish()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_transperPlayerIdsB[player_no * 2], 2);
    state = 3;                             // +0x18
}
// 0x006AB8B0 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AB8B0
// @this ecx
// @class clHudNamcamActionTransper
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionTransper::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_transperPlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
