// ---------------------------------------------------------------------------
// msg_decoded_qr_str_s.cpp - QR worker singleton release.
// ---------------------------------------------------------------------------
#include "mkdx/camera/msg_decoded_qr_str_s.h"
namespace mkdx {
// 0x00606A60 - if the QR worker exists, call its vtable slot 0 with delete
// flag 1, then clear the global.
// @lift 00606A60
// @this none
// @branches 1
// @indirect 1   (the worker's deleting destructor)
void ReleaseQRWorker()
{
    if (g_qrWorker != 0) {
        Releasable *worker = reinterpret_cast<Releasable *>(g_qrWorker);
        worker->Release(true);               // vtable slot 0
    }
    g_qrWorker = 0;                          // 0x00606A72
}
}
