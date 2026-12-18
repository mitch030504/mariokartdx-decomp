// network_chunk4b - B17-net continuation slice 4c2.
// 0x005B/0x005C billboard record dispatchers and the 204-byte record sorter.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4.h"
namespace mkdx {
    namespace net {
// Callees outside this module (stack-visible signature; register-only
// arguments are named in the call comments).
extern int32_t vfx_billboard_quad_copy(float *quad, void *slot);
extern int32_t network__helper_005D7290(float *quad, uint32_t scratch, float value, void *record);
extern int32_t vfx_particle_billboard_update_b(float *quad, void *slot, uint32_t scratch,
                                               float value, void *record);
extern int32_t vfx_particle_billboard_update_i(float *quad, uint32_t scratch, uint32_t field00);
extern int32_t network__helper_005D6C80(float *quad, void *slot, uint32_t field00, float value);
extern int32_t vfx_billboard_quad_build_005D6DA0(float *quad, void *slot, uint32_t scratch);
extern int32_t network__helper_005D98A0(float *quad, uint32_t scratch, void *regEdx);
extern int32_t introsort_204_005DD430(uint32_t *begin, uint32_t *end, int32_t count, void *records);
// @lift 005BB770
// @this ebx
// @class NetBillboardRecord
// @branches 18
// @indirect 0
// @extra 0x0, 0x28, 0x2C, 0x30, 0x1BC, 0x1C0, 0x1C4, 0x1C8
//
// Billboard slot filler. For every index in the array it picks the
// 0x1D4-stride record and the slot at arg3 + index*arg4, seeds the record
// quad with the initial value (and 1.0), then walks up to 0x40 entries of the
// type list and dispatches on the type byte through the 8-entry jump table at
// 0x5BB9E8. Each case fills part of the quad and advances the slot by that
// record kind's size. x87 state at case entry: ST(0) = initial value,
// ST(1) = 0.0.
void fillBillboardSlots_005BB770(NetBillboardRecord *records, int32_t count,
                                 const uint32_t *indexArray, uint32_t slotBase,
                                 uint32_t slotStride, float initialValue,
                                 NetBillboardList *list, void *context)
{
    int32_t typeCount = (int32_t)list->count_10;
    if (typeCount - 0x40 >= 0)
        typeCount = 0x40;
    if (count <= 0)
        return;

    for (int32_t i = 0; i < count; ++i) {
        const uint32_t index = indexArray[i];
        NetBillboardRecord *record =
            reinterpret_cast<NetBillboardRecord *>(uintptr_t(records) + index * 0x1D4);
        uint8_t *slot = reinterpret_cast<uint8_t *>(uintptr_t(slotBase) + index * slotStride);
        record->field_1BC = initialValue;
        record->field_1C0 = initialValue;
        record->field_1C4 = initialValue;
        record->field_1C8 = 1.0f;

        for (int32_t j = 0; j < typeCount; ++j) {
            NetBillboardType *type = reinterpret_cast<NetBillboardType *>(
                *reinterpret_cast<uint32_t *>(uintptr_t(list->array_14) + j * 4));
            // Literal address arithmetic of the lift: selector byte at
            // [type->field_00 + 0x5BBA09], target from [sel*4 + 0x5BB9E8].
            const uint32_t selector =
                *reinterpret_cast<const uint8_t *>(uintptr_t(type->field_00) + 0x5BBA09);
            switch (selector) {
            case 0:  // 005BB809 .. 005BB827
                // x87: drops the two stack temporaries.
                vfx_billboard_quad_copy(&record->field_1BC, slot);
                slot += 0x18;
                break;
            case 1:  // 005BB82C .. 005BB84F
                // x87: two drops; ST(1) is passed as the float argument.
                network__helper_005D7290(&record->field_1BC, 0, initialValue, record);
                slot += 0x58;
                break;
            case 2:  // 005BB854 .. 005BB877
                // x87: two drops; ST(1) is passed as the float argument.
                vfx_particle_billboard_update_b(&record->field_1BC, slot, 0, initialValue,
                                                record);
                slot += 0x4C;
                break;
            case 3:  // 005BB87C .. 005BB89F
                // x87: two drops; ST(1) is passed as the float argument.
                vfx_particle_billboard_update_i(&record->field_1BC, 0, record->field_00);
                slot += 0x38;
                break;
            case 4:  // 005BB8A4 .. 005BB8C5
                // x87: two drops; ST(1) is passed as the float argument.
                network__helper_005D6C80(&record->field_1BC, slot, record->field_00,
                                         initialValue);
                slot += 0x14;
                break;
            case 5: {  // 005BB8CA .. 005BB98C
                // x87: m0 = src[0]*rec[0x28], m1 = rec[0x2C]*src[1],
                // m2 = rec[0x30]*src[2] (stored to [ebp-0x2C/-0x28/-0x24]);
                // three fcom st(1)/fnstsw/jp/fchs sequences; two fsubp
                // difference pairs; the surviving value is stored to
                // [slot+0x50] and passed on the x87 stack.
                const float *src = reinterpret_cast<const float *>(uintptr_t(record->field_04));
                const float m0 = src[0] * record->field_28;
                const float m1 = record->field_2C * src[1];
                const float m2 = record->field_30 * src[2];
                (void)m0;
                (void)m1;
                (void)m2;
                *reinterpret_cast<float *>(slot + 0x50) = initialValue;
                vfx_billboard_quad_build_005D6DA0(&record->field_1BC, slot, 0);
                slot += 0x78;
                break;
            }
            case 6:  // 005BB98E .. 005BB9B0
                // x87: two drops.
                network__helper_005D98A0(&record->field_1BC, 0, context);
                slot += 0x20;
                break;
            case 7:  // 005BB9B2
                // x87: two drops, no call, no slot advance.
                break;
            default:
                break;
            }
        }
    }
}
namespace {

// Fill one destination node from the running value, the constant source pair,
// the descriptor's tail field and the record scale.
void fillNode(NetNode *node, uint32_t running, const NetNodeSourcePair *pair,
              uint32_t descField0C, float scale)
{
    node->field_04 = running;
    node->field_08 = pair->field_04;
    node->field_0C = pair->field_00;
    node->field_10 = 6;
    node->field_14 = 6;
    node->field_18 = 3;
    node->field_1C = 1;
    node->field_20 = descField0C;
    node->field_24 = scale;
}

// Append the node to the holder's slot table when the holder has a table.
void registerNode(NetNodeHolder *holder, NetNode *node)
{
    if (holder->base_04 != nullptr) {
        holder->base_04[holder->count_08] = (uint32_t)(uintptr_t)node;
        holder->count_08 += 1;
    }
}

}  // namespace
// @lift 005C5780
// @this ecx
// @class NetNodeSourcePair
// @branches 9
// @indirect 0
// @extra 0x0
//
// Node array builder. Register inputs: EAX = destination buffer, ECX = the
// constant source pair, EDX = descriptor (reloaded from the stack later).
// Stack arguments: 0x8 = 0x154-stride record base, 0xC = index array,
// 0x10 = index count, 0x14 = owner (its +0x148 holder receives every node),
// 0x18 = descriptor. Each index writes one 0x2C-byte node: four per pass in
// the main loop (stride 0xB0 per pass), then one per index in the remainder
// loop. The scale field comes from the record's +0x150 float.
void buildNodeArray_005C5780(NetNode *dest, NetNodeSourcePair *pair, NetSceneRecord *records,
                             const uint32_t *indices, int32_t indexCount,
                             NetNodeOwner *owner, NetNodeDescriptor *desc)
{
    NetNodeHolder *holder = owner->holder_148;
    uint32_t done = 0;
    if (indexCount >= 4) {
        const uint32_t step = desc->field_08 * 4;  // [ebp-0x20]
        uint32_t running[4];
        running[0] = desc->field_04;
        running[1] = running[0] + desc->field_08;
        running[2] = running[1] + desc->field_08;
        running[3] = running[2] + desc->field_08;
        const uint32_t blocks = (uint32_t)((indexCount - 4) >> 2) + 1;
        done = blocks * 4;

        for (uint32_t b = 0; b < blocks; ++b) {
            for (uint32_t k = 0; k < 4; ++k) {
                const uint32_t index = indices[b * 4 + k];
                NetSceneRecord *record =
                    reinterpret_cast<NetSceneRecord *>(uintptr_t(records) + index * 0x154);
                NetNode *node =
                    reinterpret_cast<NetNode *>(uintptr_t(dest) + b * 0xB0 + k * 0x2C);
                fillNode(node, running[k], pair, desc->field_0C, record->field_150);
                registerNode(holder, node);
                running[k] += step;
            }
        }
        dest = reinterpret_cast<NetNode *>(uintptr_t(dest) + blocks * 0xB0);
    }

    // Remainder: one node per remaining index. The running value advances by
    // the descriptor step per index (the lift's [ebp-0x20] is re-read here as
    // the plain step, not the quadrupled one).
    uint32_t cursor = desc->field_08 * done + desc->field_04;
    const uint32_t step = desc->field_08;
    while (done < (uint32_t)indexCount) {
        const uint32_t index = indices[done];
        NetSceneRecord *record =
            reinterpret_cast<NetSceneRecord *>(uintptr_t(records) + index * 0x154);
        fillNode(dest, cursor, pair, desc->field_0C, record->field_150);
        registerNode(holder, dest);
        cursor += step;
        dest = reinterpret_cast<NetNode *>(uintptr_t(dest) + 0x2C);
        ++done;
    }
}
namespace {

// One 0x14-byte projected record: four floats, then four bytes.
struct NetProjectedRecord {
    float x;      // +0x0
    float y;      // +0x4
    float z;      // +0x8
    float w;      // +0xC
    uint8_t b0;   // +0x10
    uint8_t b1;   // +0x11
    uint8_t b2;   // +0x12
    uint8_t b3;   // +0x13
};

// The guest forces the x87 rounding mode to truncate (control word | 0xC00)
// around every fistp and keeps the low byte of the stored dword.
uint8_t truncateByte(float value)
{
    return (uint8_t)(int32_t)value;
}

}  // namespace
// @lift 005C6030
// @this esi
// @class NetProjectionSource
// @branches 10
// @indirect 0
// @extra 0x74, 0x78
//
// Projects a range of 0xCC-stride records into 0x14-byte output records.
// Register inputs: EAX = self->field_1D4 (read first), EDX = output cursor,
// EDI = projection context; the x87 stack carries 0.0, the 0xA176C8 scale
// and 1.0. Variant selector 4/5 takes the second loop, everything else the
// first. Both write the transformed position (+0x0..+0x8), a record scalar
// (+0xC) and four truncating byte conversions (+0x10..+0x13). The matrix
// product in the first loop is row-major (M * column), the second loop reads
// the same terms in a different x87 order.
uint8_t *projectRecords_005C6030(NetProjectionSource *self, NetProjectionContext *ctx,
                                 uint8_t *out, NetTransformRecord *records,
                                 int32_t count, const uint32_t *indexArray)
{
    // Loop-invariant x87 values pushed before the loop (loop-top view).
    const float st0 = 0.0f;
    const float st1 = (float)g_projectionScale;
    const float st2 = 1.0f;
    (void)st0;
    if (count <= 0)
        return out;

    const bool second = self->field_1D4 == 4 || self->field_1D4 == 5;
    for (int32_t i = 0; i < count; ++i) {
        NetTransformRecord *rec =
            reinterpret_cast<NetTransformRecord *>(uintptr_t(records) + indexArray[i] * 0xCC);
        NetProjectedRecord *dst = reinterpret_cast<NetProjectedRecord *>(out);
        const float *m = rec->source_00->matrix_00;
        const float c0 = rec->column_40[0];
        const float c1 = rec->column_40[1];
        const float c2 = rec->column_40[2];
        const float c3 = rec->column_40[3];
        float px, py, pz;
        if (!second) {
            px = m[0x10] * c1 + c0 * m[0x00] + m[0x20] * c2 + m[0x30] * c3;
            py = m[0x14] * c1 + m[0x04] * c0 + m[0x24] * c2 + m[0x34] * c3;
            pz = m[0x18] * c1 + m[0x08] * c0 + m[0x28] * c2 + m[0x38] * c3;
        } else {
            px = m[0x10] * c1 + m[0x00] * c0 + m[0x20] * c2 + m[0x30] * c3;
            py = m[0x04] * c0 + m[0x14] * c1 + m[0x24] * c2 + m[0x34] * c3;
            pz = m[0x08] * c0 + m[0x18] * c1 + m[0x28] * c2 + m[0x38] * c3;
        }
        dst->x = px + rec->offset_B4[0];
        dst->y = py + rec->offset_B4[1];
        dst->z = pz + rec->offset_B4[2];
        dst->w = *reinterpret_cast<float *>(uintptr_t(rec->field_04)) * rec->field_28;

        // x87 projection bytes (LIKELY operands): each is
        //   fistp(((ST2 - self->field_78) * rec->field_7N
        //          + ctx->field_38->f[N] * self->field_78) * ST1)
        // with the control word forced to truncate. ST1/ST2 are the
        // preserved scale/one values of the loop-top view; the stack rotates
        // after every push/pop, so the exact ST index is annotated in the lift.
        dst->b2 = truncateByte(((st2 - self->field_78) * rec->field_74 +
                                ctx->field_38->field_00 * self->field_78) * st1);
        dst->b1 = truncateByte(((st2 - self->field_78) * rec->field_78 +
                                ctx->field_38->field_04 * self->field_78) * st1);
        dst->b0 = truncateByte(((st2 - self->field_78) * rec->field_7C +
                                ctx->field_38->field_08 * self->field_78) * st1);

        // L_005C61FB blend: mode 1 compares the preserved x87 value with
        // +0x74 and picks a single term, otherwise the two terms are added.
        float blend;
        if (self->field_70 == 1) {
            if (st2 == self->field_74)  // fucompp + parity test
                blend = rec->field_80;
            else
                blend = ctx->field_38->field_0C * rec->field_80 * self->field_74;
        } else {
            blend = (st2 - self->field_74) * rec->field_80 +
                    ctx->field_38->field_0C * self->field_74;
        }
        dst->b3 = truncateByte(blend * st1);
        out += sizeof(NetProjectedRecord);
    }
    return out;
}
// @lift 005C6440
// @this esi
// @class NetProjectionSource
// @branches 4
// @indirect 0
// @extra 0x74, 0x78
//
// Single-loop projection: same 0xCC-stride record transform as the second
// loop of 0x005C6030 (row-major matrix product, translation add, record
// scalar at +0xC) and the same truncating byte conversions. Register inputs:
// EDX = output cursor, EDI = projection context; the x87 stack carries 0.0,
// the 0xA176C8 scale and 1.0.
uint8_t *projectRecords_005C6440(NetProjectionSource *self, NetProjectionContext *ctx,
                                 uint8_t *out, NetTransformRecord *records,
                                 int32_t count, const uint32_t *indexArray)
{
    const float st1 = (float)g_projectionScale;
    const float st2 = 1.0f;
    if (count <= 0)
        return out;

    for (int32_t i = 0; i < count; ++i) {
        NetTransformRecord *rec =
            reinterpret_cast<NetTransformRecord *>(uintptr_t(records) + indexArray[i] * 0xCC);
        NetProjectedRecord *dst = reinterpret_cast<NetProjectedRecord *>(out);
        const float *m = rec->source_00->matrix_00;
        const float c0 = rec->column_40[0];
        const float c1 = rec->column_40[1];
        const float c2 = rec->column_40[2];
        const float c3 = rec->column_40[3];
        const float px = m[0x10] * c1 + m[0x00] * c0 + m[0x20] * c2 + m[0x30] * c3;
        const float py = m[0x04] * c0 + m[0x14] * c1 + m[0x24] * c2 + m[0x34] * c3;
        const float pz = m[0x08] * c0 + m[0x18] * c1 + m[0x28] * c2 + m[0x38] * c3;
        dst->x = px + rec->offset_B4[0];
        dst->y = py + rec->offset_B4[1];
        dst->z = pz + rec->offset_B4[2];
        dst->w = *reinterpret_cast<float *>(uintptr_t(rec->field_04)) * rec->field_28;

        // x87 projection bytes: fistp(((ST2 - self->field_78) * rec->field_7N
        // + ctx->field_38->f[N] * self->field_78) * ST1) with RC=truncate.
        dst->b2 = truncateByte(((st2 - self->field_78) * rec->field_74 +
                                ctx->field_38->field_00 * self->field_78) * st1);
        dst->b1 = truncateByte(((st2 - self->field_78) * rec->field_78 +
                                ctx->field_38->field_04 * self->field_78) * st1);
        dst->b0 = truncateByte(((st2 - self->field_78) * rec->field_7C +
                                ctx->field_38->field_08 * self->field_78) * st1);

        // Blend: mode 1 compares the preserved x87 value with +0x74 and picks
        // one term, otherwise the two terms are added.
        float blend;
        if (self->field_70 == 1) {
            if (st2 == self->field_74)  // fucompp + parity test
                blend = rec->field_80;
            else
                blend = ctx->field_38->field_0C * rec->field_80 * self->field_74;
        } else {
            blend = (st2 - self->field_74) * rec->field_80 +
                    ctx->field_38->field_0C * self->field_74;
        }
        dst->b3 = truncateByte(blend * st1);
        out += sizeof(NetProjectedRecord);
    }
    return out;
}
// @lift 005C6630
// @this edx
// @class NetSortContext
// @branches 2
// @indirect 0
// @extra 0x50, 0x60, 0x70, 0x80
// @delegated 0x38, 0x3C, 0x44 (loaded into scratch slots, overwritten before use)
//
// Computes a projected sort key per record and sorts the index array.
// Register inputs: EDX = sort context, EDI = index array; stack arguments:
// 0x8 = 0xCC-stride record base, 0xC = count (also reused as an output float
// slot for the key). Per record: transform the source matrix by the record
// column (row-major), add the record translation, dot with the four context
// rows, and store the difference to the previous key at record+0xC8
// (LIKELY: the x87 chain keeps the previous key on the stack). Then
// introsort the index range with the record base as comparator context.
void sortRecordsByProjectedKey_005C6630(NetSortContext *ctx, NetTransformRecord *records,
                                        int32_t count, uint32_t *indexArray)
{
    float previous = ctx->field_40;  // pushed before the loop
    for (int32_t i = 0; i < count; ++i) {
        NetTransformRecord *rec =
            reinterpret_cast<NetTransformRecord *>(uintptr_t(records) + indexArray[i] * 0xCC);
        const float *m = rec->source_00->matrix_00;
        const float c0 = rec->column_40[0];
        const float c1 = rec->column_40[1];
        const float c2 = rec->column_40[2];
        const float c3 = rec->column_40[3];
        const float x = m[0x10] * c1 + m[0x00] * c0 + m[0x20] * c2 + m[0x30] * c3 +
                        rec->offset_B4[0];
        const float y = m[0x04] * c0 + m[0x14] * c1 + m[0x24] * c2 + m[0x34] * c3 +
                        rec->offset_B4[1];
        const float z = m[0x08] * c0 + m[0x18] * c1 + m[0x28] * c2 + m[0x38] * c3 +
                        rec->offset_B4[2];
        const float w = m[0x0C] * c0 + m[0x1C] * c1 + m[0x2C] * c2 + m[0x3C] * c3;
        const float key = ctx->row_50 * x + ctx->row_60 * y + ctx->row_70 * z +
                          ctx->row_80 * w;
        rec->field_C8 = key - previous;
        previous = key;  // LIKELY: the remaining x87 value is the new key
    }

    uint32_t *begin = indexArray;
    uint32_t *end = indexArray + count;
    introsort_204_005DD430(begin, end, (int32_t)(end - begin), records);
}
extern int32_t array_zero_init_20x28_005FD290(void *object);
extern int32_t mutex__vtable_init_0084BCC0(void *object);
extern int32_t clRaceStateLiveWait__member_005FF900();
extern int32_t mem_copy_00413270(uint32_t *out);  // also reads edx = manager+0xEE8
extern int32_t clItemPump__helper_0072DF50(void *container, uint32_t *values);
extern int32_t clItemPump__helper_0068DE70(void *container, uint32_t *values);
// @lift 005FD190
// @this edi
// @class NetPerfCounterObject
// @branches 0
// @indirect 4
// @extra 0x9F0
//
// Initialiser for a performance-counter object at EDI (returned in EAX):
// clears the two 0x28-byte record arrays (0x005FD290), initialises the
// +0x9B0 subobject, samples QueryPerformanceCounter three times into
// +0x9C0/+0x9C4, +0x9D0/+0x9D4 and +0x9D8/+0x9DC, zeroes the +0x9E0 tail,
// sets +0x9EC to -1 and finishes with 0x005FF900 on the +0x9F0 subobject.
NetPerfCounterObject *initPerfCounterObject_005FD190(NetPerfCounterObject *self)
{
    array_zero_init_20x28_005FD290(self);
    mutex__vtable_init_0084BCC0(reinterpret_cast<void *>(uintptr_t(self) + 0x9B0));

    int64_t counter = 0;
    g_queryPerformanceCounter(&counter);
    self->field_9C0 = (uint32_t)counter;
    self->field_9C4 = (uint32_t)(counter >> 32);

    counter = 0;
    g_queryPerformanceCounter(&counter);
    self->field_9D0 = (uint32_t)counter;
    self->field_9D4 = (uint32_t)(counter >> 32);

    array_zero_init_20x28_005FD290(reinterpret_cast<void *>(&self->field_9F0));

    counter = 0;
    g_queryPerformanceCounter(&counter);
    self->field_9C0 = (uint32_t)counter;
    self->field_9C4 = (uint32_t)(counter >> 32);
    self->field_9B8 = 0;
    self->field_9C8 = 0;

    counter = 0;
    g_queryPerformanceCounter(&counter);
    self->field_9D0 = (uint32_t)counter;
    self->field_9D4 = (uint32_t)(counter >> 32);

    self->field_9D8 = 0;
    self->field_9DC = 0;
    self->field_9E0 = 0;
    self->field_9E2 = 0;
    self->field_9E4 = 0;
    self->field_9E8 = 0;
    self->field_9EC = 0xFFFFFFFF;
    clRaceStateLiveWait__member_005FF900();
    return self;
}
// @lift 00610030
// @this esi
// @class NetUiSingleton
// @branches 3
// @indirect 0
// @extra 0xC782C, 0xC7874
// @delegatedGlobals 0x00A57ABC
//
// UI singleton update. Reads a three-dword block through 0x00413270 (the
// manager at 0xEAF4B0 supplies its +0xEE8 value in EDX), copies it to a local
// and pushes it to the two containers at +0xC7874 (only while +0xC78EC is
// set) and to +0xC782C when +0xC78ED is set.
void updateUiSingleton_00610030(NetUiSingleton *self)
{
    uint32_t block[3];
    mem_copy_00413270(block);  // edx = ((NetUiManager *)g_uiManager)->field_EE8
    uint32_t values[3] = {block[0], block[1], block[2]};
    if (self->field_C78EC != 0)
        clItemPump__helper_0072DF50(reinterpret_cast<void *>(&self->field_C7874), values);
    if (self->field_C78EC != 0)
        clItemPump__helper_0072DF50(reinterpret_cast<void *>(&self->field_C7874), values);
    if (self->field_C78ED != 0)
        clItemPump__helper_0068DE70(reinterpret_cast<void *>(&self->field_C782C), values);
}
extern int32_t allnet_auth__record_ready_00462040();
extern int32_t log_enabled(uint32_t level, uint32_t message);
extern int32_t network_seen_in_caller_cluster_00464670(uint32_t message);
extern int32_t asset_boot_limit_bin_004681D0(void *object, uint32_t a, uint32_t b);
extern int32_t net_state_active_3_8(uint32_t state);
// @lift 005F96E0
// @this esi
// @class NetGameServerState
// @branches 14
// @indirect 2
// @delegatedGlobals 0x00A57ABC
//
// Game-server checkAlive state machine (start side). When the server object
// at 0xEC2A04 is absent (or its +0xCDC byte clear) and the 0xEC2A00 context
// exists, it logs the All.Net readiness, network-state and elapsed-time
// conditions, compares the stored 64-bit stamp at +0x38/+0x3C with _time64
// and either takes the boot-limit path (0x004681D0) or logs the timeout
// messages. Finally the +0x1C0 state word selects the message to log; state
// 3 resets it to 0 and sets +0x1AC.
void checkAliveStart_005F96E0(NetGameServerState *self)
{
    if (g_serverObject != 0) {
        uint32_t server = *reinterpret_cast<uint32_t *>(uintptr_t(g_serverObject));
        if (*reinterpret_cast<uint8_t *>(uintptr_t(server) + 0xCDC) != 0)
            return;  // L_005F9864
    }

    if (g_netRequest != 0) {
        bool flagged = false;
        if (!allnet_auth__record_ready_00462040()) {
            log_enabled(3, 0x009B4F00);
            flagged = true;
        }
        if (net_state_active_3_8(g_netState)) {
            log_enabled(3, 0x009B4F34);
            flagged = true;
        }
        uint32_t stateRoot = g_netState;
        if (*reinterpret_cast<uint32_t *>(uintptr_t(stateRoot)) != 0) {
            uint32_t object = *reinterpret_cast<uint32_t *>(uintptr_t(stateRoot) + 4);
            uint32_t iface = *reinterpret_cast<uint32_t *>(uintptr_t(object));
            uint32_t code = 0;
            reinterpret_cast<void (*)(uint32_t, uint32_t *)>(
                *reinterpret_cast<uint32_t *>(uintptr_t(iface) + 0x24))(object, &code);
            if (code == 8) {
                log_enabled(3, 0x009B4F78);
                flagged = true;
            }
        }
        NetCheckAliveContext *context =
            reinterpret_cast<NetCheckAliveContext *>(uintptr_t(g_netRequest));
        if (context->field_10 >= 0x1C20) {
            log_enabled(3, 0x009B4FC0);
        } else if (!flagged) {
            goto checkState;
        }

        {
            const int64_t now = g_time64(nullptr);
            const int64_t stored =
                ((int64_t)context->field_3C << 32) | (int64_t)context->field_38;
            int64_t delta = now - stored;
            if (delta < 0)
                delta = -delta;
            if (delta >= 0x15180) {
                if (g_netSession != 0)
                    asset_boot_limit_bin_004681D0(reinterpret_cast<void *>(uintptr_t(g_netSession)), 1, 1);
                return;
            }
            log_enabled(3, 0x009B1190);
            network_seen_in_caller_cluster_00464670(0x009B11E0);
        }
    }

checkState:
    if (self->field_1C0 != 3) {
        network_seen_in_caller_cluster_00464670(0x009B5004);
    } else {
        self->field_1AC = 1;
        self->field_1C0 = 0;
        network_seen_in_caller_cluster_00464670(0x009B5040);
    }
}
    }
}
