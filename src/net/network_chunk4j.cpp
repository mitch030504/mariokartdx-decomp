// network_chunk4j - B17-net continuation slice 4c3.
// 0x0065 car-base update, 0x0066 / 0x0067 helpers.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
#include <cstring>
namespace mkdx {
    namespace net {
extern void car_act_helper_00648CE0(uint32_t object, void *vector, uint32_t tag);  // 00648CE0
// @lift 0065B540
// @this ebx
// @class clMakeCarBase
// @branches 32
// @indirect 2
// @extra 0x0, 0x3B4, 0x3BC, 0x430, 0xB08
// @delegatedGlobals 0x00A57ABC
//
// Car-base per-frame update (ret 4, one float at [ebp+8]). The object arrives
// in ECX and is moved to EBX. It selects a speed factor from
// [[[this+0xCC]]+0x7C]->field_04 against the doubles 0xA17898/0xA17880 (x87
// stack, annotated below), stores it at +0x3BC, runs the slot-array effect
// when +0x348 is set, bookkeeps the +0xEC bit array, then dispatches on
// +0x490 through a 0x12-entry table and the vtable slot at +0x110.
// The /GS cookie (0x00A57ABC) is elided.
void table_dispatch_0065B540(clMakeCarBase *self, float speed)
{
    // x87 selector 0065B550..0065B5C9, exact instruction order:
    //   fld [ebp+8]; fld st(0); fldz; fld st(0); fucomp st(2); fnstsw;
    //   fstp st(1); fld1; jp unordered;
    //   ordered:  fcomp [0xA17898] on [[[this+0xCC]]+0x7C]->field_04;
    //             jp second;  else drop both and use the 0x00992668 constant;
    //   second:   fcomp [0xA17880]; test ah,0x41; jne keep; else drop;
    //   keep:     fstp st(1);
    //   store:    fstp [ebp-0x50]; fld [ebp-0x50];
    //   unordered: fstp st(1); fld 0x00992668; fcom st(2); test ah,0x41;
    //             jne third; else fstp st(2); fstp st(0);
    //   third:    fstp st(0); fcom st(1); jp drop; else fstp st(1);
    //   drop:     fstp [ebp-0x50]; fld [ebp-0x50]  ->  [this+0x3BC].
    // Stack positions rotate; the pairing below is LIKELY.
    const uint32_t inner = *reinterpret_cast<uint32_t *>(uintptr_t(self->field_CC));
    const uint32_t vector =
        reinterpret_cast<clMakeCarBaseLink *>(uintptr_t(inner))->field_7C;
    const float source = *reinterpret_cast<const float *>(uintptr_t(vector) + 4);
    float factor;
    if (source == source && g_doubleA17898 == g_doubleA17898) {
        factor = g_float992668;
    } else {
        factor = (source == (float)g_doubleA17880) ? g_float992668 : source;
    }
    if (speed != speed && speed == 0.0f)  // LIKELY: fcom 0 with the speed
        factor = 1.0f;
    self->field_3BC = factor;

    if (self->field_348 != 0) {
        // ESI = +0xAFC, EDX = &+0xB08, EDI = 0x4E.
        car_act_helper_00648CE0(self->field_AFC,
                                reinterpret_cast<uint8_t *>(self) + 0xB08, 0x4E);
    }

    if (self->field_434 != 0 && self->field_348 != 0) {
        const uint32_t divisor = self->field_F0;
        const uint32_t indexA = 2 / divisor;
        const uint32_t shiftA = 2 % divisor;
        const uint32_t indexB = 0xB / divisor;
        const uint32_t shiftB = 0xB % divisor;
        const uint32_t *const bits =
            reinterpret_cast<const uint32_t *>(uintptr_t(self->field_EC));
        if ((bits[indexA] & (1u << shiftA)) == 0 &&
            (bits[indexB] & (1u << shiftB)) == 0) {
            if (self->field_3F0 != 0)
                reinterpret_cast<NetCarSetting *>(uintptr_t(g_carSetting))->field_20 += 1;
            NetCarTracker *const tracker =
                reinterpret_cast<NetCarTracker *>(uintptr_t(g_carTracker));
            if (tracker->field_26C < 0xFF)
                tracker->field_26C += 1;
            reinterpret_cast<NetCarDisplay *>(uintptr_t(g_carDisplay))->field_27C =
                tracker->field_26C;
        }
    }

    const uint32_t selector = self->field_490;
    uint32_t slot = 2;
    // The 0x12-entry table is built on the stack: 1..0xE, 0x1D, 0x1E, 0x1F, 0x1C
    // reordered as {1,2,3,4,5,6,7,8,9,0xA,0x1D,0xB,0xC,0xD,0xE,0x1E,0x1F,0x1C}.
    const uint32_t table[0x12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0x1D,
                                 0xB, 0xC, 0xD, 0xE, 0x1E, 0x1F, 0x1C};
    bool skipCall = false;
    if (selector >= 0xF && selector <= 0x15) {
        const bool special = selector == 0x13 || selector == 0x14 || selector == 0x15;
        if (g_modeFlag == 0 || !special) {
            // The table holds 2 at index 1, so this scan always succeeds.
            for (int i = 0; i < 0x12; ++i) {
                if (table[i] == 2) {
                    skipCall = true;
                    break;
                }
            }
        }
    }
    if (!skipCall) {
        if ((self->field_810 & 1) != 0) {
            // vtable slot at byte offset 0x110; args (1, 0, float).
            typedef void (*DrawFn)(clMakeCarBase *, uint32_t, uint32_t, float);
            reinterpret_cast<DrawFn>(self->vtable_00[0x110 / 4])(self, 1, 0,
                                                               g_float991618);
            slot = 0x15;
        }
    }
    if (slot != self->field_48C)
        self->field_490 = slot;

    if (self->field_348 != 0) {
        int64_t counter = 0;
        g_queryPerformanceCounter(&counter);
        self->field_3E8 = (uint32_t)counter;
        self->field_3EC = (uint32_t)((uint64_t)counter >> 32);
    }

    const uint32_t mode = self->field_3A8;
    self->field_430 = 0.0f;
    self->field_434 = 0;
    if (mode == 2)
        self->field_3B4 = 1.0f;
    else if (mode == 3)
        self->field_3B4 = g_float992374;
    else if (mode == 4)
        self->field_3B4 = g_float99239C;
}
extern uint32_t helper_clItemTeresa_00672750(void *self);  // 00672750
extern uint32_t network__helper_0060ACF0(uint32_t a, uint32_t b);  // 0060ACF0
extern void copy_vec3_from_nested(float *dst, uint32_t source);  // 00430150
extern void player_car_camera_aim(float *vec, float a, float b);  // 006682E0
extern void car_transform_006684A0(void *self, float *vec, float a, float b);  // 006684A0
extern void vec3_transform_perspective_wrapper_006685A0(void *self, float *vec,
                                                        float value);  // 006685A0
// @lift 00667FE0
// @this edi
// @class clRivalCar
// @branches 20
// @indirect 1
// @extra 0x0
//
// clRivalCar item update (vtable slot 32, ret 4, one argument at [ebp+8]).
// Returns false for a null argument, a failed 0x00672750 check, or when the
// item-count dispatch misses. Otherwise it resolves the effect vector through
// 0x0060ACF0, copies the argument's 3-vector, calls the +0x80 vtable slot of
// the source object, dispatches on the source's +0x44 kind and the call
// result through the two jump tables at 0x6681A0/0x6681D0, then clamps the
// item count at +0xD30 to [0,5] and clears the +0x7C vector's +0x8.
// Jump-table selector bytes live in guest .text at 0x6681A8/0x6681DC and are
// read as literal image offsets, as in the 0x005BB770 reconstruction.
uint32_t updateRivalCarItem_00667FE0(clRivalCar *self, clRivalCarArg *arg)
{
    if (arg == nullptr)
        return 0;
    if (helper_clItemTeresa_00672750(self) == 0)
        return 0;

    clRivalCarSource *const source =
        reinterpret_cast<clRivalCarSource *>(uintptr_t(self->field_C44));
    if (source->field_44 == 0x83) {
        const clRivalCarItem *const item =
            reinterpret_cast<clRivalCarItem *>(uintptr_t(self->field_CC));
        if (item != nullptr && item->field_1D4 == 1)
            return 0;
    }

    NetCarEffectVec *const effect = reinterpret_cast<NetCarEffectVec *>(uintptr_t(
        network__helper_0060ACF0(self->field_D20, g_carObject)));
    float vec[3];
    // ECX = arg->field_CC.
    copy_vec3_from_nested(vec, arg->field_CC);

    // vtable slot at byte offset 0x80 of the source object.
    typedef uint32_t (*SourceSlotFn)(clRivalCarSource *);
    const uint32_t callResult =
        reinterpret_cast<SourceSlotFn>(source->vtable_00[0x80 / 4])(source);

    uint8_t flagB = 0;
    const clRivalCarItem *const item =
        reinterpret_cast<clRivalCarItem *>(uintptr_t(self->field_CC));
    if (item != nullptr && item->field_1D4 == 1) {
        const uint32_t index = source->field_44 - 0x50;
        if (index <= 0x24) {
            const uint8_t selector =
                *reinterpret_cast<const uint8_t *>(uintptr_t(0x006681A8) + index);
            const uint32_t target =
                *reinterpret_cast<const uint32_t *>(uintptr_t(0x006681A0) + selector * 4);
            if (target == 0x00668098)
                flagB = 1;
        }
    }
    if (callResult > 0xA)
        return 0;

    const uint8_t selector2 =
        *reinterpret_cast<const uint8_t *>(uintptr_t(0x006681DC) + callResult);
    const uint32_t target2 =
        *reinterpret_cast<const uint32_t *>(uintptr_t(0x006681D0) + selector2 * 4);

    uint32_t result = 0;
    if (target2 == 0x006680BB) {
        const uint32_t count = source->field_60;
        if (count != 0) {
            if (count - 1 != 0)
                return 0;
            // floats pushed: effect[0xC] then effect[8]; EAX = self.
            player_car_camera_aim(vec, effect->field_08, effect->field_0C);
        } else {
            // x87: 0.0 is stored at [ebp-0x18] and [ebp-0x14]; the second
            // pushed float is effect[4] (also scaled by g_doubleA177D8 into
            // [ebp-0x10]), the first is effect[0].
            car_transform_006684A0(self, vec, effect->field_00, effect->field_04);
        }
        result = 1;
    } else if (target2 == 0x0066811F) {
        // flags: push 1, floats effect[0x14] and effect[0x18]; EAX = self.
        player_car_camera_aim(vec, effect->field_14, effect->field_18);
        result = 1;
    } else if (target2 == 0x00668140) {
        // float effect[0x1C] pushed; EAX = self.
        vec3_transform_perspective_wrapper_006685A0(self, vec, effect->field_1C);
        result = 1;
    } else {
        result = 0;
    }

    if (result == 0)
        return 0;
    self->field_D30 -= 1;
    int32_t count = (int32_t)self->field_D30;
    if (count < 0)
        count = 0;
    else if (count > 5)
        count = 5;
    self->field_D30 = (uint32_t)count;
    if (flagB != 0) {
        const uint32_t vtable = *reinterpret_cast<uint32_t *>(uintptr_t(self->field_C44));
        const uint32_t vector = *reinterpret_cast<uint32_t *>(uintptr_t(vtable) + 0x7C);
        *reinterpret_cast<float *>(uintptr_t(vector) + 8) = 0.0f;
    }
    return 1;
}
    }
}
