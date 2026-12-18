// ---------------------------------------------------------------------------
// clVSAnimation2D.h - 2D VS animation object
//
// The object embeds 16 sub-object pointers at +0x90..+0x108 (stride 8) and a
// block of gate bytes at +0x161/+0x162.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

class clVSAnimation2D {
public:
    clVSAnimation2D *Release(bool deleteThis); // 0x00729250
    ~clVSAnimation2D();               // 0x00729280
    bool Slot2();                     // 0x00729610
    void Update();                    // 0x0072D7F0

    void *vtable;                     // +0x00
    float field04;                    // +0x04
    uint8_t field08;                  // +0x08
    uint8_t pad09[0x77];            // +0x09
    uint8_t field80;                  // +0x80
    uint8_t pad81[0xB];             // +0x81
    int32_t field8C;                  // +0x8C  index into the 0x00990FA4 float table
    void *objects[16];                // +0x90..0x108, stride 8
    uint8_t pad10C[0x55];            // +0x10C
    uint8_t field161;                 // +0x161
    uint8_t field162;                 // +0x162
};

// 0x00990FA4 - float table indexed by +0x8C.
extern float kVSFloatTable[];

} // namespace mkdx
