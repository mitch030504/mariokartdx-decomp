// ---------------------------------------------------------------------------
// SpriteAnimeParameterTransform.h - 2D transform parameter block.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Layout from the type corpus (SpriteAnimeParameterTransform, vtable
// 0x00A148A4, 19 slots, 0x44 bytes, base SpriteAnimeParameter). The ctor
// initialises identity values; slot 2 builds the 2x2 matrix plus translation.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx::shape {

struct SpriteAnimeParameterTransform {
    uint8_t reserved_00[0x4]; // +0x00 vptr of the base
    float scale_x;           // +0x04 m00, init 1.0
    float rotation;          // +0x08 angle, init 0.0
    float matrix_m10;        // +0x0C raw matrix element, init 0.0
    float scale_y;           // +0x10 m11, init 1.0
    float translate_x;       // +0x14 init 0.0
    float translate_y;       // +0x18 init 0.0
    uint32_t color_r;        // +0x1C init 0x100 (8.8 fixed 1.0)
    uint32_t color_g;        // +0x20 init 0x100
    uint32_t color_b;        // +0x24 init 0x100
    uint32_t color_a;        // +0x28 init 0x100
    uint32_t param_2c;       // +0x2C init 0
    uint32_t param_30;       // +0x30 init 0
    uint32_t param_34;       // +0x34 init 0
    uint32_t param_38;       // +0x38 init 0
    uint8_t flag_3c;         // +0x3C low byte of the 16-bit 0x101 store
    uint8_t flag_3d;         // +0x3D high byte; selects raw vs rotate/scale
    uint8_t reserved_3E[0x2]; // +0x3E..0x40
    uint32_t param_40;       // +0x40 init 1

    // 0x0088BC70: initialiser (this in EAX, no prologue).
    void init();
    // 0x0088BCC0: returns flag_3c.
    uint32_t flag3C();
    // 0x0088BCD0: builds the 2x2 matrix and translation into six out-pointers.
    void buildMatrix(float *m00, float *m01, float *m10, float *m11,
                     float *tx, float *ty);
    // 0x0088BDD0: returns scale_x as a float.
    float scaleX();
    uint32_t colorR();       // 0x0088BDE0
    uint32_t colorG();       // 0x0088BDF0
    uint32_t colorB();       // 0x0088BE00
    uint32_t colorA();       // 0x0088BE10
    uint32_t param2C();      // 0x0088BE20
    uint32_t param30();      // 0x0088BE30
    uint32_t param38();      // 0x0088BE40
    uint32_t param40();      // 0x0088BE50
    uint32_t param34();      // 0x0089DA00
};

// Angle conversion constants used by buildMatrix.
extern const double g_degreesToRadiansScale;  // 0x00A17AB8
extern const double g_degreesPerTurn;         // 0x00A17AC0

} // namespace mkdx::shape
