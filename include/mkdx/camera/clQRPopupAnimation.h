// ---------------------------------------------------------------------------
// clQRPopupAnimation.h - QR popup animation object.
//
// RTTI clQRPopupAnimation, vtables 0x009FACB4 / 0x009DAB14. The object owns
// four sub-objects destroyed in the destructor body (0x007AC410):
//   +0x0C  destroyed by 0x00402CD0
//   +0x84  destroyed by 0x0060D900
//   +0x90  destroyed by 0x00606C50 (pointer-holder: first dword is the node)
//   +0x98  destroyed by 0x00606C50 (pointer-holder)
// The exact sub-object sizes are not established; the spans below only keep
// the documented start offsets apart.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

// Minimal polymorphic view of the nodes held at +0x90 / +0x98 (slot 1 is
// polled by 0x007AC530).
class PopupAnimNode {
public:
    virtual void Slot0();
    virtual bool IsDone();                  // slot 1 (+0x04)
};

// A holder whose first dword is the node pointer (an owning smart pointer;
// its destructor is the 0x00606C50 call).
struct PtrHolder {
    PopupAnimNode *object;                  // +0x00 of the holder
};

class clQRPopupAnimation {
public:
    ~clQRPopupAnimation();                  // 0x007AC410 (dtor body)
    clQRPopupAnimation *Release(bool deleteThis); // 0x007AC3E0 (slot 0)
    bool IsReady();                         // 0x007AC530 (slot 2)

    u8 pad04[0x08];                         // +0x04..0x0C
    u8 sub0C[0x74];                         // +0x0C (destroyed by 0x00402CD0)
    u8 flag80;                              // +0x80
    u8 pad81[3];                            // +0x81
    u8 sub84[0x0C];                         // +0x84 (destroyed by 0x0060D900)
    PtrHolder holder90;                     // +0x90 (destroyed by 0x00606C50)
    PtrHolder holder98;                     // +0x98 (destroyed by 0x00606C50)
};

// Out-of-batch destructor helpers.
void ReleasePopupPart0C(void *part);       // 0x00402CD0
void ReleasePopupPart84(void *part);       // 0x0060D900
void ReleasePopupHolder(void *holder);     // 0x00606C50

} // namespace mkdx
