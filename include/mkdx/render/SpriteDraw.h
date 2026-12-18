#pragma once
// B12-render continuation 7, render group: sprite draw context
// (2-vertex quad drawer 0x008360E0).
#include <stdint.h>
namespace render {
// The two-vertex sprite record at the start of the draw context. Stride 0x28:
// each vertex is a float4 position followed by a float4 colour/UV.
struct SpriteQuadVertices {
    float x0;   // +0x00
    float y0;   // +0x04
    float z0;   // +0x08
    float w0;   // +0x0C
    float c00;  // +0x10
    float c01;  // +0x14
    float c02;  // +0x18
    float c03;  // +0x1C
    float z0b;  // +0x20 LIKELY z of the second position word
    float w0b;  // +0x24 LIKELY w of the second position word
    float x1;   // +0x28
    float y1;   // +0x2C
    float z1;   // +0x30
    float w1;   // +0x34
    float c10;  // +0x38
    float c11;  // +0x3C
    float c12;  // +0x40
    float c13;  // +0x44
    float z1b;  // +0x48 LIKELY z of the second vertex
    float w1b;  // +0x4C LIKELY w of the second vertex
};
// The object this drawer runs on (arrives in ESI): the vertex record followed
// by the D3D10 resources and the sprite list it submits.
struct SpriteDrawContext : SpriteQuadVertices {
    uint8_t pad50[0x4DD4]; // +0x50
    void*   list4E24;   // +0x4E24 sprite list of the 2v drawer (008360E0)
    void*   res4E28;    // +0x4E28 resource handed to device +0x2C
    void*   res4E2C;    // +0x4E2C resource handed to device +0x88 / +0x30
    uint8_t pad4E30[0x20]; // +0x4E30
    void*   list4E50;   // +0x4E50 sprite list of the 2v-b drawer (008366E0)
};
// The object at 0x00EC29C0: only its +0x04/+0x08 dimensions are established
// (g_submitCtx).
struct SubmitDimensions {
    uint8_t pad00[4]; // +0x00
    int32_t width;   // +0x04
    int32_t height;  // +0x08
};
}
