// ---------------------------------------------------------------------------
// clHudNamcamActionEgg.cpp - egg-on-the-head action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionEgg.h"
namespace mkdx {
// 0x006AA8E0 - vtable slot 2.
// @lift 006AA8E0
// @this esi
// @class clHudNamcamActionEgg
// @branches 0
// @indirect 2
void clHudNamcamActionEgg::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    hud_manager->sub58.SetParameter(g_eggPlayerIdsA[playerNo * 2], 0xC);
    hud_manager->sub58.SetParameter(g_eggPlayerIdsB[playerNo * 2], 1);
    state = 1;                             // +0x18
}
// 0x006AA930 - vtable slot 3.
// @lift 006AA930
// @this esi
// @class clHudNamcamActionEgg
// @branches 1
// @indirect 1
void clHudNamcamActionEgg::Step()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_eggPlayerIdsB[player_no * 2], 2);
    state = 2;                             // +0x18
}
// 0x006AA960 - vtable slot 4.
// @lift 006AA960
// @this esi
// @class clHudNamcamActionEgg
// @branches 0
// @indirect 1
void clHudNamcamActionEgg::Finish()
{
    hud_manager->sub58.SetParameter(g_eggPlayerIdsB[player_no * 2], 0);
    state = 3;                             // +0x18
}
// 0x006AA990 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AA990
// @this ecx
// @class clHudNamcamActionEgg
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionEgg::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_eggPlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
