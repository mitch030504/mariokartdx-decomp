// ---------------------------------------------------------------------------
// clHudNamcamActionCake.cpp - cake-in-the-face action.
//
// The four slots are the standard namcam action template: Start pushes the
// "appear" parameter pair into the HUD sub-object, Step advances it, Finish
// removes it, IsDone polls the HUD status.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionCake.h"
namespace mkdx {
// 0x006AA6E0 - vtable slot 2. Remember the HUD host and player, then push
// the two parameter ids for this player / start the action.
// @lift 006AA6E0
// @this esi
// @class clHudNamcamActionCake
// @branches 0
// @indirect 2
void clHudNamcamActionCake::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    hud_manager->sub58.SetParameter(g_cakePlayerIdsA[playerNo * 2], 0xB);
    hud_manager->sub58.SetParameter(g_cakePlayerIdsB[playerNo * 2], 1);
    state = 1;                             // +0x18
}
// 0x006AA730 - vtable slot 3.
// @lift 006AA730
// @this esi
// @class clHudNamcamActionCake
// @branches 1
// @indirect 1
void clHudNamcamActionCake::Step()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_cakePlayerIdsB[player_no * 2], 2);
    state = 2;                             // +0x18
}
// 0x006AA760 - vtable slot 4.
// @lift 006AA760
// @this esi
// @class clHudNamcamActionCake
// @branches 0
// @indirect 1
void clHudNamcamActionCake::Finish()
{
    hud_manager->sub58.SetParameter(g_cakePlayerIdsB[player_no * 2], 0);
    state = 3;                             // +0x18
}
// 0x006AA790 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AA790
// @this ecx
// @class clHudNamcamActionCake
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionCake::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_cakePlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
