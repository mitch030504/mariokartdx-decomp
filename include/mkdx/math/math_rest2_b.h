// ---------------------------------------------------------------------------
// math_rest2_b.h - B01-math continuation (cont-rest2), part B
//
// The effect/water render member 0x00425B90. It is a method of the large
// renderer object also modelled by the cont-giant slice; this header models
// the fields this function touches (absolute offsets in the comments).
// The catalog name clEffectWaterRendering is a partition label (LIKELY, no
// RTTI recovered from the lift).
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// The renderer/effect manager (this, ECX on entry -> EBX after prologue).
class EffectWaterRender {
public:
    uint8_t pad00[0x10620];
    void *source10620;          // +0x10620  pointer, may be null
    void *source10624;          // +0x10624
    void *source10628;          // +0x10628
    void *source1062C;          // +0x1062C
    void *source10630;          // +0x10630
    void *source10634;          // +0x10634
    uint8_t pad10638[0x24];
    void *target1065C;          // +0x1065C
    void *target10660;          // +0x10660
    void *target10664;          // +0x10664
    void *target10668;          // +0x10668
    uint8_t pad1066C[0x20];
    void *sink1068C;            // +0x1068C
    uint8_t pad10690[0x38];
    void *sink106C8;            // +0x106C8
    void *sink106CC;            // +0x106CC
    void *sink106D0;            // +0x106D0
    void *sink106D4;            // +0x106D4
    uint8_t pad106D8[0x4];
    void *sink106DC;            // +0x106DC
    uint8_t pad106E0[0x10];
    void *target106F0;          // +0x106F0
    void *target106F4;          // +0x106F4
    void *target106F8;          // +0x106F8
    void *target106FC;          // +0x106FC
    void *target10700;          // +0x10700
    void *target10704;          // +0x10704
    void *target10708;          // +0x10708
    uint8_t pad1070C[0x4];
    uint8_t count10710;         // +0x10710
};

// The one stack argument: +0x10 holds a pointer to the payload block.
struct RenderArg {
    uint8_t pad00[0x10];
    void *payload10;            // +0x10
};

// Singletons read by the render pass.
extern void *g_rendererSingleton;   // 0x00EAF4B0
extern void *g_worldSingleton;      // 0x00EAF4B8
extern uint32_t g_gsCookie;         // 0x00A57ABC

void Mat4Mul(float *out, const float *a, const float *b); // 0x004188E0
void SecurityCheckCookie(uint32_t cookie);                // 0x008C68A1

// 0x00425B90 - water/effect render pass (block-level: dispatch order and
// operands preserved, exact x87 stack choreography not reconstructed).
void WaterRender00425B90(EffectWaterRender *self, RenderArg *arg);

// Virtual call through a byte-offset vtable slot.
template <typename... Args>
inline void VCall(void *object, int byteOffset, Args... args)
{
    using Fn = void (*)(void *, Args...);
    Fn fn = reinterpret_cast<Fn>((*static_cast<void ***>(object))[byteOffset / 4]);
    fn(object, args...);
}

} // namespace mkdx
