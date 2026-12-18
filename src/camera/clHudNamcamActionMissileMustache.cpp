// ---------------------------------------------------------------------------
// clHudNamcamActionMissileMustache.cpp - missile moustache action.
//
// Player 0 has no id in the table and uses two fixed ids instead; every other
// player uses the interleaved 8-byte record tables.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionMissileMustache.h"
namespace mkdx {
// 0x006AAB30 - vtable slot 2.
// @lift 006AAB30
// @this esi
// @class clHudNamcamActionMissileMustache
// @branches 1
// @indirect 3
void clHudNamcamActionMissileMustache::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    if (playerNo == 0) {
        hud_manager->sub58.SetParameter(0x64403C82, 5);
        hud_manager->sub58.SetParameter(0xC66AB51, 1);
    } else {
        hud_manager->sub58.SetParameter(g_missilePlayerIdsA[playerNo * 2], 9);
    }
    hud_manager->sub58.SetParameter(g_missilePlayerIdsB[playerNo * 2], 1);
    state = 1;                             // +0x18
}
// 0x006AABA0 - vtable slot 3.
// @lift 006AABA0
// @this esi
// @class clHudNamcamActionMissileMustache
// @branches 2
// @indirect 3
void clHudNamcamActionMissileMustache::Step()
{
    if (state != 1)                        // +0x18
        return;
    if (player_no == 0)
        hud_manager->sub58.SetParameter(0xC66AB51, 3);
    hud_manager->sub58.SetParameter(g_missilePlayerIdsB[player_no * 2], 3);
    state = 2;                             // +0x18
}
// 0x006AAC00 - vtable slot 4.
// @lift 006AAC00
// @this esi
// @class clHudNamcamActionMissileMustache
// @branches 2
// @indirect 2
void clHudNamcamActionMissileMustache::Finish()
{
    if (state != 1)                        // +0x18
        return;
    if (player_no == 0)
        hud_manager->sub58.SetParameter(0xC66AB51, 3);
    hud_manager->sub58.SetParameter(g_missilePlayerIdsB[player_no * 2], 3);
    state = 3;                             // +0x18
}
// 0x006AAC50 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AAC50
// @this ecx
// @class clHudNamcamActionMissileMustache
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionMissileMustache::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_missilePlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
