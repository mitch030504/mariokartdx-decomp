// ---------------------------------------------------------------------------
// clLiveCameraPreview_rest.h - continuation of the clLiveCameraPreview group
//
// The three functions finished here were left open by the B01-math batch:
//   00871EB0  clLiveCameraPreview::ReadSample  (vtable slot 3, 0x00A13A84)
//   005DA530  LivePreviewFrame::Update
//   005DF7D0  LivePreviewFrame::ComputeSize
// The owning classes and their field names come from the parent header
// (clLiveCameraPreview.h); this header only adds the small helper records the
// three bodies touch, with their offsets.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "mkdx/math/clLiveCameraPreview.h"

namespace mkdx {

// Ring cursor read by 005DA530 (the ECX object in the lift): four rotating
// counters and a flag byte at +0x10. The rotation at +0x00..+0x0C is the
// classic 4-slot ring update; the flag selects whether it runs.
struct FrameRing {
    uint32_t slots[4];       // +0x00..+0x0C  rotated when flag10 != 0
    uint8_t flag10;         // +0x10
};

// The sink object written by 005DA530 is the clLiveCameraPreview itself
// ([ebp+8]); its fields (+0x14..+0x2E) are named in the parent header except
// the two frame metadata words at +0x14 and +0x18, which are added here as a
// separate overlay so the parent layout is not renamed:
//   +0x14  frame tag copied from the source at +0xA0 when mode == 1
//   +0x18  always zeroed when mode == 1
struct PreviewFrameMeta {
    uint8_t pad00[0x14];
    uint32_t frameTag14;    // +0x14
    uint32_t zero18;        // +0x18
};

// CRT copy reached through 0x008C6E50 (memcpy-shaped: dst, src, size).
void MemcpyGuest(void *dst, const void *src, uint32_t size); // 0x008C6E50

} // namespace mkdx
