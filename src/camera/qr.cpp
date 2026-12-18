// ---------------------------------------------------------------------------
// qr.cpp - QR worker thread entry.
// ---------------------------------------------------------------------------
#include "mkdx/camera/qr.h"
namespace mkdx {
// 0x00805D90 - thread body. Start the decoder; on success run the decode
// loop. Otherwise take the worker lock, free the pending image buffer, null
// it and unlock.
// Original ABI: context on the stack (`ret 4`).
// @lift 00805D90
// @this esi   (esi = [ebp+8], the worker context)
// @class clQRManager
// @branches 2
// @indirect 3   (init/loop are direct; lock, free and unlock are import slots)
// @extra 0x404C (the lock is reached with lea, never rd/wr)
int32_t QRWorkerThreadEntry(void *context)
{
    clQRManager *worker = static_cast<clQRManager *>(context);
    if (QRWorkerInit(worker)) {            // 0x008058F0
        QRWorkerLoop(worker);              // 0x00805DF0
        return 0;
    }

    g_enterCriticalSection(&worker->decodeLock); // [0x00943170], +0x404C
    if (worker->imagingBuffer != nullptr) {       // +0x0C
        g_freeBuffer(worker->imagingBuffer);      // [0x00943528]
        worker->imagingBuffer = nullptr;          // +0x0C
    }
    g_leaveCriticalSection(&worker->decodeLock); // [0x0094316C]
    return 0;
}
}
