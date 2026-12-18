#pragma once
// Render-graph pass helpers (B12-render continuation, render group).
#include <stdint.h>
namespace render {
// The active camera reached through [0xEC29C8]. Only the two dimensions the
// ortho pass reads are established.
struct Camera {
    uint8_t  pad00[0x28]; // +0x00
    int32_t  viewW;      // +0x28 LIKELY width in pixels
    int32_t  viewH;      // +0x2C LIKELY height in pixels
    uint8_t  pad30[0xB]; // +0x30
    uint8_t  byte3B;     // +0x3B nonzero: render graph applies its frame-time gate
};
// The object at [0xEAF4B0], passed to clAppCameraManager__update (0x008324F0)
// by the ortho pass and to the sprite players by 0x00847DC0/0x00847E10.
// cont-backend named the same address g_spriteState; the symbol map calls it
// g_pRenderState. Role not established - kept as the shared render state.
// +0x194 is the ortho-mode flag, +0x198..+0x1A4 the projection terms; the
// signs are the left/right and top/bottom pairs.
struct RenderStateB0 {
    float    float30;    // +0x30 LIKELY camera height/parameter saved around the pass
    uint8_t  pad34[0x160]; // +0x34
    uint8_t  orthoMode;   // +0x194
    uint8_t  pad195[3];    // +0x195
    float    projNegX;    // +0x198
    float    projX;       // +0x19C
    float    projY;       // +0x1A0
    float    projNegY;    // +0x1A4
    uint8_t  pad1A8[0x30]; // +0x1A8
    float    float1D8;    // +0x1D8 LIKELY mirrored with +0x30
    uint8_t  pad1DC[0x9EC]; // +0x1DC
    float    floatBC8;    // +0xBC8 LIKELY mirrored with +0x30
    uint8_t  padBCC[0x320]; // +0xBCC
    int32_t  indexEEC;    // +0xEEC LIKELY camera slot index
};
// A 4-float angle vector wrapped by WrapVec4Angles (0x004DCA30).
struct AngleVec4 {
    float x; // +0x00
    float y; // +0x04
    float z; // +0x08
    float w; // +0x0C
};
extern Camera*       g_activeCamera; // 0x00EC29C8
extern RenderStateB0* g_spriteState;  // 0x00EAF4B0 (also passed to 0x8324F0)
extern void*         g_taskManager;  // 0x00EAF4B4 (draw-batch list base)
extern const double   g_orthoScaleA;   // 0x00A17740
extern const double   g_orthoScaleB;   // 0x00A177D8
}
