// clShadowCube.cpp - fx batch B14-fx continuation (cont-particles), group `clShadowCube`.
// Reconstructed from the lifted bodies (lift/<VA>.c) following
// docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/clShadowCube.h"
#include "mkdx/fx/guest/clShadowCube.h"
#include "mkdx/crt_compat.h"
namespace mkdx::fx {
using namespace guest;
// 0068FF20 - publish the scene root's shadow parameters into the shadow
// globals. The catalog name (`clShadowCube__dtor_delete`) does not describe
// this body: nothing is destroyed and no object is touched.
// @lift 0068FF20
// @this none   (no object argument is used)
// @branches 0
// @indirect 0
void clShadowCube__publish_params()
{
    const uint8_t *root = reinterpret_cast<const uint8_t *>(g_PSCENEROOT);  // [0xEAD0B0]
    g_shadowParamX = *reinterpret_cast<const float *>(root + 0x5F00);       // [0xEAFD74]
    g_shadowParamY = *reinterpret_cast<const float *>(root + 0x5F04);       // [0xEAFD78]
    g_shadowParamZ = *reinterpret_cast<const float *>(root + 0x5F08);       // [0xEAFD7C]
    g_shadowParamW = *reinterpret_cast<const float *>(root + 0x5EFC);       // [0xEAFD70]
}
// ---------------------------------------------------------------------------
// 0068FF90 clShadowCube__dtor_009D7184   [summarized]
// difficulty medium; lifted body 75 lines; this=eax; 1 field
// offsets; 1 branches; 0 indirect dispatches.
// direct calls: (none)
// guest globals: A8F5F0,EAD0B0,EAFD18,EAFD1C,EAFD20,EAFD24,EAFD70,EAFD74,EAFD78,EAFD7C
// Lifted body: lift/0068FF90.c   facts: notes/facts/0068FF90.md
// ---------------------------------------------------------------------------
// 007BD0A0 - publish one 0x2C-byte shadow corner row into the scene root's
// shadow parameter block. The row is selected by index_3D8 out of the rows
// owned by the object itself.
// @lift 007BD0A0
// @this eax
// @class ShadowCornerSource
// @branches 2
// @indirect 0
// @delegated 0x04,0x08,0x0C (row fields: eax is reassigned to row+0x1C before these reads)
void ShadowCornerSource__publish(ShadowCornerSource *self)
{
    if (g_PSCENEROOT == 0)                       // [0xEAD0B0]
        return;
    if (self->active_3D4 == 0)                   // +0x3D4
        return;

    const uint8_t *row = reinterpret_cast<const uint8_t *>(self) + self->index_3D8 * 0x2C;  // +0x3D8
    uint8_t *root = reinterpret_cast<uint8_t *>(g_PSCENEROOT);
    *reinterpret_cast<float *>(root + 0x5F58) = *reinterpret_cast<const float *>(row + 0x00);
    *reinterpret_cast<float *>(root + 0x5F5C) = *reinterpret_cast<const float *>(row + 0x04);
    *reinterpret_cast<float *>(root + 0x5F60) = *reinterpret_cast<const float *>(row + 0x08);
    *reinterpret_cast<float *>(root + 0x5F64) = *reinterpret_cast<const float *>(row + 0x0C);
    *reinterpret_cast<float *>(root + 0x5F68) = *reinterpret_cast<const float *>(row + 0x10);
    *reinterpret_cast<float *>(root + 0x5F6C) = *reinterpret_cast<const float *>(row + 0x14);
    *reinterpret_cast<float *>(root + 0x5EFC) = *reinterpret_cast<const float *>(row + 0x18);
    *reinterpret_cast<uint32_t *>(root + 0x5F00) = *reinterpret_cast<const uint32_t *>(row + 0x1C);
    *reinterpret_cast<uint32_t *>(root + 0x5F04) = *reinterpret_cast<const uint32_t *>(row + 0x20);
    *reinterpret_cast<uint32_t *>(root + 0x5F08) = *reinterpret_cast<const uint32_t *>(row + 0x24);
    *reinterpret_cast<uint32_t *>(root + 0x5F0C) = *reinterpret_cast<const uint32_t *>(row + 0x28);
}
// 0068FF90 - apply a blend factor to the shadow cube's corner row and publish
// the result into the shadow parameter globals and the scene root.
// The catalog name (`clShadowCube__dtor`) does not describe the body: nothing
// is destroyed. When the cube's id (+0x4) differs from the cached id
// [0xA8F5F0], the previous parameter block is re-seeded from the live one
// (0x15 dwords 0xEAFD70 -> 0xEAFD18). Then for a = argument and b = 1 - a:
//   X = row[1]*a + prev[1]*b  (0xEAFD74)
//   Y = row[2]*a + prev[2]*b  (0xEAFD78)
//   Z = row[3]*a + prev[3]*b  (0xEAFD7C)
//   W = row[0]*a + prev[0]*b  (0xEAFD70)
// and the scene root receives X/Y/Z at +0x5F00/+0x5F04/+0x5F08, 1.0 at
// +0x5F0C and W at +0x5EFC. `this` in ECX (moved to EAX); one stack float; ret 4.
// @lift 0068FF90
// @this eax
// @class clShadowCube
// @branches 1
// @indirect 0
void clShadowCube__apply(clShadowCube *self, float blend)
{
    if (g_A8F5F0 != self->id) {  // [0xA8F5F0], +0x4
        memcpy(reinterpret_cast<void *>(&g_EAFD18),
               reinterpret_cast<void *>(&g_shadowParamW),
               0x15 * sizeof(uint32_t));
        g_A8F5F0 = self->id;  // +0x4
    }

    const float a = blend;          // [ebp+8]
    const float b = 1.0f - a;       // fsubrp: 1 - a

    const float *row = self->corner_data.row;  // +0xC
    auto store = [](uintptr_t &slot, float value) {
        *reinterpret_cast<float *>(&slot) = value;
    };
    store(g_shadowParamX,
          row[1] * a + *reinterpret_cast<float *>(&g_EAFD1C) * b);  // [0xEAFD74]
    store(g_shadowParamY,
          row[2] * a + *reinterpret_cast<float *>(&g_EAFD20) * b);  // [0xEAFD78]
    store(g_shadowParamZ,
          row[3] * a + *reinterpret_cast<float *>(&g_EAFD24) * b);  // [0xEAFD7C]
    store(g_shadowParamW,
          row[0] * a + *reinterpret_cast<float *>(&g_EAFD18) * b);  // [0xEAFD70]

    uint8_t *root = reinterpret_cast<uint8_t *>(g_PSCENEROOT);  // [0xEAD0B0]
    *reinterpret_cast<float *>(root + 0x5F00) = *reinterpret_cast<float *>(&g_shadowParamX);
    *reinterpret_cast<float *>(root + 0x5F04) = *reinterpret_cast<float *>(&g_shadowParamY);
    *reinterpret_cast<float *>(root + 0x5F08) = *reinterpret_cast<float *>(&g_shadowParamZ);
    *reinterpret_cast<float *>(root + 0x5F0C) = 1.0f;
    *reinterpret_cast<float *>(root + 0x5EFC) = *reinterpret_cast<float *>(&g_shadowParamW);
}
}
#include <cstring>
