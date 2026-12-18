// network_chunk4n - B17-net continuation slice 4c3.
// 0x0067 draw-object transform updates.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
#include <cstring>
namespace mkdx {
    namespace net {
extern uint32_t helper_clMakeCarBase_00838130(float x, float y, float z);  // 00838130
extern void vec3_to_homogeneous(void *out, const float *vector);  // 008379F0
extern void mat4_mul(float *out, const float *lhs, const float *rhs);  // 004188E0
extern void sprite_release_batch(uint32_t object, const float *matrix);  // 00847EB0
extern void mat4_mul_vec4(float *out, const float *matrix, const float *vector);  // 005E3EB0
extern float thunk_cisin_008F1BFA(float value);  // 008F1BFA
extern float thunk_cicos_008F1C00(float value);  // 008F1C00
namespace {

// x87 0067773B..006777FE, LIKELY: the current extent is clipped to the sum
// with the delta and floored at 1.0. The x87 stack rotates after each pop, so
// the exact operand pairing is not re-derived.
float blendExtent(float current, float delta)
{
    float value = current;
    const float sum = delta + current;
    if (sum != 0.0f && value > sum)
        value = sum;
    if (value < 1.0f)
        value = 1.0f;
    return value;
}

}  // namespace
// @lift 00677690
// @this ebx
// @class NetDrawObj
// @branches 25
// @indirect 9
// @delegated 0x19
// @delegatedGlobals 0x00A57ABC
// @extra 0x0, 0x14, 0x18, 0x28, 0x2C, 0x30
//
// Draw-object transform update (ret 8): [ebp+8] object, [ebp+0xC] blend
// float, second object in ECX (ESI). When +0x8 is clear it walks
// +0x0 -> +0x0 -> vtable slot 7 and then resets the node's +0x0/+0x4
// children through their +0x28 slot with 0.0. When +0x8 is set it blends
// +0x14 with +0x18, notifies +0x0, builds the 4x4 block at [ebp-0x48],
// transforms +0x28/+0x2C/+0x30, multiplies through mat4_mul and hands the
// result to +0x1C via vec3_to_homogeneous and sprite_release_batch.
// The nine indirect calls are the vtable slots.
uint32_t updateDrawObject_00677690(NetDrawObj *self, NetDrawContext *context, float blend)
{
    (void)blend;    // [ebp+0xC], pushed for the matrix-path notifications
    const auto callSlot = [](void *object, int slot, float value) {
        void **const vtable = *reinterpret_cast<void ***>(object);
        typedef void (*SlotFn)(void *, float);
        reinterpret_cast<SlotFn>(vtable[slot])(object, value);
    };

    self->field_09 = 0;

    if (self->field_08 == 0) {
        NetDrawInner *const inner = reinterpret_cast<NetDrawInner *>(uintptr_t(self->field_00));
        if (inner == nullptr)
            return 0;
        NetDrawNode *const node = reinterpret_cast<NetDrawNode *>(uintptr_t(inner->field_00));
        if (node == nullptr)
            return 0;
        typedef uint32_t (*SlotFn)(void *);
        if (reinterpret_cast<SlotFn>(node->vtable_00[7])(node) != 0)
            return 0;
        if (node->field_19 != 0 && node->field_08 != 0)
            callSlot(reinterpret_cast<void *>(uintptr_t(node->field_08)), 4, 0.0f);
        if (node->vtable_00 != nullptr)
            callSlot(reinterpret_cast<void *>(node->vtable_00), 0xA, 0.0f);
        if (node->field_04 != 0)
            callSlot(reinterpret_cast<void *>(uintptr_t(node->field_04)), 0xA, 0.0f);
        return 0;
    }

    // +0x8 set: blend and rebuild.
    const float extent = blendExtent(self->field_14, self->field_18);
    self->field_14 = extent;
    if (extent > 1.0f)
        self->field_18 = extent;

    NetDrawNode *const node = reinterpret_cast<NetDrawNode *>(uintptr_t(self->field_00));
    void *const first = reinterpret_cast<void *>(node->vtable_00);
    typedef uint32_t (*SlotValueFn)(void *);
    const uint32_t matrixSource = reinterpret_cast<SlotValueFn>(
        (*reinterpret_cast<void ***>(first))[0xD0 / 4])(first);
    if (node->vtable_00 != nullptr) {
        *reinterpret_cast<float *>(uintptr_t(node->vtable_00) + 0x148) = self->field_14;
    }

    if (self->field_10 == 0) {
        if (context != nullptr && context->field_00 != 0) {
            typedef void (*ChildFn)(void *, uint32_t);
            void *const child = reinterpret_cast<void *>(uintptr_t(context->field_00));
            reinterpret_cast<ChildFn>((*reinterpret_cast<void ***>(child))[0x6C / 4])(
                child, self->field_0C);
        }
        float local[16];
        std::memcpy(local, reinterpret_cast<const void *>(uintptr_t(matrixSource)),
                    sizeof(local));
        const uint32_t transformed = helper_clMakeCarBase_00838130(
            self->field_28, self->field_2C, self->field_30);
        float product[16];
        mat4_mul(product, local, reinterpret_cast<const float *>(uintptr_t(transformed)));
        std::memcpy(local, product, sizeof(local));
        vec3_to_homogeneous(reinterpret_cast<uint8_t *>(self) + 0x1C, local);
        sprite_release_batch(self->field_00, local);
    }
    return 0;
}
// @lift 00682A10
// @this edi
// @class NetBillboardOwner
// @branches 9
// @indirect 4
// @delegatedGlobals 0x00A57ABC
//
// Billboard matrix update, six passes (i = 0,4,..0x14). Each pass reads the
// index from g_billboardIndex[i/4], skips when [self+0x36C+i-0x204] is
// negative, takes the float at self + (index*3+0x4E)*4, computes its sine and
// cosine (0x008F1BFA/0x008F1C00), builds a 4x4 block at [esp+0x18], and feeds
// it to the object at self+0x108 through vtable slot 0x80 twice, with
// mat4_mul / vec3_to_homogeneous / mat4_mul_vec4 in between.
// The four indirect calls are the two vtable slots per live pass.
void updateBillboardMatrices_00682A10(NetBillboardOwner *self)
{
    uint8_t *const base = reinterpret_cast<uint8_t *>(self);
    const auto notify = [](uint32_t source, const float *matrix, uint32_t value) {
        void *const object = reinterpret_cast<void *>(uintptr_t(source));
        void *const inner =
            reinterpret_cast<void *>(uintptr_t(*reinterpret_cast<uint32_t *>(object)));
        void **const vtable = *reinterpret_cast<void ***>(inner);
        typedef void (*NotifyFn)(void *, const float *, uint32_t);
        reinterpret_cast<NotifyFn>(vtable[0x80 / 4])(inner, matrix, value);
    };

    for (uint32_t i = 0; i < 0x18; i += 4) {
        uint8_t *const slot = base + 0x36C + i;
        if (*reinterpret_cast<int32_t *>(slot - 0x204) < 0)
            continue;

        const uint32_t index = g_billboardIndex[i / 4];
        float *const entry = reinterpret_cast<float *>(base + ((index + 6) << 6));
        const float angle = *reinterpret_cast<float *>(base + (index * 3 + 0x4E) * 4);
        const float sine = thunk_cisin_008F1BFA(angle);
        const float cosine = thunk_cicos_008F1C00(angle);

        // Stores from the lift, grouped by value (offsets are ESP-relative and
        // shift with the interleaved pushes; slot mapping LIKELY):
        //   0.0 -> the ten zero slots, 1.0 -> [esp+0x1C]/[esp+0x58],
        //   sin -> [esp+0x34], -sin -> [esp+0x40], cos -> [esp+0x30]/[esp+0x44].
        float matrix[16] = {};
        matrix[0] = 1.0f;
        matrix[5] = 1.0f;
        matrix[6] = cosine;
        matrix[7] = sine;
        matrix[10] = -sine;
        matrix[11] = cosine;
        matrix[15] = 1.0f;

        mat4_mul(matrix, entry, matrix);
        if (self->field_108 != 0)
            notify(self->field_108, matrix, *reinterpret_cast<uint32_t *>(slot - 0x204));

        vec3_to_homogeneous(matrix, entry);
        if (self->field_108 != 0)
            notify(self->field_108, matrix, *reinterpret_cast<uint32_t *>(slot));

        vec3_to_homogeneous(matrix, entry);
        mat4_mul_vec4(reinterpret_cast<float *>(base + 0x314), matrix, entry);
        if (self->field_108 != 0)
            notify(self->field_108, matrix, *reinterpret_cast<uint32_t *>(slot + 0x18));
        if (*reinterpret_cast<int32_t *>(slot + 0x30) >= 0 && self->field_108 != 0) {
            void *const object = reinterpret_cast<void *>(uintptr_t(self->field_108));
            void *const inner = reinterpret_cast<void *>(
                uintptr_t(*reinterpret_cast<uint32_t *>(object)));
            void **const vtable = *reinterpret_cast<void ***>(inner);
            typedef void (*NotifyFn)(void *, const float *, uint32_t);
            reinterpret_cast<NotifyFn>(vtable[0x80 / 4])(
                inner, entry, *reinterpret_cast<uint32_t *>(slot + 0x30));
        }
    }
}
    }
}
