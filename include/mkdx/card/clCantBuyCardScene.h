// ---------------------------------------------------------------------------
// clCantBuyCardScene.h - "cannot buy card" menu scene (vtable 0x00A05704,
// 23 slots, base clMenuSceneBase).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/card/Common.h"

// Guest services called by this group (outside the batch).
void ChallengeClearAnimationUpdate(clScene *scene, int arg); // 0x007FB330
void RaceSettingFlagInit(float a, float b);                  // 0x00606B20
int SceneElapsedFrames(clScene *scene);                      // 0x007FB820
bool PlayerInputLocked();                                   // 0x006CAF80
int SceneTransitionSeconds(clScene *scene);                  // 0x007B65C0
void SceneTransitionFlagSet(clSceneManager *manager);        // 0x007FC470
bool UsesCrt();                                             // 0x007C00F0

struct clCantBuyCardScene : clMenuSceneBase {
    void *Release(bool deleteThis); // 0x007D6850 (scalar deleting dtor)
    const char *GetString();        // 0x007D6810 (vtable slot 6)
    void EnterScene();              // 0x007D68C0 (vtable slot 8)
    void LeaveScene();              // 0x007D6960 (vtable slot 9)
    bool IsSceneReady();            // 0x007D69D0 (vtable slot 11)
    void UpdateState(bool flag);    // 0x007D69F0 (vtable slot 18)
    void UpdateMenuTransition();    // 0x007579C0 (symbol map: member)
    void PollTransitionEnd();       // 0x0075DB10 (symbol map: member)

    uint8_t message_buffer[16]; // +0x00A4  SSO buffer of the message string
    uint32_t message_size;     // +0x00B4
    uint32_t message_capacity; // +0x00B8
};
