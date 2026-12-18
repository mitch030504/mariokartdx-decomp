// ---------------------------------------------------------------------------
// clQRReadScene.h - the QR-code read scene (sel=21 style popup, vtable
// 0x00A09614, 23 slots).
//
// Layout follows the type corpus entry mkdx_cl_qr_read_scene (CONFIRMED):
// base clMenuSceneBase, an MSVC std::string at +0xA4, embedded animation
// sub-objects from +0xC0, and the state machine block at +0x284.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"
#include "NamCamHud.h"

namespace mkdx {

// Parameter map reached through +0x64: slot 5 writes one key/value pair.
class ParamMap {
public:
    virtual void SetParameter(u32 key, int value); // slot 5 (vtable +0x14)
    virtual int QueryStatus(u32 id);               // slot 8 (vtable +0x20): select id, return status
};

// Common animation base (clMenuAnimationBase, slot 2 is a predicate).
class MenuAnimation {
public:
    virtual bool QueryReady();            // slot 2 (vtable +0x08)
};

class clQRReadScene {
public:
    void *Release(bool deleteThis);       // slot 0 (0x007F2400)
    void *Destroy(bool deleteThis);       // 0x007F2430 (destructor body)
    void ResetAnimations();               // 0x007F2550 (slot 7)
    void *GetTextBuffer();                // 0x007F2120 (string-pool accessor)
    void SetTimerFlags();                 // 0x008E6D60
    bool Slot10();                        // 0x007F27F0 (tail-calls 0x007E9440)
    bool Slot11();                        // 0x007F2810
    void ApplyParameterSet();             // 0x007AC620
    void SubmitParameters();              // 0x007AC740

    u8 field_49;                          // +0x0049 base clMenuSceneBase field
    char qr_text_buf;                     // +0x00A4 MSVC std::string SSO buffer (0x10 bytes)
    u32 qr_text_size;                     // +0x00B4
    u32 qr_text_capacity;                 // +0x00B8
    GuestPtr field_14;                    // +0x0014 base field
    GuestPtr field_64;                    // +0x0064 base parameter-map pointer
    u32 field_8c;                         // +0x008C base animation state
    MenuAnimation anim_frame;             // +0x00C0 embedded animation
    MenuAnimation anim_qr;                // +0x0154 embedded QR popup animation
    MenuAnimation anim_overlay;           // +0x01F8 embedded overlay animation
    u8 timer_running;                     // +0x0289 gates the elapsed_time accumulation
    u8 field_28c;                         // +0x028C
    u32 field_2c4;                        // +0x02C4
    GuestPtr field_2b4;                   // +0x02B4
};

// Out-of-batch helpers (in-batch VAs, not reconstructed).
void Sub_007E9490(int arg);               // 0x007E9490
void Sub_007AC740(void *anim);            // 0x007AC740
void Sub_007AC4A0(void *anim);            // 0x007AC4A0
void Sub_007AC410(void *anim);            // 0x007AC410
void Sub_007E8F40(void *scene);           // 0x007E8F40
void Sub_0042A440();                     // 0x0042A440
void ReleasePopupPart84(void *object);   // 0x0060D900
void ReleasePopupPart0C(void *object);   // 0x00402CD0
void Sub_007F2430(clQRReadScene *self);   // 0x007F2430 (dtor body, this pushed)
bool Sub_007E9440();                      // 0x007E9440 (in-batch, not reconstructed)

} // namespace mkdx
