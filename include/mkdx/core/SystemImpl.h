// ---------------------------------------------------------------------------
// SystemImpl.h - global system record initialisation ([0x00EC3378] block).
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

class DeviceContext {
public:
    u8 pad00[0x39C];
    float field39C;                     // +0x39C
    s32 field3A0;                       // +0x3A0
};

class Renderer {
public:
    u8 pad00[0x28];
    u32 field28;                        // +0x28
    u32 field2C;                        // +0x2C
};

class SystemImpl {
public:
    SystemImpl();                       // 0x005F4940 (this in EAX)

    u8 pad00[4];                        // +0x00
    DeviceContext *field04;             // +0x04
    u8 field08[4];                      // +0x08  (address published to [0x00EC3380])
    u8 pad0C[0x250];                    // +0x0C
    void *field25C;                     // +0x25C
};

extern void *g_systemVtableHolder;      // 0x00EC3378
extern void *g_systemFieldC;            // 0x00EC337C
extern void *g_systemField80;           // 0x00EC3380
extern void *g_systemField84;           // 0x00EC3384
extern Renderer *g_rendererImpl;        // 0x00EC29C8
extern float g_systemColorR;            // 0x00EC3710
extern float g_systemColorG;            // 0x00EC3714
extern float g_systemColorB;            // 0x00EC3718
extern float g_systemColorA;            // 0x00EC371C

void DeviceContextInit();               // 0x008A77A0
void SystemImplUpdate(u32 *timingBlock); // 0x008A7A70

} // namespace mkdx
