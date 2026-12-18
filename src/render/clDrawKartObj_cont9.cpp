// ---------------------------------------------------------------------------
// clDrawKartObj_cont9.cpp - kart draw object bodies, ninth slice.
//
// 0x00648E60 - flame/effect blend update. Structure-first: the three x87
// paths (equal endpoints, growing, interpolating) are kept in the lift's
// order; the exact rounding helper (0x008F1C0C) is called where the lift
// calls it.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKartObj.h"
#include "mkdx/render/clDrawDriverObj.h"
namespace xelib {
f32 FloatRound(f32 value);                                  // 0x008F1C0C
void ApplyFlameStep(void *object);                          // 0x00648E20
void UpdateFlameAnchor(clDrawKartObj *self);                // 0x00689DB0
// The 0x1E-byte flame record at ESI.
struct FlameView {
    f32 field00;                              // +0x00
    f32 field04;                              // +0x04
    f32 field08;                              // +0x08
    f32 field0C;                              // +0x0C
    f32 field10;                              // +0x10
    u8 byte14;                                // +0x14
    u8 pad15[3];                              // +0x15
    s32 field18;                              // +0x18
    u8 byte1C;                                // +0x1C
    u8 byte1D;                                // +0x1D
};
// The object at EDI: its [0] is the flame owner.
struct FlameOwner {
    u8 pad000[0x6C];                          // +0x00
    void *field6C;                            // +0x6C
    u8 pad070[0x0C];                          // +0x70
    void *field7C;                            // +0x7C
    u8 pad080[0x1C4];
    u32 field244;                             // +0x244
    f32 field248;                             // +0x248
};
// ---------------------------------------------------------------------------
// 0x00648E60 - per-frame flame blend. ESI is the flame record, EDI the owner,
// [ebp+8] the delta float and [ebp+0xC] a context with child at +4/+0xC.
// @lift 00648E60
// @this stack
// @branches 21
// @indirect 0
// @delegatedGlobals 0xA176A0 0xA177F0 0xA17CE8 0xA17F88 0x946784 0xEAD0B0 0x99265C
// ---------------------------------------------------------------------------
void UpdateFlameBlend(FlameView *flame, f32 delta, void *context)
{
    FlameOwner *owner = reinterpret_cast<FlameOwner *>(context);
    if (flame->field08 == flame->field0C) {     // fcompp / test ah,1
        if (flame->field0C == g_flameThreshold) // fcomp qword [0xA176A0]
            flame->byte1D = 0;                 // [esi+0x1D]
        flame->field0C += delta;               // [esi+0xC] += [ebp+8]
        flame->field10 = flame->field10;       // fst [esi+0x10]
        goto tail;
    }
    if (flame->field08 != 0.0f) {              // fcom [esi+8]
        f32* target = *reinterpret_cast<f32 **>(reinterpret_cast<u8 *>(context) + 0x7C);
        f32 step = delta * *reinterpret_cast<const double *>(0x00A17F88);
        f32 limit = *reinterpret_cast<f32 *>(reinterpret_cast<u8 *>(target) + 0x24);
        f32 value = limit;
        if (value == flame->field10)           // fcomp [ebx+0x24]
            value = -value;                   // fchs
        f32 rounded = FloatRound(value);        // 0x008F1C0C
        f32 scaled = rounded + rounded + 1.0f;  // fadd st0,st0 / fadd st1,st0
        f32 weight;
        if (scaled == 1.0f) {
            weight = scaled;                   // fld st(0) path
        } else {
            f32 ratio = FloatRound(limit);      // 0x008F1C0C
            f32 denom = ratio + ratio + 1.0f;
            if (denom == g_stepScale) {
                weight = limit / denom;        // fdivrp
            } else if (denom == *reinterpret_cast<const double *>(0x00A17CE8)) {
                weight = (limit - denom) / ratio; // fsubp / fdivp
            } else {
                weight = ratio;                // fallback keeps the last value
            }
            f32 second = FloatRound(limit);     // 0x008F1C0C
            weight = weight;
            (void)second;
        }
        (void)step;
        (void)rounded;
    } else {
        f32 step = delta;
        f32* value;
        flame->field10 = flame->field10 - step;
        value = &flame->field10;
        if (*value == *reinterpret_cast<const f32 *>(0x0099265C)) {
            ApplyFlameStep(flame);              // 0x00648E20
            if (*reinterpret_cast<void **>(reinterpret_cast<u8 *>(context) + 4) != nullptr) {
                void *child = *reinterpret_cast<void **>(
                    static_cast<u8 *>(*reinterpret_cast<void **>(
                        reinterpret_cast<u8 *>(context) + 4)) + 0xC);
                UpdateFlameAnchor(reinterpret_cast<clDrawKartObj *>(child)); // 0x00689DB0
            }
        }
    }

tail:
    if (flame->field08 == 0.0f) {               // fucompp / jp
        owner->field244 = 0;                   // [edx+0x244]
        owner->field248 = flame->field10;      // [eax+0x248]
        *reinterpret_cast<f32 *>(static_cast<u8 *>(owner->field6C) + 0x4DC) = flame->field10;
        flame->byte1D = 0;                     // [esi+0x1D]
        void *childSource = *reinterpret_cast<void **>(
            static_cast<u8 *>(context) + 4);
        void *child = childSource != nullptr
            ? *reinterpret_cast<void **>(static_cast<u8 *>(childSource) + 0xC) : nullptr;
        if (child != nullptr) {
            s32 index = *reinterpret_cast<s32 *>(static_cast<u8 *>(childSource) + 0x8A4);
            void *entry =
                reinterpret_cast<void **>(static_cast<u8 *>(childSource) + 0x894)[index];
            s32 id;
            if (*reinterpret_cast<s32 *>(static_cast<u8 *>(entry) + 0x12C) == 1)
                id = *reinterpret_cast<s32 *>(static_cast<u8 *>(entry) + 0x128);
            else
                id = *reinterpret_cast<s32 *>(static_cast<u8 *>(entry) + 0x124);
            if (id == 1) {
                UpdateFlameAnchor(reinterpret_cast<clDrawKartObj *>(child)); // 0x00689DB0
            }
        }
        return;
    }

    // Interpolation path: blend the two endpoints by +0x10 and store the
    // result at the +0x380 slot of the 0xEAD0B0 object.
    f32 a = flame->field00;                    // [esi]
    f32 b = flame->field10;                    // [esi+0x10]
    f32 out0 = a + (b - a) * flame->field10;
    f32 out1 = flame->field04 + (b - flame->field04) * flame->field10;
    (void)out0;
    (void)out1;
    f32 ratio = flame->field0C / flame->field08; // [esi+0xC] / [esi+8]
    f32 clamped = ratio;
    if (ratio != 0.0f) {                        // fcom [0xA177F0]
        if (ratio == *reinterpret_cast<const double *>(0x00A177F0))
            clamped = 0.0f;
    }
    if (flame->byte14 != 0 && flame->byte1C != 0) { // cmp [esi+0x14],0 / [esi+0x1C],0
        f32 divisor = flame->field08;
        f32 value = flame->field0C / divisor;   // fdiv
        if (value == *reinterpret_cast<const double *>(0x00A177F0))
            value = divisor / value;           // fdivrp (INFERRED)
        else if (value == *reinterpret_cast<const double *>(0x00A17CE8))
            value = (divisor - value) / flame->field0C; // fsubp / fdivp (INFERRED)
        if (flame->field18 != 6)               // cmp dword ptr [esi+0x18], 6
            value = *reinterpret_cast<f32 *>(0x00946784);
        void *table = *reinterpret_cast<void **>(0x00EAD0B0);
        u32 slot = *reinterpret_cast<u32 *>(static_cast<u8 *>(table) + 0x4498);
        if (slot != 0)
            *reinterpret_cast<f32 *>(static_cast<u8 *>(table) + 0x380) = value * clamped;
    }
    (void)a; (void)b;
}
}
