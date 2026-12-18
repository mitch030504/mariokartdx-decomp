// ---------------------------------------------------------------------------
// MatrixStackNode.h - the task node initialised by 0x00609AB0.
//
// Class identity is not established by RTTI in this pass: the ctor installs
// vtable 0x009BAD9C on a xelib::clTaskBase node (kind 5) and then initialises
// a 0x140-byte work block at +0x38 and a second array of reference-counted
// pairs at +0x178. The name is descriptive; the layout is the evidence.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/clTaskBase.h"

namespace mkdx {

struct MatrixStackNode : clTaskBase {
    char nameBuf[0x10];  // +0x1C
    u32 nameLen;        // +0x2C
    u32 nameCap;        // +0x30
    // First work block (+0x38..+0x178, 0x140 bytes, memset 0): reference
    // counted pairs at 0x38/0x3C, 0x40/0x44, 0x48/0x4C, 0x54/0x58, 0x5C.
    u32 ref38;          // +0x38
    u32 ref3C;          // +0x3C
    u32 ref40;          // +0x40
    u32 ref44;          // +0x44
    u32 ref48;          // +0x48
    u32 ref4C;          // +0x4C
    u32 ref54;          // +0x54
    u32 ref58;          // +0x58
    u32 ref5C;          // +0x5C
    // Second array of reference-counted pairs (+0x178..+0x1C0).
    u32 field178;       // +0x178
    u32 field17C;       // +0x17C
    u32 field180;       // +0x180
    u32 field184;       // +0x184
    u32 field188;       // +0x188
    u32 field18C;       // +0x18C
    u32 field190;       // +0x190
    u32 field194;       // +0x194
    u32 field198;       // +0x198
    u32 field19C;       // +0x19C
    u32 field1A0;       // +0x1A0
    u32 field1A4;       // +0x1A4
    u32 field1A8;       // +0x1A8
    u32 field1AC;       // +0x1AC
    u32 field1B0;       // +0x1B0
    u32 field1B4;       // +0x1B4
    u32 field1B8;       // +0x1B8
    u32 field1BC;       // +0x1BC

    MatrixStackNode *Init_9BAD9C(void *mem); // 0x00609AB0
};

} // namespace mkdx
