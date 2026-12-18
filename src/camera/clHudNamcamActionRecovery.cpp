// ---------------------------------------------------------------------------
// clHudNamcamActionRecovery.cpp - recovery action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionRecovery.h"
namespace mkdx {
// 0x006AB260 - vtable slot 2.
// @lift 006AB260
// @this esi
// @class clHudNamcamActionRecovery
// @branches 0
// @indirect 2
void clHudNamcamActionRecovery::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    hud_manager->sub58.SetParameter(g_recoveryPlayerIdsA[playerNo * 2], 8);
    hud_manager->sub58.SetParameter(g_recoveryPlayerIdsB[playerNo * 2], 1);
    is_active = 1;                          // +0x08
    state = 1;                              // +0x18
}
// 0x006AB2B0 - vtable slot 4.
// @lift 006AB2B0
// @this esi
// @class clHudNamcamActionRecovery
// @branches 1
// @indirect 1
void clHudNamcamActionRecovery::Finish()
{
    if (state == 3)                         // +0x18
        return;
    hud_manager->sub58.SetParameter(g_recoveryPlayerIdsB[player_no * 2], 3);
    timer = 0.0f;                           // +0x04
    is_active = 0;                          // +0x08
    state = 3;                              // +0x18
}
// 0x006AB2F0 - destructor body. State 1 is compared against a double
// constant; state 2 asks the action whether it is done and finishes it.
// @lift 006AB2F0
// @this esi
// @class clHudNamcamActionRecovery
// @branches 4
// @indirect 2
clHudNamcamActionRecovery::~clHudNamcamActionRecovery()
{
    if (state == 1) {                       // +0x18
        if (timer == g_recoveryTime)        // +0x04 vs 0x00A17738
            state = 2;                     // +0x18
    } else if (state == 2) {
        if (IsDone())                      // slot 5
            Finish();                      // slot 4
    }
}
// 0x006AB330 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AB330
// @this ecx
// @class clHudNamcamActionRecovery
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionRecovery::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_recoveryPlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
