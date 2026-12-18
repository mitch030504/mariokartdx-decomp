// ---------------------------------------------------------------------------
// clHudNamcamActionRabbitEar.cpp - rabbit-ear action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionRabbitEar.h"
namespace mkdx {
// 0x006AB170 - vtable slot 2.
// @lift 006AB170
// @this esi
// @class clHudNamcamActionRabbitEar
// @branches 0
// @indirect 2
void clHudNamcamActionRabbitEar::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    hud_manager->sub58.SetParameter(g_rabbitEarPlayerIdsA[playerNo * 2], 3);
    hud_manager->sub58.SetParameter(g_rabbitEarPlayerIdsB[playerNo * 2], 1);
    state = 1;                             // +0x18
}
// 0x006AB1C0 - vtable slot 3.
// @lift 006AB1C0
// @this esi
// @class clHudNamcamActionRabbitEar
// @branches 1
// @indirect 1
void clHudNamcamActionRabbitEar::Step()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_rabbitEarPlayerIdsB[player_no * 2], 3);
    state = 2;                             // +0x18
}
// 0x006AB1F0 - vtable slot 4.
// @lift 006AB1F0
// @this esi
// @class clHudNamcamActionRabbitEar
// @branches 1
// @indirect 1
void clHudNamcamActionRabbitEar::Finish()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_rabbitEarPlayerIdsB[player_no * 2], 3);
    state = 3;                             // +0x18
}
// 0x006AB220 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AB220
// @this ecx
// @class clHudNamcamActionRabbitEar
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionRabbitEar::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_rabbitEarPlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
