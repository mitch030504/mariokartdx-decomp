// ---------------------------------------------------------------------------
// clMakeLineManager.h - line/rail manager derived from clLineManager
// (vtable 0x009A0194).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class clMakeLineManager {
public:
    clMakeLineManager();                // 0x00432EB0 (this in EAX)
    void *Release(bool deleteThis);     // 0x00432FF0
    void Destroy();                     // 0x00433020
    bool TryBegin(u32 arg);             // 0x00433090

    void *vtable;                       // +0x00
    void *field04;                      // +0x04
    u8 pad08[0x58];
    u32 field60;                        // +0x60
    u32 field64;                        // +0x64
    u32 field68;                        // +0x68
    u32 field6C;                        // +0x6C
    u32 field70;                        // +0x70
    u32 field74;                        // +0x74
    u32 field78;                        // +0x78
    u32 field7C;                        // +0x7C
    u32 field80;                        // +0x80
    u32 field84;                        // +0x84
    u32 field88;                        // +0x88
    u32 field8C;                        // +0x8C
    u32 field90;                        // +0x90
    u32 field94;                        // +0x94
    float m98;                          // +0x98
    float m9C;                          // +0x9C
    float mA0;                          // +0xA0
    float mA4;                          // +0xA4
    u32 fieldA8;                        // +0xA8
    u32 fieldAC;                        // +0xAC
    u32 fieldB0;                        // +0xB0
    u32 fieldB4;                        // +0xB4
    u32 fieldB8;                        // +0xB8
    u32 fieldBC;                        // +0xBC
    u32 fieldC0;                        // +0xC0
    u32 fieldC4;                        // +0xC4
};

void LineManagerInitBase();             // 0x004315E0
void LineManagerFinalize();             // 0x004316A0
bool LineManagerCanBegin(void *self, u32 arg); // 0x00431710

} // namespace mkdx
