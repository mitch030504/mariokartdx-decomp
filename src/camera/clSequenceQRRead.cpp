// ---------------------------------------------------------------------------
// clSequenceQRRead.cpp - deleting destructor and scene creation.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clSequenceQRRead.h"
namespace mkdx {
// 0x00767460 - MSVC scalar deleting destructor (slot 0): releases the scene,
// frees the owned buffer, then frees the object when the delete flag bit 0 is
// set. The base vtable 0x009F4D2C is re-stamped before the free.
// Original ABI: this in ECX, delete flag on the stack (`ret 4`).
// @lift 00767460
// @this esi   (esi = ecx at entry)
// @class clSequenceQRRead
// @branches 3
// @indirect 3   (scene slot 0, buffer free, self free)
clSequenceQRRead *clSequenceQRRead::Release(bool deleteThis)
{
    if (scene28 != nullptr) {               // +0x28
        Releasable *scene = reinterpret_cast<Releasable *>(scene28);
        scene->Release(true);              // vtable slot 0
        scene28 = nullptr;                 // +0x28
    }
    if (buffer2C != nullptr) {              // +0x2C
        g_activeQRScene = 0;               // 0x00EAEE74
        --g_liveBlockCount;                // 0x00EAF02C
        g_free(buffer2C);                  // [0x00943480]
        buffer2C = nullptr;                // +0x2C
    }
    if (deleteThis & 1) {
        --g_liveBlockCount;                // 0x00EAF02C
        g_free(this);                      // [0x00943480]
    }
    return this;
}
// 0x00767500 - create the 0x2D0-byte QR read scene, passing the +0x30 flag.
// @lift 00767500
// @this esi
// @class clSequenceQRRead
// @branches 1
// @indirect 0
void clSequenceQRRead::Init()
{
    clQRReadScene *scene =
        static_cast<clQRReadScene *>(OperatorNew(0x2D0));
    if (scene != nullptr) {
        ConstructQRReadScene(scene, flag30); // 0x007F2160, +0x30
        scene28 = scene;                     // +0x28
    } else {
        scene28 = nullptr;                   // +0x28
    }
}
}
