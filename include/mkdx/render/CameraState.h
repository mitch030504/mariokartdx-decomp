#pragma once
// Camera / effect state (B12-render continuation 3).
#include <stdint.h>
namespace render {
// The 0x1A8-byte state block copied by CopyCameraEffectState (0x00405160).
// The four 16-dword blocks are the matrix-like parts; the tail is scalar.
struct CameraEffectState {
    uint32_t head[9];  // +0x00 .. +0x20
    float    f24;      // +0x24
    float    f28;      // +0x28
    float    f2C;      // +0x2C
    float    f30;      // +0x30
    uint32_t block34[16]; // +0x34
    uint32_t block74[16]; // +0x74
    uint32_t blockB4[16]; // +0xB4
    uint32_t blockF4[16]; // +0xF4
    uint32_t tail134[24]; // +0x134 .. +0x190
    uint8_t  byte194;  // +0x194
    float    f198;     // +0x198
    float    f19C;     // +0x19C
    float    f1A0;     // +0x1A0
    float    f1A4;     // +0x1A4
};
}
