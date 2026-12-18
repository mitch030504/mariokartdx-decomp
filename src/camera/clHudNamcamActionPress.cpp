// ---------------------------------------------------------------------------
// clHudNamcamActionPress.cpp - press action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionPress.h"
namespace mkdx {
// 0x006AAFF0 - vtable slot 2. Push the player's four ids with distinct modes.
// @lift 006AAFF0
// @this esi
// @class clHudNamcamActionPress
// @branches 0
// @indirect 4
void clHudNamcamActionPress::Start(NamCamHudHost *manager, int playerNo)
{
    player_no = playerNo;                   // +0x14
    NamcamActionParam &param = g_pressParams[playerNo];
    hud_manager = manager;                  // +0x10
    hud_manager->sub58.SetParameter(param.id0, 1);
    hud_manager->sub58.SetParameter(param.id1, 1);
    hud_manager->sub58.SetParameter(param.id2, 2);
    hud_manager->sub58.SetParameter(param.id3, 1);
    state = 1;                              // +0x18
}
// 0x006AB070 - vtable slot 3.
// @lift 006AB070
// @this edi
// @class clHudNamcamActionPress
// @branches 1
// @indirect 2
void clHudNamcamActionPress::Step()
{
    if (state != 1)                         // +0x18
        return;
    NamcamActionParam &param = g_pressParams[player_no];
    hud_manager->sub58.SetParameter(param.id1, 3);
    hud_manager->sub58.SetParameter(param.id3, 3);
    state = 2;                              // +0x18
}
// 0x006AB0C0 - vtable slot 4.
// @lift 006AB0C0
// @this edi
// @class clHudNamcamActionPress
// @branches 0
// @indirect 2
void clHudNamcamActionPress::Finish()
{
    NamcamActionParam &param = g_pressParams[player_no];
    hud_manager->sub58.SetParameter(param.id1, 3);
    hud_manager->sub58.SetParameter(param.id3, 0);
    state = 3;                              // +0x18
}
// 0x006AB110 - vtable slot 5: done when either id reports state 2 or 4.
// @lift 006AB110
// @this edi
// @class clHudNamcamActionPress
// @branches 4
// @indirect 2
bool clHudNamcamActionPress::IsDone()
{
    NamcamActionParam &param = g_pressParams[player_no];
    int status1 = hud_manager->sub58.GetStatus(param.id1);
    if (status1 == 2 || status1 == 4)
        return true;
    int status3 = hud_manager->sub58.GetStatus(param.id3);
    return status3 == 2 || status3 == 4;
}
}
