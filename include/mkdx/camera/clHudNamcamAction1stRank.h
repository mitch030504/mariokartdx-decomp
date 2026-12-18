// ---------------------------------------------------------------------------
// clHudNamcamAction1stRank.h - the first-place ranking namcam HUD action.
//
// RTTI class of the HUD namcam action family (vtable 0x009DA378). It derives
// from clHudNamcamActionBase (which supplies hud_manager +0x10, player_no
// +0x14 and state +0x18) and owns a large host/render block reached at
// +0x46..+0xDF0. The exact class boundary is NOT established: the 0x6A5xxx
// functions of this group may act on the HUD frame host rather than on the
// action object, so the fields below are named by access shape only.
//
// The per-player id table at 0xA9A8A8 is the same 8-byte-record table family
// used by the other HUD actions.
// ---------------------------------------------------------------------------
#pragma once

#include "clHudNamcamActionBase.h"

namespace mkdx {

extern u32 g_firstRankPlayerIds[];       // 0x00A9A8A8 (8-byte records, first dword read)

// An 8-byte intrusive smart pointer (object + control block), copied to the
// stack by the create/init paths.
struct NamcamSmartPtr {
    void *object;                        // +0x00
    u32 *control;                        // +0x04
};

class clHudNamcamAction1stRank : public clHudNamcamActionBase {
public:
    void Start(NamCamHudHost *manager, int playerNo); // slot 2 (0x006AA620)
    void Step();                         // slot 3 (0x006AA640)
    void Finish();                       // slot 4 (0x006AA670)
    bool IsDone();                       // slot 5 (0x006AA6A0)
    void AdvanceState(int arg);           // 0x006AB880 (ret 4)
    void Create();                       // 0x006A5CF0
    void InitHandles();                  // 0x006A5D80

    // Fields of the host/render block, by access shape only (LIKELY).
    u8 field_46;                         // +0x0046
    u8 field_48;                         // +0x0048
    u32 field_7c;                        // +0x007C
    void *field_94;                      // +0x0094 smart-pointer object half
    u32 *field_98;                       // +0x0098 smart-pointer control half
    u8 field_bc;                         // +0x00BC address taken as an argument
    void *field_df0;                     // +0x0DF0 passed to the animation helpers
};

// 0x006B3920 - create the 0x1C-byte action object into the holder at +0x08.
void CreateFirstRankAction(void *holder);

// Out-of-batch HUD animation helpers (in-batch VAs, not reconstructed).
void Sub_006AC830(void *host, void *fieldBc, int mode, NamcamSmartPtr *anim); // 0x006AC830
void Sub_006AD060(void *host);            // 0x006AD060 (argument in ESI)

} // namespace mkdx
