// ---------------------------------------------------------------------------
// clHudNamcamAction1stRank.cpp - first-place ranking namcam HUD action.
//
// The four vtable slots follow the family template (Start remembers the HUD
// host and player, Step/Finish push the id and advance the state, IsDone
// polls the HUD status). The two 0x6A5xxx functions are the create/init path
// that hands the animation pointer to the HUD host under its lock; the object
// they act on is larger than the action itself (+0xDF0), so the class
// attribution there is LIKELY only.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clHudNamcamAction1stRank.h"
namespace mkdx {
// 0x006AA620 - vtable slot 2: remember the HUD host and the player number.
// @lift 006AA620
// @this ecx
// @class clHudNamcamAction1stRank
// @branches 0
// @indirect 0
void clHudNamcamAction1stRank::Start(NamCamHudHost *manager, int playerNo)
{
    hud_manager = manager;                // +0x10
    player_no = playerNo;                 // +0x14
}
// 0x006AA640 - vtable slot 3.
// @lift 006AA640
// @this esi
// @class clHudNamcamAction1stRank
// @branches 1
// @indirect 1
void clHudNamcamAction1stRank::Step()
{
    if (state != 1)                       // +0x18
        return;
    hud_manager->sub58.SetParameter(g_firstRankPlayerIds[player_no * 2], 3); // +0x10, +0x14
    state = 2;                            // +0x18
}
// 0x006AA670 - vtable slot 4.
// @lift 006AA670
// @this esi
// @class clHudNamcamAction1stRank
// @branches 1
// @indirect 1
void clHudNamcamAction1stRank::Finish()
{
    if (state != 1)                       // +0x18
        return;
    hud_manager->sub58.SetParameter(g_firstRankPlayerIds[player_no * 2], 3); // +0x10, +0x14
    state = 3;                            // +0x18
}
// 0x006AA6A0 - vtable slot 5: done when the HUD reports state 2 or 4.
// @lift 006AA6A0
// @this ecx
// @class clHudNamcamAction1stRank
// @branches 2
// @indirect 1
// @delegated 0x58 (ecx is reloaded with the HUD host; [ecx+0x58] is its sub-object, inlined)
bool clHudNamcamAction1stRank::IsDone()
{
    int status = hud_manager->sub58.GetStatus(g_firstRankPlayerIds[player_no * 2]); // +0x10, +0x14
    return status == 2 || status == 4;
}
// 0x006AB880 - advance from state 2 to 3 when the action reports done
// (vtable slot 5 called through [vtable+0x14]); one stack argument, ret 4.
// @lift 006AB880
// @this esi
// @class clHudNamcamAction1stRank
// @branches 2
// @indirect 1
void clHudNamcamAction1stRank::AdvanceState(int arg)
{
    (void)arg;
    if (state != 2)                       // +0x18
        return;
    bool (clHudNamcamAction1stRank::*isDone)() = &clHudNamcamAction1stRank::IsDone;
    if (!(this->*isDone)())
        return;
    state = 3;                            // +0x18
}
// 0x006A5CF0 - create path: if the animation pointer exists, copy the
// ref-counted pair at +0x94/+0x98 onto the stack and hand it to the HUD host
// animation helper, then reset the state to 2.
// @lift 006A5CF0
// @this edi
// @class clHudNamcamAction1stRank
// @branches 2
// @indirect 0
// @extra 0xBC (only its address is taken with lea for the animation helper)
void clHudNamcamAction1stRank::Create()
{
    if (!field_df0)                       // +0xDF0
        return;
    NamcamSmartPtr tmp = {field_94, field_98}; // +0x94, +0x98
    if (tmp.control)
        ++*tmp.control;                   // intrusive refcount
    Sub_006AC830(field_df0, &field_bc, 1, &tmp); // +0xDF0, +0xBC (arg layout LIKELY)
    Sub_006AD060(field_df0);               // argument in ESI (custom ABI)
    field_7c = 2;                         // +0x7C
}
// 0x006A5D80 - init path: same hand-off as Create with mode 0, after setting
// the render state to 5 and the enable byte to 1.
// @lift 006A5D80
// @this ecx
// @class clHudNamcamAction1stRank
// @branches 3
// @indirect 0
// @extra 0xBC (only its address is taken with lea for the animation helper)
void clHudNamcamAction1stRank::InitHandles()
{
    if (!field_48)                        // +0x48
        return;
    bool hasAnim = field_df0 != 0;         // +0xDF0
    field_7c = 5;                         // +0x7C
    field_46 = 1;                         // +0x46
    if (!hasAnim)
        return;
    NamcamSmartPtr tmp = {field_94, field_98}; // +0x94, +0x98
    if (tmp.control)
        ++*tmp.control;
    Sub_006AC830(field_df0, &field_bc, 0, &tmp); // +0xBC
}
// 0x006B3920 - create the 0x1C-byte action object into the holder at +0x08
// (holder in ESI, accessed through c->esi directly so no field annotation),
// then tail-call its vtable slot 2.
// @lift 006B3920
// @branches 2
// @indirect 1
void CreateFirstRankAction(void *holder)
{
    struct Holder {
        u8 pad[8];
        clHudNamcamAction1stRank *action;  // +0x08
    };
    Holder *self = (Holder *)holder;
    if (self->action) {
        void **vtable = *(void ***)self->action;
        ((void (*)(void *, int))vtable[1])(self->action, 1); // slot 1 with arg 1
        self->action = 0;                 // +0x08
    }
    clHudNamcamAction1stRank *action = (clHudNamcamAction1stRank *)OperatorNew(0x1C);
    if (action) {
        action->timer = 0.0f;             // +0x04
        action->is_active = 0;            // +0x08
        action->action_id = -1;           // +0x0C
        action->hud_manager = 0;          // +0x10
        action->state = 0;               // +0x18
        // vtable 0x009DA378
    } else {
        action = 0;
    }
    self->action = action;                // +0x08
    void **vtable = *(void ***)action;
    ((void (*)(void *))vtable[2])(action); // tail call slot 2
}
}
