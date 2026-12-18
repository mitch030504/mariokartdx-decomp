// ---------------------------------------------------------------------------
// clPlayDemoFile.h - demo playback file object (vtable 0x009BC4D8)
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

class clPlayDemoFile {
public:
    clPlayDemoFile *Release(bool deleteThis); // 0x0061ACF0 (slot 0)
    void ReleaseMembers();            // 0x0061B040
    void InitBuffer();                // 0x0061B310

    void *vtable;                     // +0x00
    void *field04;                    // +0x04  demo buffer
    void *field08;                    // +0x08
    void *field0C;                    // +0x0C
};

// 0x008494D0 - demo buffer teardown.
void ReleaseDemoBuffer(void *buffer);

// 0x0061B630 - post-construction hook of the demo buffer.
void InitDemoFileBuffer(void *owner);

} // namespace mkdx
