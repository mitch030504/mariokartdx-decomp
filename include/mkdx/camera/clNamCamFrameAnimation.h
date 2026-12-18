// ---------------------------------------------------------------------------
// clNamCamFrameAnimation.h - NamCam frame animation object.
//
// RTTI clNamCamFrameAnimation, vtables 0x009FABC4 / 0x009DAB14. The
// destructor body (0x007A80F0) tears down the sub-objects at +0x94, +0x8C
// (0x00606C50), +0x84 (0x0060D900) and +0x0C (0x00402CD0).
// ---------------------------------------------------------------------------
#pragma once

#include "NamCamHud.h"

namespace mkdx {

class clNamCamFrameAnimation {
public:
    ~clNamCamFrameAnimation();             // 0x007A80F0 (dtor body)
    clNamCamFrameAnimation *Release(bool deleteThis); // 0x007A80C0
    void Update();                         // 0x007A8450 (per-frame body)

    u8 pad04[0x00];                        // (vptr at +0x00)
    f32 timer;                             // +0x04
    u8 flag08;                             // +0x08
    u8 pad09[3];                          // +0x09..0x0C
    u8 sub0C[0x58];                       // +0x0C..0x64 (destroyed by 0x00402CD0)
    NamCamHudSub58 sub64;                  // +0x64 (parameter interface)
    u8 pad6C[0x14];                        // +0x6C..0x80
    u8 flag80;                             // +0x80
    u8 pad81[3];                           // +0x81..0x84
    u8 sub84[8];                           // +0x84 (destroyed by 0x0060D900)
    u8 sub8C[8];                           // +0x8C (holder, 0x00606C50)
    u8 sub94[8];                           // +0x94 (holder, 0x00606C50)
    u8 pad9C[0x38];                        // +0x9C..0xD4
    s32 fieldD4;                           // +0xD4
    void *ptrD8;                           // +0xD8
    u8 flagDC;                             // +0xDC
    u8 flagDD;                             // +0xDD
    u8 flagDE;                             // +0xDE
    u8 flagDF;                             // +0xDF
    f32 fieldE0;                           // +0xE0
    f32 fieldE4;                           // +0xE4
    f32 fieldE8;                           // +0xE8
};

// 0x007A7DD0 - copy the two scene-manager dwords at +0xC8/+0xCC into `out`.
void GetSceneCameraFields(void *out);

// 0x008010D0 - play the namcam sound selected by `index` when the sound
// system exists (audio subsystem).
extern GuestPtr g_soundSystem;              // 0x00EC2A34
extern u32 g_namcamSoundIds[];              // 0x0098C098
void PlaySoundById(GuestPtr system, u32 soundId); // 0x004B75D0
void PlayNamCamSound(int index);

} // namespace mkdx
