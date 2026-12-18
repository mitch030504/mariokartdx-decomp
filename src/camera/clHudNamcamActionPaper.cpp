// ---------------------------------------------------------------------------
// clHudNamcamActionPaper.cpp - paper action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionPaper.h"
namespace mkdx {
// 0x006AAD80 - vtable slot 2. Push all four ids of the player's record.
// @lift 006AAD80
// @this esi
// @class clHudNamcamActionPaper
// @branches 0
// @indirect 4
void clHudNamcamActionPaper::Start(NamCamHudHost *manager, int playerNo)
{
    player_no = playerNo;                   // +0x14
    NamcamActionParam &param = g_paperParams[playerNo];
    hud_manager = manager;                  // +0x10
    hud_manager->sub58.SetParameter(param.id0, 0);
    hud_manager->sub58.SetParameter(param.id1, 1);
    hud_manager->sub58.SetParameter(param.id2, 1);
    hud_manager->sub58.SetParameter(param.id3, 1);
    state = 1;                              // +0x18
}
// 0x006AAE00 - vtable slot 3.
// @lift 006AAE00
// @this edi
// @class clHudNamcamActionPaper
// @branches 1
// @indirect 2
void clHudNamcamActionPaper::Step()
{
    if (state != 1)                         // +0x18
        return;
    NamcamActionParam &param = g_paperParams[player_no];
    hud_manager->sub58.SetParameter(param.id1, 3);
    hud_manager->sub58.SetParameter(param.id2, 3);
    state = 2;                              // +0x18
}
// 0x006AAE50 - vtable slot 4.
// @lift 006AAE50
// @this edi
// @class clHudNamcamActionPaper
// @branches 0
// @indirect 2
void clHudNamcamActionPaper::Finish()
{
    NamcamActionParam &param = g_paperParams[player_no];
    hud_manager->sub58.SetParameter(param.id1, 3);
    hud_manager->sub58.SetParameter(param.id3, 0);
    state = 3;                              // +0x18
}
// 0x006AAEA0 - vtable slot 5: done when either id reports state 2 or 4.
// @lift 006AAEA0
// @this edi
// @class clHudNamcamActionPaper
// @branches 4
// @indirect 2
bool clHudNamcamActionPaper::IsDone()
{
    NamcamActionParam &param = g_paperParams[player_no];
    int status1 = hud_manager->sub58.GetStatus(param.id1);
    if (status1 == 2 || status1 == 4)
        return true;
    int status3 = hud_manager->sub58.GetStatus(param.id3);
    return status3 == 2 || status3 == 4;
}
}
