// ---------------------------------------------------------------------------
// clHudNamcamActionSpider.cpp - spider action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionSpider.h"
namespace mkdx {
// 0x006AB5C0 - vtable slot 2.
// @lift 006AB5C0
// @this esi
// @class clHudNamcamActionSpider
// @branches 0
// @indirect 2
void clHudNamcamActionSpider::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    hud_manager->sub58.SetParameter(g_spiderPlayerIdsA[playerNo * 2], 4);
    hud_manager->sub58.SetParameter(g_spiderPlayerIdsB[playerNo * 2], 1);
    state = 1;                             // +0x18
}
// 0x006AB610 - vtable slot 3.
// @lift 006AB610
// @this esi
// @class clHudNamcamActionSpider
// @branches 1
// @indirect 1
void clHudNamcamActionSpider::Step()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_spiderPlayerIdsB[player_no * 2], 3);
    state = 2;                             // +0x18
}
// 0x006AB640 - vtable slot 4.
// @lift 006AB640
// @this esi
// @class clHudNamcamActionSpider
// @branches 1
// @indirect 1
void clHudNamcamActionSpider::Finish()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_spiderPlayerIdsB[player_no * 2], 3);
    state = 3;                             // +0x18
}
// 0x006AB670 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AB670
// @this ecx
// @class clHudNamcamActionSpider
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionSpider::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_spiderPlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
