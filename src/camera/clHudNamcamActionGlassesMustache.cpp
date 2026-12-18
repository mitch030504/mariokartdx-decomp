// ---------------------------------------------------------------------------
// clHudNamcamActionGlassesMustache.cpp - glasses + moustache action.
//
// Player 0 has no id in the table and uses two fixed ids instead; every other
// player uses the interleaved 8-byte record tables.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionGlassesMustache.h"
namespace mkdx {
// 0x006AA9D0 - vtable slot 2.
// @lift 006AA9D0
// @this esi
// @class clHudNamcamActionGlassesMustache
// @branches 1
// @indirect 3
void clHudNamcamActionGlassesMustache::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    if (playerNo == 0) {
        hud_manager->sub58.SetParameter(0x64403C82, 4);
        hud_manager->sub58.SetParameter(0x82AF4398, 1);
    } else {
        hud_manager->sub58.SetParameter(g_glassesPlayerIdsA[playerNo * 2], 7);
    }
    hud_manager->sub58.SetParameter(g_glassesPlayerIdsB[playerNo * 2], 1);
    state = 1;                             // +0x18
}
// 0x006AAA40 - vtable slot 3.
// @lift 006AAA40
// @this esi
// @class clHudNamcamActionGlassesMustache
// @branches 2
// @indirect 3
void clHudNamcamActionGlassesMustache::Step()
{
    if (state != 1)                        // +0x18
        return;
    if (player_no == 0)
        hud_manager->sub58.SetParameter(0x82AF4398, 3);
    hud_manager->sub58.SetParameter(g_glassesPlayerIdsB[player_no * 2], 3);
    state = 2;                             // +0x18
}
// 0x006AAAA0 - vtable slot 4.
// @lift 006AAAA0
// @this esi
// @class clHudNamcamActionGlassesMustache
// @branches 2
// @indirect 2
void clHudNamcamActionGlassesMustache::Finish()
{
    if (state != 1)                        // +0x18
        return;
    if (player_no == 0)
        hud_manager->sub58.SetParameter(0x82AF4398, 3);
    hud_manager->sub58.SetParameter(g_glassesPlayerIdsB[player_no * 2], 3);
    state = 3;                             // +0x18
}
// 0x006AAAF0 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AAAF0
// @this ecx
// @class clHudNamcamActionGlassesMustache
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionGlassesMustache::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_glassesPlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
