// ---------------------------------------------------------------------------
// qr.h - QR worker thread entry (group qr).
//
// The worker is the clQRManager singleton at [0x00EC3754] (see clQRManager.h
// and docs/plans/re/camera-qr-okao.md §1.4). Its thread is created with
// 0x00805D90 as the body; the body initialises the decoder and runs the
// decode loop, or - when the decoder cannot start - releases the pending
// image buffer under the worker lock and returns.
// ---------------------------------------------------------------------------
#pragma once

#include "clQRManager.h"

namespace mkdx {

// Thread body of the QR worker (0x00805D90).
int32_t QRWorkerThreadEntry(void *context);

// Out-of-batch helpers called by the thread body.
bool QRWorkerInit(clQRManager *worker);     // 0x008058F0
void QRWorkerLoop(clQRManager *worker);     // 0x00805DF0

} // namespace mkdx
