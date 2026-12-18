// ---------------------------------------------------------------------------
// math_rest2_b.cpp - B01-math continuation (cont-rest2), part B
//
// 0x00425B90 - water/effect render pass. Block level: every virtual dispatch
// in the lift is reproduced in order with its object (a renderer field), its
// vtable byte offset and the operand it is handed; the exact x87 stack
// choreography that assembles the vec4 rows is not re-derived, so the rows are
// built from the same source fields in the same store order and marked.
// ---------------------------------------------------------------------------
#include "mkdx/math/math_rest2_b.h"
namespace mkdx {
namespace {

float F32(const uint8_t *p) { return *reinterpret_cast<const float *>(p); }
uint32_t U32(const uint8_t *p) { return *reinterpret_cast<const uint32_t *>(p); }

// A vec4 row: three consecutive floats from the source plus w = 1.0f.
void Row4(float *dst, const uint8_t *src, uint32_t off)
{
    dst[0] = F32(src + off);
    dst[1] = F32(src + off + 4);
    dst[2] = F32(src + off + 8);
    dst[3] = 1.0f;
}

// The per-sink forward shared by the six trailing pairs.
void Forward(void *source, void *sink)
{
    if (source == nullptr)
        return;
    VCall(sink, 0x64, *reinterpret_cast<uint32_t *>(
                          static_cast<uint8_t *>(source) + 0x10C));
}

} // namespace
// ===========================================================================
// 0x00425B90 - water/effect render pass
//
// this: ECX on entry, moved to EBX. One stack argument (ret 4) whose +0x10
// holds the payload block. The renderer object supplies a row of pass
// targets (+0x1065C..+0x10708) and six source->sink forward pairs
// (+0x10620..+0x10634 -> +0x1068C, +0x106C8..+0x106DC).
// @lift 00425B90
// @this ebx
// @class EffectWaterRender
// @branches 6
// @indirect 17
// @delegated 0x0   ([ebx] after ebx is reloaded from the sink pointer: the sink's vtable)
// ===========================================================================
void WaterRender00425B90(EffectWaterRender *self, RenderArg *arg)
{
    uint8_t *world = static_cast<uint8_t *>(g_worldSingleton);        // esi, [0xEAF4B8]
    uint8_t *renderer = static_cast<uint8_t *>(g_rendererSingleton);  // edi, [0xEAF4B0]

    // 0x00425BC2: bind the water block to the first pass target.
    VCall(self->target106FC, 0x6C, static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(world + 0x4C4)));

    // 0x00425BD7: three vec4 rows from the world block, each to its target.
    float rowA[4];
    Row4(rowA, world, 0x488);
    VCall(self->target106F0, 0x6C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rowA)));

    float rowB[4];
    Row4(rowB, world, 0x498);
    VCall(self->target106F4, 0x6C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rowB)));

    float rowC[4];
    Row4(rowC, world, 0x4A8);
    VCall(self->target106F8, 0x6C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(rowC)));

    // 0x00425CA8: one float from the world block.
    VCall(self->target10700, 0x64, F32(world + 0x4D8));

    // 0x00425CC0: two products into the viewport block.
    uint8_t *viewport = *reinterpret_cast<uint8_t **>(renderer + 0xEE8);
    uint8_t *payload = static_cast<uint8_t *>(arg->payload10);
    uint32_t item = U32(payload + 0x10);

    float mFirst[16];
    Mat4Mul(mFirst, reinterpret_cast<const float *>(viewport + 0x34),
            reinterpret_cast<const float *>(item));            // 0x004188E0
    float mSecond[16];
    Mat4Mul(mSecond, reinterpret_cast<const float *>(viewport + 0xF4),
            reinterpret_cast<const float *>(item));            // 0x004188E0

    // 0x00425CF3..0x00425D32: the products and the payload go to three targets.
    VCall(self->target1065C, 0x64,
          static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mSecond)));
    VCall(self->target10660, 0x64,
          static_cast<uint32_t>(reinterpret_cast<uintptr_t>(mFirst)));
    VCall(self->target10664, 0x64,
          static_cast<uint32_t>(reinterpret_cast<uintptr_t>(payload)));

    // 0x00425D32: a vec4 from the viewport head {+4, +8, +0, 0.0f}.
    float viewRow[4] = { F32(viewport + 0x4), F32(viewport + 0x8),
                         F32(viewport + 0x0), 0.0f };
    VCall(self->target10708, 0x6C,
          static_cast<uint32_t>(reinterpret_cast<uintptr_t>(viewRow)));

    // 0x00425D75: the 16 dwords of viewport + 0x34.
    uint32_t matrixBlock[16];
    for (int i = 0; i < 16; ++i)
        matrixBlock[i] = U32(viewport + 0x34 + i * 4);
    VCall(self->target10668, 0x64,
          static_cast<uint32_t>(reinterpret_cast<uintptr_t>(matrixBlock)));

    // 0x00425DA2: byte count.
    VCall(self->target10704, 0x84, static_cast<uint32_t>(self->count10710));

    // 0x00425DBB..0x00425E75: six conditional source -> sink forwards.
    Forward(self->source10620, self->sink1068C);
    Forward(self->source10624, self->sink106C8);
    Forward(self->source10628, self->sink106CC);
    Forward(self->source1062C, self->sink106D0);
    Forward(self->source10630, self->sink106D4);
    Forward(self->source10634, self->sink106DC);

    SecurityCheckCookie(g_gsCookie ^ static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(self)));                  // 0x008C68A1
}
}
