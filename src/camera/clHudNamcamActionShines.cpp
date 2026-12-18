// ---------------------------------------------------------------------------
// clHudNamcamActionShines.cpp - sparkle action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionShines.h"
namespace mkdx {
// 0x006AB4D0 - vtable slot 2.
// @lift 006AB4D0
// @this esi
// @class clHudNamcamActionShines
// @branches 0
// @indirect 2
void clHudNamcamActionShines::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    hud_manager->sub58.SetParameter(g_shinesPlayerIdsA[playerNo * 2], 8);
    hud_manager->sub58.SetParameter(g_shinesPlayerIdsB[playerNo * 2], 1);
    state = 1;                             // +0x18
}
// 0x006AB520 - vtable slot 3.
// @lift 006AB520
// @this esi
// @class clHudNamcamActionShines
// @branches 1
// @indirect 1
void clHudNamcamActionShines::Step()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_shinesPlayerIdsB[player_no * 2], 3);
    state = 2;                             // +0x18
}
// 0x006AB550 - vtable slot 4.
// @lift 006AB550
// @this esi
// @class clHudNamcamActionShines
// @branches 1
// @indirect 1
void clHudNamcamActionShines::Finish()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_shinesPlayerIdsB[player_no * 2], 3);
    state = 3;                             // +0x18
}
// 0x006AB580 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AB580
// @this ecx
// @class clHudNamcamActionShines
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionShines::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_shinesPlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
