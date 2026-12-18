// ---------------------------------------------------------------------------
// clGameDemoObjLoader.h - demo object loader (vtable 0x009BB118)
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

class clGameDemoObjLoader {
public:
    void Construct();                 // 0x0060CB60
    void ReleaseMembers();            // 0x00611760

    void *vtable;                     // +0x00
    void *field04;                    // +0x04
    void *field08;                    // +0x08
    void *field0C;                    // +0x0C
};

// 0x0060C660 - post-construction hook of the loaded demo object.
void ConstructDemoObject();

} // namespace mkdx
