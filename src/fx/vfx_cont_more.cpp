// vfx_cont_more.cpp - B14-fx continuation, group `vfx`.
// More vfx helpers reconstructed from the lifted bodies (lift/<VA>.c)
// following docs/validation/decomp/2026-12-17/pilot/METHOD.md.
#include "mkdx/fx/vfx_cont.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 004BE390 vec3_normalize_copy   [reconstructed]
// Normalises the 3-vector in ESI in place: len^2 = x^2 + y^2 + z^2; when it is
// zero or NaN nothing is written, otherwise each component is scaled by
// (1 / 00410120(len^2)) * the stack argument. 00410120 receives len^2 on the
// stack and its result is the divisor (fdivrp with 1.0 pushed).
// @lift 004BE390
// @branches 1
// @indirect 0
void vec3_normalize_copy(float *v, float scale)
{
    const float len_sq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (len_sq == 0.0f || len_sq != len_sq)
        return;                                // zero and NaN skip the writes

    const float root = guest::fn_3_component_vector_arithmetic_00410120(len_sq);
    const float inv = 1.0f / root;
    const float s = inv * scale;
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}
// ---------------------------------------------------------------------------
// 004C1970 clVfx__set_scale   [reconstructed]
// Stores the scale at +0x5C and, when it is >= 0 (the jp on the x87 status
// skips negatives and NaN), copies it to the three floats at 0x14 stride
// (+0x0C, +0x20, +0x34). A NaN scale runs the original's assert path: two
// indirect calls through [0x9434CC] and [0x943658] with the literals at
// g_A102E0/g_A10334 and g_9B4198, reproduced here as the generic calls they
// are (the buffer is 0x404 bytes).
// @lift 004C1970
// @this esi
// @class VfxScaleTarget
// @branches 2
// @indirect 2
void clVfx__set_scale(VfxScaleTarget *self, float scale)
{
    if (scale != scale) {                      // unordered -> assert path
        char buffer[0x404];
        using ReportFn = int (*)(char *, uintptr_t, uintptr_t, int);
        reinterpret_cast<ReportFn>(g_9434CC)(buffer, g_A102E0,
                                             static_cast<uintptr_t>(g_9B4198), 0x1BD);
        using ShowFn = void (*)(uintptr_t, char *, uint32_t, uint32_t);
        reinterpret_cast<ShowFn>(g_943658)(g_A10334, buffer, 0x41000, 0);
    }

    self->scale_5C = scale;                    // +0x5C
    if (scale >= 0.0f) {                       // NaN and negatives skip
        self->field_0C = scale;                 // +0x0C
        self->field_20 = scale;                 // +0x20
        self->field_34 = scale;                 // +0x34
    }

    guest::KEEP_security_check_cookie(g_A57ABC);  // 0xA57ABC
}
// ---------------------------------------------------------------------------
// 004D0CA0 Font__helper_004D0CA0   [reconstructed]
// Per-element type dispatcher. For every selector word at table+0x0C
// (2-byte stride, count at +0x98, skipped entirely when +0x8C or +0x98 is
// zero) it computes value = (int16)word + table+0x8C, resolves the element
// through ((void**)*(table+0x94))[1][i], takes the element's first dword as
// an index into the byte lookup table at 0x4D0D55 and switches on that byte
// (jump table 0x4D0D34, 8 entries):
//   0 -> Font__member_004C4CA0 (ECX = value, stack = arg)
//   1 -> vfx_type_update_004C4D60
//   2 -> vfx_type_update_004C4E00
//   3 -> vfx_type_update_004C4EA0
//   4 -> Font__helper_004C4F40 (ECX = value, stack = arg)
//   5 -> vfx_type_update_004C4FE0
//   6 -> vfx_type_update_004C5080
//   7 -> nothing
// @lift 004D0CA0
// @this esi
// @class VfxTypeTable
// @branches 11
// @indirect 0
void Font__helper_004D0CA0(VfxTypeTable *table, void *arg)
{
    if (!table->field_8C || !table->field_98)   // +0x8C, +0x98
        return;

    // Dispatcher tables (code addresses, recorded by the lift as globals):
    // jump table g_4D0D34 (0x4D0D34) with 8 entries, byte lookup table
    // g_4D0D55 (0x4D0D55), case targets g_4D0CEB, g_4D0CF5, g_4D0CFC,
    // g_4D0D03, g_4D0D0A, g_4D0D12, g_4D0D19 and g_4D0D1E.
    const uint16_t *cursor = reinterpret_cast<const uint16_t *>(&table->block_0C);  // +0x0C
    for (uint32_t i = 0; i < table->field_98; ++i) {
        const uint32_t value =
            static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(cursor[i])) +
                                  static_cast<int32_t>(table->field_8C));
        void **array = *reinterpret_cast<void ***>(&table->field_94);   // +0x94
        void **list = reinterpret_cast<void **>(array[1]);
        uint32_t *element = reinterpret_cast<uint32_t *>(list[i]);
        const uintptr_t type_index = *reinterpret_cast<uintptr_t *>(element);
        const uint8_t kind = *reinterpret_cast<const uint8_t *>(type_index + 0x4D0D55);

        switch (kind) {
        case 0:
            guest::Font__member_004C4CA0(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arg)), value);
            break;
        case 1:
            vfx_type_update_004C4D60(reinterpret_cast<VfxTypeUpdate *>(value),
                                     reinterpret_cast<VfxTypeCtx *>(arg));
            break;
        case 2:
            vfx_type_update_004C4E00(reinterpret_cast<VfxTypeUpdate *>(value),
                                     reinterpret_cast<VfxTypeCtx *>(arg));
            break;
        case 3:
            vfx_type_update_004C4EA0(reinterpret_cast<VfxTypeUpdate *>(value),
                                     reinterpret_cast<VfxTypeCtx *>(arg));
            break;
        case 4:
            guest::Font__helper_004C4F40(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arg)), value);
            break;
        case 5:
            vfx_type_update_004C4FE0(reinterpret_cast<VfxTypeUpdate *>(value),
                                     reinterpret_cast<VfxTypeCtx *>(arg));
            break;
        case 6:
            vfx_type_update_004C5080(reinterpret_cast<VfxTypeUpdate *>(value),
                                     reinterpret_cast<VfxTypeCtx *>(arg));
            break;
        default:
            break;                             // case 7: no call
        }
    }
}
// ---------------------------------------------------------------------------
// 004D38E0 vec3_pair_range_test_004D38E0   [reconstructed]
// Compares a pair of 3-vectors against a center vector: d = b - a must differ
// from center on every axis, and s = b + a must be greater than center (or
// NaN - the jnp keeps the unordered case on the continue path, preserved
// here) on every axis. Returns true only when both hold.
// @lift 004D38E0
// @this esi
// @class Vec3Fields
// @branches 6
// @indirect 0
bool vec3_pair_range_test_004D38E0(Vec3Fields *center, const float *a, const float *b)
{
    const float d0 = b[0] - a[0];
    const float d1 = b[1] - a[1];
    const float d2 = b[2] - a[2];

    if (d0 == center->x)
        return false;
    if (d1 == center->y)
        return false;
    if (d2 == center->z)
        return false;

    const float s0 = b[0] + a[0];
    const float s1 = b[1] + a[1];
    const float s2 = b[2] + a[2];

    if (!(s0 > center->x || s0 != s0))
        return false;
    if (!(s1 > center->y || s1 != s1))
        return false;
    if (!(s2 > center->z || s2 != s2))
        return false;
    return true;
}
// ---------------------------------------------------------------------------
// 005E4750 clVfxManager__update_all   [reconstructed]
// Walks the intrusive emitter list at core+0x3C0. For each node whose instance
// (node+8) reports "needs destruction" (004C1B30 non-zero) and whose alive
// latch (+9) is zero, destroys and frees the instance, unlinks and frees the
// node and decrements core+0x3C4. Otherwise the instance is updated with the
// delta time at [ebp+0xC]. The catalog name of 004C1B30 (`is_alive`) is not
// confirmed by this use - it is treated as the destroy predicate here.
// @lift 005E4750
// @this ebx
// @class VfxCore
// @branches 7
// @indirect 2
void clVfxManager__update_all(VfxCore *core, float delta_time)
{
    void *sentinel = core->emitter_list_3C0;   // +0x3C0
    uint8_t *node = *reinterpret_cast<uint8_t **>(sentinel);
    if (node == sentinel)
        return;

    do {
        clVfxInstance *inst = *reinterpret_cast<clVfxInstance **>(node + 8);

        if (guest::clVfx__is_alive(inst) && inst->alive == 0) {   // +0x9
            if (inst) {
                guest::clVfx__clVfx(reinterpret_cast<VfxInstanceExt *>(inst));  // 004C0C30
                --g_liveBlockCount;
                reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(inst);
                *reinterpret_cast<void **>(node + 8) = nullptr;
            }

            uint8_t *link0 = *reinterpret_cast<uint8_t **>(node);      // walk link
            uint8_t *link1 = *reinterpret_cast<uint8_t **>(node + 4);  // back link
            --g_liveBlockCount;
            *reinterpret_cast<uint8_t **>(link1) = link0;
            *reinterpret_cast<uint8_t **>(link0 + 4) = link1;
            reinterpret_cast<void (*)(void *)>(g_freeFn_943480)(node);
            --core->emitter_count_3C4;         // +0x3C4

            node = link0;
            if (node == sentinel)
                return;
        } else {
            guest::clVfx__update(reinterpret_cast<clVfxInstance *>(inst), delta_time);  // 004C0D30
            node = *reinterpret_cast<uint8_t **>(node);
        }
    } while (node != sentinel);
}
// ---------------------------------------------------------------------------
// 005E5AB0 clVfx__ctor_a   [reconstructed, SEH scaffolding not reproduced]
// Allocates a 0x240-byte instance and constructs it (004C0B60 with EAX =
// instance pushed and ESI = pool), then links it at the tail of the emitter
// list owned by owner+0x38: a list node is built on the stack (0084D1B0 with
// ECX = &node, stack = sentinel, sentinel->next), the count at core+0x3C4 is
// bounds-checked (0x3FFFFFFE - count < 1 throws length_error with g_99C778)
// and incremented, and the node is linked. Returns the instance.
// @lift 005E5AB0
// @branches 3
// @indirect 0
void *clVfx__ctor_a(VfxCore *owner, void *pool)
{
    // SEH frame (handler g_9159FB, cookie g_A57ABC) is compiler scaffolding.
    void *inst = nullptr;

    if (pool) {
        inst = static_cast<void *>(guest::operator_new(0x240));
        if (inst)
            guest::clVfx__ctor(inst, pool);     // EAX = inst pushed, ESI = pool
        else
            inst = nullptr;
    }

    VfxCore *core = *reinterpret_cast<VfxCore **>(reinterpret_cast<uint8_t *>(owner) + 0x38);
    void *sentinel = core->emitter_list_3C0;   // +0x3C0
    void *next = *reinterpret_cast<void **>(reinterpret_cast<uint8_t *>(sentinel) + 4);

    uint8_t node[4];
    *reinterpret_cast<void **>(node) = inst;
    guest::bad_alloc__vtable_init_0084D1B0(node, sentinel, next);

    uint32_t count = core->emitter_count_3C4;   // +0x3C4
    const uint32_t room = 0x3FFFFFFEu - count;
    if (room < 1) {
        guest::length_error__vtable_init_008B2BC6(g_99C778);
    }
    core->emitter_count_3C4 = count + 1;

    *reinterpret_cast<void **>(reinterpret_cast<uint8_t *>(sentinel) + 4) =
        node;                                   // [edi+4] = eax
    *reinterpret_cast<void **>(node) = node;     // [eax+4] -> [..] = eax
    return inst;
}
// ---------------------------------------------------------------------------
// 004DA660 vfx_curve_object_004DA660   [reconstructed]
// Three independent curve-driven accumulations onto the output record:
//  - +0x40 == 0: out+0x20 += in+0x44 * param+0x18;
//  - +0x40 == 1: out+0x20 += curve(in+0x48, *curve_value) * param+0x18;
//  - +0x64 == 1: 16-byte curve block from in+0x78 copied to out+0x24..0x30;
//  - +0x54 == 2: out+0x34 = curve(in+0x5C, *curve_value).
// ABI: EAX = param (read at +0x18), ESI = out, [ebp+8] = in, [ebp+0xC] =
// curve_value.
// @lift 004DA660
// @this esi
// @class VfxCurveOut
// @branches 4
// @indirect 0
void vfx_curve_object_004DA660(VfxCurveOut *out, VfxCurveIn *curve_in,
                               const float *curve_value, void *param)
{
    float *param_floats = reinterpret_cast<float *>(param);

    if (curve_in->field_40 == 0) {              // +0x40
        out->field_20 += static_cast<uint32_t>(curve_in->field_44 * param_floats[6]);  // +0x44, param+0x18
    }

    if (curve_in->field_40 == 1) {              // +0x40
        const float mul = param_floats[6];      // +0x18
        const float v = guest::vfx_curve_eval(
            reinterpret_cast<uint8_t *>(curve_in) + 0x48, *curve_value);
        out->field_20 += static_cast<uint32_t>(v * mul);
    }

    if (curve_in->field_64 == 1) {              // +0x64
        uint32_t block[4];
        guest::render_object_helper_004D4490(
            reinterpret_cast<uint8_t *>(curve_in) + 0x78, *curve_value, block);
        out->field_24 = block[0];               // +0x24
        out->field_28 = block[1];               // +0x28
        out->field_2C = block[2];               // +0x2C
        out->field_30 = block[3];               // +0x30
    }

    if (curve_in->field_54 == 2) {              // +0x54
        out->field_34 = static_cast<uint32_t>(guest::vfx_curve_eval(
            reinterpret_cast<uint8_t *>(curve_in) + 0x5C, *curve_value));
    }
}
}
