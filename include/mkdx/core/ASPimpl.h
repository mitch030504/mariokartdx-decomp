// ---------------------------------------------------------------------------
// ASPimpl.h - ASP (audio/sound platform) implementation object
// (vtable 0x009B531C).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class ASPimpl {
public:
    ASPimpl();                          // 0x005F85A0 (this on the stack)
    void *Release(bool deleteThis);     // 0x005F86E0
    void DestroyASP();                  // 0x005F8710
    void *ReleaseFull(bool deleteThis); // 0x005F87A0

    void *vtable;                       // +0x00
    u8 pad04[0x14];
    u32 field18;                        // +0x18
    u32 field1C;                        // +0x1C
    u32 field20;                        // +0x20
    u32 field24;                        // +0x24
    u8 pad28[8];
    void *field30;                      // +0x30
    void *field34;                      // +0x34
    void *field38;                      // +0x38
    void *field3C;                      // +0x3C
    void *field40;                      // +0x40
    u8 pad44[0x70];
    void *fieldB4;                      // +0xB4
    void *fieldB8;                      // +0xB8
    u8 padBC[0x14];
    void *fieldD0;                      // +0xD0
    void *fieldD4;                      // +0xD4
};

// Generic settings block initialised by 0x00600B50.
class ASPSettings {
public:
    void Init();                        // 0x00600B50 (this in EAX)
    u32 field00;                        // +0x00
    u32 field04;                        // +0x04
    u32 field08;                        // +0x08
    u32 field0C;                        // +0x0C
    u32 field10;                        // +0x10
    u16 field14;                        // +0x14
    u16 field16;                        // +0x16
    u16 field18;                        // +0x18
    u16 field1A;                        // +0x1A
    u8 field1C;                         // +0x1C
    u8 pad1D[3];
    u32 field20;                        // +0x20
    u32 field24;                        // +0x24
    u32 field28;                        // +0x28
    u32 field2C;                        // +0x2C
    u32 field30;                        // +0x30
    u32 field34;                        // +0x34
    u32 field38;                        // +0x38
    u32 field3C;                        // +0x3C
    u32 field40;                        // +0x40
    u32 field44;                        // +0x44
    u32 field48;                        // +0x48
    u32 field4C;                        // +0x4C
    u32 field50;                        // +0x50
    u32 field54;                        // +0x54
    u32 field58;                        // +0x58
    u32 field5C;                        // +0x5C
    u32 field60;                        // +0x60
    u32 field64;                        // +0x64
    u32 field68;                        // +0x68
    u32 field6C;                        // +0x6C
    u32 field70;                        // +0x70
    u16 field74;                        // +0x74
    u16 field76;                        // +0x76
    u32 field78;                        // +0x78
    u32 field7C;                        // +0x7C
    u32 field80;                        // +0x80
    u32 field84;                        // +0x84
    u32 field88;                        // +0x88
    u32 field8C;                        // +0x8C
    u32 field90;                        // +0x90
    u32 field94;                        // +0x94
    u32 field98;                        // +0x98
    u32 field9C;                        // +0x9C
    u8 fieldA0;                         // +0xA0
};

void Sub53610(void *object);            // 0x00853610
void Sub5F70D0(void *object);            // 0x005F70D0
void Sub5FD190(void *object);            // 0x005FD190
void Sub600B50(ASPSettings *settings);   // 0x00600B50

} // namespace mkdx
