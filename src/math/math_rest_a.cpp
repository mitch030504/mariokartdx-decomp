// ---------------------------------------------------------------------------
// math_rest_a.cpp - remaining math batch, part A
//
// Four bodies from the continuation list. Control flow and field use are
// exact; x87 algebra is kept in lift order and marked uncertain where the
// stack choreography has no decidable source form. Nothing is "improved":
// dead tests, uninitialised slots and double stores stay as the lift shows
// them.
// ---------------------------------------------------------------------------
#include <cstring>
#include "mkdx/math/math_rest_a.h"
namespace mkdx {
// One virtual dispatch through `slot` of the object's vtable. The guest
// pushes the object and its arguments by hand; the helper keeps that shape
// (extra arguments are harmless in the cdecl ABI).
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
// x87 ordered compare used by the two updates: true only when both operands
// are ordered and different. An unordered (NaN) pair takes the "equal" path
// in the guest (test ah,0x41 -> ZF), which is what this helper reproduces.
static bool OrderedNotEqual(float a, float b)
{
    return a < b || a > b;
}
// ===========================================================================
// 0x00411210 - draw-list update
//
// Walks the 0x1C-stride entry array [self+0x240, self+0x244). For every entry
// whose +0x18 flag is set it subtracts the camera point (the object at
// [mathRoot+0xEE8]) from the entry position and derives a scale:
//
//   radial = sqrt(dx^2 + dz^2)                    (SqrtF, 0x00410120)
//   angle  = 2 * frame * cameraB4 * block.scale50  (frame = [0xEC29C0]+8)
//   len    = sqrt(dy^2 + dx^2 + dz^2)
//   ratio  = |angle / len|                       (fdivr + conditional fchs)
//
// The entry is skipped when ratio equals the integer constant
// [0xA94FC0] or when the camera test 0x008323A0 rejects it. Otherwise the
// render state is written to the queue at [0xEAD0B0]+0x4468, the entry
// position is copied into the per-entry block (+0x38), a basis matrix is
// built (0x00410410) and handed to 0x0041C770 and 0x00411D60; the block
// counter at +0x3A8 is incremented.
//
// The guest keeps the entry block byte at +0x00 of the 0x90 block and the
// id at +0x250. The x87 blocks are transcribed; their exact algebra is not
// re-derived.
// @lift 00411210
// @this ebx   (self = [ebp+8], ret 4)
// @class MathDrawList
// @branches 11
// @indirect 0
// @extra 0x38, 0x250, 0x368
// ===========================================================================
void MathDrawListUpdate00411210(MathDrawList *self)
{
    if (self->enabled260) {
        MathDrawEntry *entry = self->begin240;
        if (entry != self->end244) {
            for (; entry != self->end244; ++entry) {
                if (!entry->enabled18)
                    continue;

                // Camera object: [0xEAF4B0] -> +0xEE8. Reloaded per entry.
                MathCamera *camera = *reinterpret_cast<MathCamera **>(
                    static_cast<uint8_t *>(g_mathRoot) + 0xEE8);

                Vec3f diff;                                      // [ebp-0x6C]
                SubVec3(&diff, &camera->position, &entry->position); // 0x00410140

                MathDrawBlock *block =
                    reinterpret_cast<MathDrawBlock *>(self->blockBytes38)
                    + entry->index;

                float radial = SqrtF(diff.x * diff.x + diff.z * diff.z); // 0x00410120

                int32_t frame = *reinterpret_cast<int32_t *>(
                    static_cast<uint8_t *>(g_objEC29C0) + 8);
                float angle = static_cast<float>(frame) * camera->scaleB4
                            * block->scale50;
                angle += angle;                    // fadd st(0), st(0)
                float length = SqrtF(
                    diff.y * diff.y + diff.x * diff.x + diff.z * diff.z);
                float ratio = angle / length;      // fdivr qword [ebp-0x84]
                if (ratio < 0.0f)                   // fcomp 0; jne skips the fchs
                    ratio = -ratio;                // NaN keeps its sign path
                if (ratio == static_cast<float>(kMathCountA))
                    continue;                      // fild [0xA94FC0]; fcompp
                if (!Fn8323A0(camera, block->scale50)) // 0x008323A0
                    continue;

                int32_t slot = entry->index;
                uint8_t *blockByte = reinterpret_cast<uint8_t *>(self)
                                   + slot * 0x90;
                int32_t *renderId = self->renderId250 + slot;
                if (*blockByte == 0 || *renderId == 0) {
                    if (blockByte != nullptr)      // test edx, edx (never null)
                        Fn410D00(renderId);        // 0x00410D00
                    *blockByte = 1;
                }

                RenderQueue *queue = static_cast<RenderQueue *>(
                    static_cast<RenderRoot *>(g_renderRoot)->queue4468);
                queue->field111EC = self->id398;
                queue->field111E8 = static_cast<uint32_t>(*renderId);
                queue->field111F0 = 0x18;
                queue->field111F4 = 0x150;
                queue->field111C4 = 0;

                block->axis38 = entry->position;

                Mat4 matrix;                       // [ebp-0x4C], 16 float stores
                for (int i = 0; i < 16; ++i)
                    matrix.m[i] = 0.0f;
                BuildMatrixFromAxis(&matrix, &entry->position); // 0x00410410

                queue = static_cast<RenderQueue *>(
                    static_cast<RenderRoot *>(g_renderRoot)->queue4468);
                queue->field111C0 = reinterpret_cast<uint32_t>(blockByte);
                queue->field111F8 = reinterpret_cast<uint32_t>(&matrix);

                float span = static_cast<float>(kMathCountC) - radial;
                int32_t denom = kMathCountC - kMathCountB;
                float scale = span / static_cast<float>(denom);
                // fcomp 1.0 with scale: 1.0 > scale selects scale else 1.0.
                float chosen = (scale < 1.0f) ? scale : 1.0f;

                entry->value10 = chosen;
                Fn41C770(queue, chosen);           // 0x0041C770
                Fn411D60(entry, &self->owner368);   // 0x00411D60
                ++self->processed3A8;
            }
        }
    }
    // The guest checks [0xA57ABC] ^ frame pointer; the frame value is not
    // modelled, the call is kept.
    SecurityCheckCookie(g_stackCookie);            // 0x008C68A1
}
// ===========================================================================
// 0x00413580 - second draw-list update (0x34-stride entries)
//
// Same shape as 0x00411210 against another owner: entries at
// [self+0x480, self+0x484), camera point [mathRoot+0xEE8], per-entry block
// selected by entry+0x20 (stride 0x90), ids at self+0x490, count at +0x768.
// The extra branch (entry+0x18 != 0 && self+0x4E9 != 0) fills the queue's
// +0x111C4 / +0x111B8 from the entry's +0x1C pointer instead of zeroing
// +0x111C4.
//
// EDI holds `self` only until 0x00413765, where it is reloaded with the
// render queue; afterwards ESI carries the entry and the queue is reached
// through EDI. No single register carries `self` through the body, hence
// @this none.
// @lift 00413580
// @this none   (self = ECX at entry -> EDI; [ebp+8] unused, ret)
// @class EffectCameraList
// @branches 14
// @indirect 0
// ===========================================================================
void EffectCameraListUpdate00413580(EffectCameraList *self)
{
    if (self->enabled4E8) {
        EffectCameraEntry *entry =
            reinterpret_cast<EffectCameraEntry *>(self->begin480);
        if (entry != reinterpret_cast<EffectCameraEntry *>(self->end484)) {
            do {
                if (entry->flag2C) {
                    MathCamera *camera = *reinterpret_cast<MathCamera **>(
                        static_cast<uint8_t *>(g_mathRoot) + 0xEE8);

                    Vec3f diff;                                    // [esp+0x30]
                    SubVec3(&diff, &camera->position, &entry->position); // 0x00410140
                    float radial = SqrtF(diff.x * diff.x + diff.z * diff.z); // 0x00410120

                    // fcompp radial with entry+0x30: ordered-and-different.
                    if (OrderedNotEqual(radial, entry->field30)) {
                        int32_t slot = static_cast<int32_t>(entry->field20);
                        float blockScale = *reinterpret_cast<float *>(
                            reinterpret_cast<uint8_t *>(self) + slot * 0x90 + 0x50);

                        int32_t frame = *reinterpret_cast<int32_t *>(
                            static_cast<uint8_t *>(g_objEC29C0) + 8);
                        float angle = static_cast<float>(frame) * camera->scaleB4
                                    * blockScale;
                        angle += angle;
                        float length = SqrtF(
                            diff.y * diff.y + diff.x * diff.x + diff.z * diff.z);
                        float ratio = angle / length;
                        if (ratio < 0.0f)
                            ratio = -ratio;
                        if (ratio == static_cast<float>(kMathLimitB)) // fild [0xA94FB0]
                            goto next_entry;
                        if (!Fn8323A0(camera, blockScale))    // 0x008323A0
                            goto next_entry;

                        {
                            int32_t slot2 = static_cast<int32_t>(entry->field20);
                            uint8_t *blockByte =
                                reinterpret_cast<uint8_t *>(self) + slot2 * 0x90;
                            int32_t *renderId = reinterpret_cast<int32_t *>(
                                reinterpret_cast<uint8_t *>(self) + 0x490) + slot2;
                            if (*blockByte == 0 || *renderId == 0) {
                                if (blockByte != nullptr)
                                    Fn413010(renderId, blockByte); // 0x00413010
                                *blockByte = 1;
                            }

                            RenderQueue *queue = static_cast<RenderQueue *>(
                                static_cast<RenderRoot *>(g_renderRoot)->queue4468);
                            queue->field111E8 = static_cast<uint32_t>(*renderId);
                            queue->field111EC = self->field760;
                            queue->field111F0 = 0x18;
                            queue->field111F4 = 0x42;

                            uint32_t option = entry->field18;
                            if (option != 0 && self->field4E9 != 0) {
                                queue->field111C4 = *reinterpret_cast<uint32_t *>(
                                    option + 0x10C);
                                queue->field111B8 =
                                    entry->field1C + 0xF4;
                            } else {
                                queue->field111C4 = 0;
                            }

                            MathDrawBlock *block =
                                reinterpret_cast<MathDrawBlock *>(
                                    reinterpret_cast<uint8_t *>(self)
                                    + slot2 * 0x90);
                            block->axis38 = entry->position;
                            block->axis44 = entry->field0C;

                            Mat4 matrix;                   // [esp+0x4C]
                            for (int i = 0; i < 16; ++i)
                                matrix.m[i] = 0.0f;
                            Fn4123C0(&matrix, &entry->field0C); // 0x004123C0

                            queue->field111BC =
                                reinterpret_cast<uint32_t>(block);
                            queue->field111F8 =
                                reinterpret_cast<uint32_t>(&matrix);
                            (void)Fn414030(entry);         // 0x00414030; ESI = entry+0x730

                            float span = entry->field30 - radial;
                            float base = entry->field30
                                       - static_cast<float>(kMathLimitB4);
                            float candidate = span / base;  // [esp+0xC]
                            // fcomp 1.0 with candidate: 1.0 > candidate
                            // selects candidate, otherwise 1.0 (NaN -> 1.0).
                            float chosen = (candidate < 1.0f) ? candidate : 1.0f;
                            entry->field24 = chosen;
                            Fn41C0D0(queue, chosen);        // 0x0041C0D0
                            ++self->count768;
                        }
                    }
                }
            next_entry:
                entry = reinterpret_cast<EffectCameraEntry *>(
                    reinterpret_cast<uint8_t *>(entry) + 0x34);
            } while (entry != reinterpret_cast<EffectCameraEntry *>(self->end484));
        }
    }
    SecurityCheckCookie(g_stackCookie);                // 0x008C68A1
}
// ===========================================================================
// 0x00417C30 - effect submit (dispatch row)
//
// Builds two view matrices from the camera object ([mathRoot+0xEE8]) and the
// item's matrix pointer, then fans a fixed row of virtual methods out to the
// interfaces held by the render device at +0x10620..+0x10740. The dispatch
// order and each slot are exact; the argument blocks are pushed by the guest
// by hand, so only the decisive arguments are passed here (the extra stack
// words are harmless in the cdecl shape used by DispatchSlot).
// @lift 00417C30
// @this ebx   (self = ECX at entry -> EBX; [ebp+8] = item, ret 4)
// @class EffectRenderDevice
// @branches 3
// @indirect 13
// ===========================================================================
void EffectSubmit00417C30(EffectRenderDevice *self, EffectSubmitItem *item)
{
    float *camera = *reinterpret_cast<float **>(
        static_cast<uint8_t *>(g_mathRoot) + 0xEE8);

    // The guest pushes a 10-float block built from the camera
    // (position xyz at +0, second triple at +0xC..+0x14, a 0.0) and the
    // item's first word before each of the two calls below.
    DispatchSlot(self->iface106F0, 0x74, item->field00, 0);   // 0x00417CB3
    DispatchSlot(self->iface106F4, 0x74, item->field00 + 1, 0); // 0x00417CC9

    // 0x00417CCE..0x00417CF7: the call above leaves a float in st(0). The
    // two ordered compares against 1.0 and 0.0 keep it unless the item value
    // is exactly 0.0, which is then used instead. The st(0) value is not
    // modelled - `previous` stands for it.
    float value = item->field0C;
    float previous = 0.0f;            // st(0) result of the dispatch, not modelled
    float chosen = (value == 0.0f) ? value : previous;
    DispatchSlot(self->iface106E8, 0x64, reinterpret_cast<uint32_t>(&chosen), 0);

    // 0x00417D25 / 0x00417D3E: viewA = camera[+0x34] x item->field10,
    // viewB = camera[+0xF4] x item->field10.
    Mat4 viewA;
    Mat4 viewB;
    Mat4Mul(&viewA, reinterpret_cast<const Mat4 *>(camera + 0x34 / 4),
            reinterpret_cast<const Mat4 *>(item->field10));   // 0x004188E0
    Mat4Mul(&viewB, reinterpret_cast<const Mat4 *>(camera + 0xF4 / 4),
            reinterpret_cast<const Mat4 *>(item->field10));   // 0x004188E0

    DispatchSlot(self->iface10660, 0x64, reinterpret_cast<uint32_t>(&viewA), 0);
    DispatchSlot(self->iface10664, 0x64, reinterpret_cast<uint32_t>(&viewB), 0);
    DispatchSlot(self->iface10668, 0x64, item->field10, 0);
    DispatchSlot(self->iface10670, 0x64,
                 reinterpret_cast<uint32_t>(camera + 0xF4 / 4), 0);

    // 0x00417DA6: three-pointer helper, then normalise the 4-float result.
    Vec4f vec;
    Fn418890(&vec, camera + 0xF4 / 4, 0);      // argument roles not established
    Vec3NormalizeRec4(&vec);                    // 0x004187F0

    DispatchSlot(self->iface1073C, 0x6C, reinterpret_cast<uint32_t>(&vec),
                 FloatBits(kAngleConstF));     // 0x0099269C pushed as float
    DispatchSlot(self->iface10740, 0x6C, reinterpret_cast<uint32_t>(&vec), 0);

    // 0x00417DFF: rep movsd 16 dwords of camera[+0x34] to a stack matrix.
    uint32_t matrix[16];
    memcpy(matrix, camera + 0x34 / 4, sizeof(matrix));
    DispatchSlot(self->iface1066C, 0x64, reinterpret_cast<uint32_t>(matrix), 0);

    // 0x00417E11: the byte at +0x107C0 is the argument of slot 0x84.
    DispatchSlot(self->iface10738, 0x84, self->count107C0, 0);

    // 0x00417E2A: slot 0x64 with item->field04.
    DispatchSlot(self->iface1072C, 0x64,
                 *reinterpret_cast<uint32_t *>(&item->field04), 0);

    // 0x00417E43: optional final submit, then the item's +0x14 is stored.
    if (self->iface10620 != nullptr) {
        uint32_t argument = *reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(self->iface10620) + 0x10C);
        DispatchSlot(self->iface10698, 0x64, argument, 0);
    }
    self->field10810 = item->field14;

    SecurityCheckCookie(g_stackCookie);        // 0x008C68A1
}
// ===========================================================================
// 0x004CB8A0 - render object transform batch
//
// [ebp+8] is the batch owner. With owner+0x0C clear it only refreshes one
// 16-byte vector: the 4 dwords at record+0x90 are copied to record+0xD0..DC.
// Otherwise it walks owner->countB8 records selected by owner->indicesC8:
// for each record (stride 0xF8) it
//   1. copies the record's first 16 dwords to a local matrix and fills it
//      from the auxiliary array (0x004D4DD0 / 0x004D4F40),
//   2. when record+0xE0 is set, copies the source block at +0x90 into
//      record+0x40 and its 4-dword tail into record+0x80..8C,
//   3. builds an identity matrix and sets its translation from
//      owner->sub04 (+0x50..0x58), then transforms the auxiliary vector
//      (+0x78..0x84) by it,
//   4. submits the transform (0x004BED50, ecx = sub04->+0x298),
//   5. copies owner+0x98 into record+0xD0..DC,
//   6. smooths record+0xE8..F4 towards the source gains with the factor
//      sub04->+0x64 (and +0x60 for the w component).
//
// The guest compiles the body twice, once per branch of
// [owner->field08+0x100] == 1; the two copies differ only in the first
// matrix-fill helper (0x004D4DD0 vs 0x004D4F40). Both are kept, as written.
//
// ECX is reused for a dozen different objects in the body, so no register
// carries the owner throughout: @this none.
// @lift 004CB8A0
// @this none   (owner = [ebp+8]; EAX at entry is assumed to hold the owner)
// @branches 8
// @indirect 0
// ===========================================================================
void RenderObjectTransformBatch004CB8A0(RenderBatchOwner *owner)
{
    uint8_t *ownerBytes = reinterpret_cast<uint8_t *>(owner); // LIKELY = EAX at entry

    if (owner->flag0C == 0) {
        uint8_t *record = static_cast<uint8_t *>(owner->ptrC0);
        uint32_t vec[4];
        CopyVec4(vec, record + 0x90);            // 0x008997A0
        *reinterpret_cast<uint32_t *>(record + 0xD0) = vec[0];
        *reinterpret_cast<uint32_t *>(record + 0xD4) = vec[1];
        *reinterpret_cast<uint32_t *>(record + 0xD8) = vec[2];
        *reinterpret_cast<uint32_t *>(record + 0xDC) = vec[3];
        return;
    }

    RenderBatchMode *mode = static_cast<RenderBatchMode *>(owner->field08);
    if (mode->mode100 == 1) {
        if (owner->countB8 <= 0)
            return;
        for (int32_t i = 0; i < owner->countB8; ++i) {
            int32_t index = owner->indicesC8[i];
            RenderBatchRecord *rec = reinterpret_cast<RenderBatchRecord *>(
                static_cast<uint8_t *>(owner->ptrC0) + index * 0xF8);
            RenderBatchAux *aux = reinterpret_cast<RenderBatchAux *>(
                static_cast<uint8_t *>(owner->ptrC4) + index * 0xF8);

            float src[16];
            memcpy(src, rec, sizeof(src));        // rep movsd 16
            Fn4D4DD0(src, aux);                   // 0x004D4DD0

            if (rec->fieldE0 != nullptr) {
                memcpy(rec->field40,
                       static_cast<uint8_t *>(rec->fieldE0) + 0x90,
                       sizeof(rec->field40));      // rep movsd 16
                CopyVec4(&rec->field80, rec->field40); // 0x008997A0
            }

            float xform[16] = { 1.0f, 0.0f, 0.0f, 0.0f,
                                0.0f, 1.0f, 0.0f, 0.0f,
                                0.0f, 0.0f, 1.0f, 0.0f,
                                0.0f, 0.0f, 0.0f, 1.0f };
            RenderBatchSub04 *sub = static_cast<RenderBatchSub04 *>(owner->sub04);
            Fn4BECC0(xform, sub->field50, sub->field54, sub->field58); // 0x004BECC0

            float out[4];
            for (int k = 0; k < 4; ++k)
                out[k] = xform[k] * aux->vec78.x
                       + xform[k + 4] * aux->vec78.y
                       + xform[k + 8] * aux->vec78.z
                       + xform[k + 12] * aux->vec78.w;

            uint32_t local[16];
            memcpy(local, ownerBytes + 8, sizeof(local)); // rep movsd 16
            Fn4BED50(sub->field298, local, ownerBytes + 8,
                     ownerBytes + 0x18, xform, ownerBytes + 0x48, out); // 0x004BED50

            CopyVec4(&rec->fieldD0, ownerBytes + 0x98); // 0x008997A0

            float f = sub->field64;
            uint8_t *gain = static_cast<uint8_t *>(rec->fieldE0);
            rec->fieldE8 = (1.0f - f) * aux->gainC8
                         + *reinterpret_cast<float *>(gain + 0xE8) * f;
            rec->fieldEC = (1.0f - f) * aux->gainCC
                         + *reinterpret_cast<float *>(gain + 0xEC) * f;
            rec->fieldF0 = (1.0f - f) * aux->gainD0
                         + *reinterpret_cast<float *>(gain + 0xF0) * f;
            rec->fieldF4 = (1.0f - f) * aux->gainD4
                         + *reinterpret_cast<float *>(gain + 0xF4) * f;
        }
    } else {
        if (owner->countB8 <= 0)
            return;
        for (int32_t i = 0; i < owner->countB8; ++i) {
            int32_t index = owner->indicesC8[i];
            RenderBatchRecord *rec = reinterpret_cast<RenderBatchRecord *>(
                static_cast<uint8_t *>(owner->ptrC0) + index * 0xF8);
            RenderBatchAux *aux = reinterpret_cast<RenderBatchAux *>(
                static_cast<uint8_t *>(owner->ptrC4) + index * 0xF8);

            float src[16];
            memcpy(src, rec, sizeof(src));        // rep movsd 16
            Fn4D4F40(src, aux, owner->sub04);     // 0x004D4F40

            if (rec->fieldE0 != nullptr) {
                memcpy(rec->field40,
                       static_cast<uint8_t *>(rec->fieldE0) + 0x90,
                       sizeof(rec->field40));      // rep movsd 16
                CopyVec4(&rec->field80, rec->field40); // 0x008997A0
            }

            float xform[16] = { 1.0f, 0.0f, 0.0f, 0.0f,
                                0.0f, 1.0f, 0.0f, 0.0f,
                                0.0f, 0.0f, 1.0f, 0.0f,
                                0.0f, 0.0f, 0.0f, 1.0f };
            RenderBatchSub04 *sub = static_cast<RenderBatchSub04 *>(owner->sub04);
            Fn4BECC0(xform, sub->field50, sub->field54, sub->field58); // 0x004BECC0

            float out[4];
            for (int k = 0; k < 4; ++k)
                out[k] = xform[k] * aux->vec78.x
                       + xform[k + 4] * aux->vec78.y
                       + xform[k + 8] * aux->vec78.z
                       + xform[k + 12] * aux->vec78.w;

            uint32_t local[16];
            memcpy(local, ownerBytes + 8, sizeof(local)); // rep movsd 16
            Fn4BED50(sub->field298, local, ownerBytes + 8,
                     ownerBytes + 0x18, xform, ownerBytes + 0x48, out); // 0x004BED50

            CopyVec4(&rec->fieldD0, ownerBytes + 0x98); // 0x008997A0

            float f = sub->field64;
            uint8_t *gain = static_cast<uint8_t *>(rec->fieldE0);
            rec->fieldE8 = (1.0f - f) * aux->gainC8
                         + *reinterpret_cast<float *>(gain + 0xE8) * f;
            rec->fieldEC = (1.0f - f) * aux->gainCC
                         + *reinterpret_cast<float *>(gain + 0xEC) * f;
            rec->fieldF0 = (1.0f - f) * aux->gainD0
                         + *reinterpret_cast<float *>(gain + 0xF0) * f;
            rec->fieldF4 = (1.0f - f) * aux->gainD4
                         + *reinterpret_cast<float *>(gain + 0xF4) * f;
        }
    }
}
}
