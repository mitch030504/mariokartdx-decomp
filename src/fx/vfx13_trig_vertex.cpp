// vfx13_trig_vertex.cpp - B14-fx continuation 13, group `vfx`.
// 005D0750 vfx_trig_vertex_build: builds four vertices per element (position,
// texture coordinates, packed colour bytes) and emits them through the
// per-type callback and the vertex writer.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
#include <cstring>
namespace mkdx::fx {
namespace {

// One 0x160-byte element of the base array (the same element as 004DB0C0):
// a 4x4 object matrix at +0x00, the source row at +0x88, a translation at
// +0x14C and the packed bounds at +0x13C.
struct VfxTrigElement {
    float *object_00;        // +0x00 -> 4x4 matrix
    uint8_t _reserved_04[0x24]; // +0x04..0x28
    float field_28;          // +0x28
    uint8_t _reserved_2C[0x5C]; // +0x2C..0x88
    float vector_88[4];      // +0x88
    uint8_t _reserved_98[0x24]; // +0x98..0xBC
    float weight_BC[4];      // +0xBC
    uint8_t _reserved_CC[0x70]; // +0xCC..0x13C
    float bounds_13C[4];     // +0x13C
    float translation_14C[3]; // +0x14C
};

// The truncating fistp used for the colour bytes: the control word is forced
// to 0xC00 (round toward zero, 64-bit precision) around it.
inline uint8_t pack_byte(float value)
{
    return static_cast<uint8_t>(static_cast<int32_t>(value));
}

} // namespace
// ---------------------------------------------------------------------------
// 005D0750 vfx_trig_vertex_build_005D0750   [reconstructed, x87 detail marked]
// Stack arguments: [ebp+8] output buffer, [ebp+0xC] element base, [ebp+0x10]
// element count, [ebp+0x14] index array, [ebp+0x18] vector source, [ebp+0x1C]
// object source, [ebp+0x20] owner, [ebp+0x24] value. ret 0x20. The incoming
// ECX is not read before being overwritten.
//
// 1. callback count = type table [0x9B3E48][owner+0x2F8]; for each of them the
//    array at [ebp-0x40] receives one of five emitters selected by owner+0x320
//    (first) / owner+0x358 (others) through the jump table at 0x5D1258:
//    0x625D90, 0x5D9E40, 0x5D9ED0, 0x5D9F50, 0x5D9FB0;
// 2. the blend ratio: n = *[ebp+0x1C] - 1; t = 1.0 - n; then compared with
//    g_946774 (see the NOTE on the x87 stack), and [ebp-0x20] = output+0x04 * t;
// 3. the flag at [ebp+0x23] is (count >= 3 && output->field_00 ==
//    double 0xA17740);
// 4. the 0x160-stride element loop: element = base + indices[i]*0x160; the
//    element's object matrix is multiplied with the element's +0x88 row and
//    the +0x14C translation is added; position, colour bytes and texture
//    coordinates are stored in the vertex (and mirrored at
//    vector_18->+0x0C + vertex);
// 5. the per-type emitter callback is called per element;
// 6. the vertex writer (004BFFD0) is called twice;
// 7. returns output->field_04 accumulated by value / output->stride_0C.
// @lift 005D0750
// @branches 33
// @indirect 2
// @delegatedGlobals 0x5D079D 0x5D07A7 0x5D07B1 0x5D07BB 0x5D07C1 0x5D1258 0x5D9E40 0x5D9ED0 0x5D9F50 0x5D9FB0 0x625D90
uint32_t vfx_trig_vertex_build_005D0750(
    uint32_t ecx_in, VfxTrigOutput *output, uint8_t *base, int32_t count,
    uint32_t *indices, uint8_t *vector_18, VtableHolder *object_1C,
    VfxTrigOwner *owner, uint32_t value)
{
    (void)ecx_in;   // dead incoming register

    // ---- 005D075A: per-type callback dispatch --------------------------
    uint32_t callbacks =
        reinterpret_cast<uint32_t *>(&g_9B3E48)[owner->field_2F8]; // +0x2F8
    uintptr_t emitters[5] = {0, 0, 0, 0, 0};                          // [ebp-0x40]
    for (uint32_t i = 0; i < callbacks; ++i) {
        uint32_t slot = i == 0 ? owner->field_320                  // +0x320
                              : owner->field_358;                  // +0x358
        switch (slot) {
        case 0: emitters[i] = 0x625D90; break;
        case 1: emitters[i] = 0x5D9E40; break;
        case 2: emitters[i] = 0x5D9ED0; break;
        case 3: emitters[i] = 0x5D9F50; break;
        case 4: emitters[i] = 0x5D9FB0; break;
        default: break;   // slot > 4 keeps the previous entry
        }
    }

    // ---- 005D07CA: the blend ratio -------------------------------------
    // NOTE: the x87 stack carries (1.0, 0.0) here; the sequence
    // fild / fsubrp / fcomp g_946774 / test ah,1 / fstp / fld1 / fdivr is
    // reproduced at the level of what is stored. The exact operand pairing of
    // the fdivr is the lift's (x87sim) model.
    int32_t n = *reinterpret_cast<int32_t *>(object_1C) - 1;         // [ebp+0x1C]
    float t = 1.0f - static_cast<float>(n);
    float limit = *reinterpret_cast<float *>(&g_946774);            // 0x946774
    float divisor = (t >= limit) ? 1.0f : t;    // test ah,1 (C0) as in the lift
    float scale = divisor;                     // fdivr st(1) against the 1.0 slot
    *reinterpret_cast<float *>(&output) = t;    // [ebp+0x20] is reused as scratch
    float step = static_cast<float>(output->field_04) * scale;       // +0x04
    float acc = 0.0f;                          // [ebp-0x20], the running offset

    uint8_t flag = 0;                                                   // [ebp+0x23]
    if (count >= 3) {                                                   // [ebp+0x10]
        float first = output->field_00;                                // +0x00
        double gate = *reinterpret_cast<double *>(&g_A17740);          // 0xA17740
        flag = (first == static_cast<float>(gate)) ? 1 : 0;
    }

    // ---- 005D0837: element loop --------------------------------------
    // The 0x160-stride element array; the loop runs `count` times.
    int32_t elementIndex = 0;                  // [ebp-0x18]
    int32_t mirrorOffset = 0;                   // [ebp-0x14]
    for (; elementIndex < count; ++elementIndex) {
        uint32_t index = indices[elementIndex];                         // [ebp+0x14]
        VfxTrigElement *element = reinterpret_cast<VfxTrigElement *>(
            base + index * 0x160);                                     // [ebp+0xC]

        // 005D0897: the element's +0x88 4-vector and the matrix at its +0x00.
        float v0 = element->vector_88[0];                               // +0x88
        float v1 = element->vector_88[1];                               // +0x8C
        float v2 = element->vector_88[2];                               // +0x90
        float v3 = element->vector_88[3];                               // +0x94
        float k = v0 * element->field_28;                               // +0x28

        // 005D08A7: the vector at vector_18+0x08..0x10 scaled by k.
        float s0 = *reinterpret_cast<float *>(vector_18 + 0x08) * k;
        float s1 = *reinterpret_cast<float *>(vector_18 + 0x0C) * k;
        float s2 = *reinterpret_cast<float *>(vector_18 + 0x10) * k;

        // 005D08C4: the object matrix times the element vector, plus the
        // +0x14C translation on the first three components.
        const float *m = element->object_00;                            // +0x00
        float out0 = m[0] * v0 + m[4] * v1 + m[8] * v2 + m[12] * v3;
        float out1 = m[1] * v0 + m[5] * v1 + m[9] * v2 + m[13] * v3;
        float out2 = m[2] * v0 + m[6] * v1 + m[10] * v2 + m[14] * v3;
        float out3 = m[3] * v0 + m[7] * v1 + m[11] * v2 + m[15] * v3;
        out0 += element->translation_14C[0];                            // +0x14C
        out1 += element->translation_14C[1];                            // +0x150
        out2 += element->translation_14C[2];                            // +0x154
        (void)out3;   // computed and dropped by the original

        // 005D097C: the vertex at `value + n*0x10` and its mirror image at
        // vector_18->+0x0C + vertex (the two float stores the lift writes).
        VfxTrigVertex *vertex = reinterpret_cast<VfxTrigVertex *>(
            static_cast<uintptr_t>(value) + static_cast<uintptr_t>(mirrorOffset));
        uintptr_t mirror = *reinterpret_cast<uint32_t *>(vector_18 + 0x0C) +
                           reinterpret_cast<uintptr_t>(vertex);
        vertex->position_00[0] = out0 - s0;
        vertex->position_00[1] = out1 - s1;
        vertex->position_00[2] = out2 - s2;
        *reinterpret_cast<float *>(mirror) = s0 + out0;
        *reinterpret_cast<float *>(mirror + 4) = s1 + out1;
        *reinterpret_cast<float *>(mirror + 8) = s2 + out2;

        // 005D09C5: colour bytes. Each is the truncating fistp of
        // (1 - owner->field_74) * element weight + matrix entry *
        // owner->field_74, times the carried x87 factor. The multiplication
        // order is the lift's; the carried factors are the two x87 slots.
        // NOTE: the exact pairing of the carried x87 slots (the 0xA176C8
        // double and the 1.0 pushed at the loop head) is not decidable from
        // the lift; `carried` and `factor` are named placeholders for them.
        float blink = owner->field_74;                                  // +0x74
        float carried = static_cast<float>(
            *reinterpret_cast<double *>(&g_A176C8));               // 0xA176C8
        float factor = 1.0f;
        float *obj = reinterpret_cast<float *>(object_1C->field_38);    // +0x38
        vertex->color_0E = pack_byte(
            ((carried - blink) * element->weight_BC[0] + obj[0] * blink) *
            factor);                                               // +0xBC
        vertex->color_0D = pack_byte(
            ((carried - blink) * element->weight_BC[1] + obj[1] * blink) *
            factor);
        vertex->color_0C = pack_byte(
            ((carried - blink) * element->weight_BC[2] + obj[2] * blink) *
            factor);
        vertex->color_0F = pack_byte(
            ((carried - blink) * element->weight_BC[3] + obj[3] * blink) *
            factor);

        // 005D0BD0: the emitter callback, with the vertex and the 5-argument
        // record in the stack.
        using Emitter = void (*)(uint32_t, uint32_t, uint32_t, uint32_t,
                                 uint32_t, float, uint32_t, uint32_t);
        reinterpret_cast<Emitter>(emitters[0])(
            reinterpret_cast<uint32_t>(&vertex->texU_10), mirrorOffset,
            reinterpret_cast<uint32_t>(&output->stride_0C), 0, 0, acc,
            reinterpret_cast<uint32_t>(vector_18), 0);

        // 005D0BF1: vertex writer #1 (004BFFD0). ECX = &[ebp-0x8C],
        // EAX = &[ebp-0x80]; stack: output->stride_0C, mirrorOffset, vertex,
        // 0, owner, 0.
        guest::vfx_vertex_writer(
            reinterpret_cast<uint32_t>(&output->stride_0C), mirrorOffset,
            reinterpret_cast<uint32_t>(vertex), 0,
            reinterpret_cast<uint32_t>(owner), 0);

        // 005D0C33 / 005D0C41: sin and cos of the carried angle feed the
        // texture coordinates.
        float angle = *reinterpret_cast<float *>(&vertex->texU_10);
        float sn = static_cast<float>(guest::sin_wrapper(angle));   // 00415590
        float cs = static_cast<float>(guest::cos_wrapper(angle));   // 00415570
        vertex->texU_10 = sn;
        vertex->texV_18 = cs;

        mirrorOffset += static_cast<int32_t>(sizeof(VfxTrigVertex));
        acc += step;   // [ebp-0x20] += [ebp-0x38]
    }

    // ---- 005D0DB6: final writer when the flag is set -------------------
    if (flag != 0) {
        guest::vfx_vertex_writer(
            reinterpret_cast<uint32_t>(&output->stride_0C), mirrorOffset,
            reinterpret_cast<uint32_t>(vector_18), 1,
            reinterpret_cast<uint32_t>(owner), 0);
        mirrorOffset = static_cast<int32_t>(guest::vfx_vertex_writer(
            reinterpret_cast<uint32_t>(&output->stride_0C), mirrorOffset,
            reinterpret_cast<uint32_t>(vector_18), 1,
            reinterpret_cast<uint32_t>(owner), 0));
    }

    // 005D0DD9: eax = output->field_04 + mirrorOffset / output->stride_0C.
    output->field_04 += (mirrorOffset - static_cast<int32_t>(value)) /
                        output->stride_0C;
    return static_cast<uint32_t>(mirrorOffset);
}
}
