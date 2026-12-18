// ---------------------------------------------------------------------------
// clGameDemoTask_C19.h - demo task object (group clGameDemoTask_C19)
//
// Only the functions assigned to this chunk are declared. The object is large
// (fields beyond +0x23C exist); members below are exactly the offsets the
// assigned lifts touch, named by shape where the role is not established.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"

namespace mkdx {

// Guest globals the initialiser reads (declared here so the global check can
// resolve them by name).
extern float g_a8cfe4;                  // 0x00A8CFE4
extern float g_a17b3c;                  // 0x00A17B3C
extern float g_a17b38;                  // 0x00A17B38
extern float g_98be38;                  // 0x0098BE38

// [0x00EC29C0]: two ints used as a ratio by the initialiser.
struct C19RatioSource {
    int32_t num;                       // +0x04
    int32_t den;                       // +0x08
};
extern C19RatioSource *g_ec29c0;         // 0x00EC29C0

// Sub-object at clGameDemoTask_C19 +0x74; 0x00831650 initialises it.
struct C19Sub74 {
    void InitDefaults();

    float f00;                          // +0x0
    float f04;                          // +0x4
    float f08;                          // +0x8
    float f0C;                          // +0xC
    float f10;                          // +0x10
    float f14;                          // +0x14
    float f18;                          // +0x18
    float f1C;                          // +0x1C
    float f20;                          // +0x20
    float f24;                          // +0x24
    float f28;                          // +0x28
    float f2C;                          // +0x2C
    float f30;                          // +0x30
    float f34;                          // +0x34
    float f38;                          // +0x38
    float f3C;                          // +0x3C
    float f40;                          // +0x40
    float f44;                          // +0x44
    float f48;                          // +0x48
    float f4C;                          // +0x4C
    float f50;                          // +0x50
    float f54;                          // +0x54
    float f58;                          // +0x58
    float f5C;                          // +0x5C
    float f60;                          // +0x60
    float f64;                          // +0x64
    float f68;                          // +0x68
    float f6C;                          // +0x6C
    float f70;                          // +0x70
    float f74;                          // +0x74
    float f78;                          // +0x78
    float f7C;                          // +0x7C
    float f80;                          // +0x80
    float f84;                          // +0x84
    float f88;                          // +0x88
    float f8C;                          // +0x8C
    float f90;                          // +0x90
    float f94;                          // +0x94
    float f98;                          // +0x98
    float f9C;                          // +0x9C
    float fA0;                          // +0xA0
    float fA4;                          // +0xA4
    float fA8;                          // +0xA8
    float fAC;                          // +0xAC
    float fB0;                          // +0xB0
    float fB4;                          // +0xB4
    float fB8;                          // +0xB8
    float fBC;                          // +0xBC
    float fC0;                          // +0xC0
    float fC4;                          // +0xC4
    float fC8;                          // +0xC8
    float fCC;                          // +0xCC
    float fD0;                          // +0xD0
    float fD4;                          // +0xD4
    float fD8;                          // +0xD8
    float fDC;                          // +0xDC
    float fE0;                          // +0xE0
    float fE4;                          // +0xE4
    float fE8;                          // +0xE8
    float fEC;                          // +0xEC
    float fF0;                          // +0xF0
    float fF4;                          // +0xF4
    float fF8;                          // +0xF8
    float fFC;                          // +0xFC
    float f100;                         // +0x100
    float f104;                         // +0x104
    float f108;                         // +0x108
    float f10C;                         // +0x10C
    float f110;                         // +0x110
    float f114;                         // +0x114
    float f118;                         // +0x118
    float f11C;                         // +0x11C
    float f120;                         // +0x120
    float f124;                         // +0x124
    float f128;                         // +0x128
    float f12C;                         // +0x12C
    float f130;                         // +0x130
    uint8_t b194;                       // +0x194
    float f198;                         // +0x198
    float f19C;                         // +0x19C
    float f1A0;                         // +0x1A0
    float f1A4;                         // +0x1A4
};

class clGameDemoTask_C19 {
public:
    void InitMembers();                 // 0x004BE0A0

    // ---- fields written by InitMembers (0x004BE0A0) ----------------------
    uint32_t i04;                       // +0x04
    uint16_t i08;                       // +0x08
    float f0C;                          // +0x0C
    float f10;                          // +0x10
    float f14;                          // +0x14
    float f18;                          // +0x18
    float f1C;                          // +0x1C
    float f20;                          // +0x20
    float f24;                          // +0x24
    float f28;                          // +0x28
    float f2C;                          // +0x2C
    float f30;                          // +0x30
    float f34;                          // +0x34
    float f38;                          // +0x38
    float f3C;                          // +0x3C
    float f40;                          // +0x40
    float f44;                          // +0x44
    float f48;                          // +0x48
    float f4C;                          // +0x4C
    float f50;                          // +0x50
    float f54;                          // +0x54
    float f58;                          // +0x58
    float f5C;                          // +0x5C
    float f60;                          // +0x60
    float f64;                          // +0x64
    uint32_t i68;                       // +0x68
    uint32_t i6C;                       // +0x6C
    uint8_t b70;                        // +0x70
    C19Sub74 sub74;                     // +0x74
    uint8_t b21C;                       // +0x21C
    uint32_t i220;                      // +0x220
    uint32_t i224;                      // +0x224
    uint32_t i228;                      // +0x228
    uint32_t i22C;                      // +0x22C
    uint32_t i238;                      // +0x238
    uint8_t b23C;                       // +0x23C
};

} // namespace mkdx
