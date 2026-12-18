// ---------------------------------------------------------------------------
// clSequenceQRRead.h - QR read sequence object.
//
// RTTI clSequenceQRRead, vtable 0x009F5BB4, base clSequenceBase (vtable
// 0x009F4D2C). Owns the QR read scene at +0x28 and a heap buffer at +0x2C;
// +0x30 is the byte flag passed to the scene constructor.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

class clQRReadScene;

// The QR scene singleton pointer cleared when the sequence buffer is freed
// (0x00EAEE74). LIKELY: the active QR scene.
extern GuestPtr g_activeQRScene;             // 0x00EAEE74

class clSequenceQRRead {
public:
    clSequenceQRRead *Release(bool deleteThis); // 0x00767460 (slot 0)
    void Init();                            // 0x00767500

    u32 reserved04[9];                      // +0x04..0x28
    clQRReadScene *scene28;                 // +0x28
    void *buffer2C;                         // +0x2C
    u8 flag30;                              // +0x30
};

// Out-of-batch helpers.
void ConstructQRReadScene(clQRReadScene *scene, u8 flag); // 0x007F2160
void ReleaseQRReadScene(clQRReadScene *scene);            // slot 0 of the scene

} // namespace mkdx
