// ---------------------------------------------------------------------------
// msg_decoded_qr_str_s.h - reset of the QR worker singleton (group
// msg_decoded_qr_str_s).
//
// The group name comes from the partition's symbol heuristic; the body is a
// plain singleton release, not a string helper.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace mkdx {

// The lazily created QR worker singleton (docs/plans/re/camera-qr-okao.md
// §1.4: "the QR scene owns a lazily created singleton at [0x00EC3754]").
extern GuestPtr g_qrWorker;                  // 0x00EC3754

// 0x00606A60 - release the QR worker singleton through its vtable and clear
// the global. The worker is destroyed with delete flag 1 (slot 0 = scalar
// deleting destructor).
void ReleaseQRWorker();

} // namespace mkdx
