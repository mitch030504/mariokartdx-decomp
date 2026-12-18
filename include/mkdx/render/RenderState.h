#pragma once
// Render-state cache and locale facet lookup (B12-render continuation).
#include <stdint.h>
namespace mkdx {
// D3D10 device singleton (same address the d3d10 group clears on device loss).
extern void* g_d3d10Device; // 0x00EABAA8
}
namespace render {
// The object re-applying its cached pipeline state (0x00847640). The three
// "current" handles are pushed into the device and then recorded as cached.
struct RenderStateCache {
    uint8_t  pad00[0x44];  // +0x00
    uint8_t  byte44;      // +0x44 mode passed to device vtable +0x68
    uint8_t  pad45[0x57];  // +0x45
    void*    cachedRS;    // +0x9C
    void*    cachedDS;    // +0xA0
    void*    cachedBlend; // +0xA4
    void*    rs;          // +0xA8
    void*    ds;          // +0xAC
    void*    blend;       // +0xB0
};
// Facet id slot written by LookupFacetRecord (0x00898750).
struct FacetId {
    void*    value;  // +0x00
    void*    field4; // +0x04
    void*    field8; // +0x08
};
// The first argument of LookupFacetRecord: an owner whose +0 is a pointer to a
// pointer to the facet record and whose +8 is a byte base.
struct LocaleFacetOwner {
    void*    impl;   // +0x00
    uint32_t pad04;  // +0x04
    void*    base8;  // +0x08
};
}
