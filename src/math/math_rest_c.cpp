#include <cstring>
#include "mkdx/math/math_rest_c.h"
namespace mkdx {
// One virtual dispatch through `slot` of the object's vtable.
static void DispatchSlot(void *object, int slot, uint32_t a1 = 0, uint32_t a2 = 0)
{
    typedef void (*Fn)(void *, uint32_t, uint32_t);
    void **vt = *reinterpret_cast<void ***>(object);
    reinterpret_cast<Fn>(vt[slot / 4])(object, a1, a2);
}
// Bit pattern of a float, for passing it through the word-typed helpers.
static uint32_t FloatBits(float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}
// ===========================================================================
// 0x00425B90 - effect submit
//
// this = ECX at entry (kept in EBX). The device at self holds a row of
// interface pointers at +0x10620..+0x10710 which are fed from the camera
// block [0xEAF4B0] -> +0xEE8 and the scratch block [0xEAF4B8]:
//
//   - +0x106FC slot 0x6C gets scratch+0x4C4;
//   - a 4x4 matrix is built at [esp+0x48] from scratch+0x488/+0x48C/+0x490
//     and +0x498..+0x4A0, and a second at [esp+0x38] from +0x4A8..+0x4B0;
//     +0x106F0 / +0x106F4 / +0x106F8 dispatch slot 0x6C with them;
//   - two Mat4Mul products (camera+0x34 and camera+0xF4 against item+0x10)
//     feed +0x1065C / +0x10660 / +0x10664;
//   - +0x10708 slot 0x6C gets the camera position block, +0x10704 slot 0x84
//     gets the byte at +0x10710, and +0x10668 gets the camera+0x34 matrix
//     copied with rep movsd 16;
//   - a final guarded row (+0x10620..+0x10634 with +0x106C8..+0x106DC)
//     dispatches slot 0x64 for every non-null interface.
//
// @lift 00425B90
// @this none   (this = ECX -> EBX; EBX is reloaded at 0x00425E60)
// @class EffectSubmitDevice
// @branches 6
// @indirect 17
// ===========================================================================
void EffectSubmit00425B90(EffectSubmitDevice *self, void *item)
{
    uint8_t *scratch = static_cast<uint8_t *>(*reinterpret_cast<void **>(0x00EAF4B8));
    float *camera = *reinterpret_cast<float **>(
        static_cast<uint8_t *>(g_mathRoot) + 0xEE8);

    DispatchSlot(self->iface106FC, 0x6C,
                 reinterpret_cast<uint32_t>(scratch + 0x4C4), 0); // 0x00425BD5
    DispatchSlot(self->iface106F0, 0x6C,
                 reinterpret_cast<uint32_t>(scratch + 0x48), 0);  // 0x00425C80
    DispatchSlot(self->iface106F4, 0x6C,
                 reinterpret_cast<uint32_t>(scratch + 0x18), 0);  // 0x00425C93
    DispatchSlot(self->iface106F8, 0x6C,
                 reinterpret_cast<uint32_t>(scratch + 0x38), 0);  // 0x00425CA6

    Mat4 viewA;                                  // [esp+0x98]
    Mat4 viewB;                                  // [esp+0x58]
    Mat4Mul(&viewA, reinterpret_cast<const Mat4 *>(camera + 0x34 / 4),
            reinterpret_cast<const Mat4 *>(
                *reinterpret_cast<void **>(static_cast<uint8_t *>(item) + 0x10))); // 0x004188E0
    Mat4Mul(&viewB, reinterpret_cast<const Mat4 *>(camera + 0xF4 / 4),
            reinterpret_cast<const Mat4 *>(
                *reinterpret_cast<void **>(static_cast<uint8_t *>(item) + 0x10))); // 0x004188E0

    DispatchSlot(self->iface1065C, 0x64,
                 reinterpret_cast<uint32_t>(&viewB), 0);         // 0x00425D04
    DispatchSlot(self->iface10660, 0x64,
                 reinterpret_cast<uint32_t>(&viewA), 0);         // 0x00425D1A
    DispatchSlot(self->iface10664, 0x64,
                 *reinterpret_cast<uint32_t *>(
                     static_cast<uint8_t *>(item) + 0x10), 0);   // 0x00425D30
    DispatchSlot(self->iface10708, 0x6C,
                 reinterpret_cast<uint32_t>(camera), 0);          // 0x00425D73

    // 0x00425D97: rep movsd 16 dwords of camera+0x34, then dispatch.
    Mat4 cameraMatrix;
    memcpy(&cameraMatrix, camera + 0x34 / 4, sizeof(cameraMatrix));
    DispatchSlot(self->iface10668, 0x64,
                 reinterpret_cast<uint32_t>(&cameraMatrix), 0);   // 0x00425DA0
    DispatchSlot(self->iface10704, 0x84, self->byte10710, 0);    // 0x00425DB9

    if (self->iface10620 != nullptr)
        DispatchSlot(self->iface1068C, 0x64,
                     *reinterpret_cast<uint32_t *>(
                         static_cast<uint8_t *>(self->iface10620) + 0x10C), 0); // 0x00425DD8
    if (self->iface10624 != nullptr)
        DispatchSlot(self->iface106C8, 0x64,
                     *reinterpret_cast<uint32_t *>(
                         static_cast<uint8_t *>(self->iface10624) + 0x10C), 0); // 0x00425DF7
    if (self->iface10628 != nullptr)
        DispatchSlot(self->iface106CC, 0x64,
                     *reinterpret_cast<uint32_t *>(
                         static_cast<uint8_t *>(self->iface10628) + 0x10C), 0); // 0x00425E16
    if (self->iface1062C != nullptr)
        DispatchSlot(self->iface106D0, 0x64,
                     *reinterpret_cast<uint32_t *>(
                         static_cast<uint8_t *>(self->iface1062C) + 0x10C), 0); // 0x00425E35
    if (self->iface10630 != nullptr)
        DispatchSlot(self->iface106D4, 0x64,
                     *reinterpret_cast<uint32_t *>(
                         static_cast<uint8_t *>(self->iface10630) + 0x10C), 0); // 0x00425E54
    if (self->iface10634 != nullptr)
        DispatchSlot(self->iface106DC, 0x64,
                     *reinterpret_cast<uint32_t *>(
                         static_cast<uint8_t *>(self->iface10634) + 0x10C), 0); // 0x00425E73

    (void)self->firstWord00;
    SecurityCheckCookie(g_stackCookie);                          // 0x008C68A1
}
// ===========================================================================
// 0x00425FB0 - second effect submit
//
// this = ECX at entry -> EDI; [ebp+8] is a state object (EBX) and
// [0xEAD0B0] the render root (ESI). The device row is fed from the state:
//
//   - if state->[0x00] is non-null, the record it points at (+0x00..+0x40)
//     is packed into three 4x4 blocks and dispatched through +0x10638 /
//     +0x1063C / +0x10640 (slot 0x6C) and +0x10644 / +0x10648 (slot 0x64);
//   - +0x1064C gets either state+0x58 or four zeros (slot 0x6C);
//   - +0x106A4, +0x106B0 (with +0x10714), +0x106A0, +0x106AC, +0x106A8
//     carry the corresponding state words and nested pointers;
//   - +0x10698 and +0x10690 slot 0x74 get booleans derived from +0x3C;
//   - the block at state+0x40 (0x00836F70) gates +0x1069C, then +0x10694
//     slot 0x74 gets 0; when state+0x24 == 1 the pair +0x10650 /
//     +0x10654 receives state+0x04 and state+0x14, else a 1.0/0.0 block;
//   - the scratch block [0xEAF4B8] supplies +0x106E4 (slot 0x6C) and the
//     bytes at +0x4EC / +0x50C for +0x106E8 / +0x106EC (slot 0x84).
//
// EDI is reloaded at 0x00426326, so @this is none; the layout is documented
// in EffectSubmitDeviceB.
// @lift 00425FB0
// @this none   (this = ECX -> EDI; EDI reloaded at 0x00426326)
// @branches 10
// @indirect 26
// ===========================================================================
void EffectSubmit00425FB0(EffectSubmitDeviceB *self, EffectSubmitState *state)
{
    uint8_t *render = static_cast<uint8_t *>(g_renderRoot);
    uint8_t *record = static_cast<uint8_t *>(state->record00);

    if (record != nullptr) {
        // The guest builds three 4x4 blocks on the stack from the record.
        DispatchSlot(self->iface1063C, 0x6C, reinterpret_cast<uint32_t>(record + 0x04), 0); // 0x0042606D
        DispatchSlot(self->iface10640, 0x6C, reinterpret_cast<uint32_t>(record + 0x34), 0); // 0x00426080
        DispatchSlot(self->iface10638, 0x6C, reinterpret_cast<uint32_t>(record + 0x10), 0); // 0x00426093
        DispatchSlot(self->iface10644, 0x64, FloatBits(*reinterpret_cast<float *>(record + 0x20)), 0); // 0x004260AA
        DispatchSlot(self->iface10648, 0x64, FloatBits(*reinterpret_cast<float *>(record + 0x40)), 0); // 0x004260C1
    }

    if (state->field58 != 0)
        DispatchSlot(self->iface1064C, 0x6C, state->field58, 0);   // 0x004260FC
    else
        DispatchSlot(self->iface1064C, 0x6C, 0, 0);                // four zero floats

    if (state->field34 != 0)
        DispatchSlot(self->iface106A4, 0x64, *reinterpret_cast<uint32_t *>(state->field34 + 0x10C), 0); // 0x00426118
    else
        DispatchSlot(self->iface106A4, 0x64,
                     *reinterpret_cast<uint32_t *>(render + 0x1414), 0); // 0x00426129
    DispatchSlot(self->iface106B0, 0x64, self->field10714, 0);     // 0x0042613E

    if (state->field3C != 0)
        DispatchSlot(self->iface106A0, 0x64,
                     *reinterpret_cast<uint32_t *>(state->field3C + 0x10C), 0); // 0x0042615A
    else
        DispatchSlot(self->iface106A0, 0x64,
                     *reinterpret_cast<uint32_t *>(render + 0x12D0), 0); // 0x00426171

    if (state->field44 != 0)
        DispatchSlot(self->iface106AC, 0x64,
                     *reinterpret_cast<uint32_t *>(state->field44 + 0x10C), 0); // 0x0042618D
    DispatchSlot(self->iface10698, 0x74, state->field44 != 0 ? 1 : 0, 0); // 0x004261A1

    if (state->field38 != 0)
        DispatchSlot(self->iface106A8, 0x64,
                     *reinterpret_cast<uint32_t *>(state->field38 + 0x10C), 0); // 0x004261BD
    else
        DispatchSlot(self->iface106A8, 0x64,
                     *reinterpret_cast<uint32_t *>(render + 0x1414), 0); // 0x004261CE

    DispatchSlot(self->iface10690, 0x74, state->field3C != 0 ? 1 : 0, 0); // 0x004261E8

    if (state->field40 != 0) {
        bool accepted = Fn836F70(state->field40);                  // 0x00836F70
        if (accepted)
            DispatchSlot(self->iface1069C, 0x64,
                         *reinterpret_cast<uint32_t *>(render + 0x12D0), 0); // 0x0042621E
        else
            DispatchSlot(self->iface1069C, 0x64,
                         *reinterpret_cast<uint32_t *>(state->field40 + 0x10C), 0); // 0x00426237
    } else {
        DispatchSlot(self->iface1069C, 0x64,
                     *reinterpret_cast<uint32_t *>(render + 0x12D0), 0); // 0x00426237
    }
    DispatchSlot(self->iface10694, 0x74, 0, 0);                    // 0x00426247

    if (state->field24 == 1) {
        DispatchSlot(self->iface10650, 0x6C,
                     reinterpret_cast<uint32_t>(&state->field04), 0); // 0x0042625F
        DispatchSlot(self->iface10654, 0x6C,
                     reinterpret_cast<uint32_t>(&state->field14), 0); // 0x00426271
    } else {
        DispatchSlot(self->iface10650, 0x6C, 0, 0);                // 1.0 block
        DispatchSlot(self->iface10654, 0x6C, 0, 0);
    }

    uint8_t *scratch = static_cast<uint8_t *>(*reinterpret_cast<void **>(0x00EAF4B8));
    DispatchSlot(self->iface106E4, 0x6C,
                 reinterpret_cast<uint32_t>(scratch + 0x4F0), 0); // 0x00426304
    DispatchSlot(self->iface106E8, 0x84, scratch[0x4EC], 0);      // 0x0042631D
    DispatchSlot(self->iface106EC, 0x84, scratch[0x50C], 0);      // 0x00426336

    SecurityCheckCookie(g_stackCookie);                           // 0x008C68A1
}
namespace {

// One virtual dispatch: the guest loads the vtable, fetches the slot and
// calls it with `this` in ECX plus hand-pushed stack arguments.
typedef int (*SlotFn)(void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

int CallSlot(void *object, int slot, uint32_t a1 = 0, uint32_t a2 = 0,
             uint32_t a3 = 0, uint32_t a4 = 0, uint32_t a5 = 0)
{
    void **vt = *reinterpret_cast<void ***>(object);
    return reinterpret_cast<SlotFn>(vt[slot / 4])(object, a1, a2, a3, a4, a5);
}

uint32_t Bits(float value)
{
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

} // namespace
// ===========================================================================
// 0x004B9780 - effect batch submit (per id)
//
// Signature: ret 0xc -> three stack arguments:
//   [ebp+8]  owner object (EBX at entry)
//   [ebp+0xC] pointer to a zero-terminated uint16 id list
//   [ebp+0x10] int count, converted to float for the matrix builder
//
// At entry the owner's sink ([owner+0xA0]) must have a non-zero byte at
// [sink->core+0x40], otherwise only the security cookie check runs. The body:
//   1. builds a matrix from nine floats (1, 1, 0, 0, 0, 0, A17E00, count, 0)
//      and keeps its 16 dwords;
//   2. calls 0x004B8F70 with a 4-float block and either the id list (count
//      <= 0) or null (count > 0);
//   3. drives the renderer (sink->core->+0x2C) through slots 0x20, 0x4C,
//      0x04, 0x3C, 0x14, 0x18, 0x34, 0x44 and 0x1C;
//   4. for every id but 0xA assembles the draw state and hands it to
//      0x008883A0 with the object at [owner+0x98];
//   5. keeps a running x87 value across the loop (carried138) and an
//      accumulator (accum13C) that only the id==0xA path updates.
// The x87 arithmetic is transcribed store for store; multiplications by the
// 1.0 / 0.0 constants are written as the lift performs them. owner->count04
// is set to -1 on every path inside the body (0x004B9C2D).
//
// EBX carries the owner only up to 0x004B9943 and is then reloaded with the
// renderer, so the offsets checked here are the owner's.
// @lift 004B9780
// @this ebx
// @class EffectBatchOwner
// @branches 7
// @indirect 9
// @delegated 0x0   ([ebx] is the renderer vtable loaded into EBX later, not an owner member)
// @extra 0x98
// ===========================================================================
void EffectBatchProcess004B9780(EffectBatchOwner *owner, uint16_t *ids,
                                int32_t count)
{
    if (owner->sinkA0->core00->enabled40) {
        // ---- 0x004B97D3..: matrix from nine floats ---------------------------
        Mat4 matE4;                                   // [ebp-0xE4]
        const float *built = Fn8382F0(
            1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_effectScaleA17E00,
            static_cast<float>(count), 0.0f);          // 0x004B983C
        memcpy(&matE4, built, sizeof(matE4));          // rep movsd 16

        float scale1_148 = 1.0f;                       // [ebp-0x148]
        float scale1_144 = 1.0f;                       // [ebp-0x144]
        float slotResult180;                          // [ebp-0x140]  written by the first dispatch
        float accum13C = 0.0f;                         // [ebp-0x13C]  fstp of the zero left by the builder

        // 0x004B985F: owner->count04 > 0 selects the null second argument.
        Fn4B8F70(&scale1_148, owner->count04 > 0 ? nullptr : ids); // 0x004B987C

        // 0x004B9883: fldz * (double)A18258; the product scales the first
        // array element into the running value.
        const float scale164 = 0.0f * static_cast<float>(g_effectScaleA18258);
        int32_t *cursor = &owner->values0C[0];         // EDI = owner+0x0C
        float carried138 = static_cast<float>(owner->values0C[0]) * scale164;

        // ---- 0x004B98A0..: draw state initialisation -------------------------
        EffectDrawState state;                        // [ebp-0x1DC]
        state.table = g_effectTableA14764;
        state.id = 0;
        state.flag = 1;
        state.mat[0] = 1.0f;
        state.mat[1] = 1.0f;
        state.mat[2] = 0.0f;
        state.mat[3] = 0.0f;
        state.mat[4] = 0.0f;
        state.mat[5] = 0.0f;
        state.mat[6] = 0.0f;
        state.mat[7] = 0.0f;
        state.mat[8] = 1.0f;
        state.mat[9] = 1.0f;
        state.mat[10] = 0.0f;
        state.mat[11] = 0.0f;
        state.mat[12] = 0.0f;
        state.mat[13] = 0.0f;
        state.mat[14] = 0.0f;
        state.mat[15] = 0.0f;

        int32_t prevId134 = -1;                        // [ebp-0x134]  was owner->values0C[0] before

        // ---- 0x004B9932: first dispatch -------------------------------------
        EffectRenderer *renderer = owner->sinkA0->core00->renderer2C;
        slotResult180 = static_cast<float>(CallSlot(renderer, 0x20)); // 0x004B994A

        uint32_t id = *ids;                            // movzx esi, word [ids]
        if (id != 0) {
            // ---- 0x004B9978: id loop ----------------------------------------
            uint32_t buf24[4];                        // [ebp-0x24]  filled by slot 0x04
            for (;;) {
                ++ids;                                // add [ebp-0x130], 2
                if (!CallSlot(renderer, 0x4C, static_cast<uint16_t>(id))) // 0x004B998A
                    id = 0x25A0;                      // fallback id
                CallSlot(renderer, 0x04, static_cast<uint16_t>(id),
                         reinterpret_cast<uint32_t>(buf24)); // 0x004B99AC
                int32_t result140 = CallSlot(renderer, 0x3C,
                                            static_cast<uint16_t>(id)); // 0x004B99B9

                if (id == 0xA) {
                    // 0x004B99C7: fild [ebp-0x180]; fmul 1.0; fadd accum13C; fstp
                    accum13C = slotResult180 * 1.0f + accum13C;
                    ++cursor;
                    // fild [cursor]; fmul scale164; left on st(0) and popped
                    // at 0x004B9C09 into carried138.
                    carried138 = static_cast<float>(*cursor) * scale164;
                } else {
                    // 0x004B99FB: three more slots, then the state is completed.
                    int32_t a12C = CallSlot(renderer, 0x14,
                                           static_cast<uint16_t>(id)); // 0x004B9A03
                    float prev17C = static_cast<float>(a12C) + carried138;  // [ebp-0x17C]
                    int32_t b12C = CallSlot(renderer, 0x18, static_cast<uint16_t>(id),
                                           Bits(0.0f));         // 0x004B9A2B
                    float cur12C = static_cast<float>(b12C) + accum13C;     // [ebp-0x12C]

                    // 0x004B9A87: eight floats -> matrix, copied to [ebp-0xA4].
                    Mat4 matA4;
                    const float *built2 = Fn8382F0(scale1_148, scale1_144, 0.0f,
                                                  0.0f, 0.0f, 0.0f, prev17C,
                                                  cur12C);
                    memcpy(&matA4, built2, sizeof(matA4));

                    // 0x004B9AAE: EAX = [ebp-0x64] (out), ECX = [ebp-0xE4],
                    // stack [ebp-0xA4]; parameter roles of 0x004188E0 are not
                    // re-derived here.
                    Mat4 mat64;
                    Mat4Mul(&mat64, &matE4, &matA4);

                    // 0x004B9ADE: four float outputs.
                    float out160 = 0.0f;              // [ebp-0x160]
                    float out158 = 0.0f;              // [ebp-0x158]
                    float out150 = 0.0f;              // [ebp-0x150]
                    float out154 = 0.0f;              // [ebp-0x154]
                    CallSlot(renderer, 0x34, static_cast<uint16_t>(id),
                             reinterpret_cast<uint32_t>(&out160),
                             reinterpret_cast<uint32_t>(&out158),
                             reinterpret_cast<uint32_t>(&out150),
                             reinterpret_cast<uint32_t>(&out154));

                    // 0x004B9B16: re-issue slot 0x44 only when the id differs
                    // from the previous one.
                    if (prevId134 != result140) {
                        prevId134 = result140;
                        state.id = static_cast<uint32_t>(CallSlot(
                            renderer, 0x44, static_cast<uint16_t>(id))); // 0x004B9B2C
                    }

                    // 0x004B9B3A..0x004B9BE2: the gathered values land in the
                    // state. The four outputs are copied -0x160..-0x154 ->
                    // -0x174..-0x168.
                    state.mat[6] = out160;
                    state.mat[7] = out158;
                    state.mat[8] = out150;
                    state.mat[9] = out154;
                    state.mat[0] = mat64.m[0];
                    state.mat[1] = 0.0f;
                    state.mat[2] = 0.0f;
                    state.mat[3] = mat64.m[5];         // [ebp-0x50]
                    state.mat[4] = mat64.m[12];        // [ebp-0x34]
                    state.mat[5] = mat64.m[13];        // [ebp-0x30]
                    state.mat[10] = buf24[2];          // [ebp-0x1C]
                    state.mat[11] = buf24[3];          // [ebp-0x18]
                    Fn8883A0(&state, *static_cast<void **>(owner->field98)); // 0x004B9BE2

                    result140 = CallSlot(renderer, 0x1C,
                                         static_cast<uint16_t>(id)); // 0x004B9BF5
                    // 0x004B9BFD: fild result140; fadd carried138; on st(0).
                    carried138 = static_cast<float>(result140) + carried138;
                }

                // 0x004B9C09: fstp st(0) -> carried138; read the next id.
                id = *ids;
                if (id == 0)
                    break;
            }
        }
        owner->count04 = -1;                          // 0x004B9C2D
    }

    SecurityCheckCookie(g_stackCookie);               // 0x004B9C47
}
}
// ---------------------------------------------------------------------------
// math_rest_c.cpp - remaining math batch, part C
//
// 0x004B9780. Structure-first reconstruction: the call spine, the vtable
// slots, the loop over the id list and the field/stack use are transcribed
// from the lift; the x87 algebra is kept in lift order and the running value
// is modelled as one float (see the comments).
// ---------------------------------------------------------------------------
#include <cstdint>
