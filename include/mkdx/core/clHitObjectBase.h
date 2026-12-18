// ---------------------------------------------------------------------------
// clHitObjectBase.h - hit-object base (vtable 0x00A11930).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// The object is a block of float vectors; all members are written by the
// reset helper 0x0064B2E0 (which stores 0.0f).
class clHitObjectBase {
public:
    clHitObjectBase *Reset();              // 0x0064B2E0 (this in ESI)
    void *Release(bool deleteThis);        // 0x008592A0
    void SubInit();                        // 0x00859260 (ret 0xC)
    void SubInit2();                       // 0x00859280 (ret 0x10)

    void *vtable;                       // +0x00
    float v04;                          // +0x04
    float v08;                          // +0x08
    float v0C;                          // +0x0C
    float v10;                          // +0x10
    float v14;                          // +0x14
    float v18;                          // +0x18
    float v1C;                          // +0x1C
    float v20;                          // +0x20
    float v24;                          // +0x24
    float v34;                          // +0x34
    float v38;                          // +0x38
    float v3C;                          // +0x3C
    float v40;                          // +0x40
    float v44;                          // +0x44
    float v48;                          // +0x48
    float v4C;                          // +0x4C
    float v50;                          // +0x50
    float v54;                          // +0x54
    float v58;                          // +0x58
    float v5C;                          // +0x5C
    float v60;                          // +0x60
    float v64;                          // +0x64
    float v68;                          // +0x68
    float v6C;                          // +0x6C
    float v70;                          // +0x70
    float v74;                          // +0x74
    float v78;                          // +0x78
    float v7C;                          // +0x7C
    float v80;                          // +0x80
    float v84;                          // +0x84
    float v88;                          // +0x88
    float v8C;                          // +0x8C
    float v90;                          // +0x90
    float v94;                          // +0x94
};

void HitObjectInit(/* this in esi */);      // 0x0064B430

} // namespace mkdx
