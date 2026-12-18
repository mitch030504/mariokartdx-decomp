// ---------------------------------------------------------------------------
// clHudNamcamActionDamage.cpp - damage action.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamActionDamage.h"
namespace mkdx {
// 0x006AA7D0 - vtable slot 2.
// @lift 006AA7D0
// @this esi
// @class clHudNamcamActionDamage
// @branches 0
// @indirect 2
void clHudNamcamActionDamage::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                  // +0x10
    player_no = playerNo;                   // +0x14
    hud_manager->sub58.SetParameter(g_damagePlayerIdsA[playerNo * 2], 0);
    hud_manager->sub58.SetParameter(g_damagePlayerIdsB[playerNo * 2], 1);
    is_active = 1;                          // +0x08
    state = 1;                              // +0x18
}
// 0x006AA820 - vtable slot 4.
// @lift 006AA820
// @this esi
// @class clHudNamcamActionDamage
// @branches 1
// @indirect 1
void clHudNamcamActionDamage::Finish()
{
    if (state == 3)                         // +0x18
        return;
    hud_manager->sub58.SetParameter(g_damagePlayerIdsB[player_no * 2], 3);
    timer = 0.0f;                           // +0x04
    is_active = 0;                          // +0x08
    state = 3;                              // +0x18
}
// 0x006AA860 - destructor body. State 1 expires after g_namcamDamageTime;
// state 2 asks the action whether it is done and finishes it.
// @lift 006AA860
// @this esi
// @class clHudNamcamActionDamage
// @branches 4
// @indirect 2
clHudNamcamActionDamage::~clHudNamcamActionDamage()
{
    if (state == 1) {                       // +0x18
        if (timer > g_namcamDamageTime)     // +0x04 vs 0x0099239C
            state = 2;                     // +0x18
    } else if (state == 2) {
        if (IsDone())                      // slot 5
            Finish();                      // slot 4
    }
}
// 0x006AA8A0 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AA8A0
// @this ecx
// @class clHudNamcamActionDamage
// @branches 2
// @indirect 1
// @delegated 0x58 (the access is on the HUD host reached through +0x10, inlined)
bool clHudNamcamActionDamage::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_damagePlayerIdsB[player_no * 2]);
    return status == 2 || status == 4;
}
}
