// ---------------------------------------------------------------------------
// clHudNamcamActionSuperMic.cpp - microphone action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionSuperMic.h"
namespace mkdx {
// 0x006AB6E0 - vtable slot 2.
// @lift 006AB6E0
// @this esi
// @class clHudNamcamActionSuperMic
// @branches 0
// @indirect 2
void clHudNamcamActionSuperMic::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    hud_manager->sub58.SetParameter(g_superMicPlayerIdsA[playerNo * 2], 8);
    hud_manager->sub58.SetParameter(g_superMicPlayerIdsB[playerNo * 2], 1);
    state = 1;                             // +0x18
}
// 0x006AB730 - vtable slot 3.
// @lift 006AB730
// @this esi
// @class clHudNamcamActionSuperMic
// @branches 1
// @indirect 1
void clHudNamcamActionSuperMic::Step()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_superMicPlayerIdsB[player_no * 2], 3);
    state = 2;                             // +0x18
}
// 0x006AB760 - vtable slot 4.
// @lift 006AB760
// @this esi
// @class clHudNamcamActionSuperMic
// @branches 1
// @indirect 1
void clHudNamcamActionSuperMic::Finish()
{
    if (state != 1)                        // +0x18
        return;
    hud_manager->sub58.SetParameter(g_superMicPlayerIdsB[player_no * 2], 3);
    state = 3;                             // +0x18
}
// 0x006AB790 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AB790
// @this ecx
// @class clHudNamcamActionSuperMic
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionSuperMic::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_superMicPlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
