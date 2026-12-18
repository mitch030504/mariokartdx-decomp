// network_chunk4f - B17-net continuation slice 4c3.
// 0x005B billboard slot filler and 0x005C render command writer.
// Reconstructed from B17-net/lift/<VA>.c.
#include "mkdx/net/network_chunk4c3.h"
#include <cstring>
namespace mkdx {
    namespace net {
// Callees outside this slice, named as the batch mapping does.
extern void vfx_billboard_quad_copy(float *quad, void *slot);                        // 004C5460
extern void network__helper_005D9B00(float *quad, NetBillboardType *type,
                                    uint32_t context1C, NetBillboardRecord *record);  // 005D9B00
extern void vfx_particle_billboard_update(float *quad, void *slot, NetBillboardType *type,
                                         uint32_t context1C, NetBillboardRecord *record);  // 005D74E0
extern void vfx_particle_billboard_update_i(float *quad, NetBillboardType *type,
                                           uint32_t source);                         // 005D7990
extern void network__helper_005DA0D0(float *out, void *slot, uint32_t matrix,
                                    uint32_t scaleObject);                           // 005DA0D0
extern void vfx_billboard_quad_build_005D6DA0(float *quad, void *slot,
                                              NetBillboardType *type);              // 005D6DA0
extern void network__helper_005D98A0(float *quad, NetBillboardType *type);           // 005D98A0
namespace {

// fcom st(1); fnstsw ax; jp skip; fchs; skip:  (negate only when ordered)
float orderedNegate(float value, float other)
{
    const bool unordered = (value != value) || (other != other);
    return unordered ? value : -value;
}

// fcomp st(n); fnstsw ax; test ah,1; jne keep; fstp st(0); jmp done;
// keep: fstp st(1)
// C0 is set when the candidate is below the value underneath it.
float keepSmaller(float candidate, float current)
{
    return candidate < current ? candidate : current;
}

}  // namespace
// @lift 005BBA20
// @this ebx
// @class NetBillboardRecord
// @branches 18
// @indirect 0
// @extra 0x0, 0x28, 0x2C, 0x30, 0x1BC, 0x1C0, 0x1C4, 0x1C8
//
// Billboard slot filler, the sibling of 0x005BB770. Arguments:
//   [ebp+8]  records (0x1D4-stride), [ebp+0xC]  count,
//   [ebp+0x10] index array, [ebp+0x14] slot base, [ebp+0x18] slot stride,
//   [ebp+0x1C] context pointer, [ebp+0x20] type list, [ebp+0x24] context2.
// For each index it seeds the record quad (three zeros, w = 1.0) and walks up
// to 0x40 type entries, dispatching on the selector byte
// [type->field_00 + 0x5BBCA1] through the 8-entry jump table at 0x5BBC80.
// Each case fills part of the quad and advances the slot by the record kind's
// size. ST0 across the loop is the running value pushed by fldz.
void fillBillboardSlots_005BBA20(NetBillboardRecord *records, int32_t count,
                                 const uint32_t *indexArray, uint32_t slotBase,
                                 uint32_t slotStride, uint32_t context1C,
                                 NetBillboardList *list, uint32_t context24)
{
    (void)context24;  // read from EAX by cases 1, 2 and 6
    int32_t typeCount = (int32_t)list->count_10;
    if (typeCount - 0x40 >= 0)
        typeCount = 0x40;
    if (count <= 0)
        return;

    for (int32_t i = 0; i < count; ++i) {
        const uint32_t index = indexArray[i];
        NetBillboardRecord *record = reinterpret_cast<NetBillboardRecord *>(
            reinterpret_cast<uint8_t *>(records) + index * 0x1D4);
        uint8_t *slot = reinterpret_cast<uint8_t *>(uintptr_t(slotBase) + index * slotStride);

        // fldz; fst [record+0x1BC/0x1C0/0x1C4]; fld1; fstp [record+0x1C8]
        const float running = 0.0f;
        record->field_1BC = running;
        record->field_1C0 = running;
        record->field_1C4 = running;
        record->field_1C8 = 1.0f;

        for (int32_t j = 0; j != typeCount; ++j) {
            NetBillboardType *type = reinterpret_cast<NetBillboardType *>(
                uintptr_t(*reinterpret_cast<uint32_t *>(uintptr_t(list->array_14) + j * 4)));
            // Literal lift arithmetic: selector at [type->field_00 + 0x5BBCA1],
            // target at [selector*4 + 0x5BBC80].
            const uint32_t selector =
                *reinterpret_cast<const uint8_t *>(uintptr_t(type->field_00) + 0x5BBCA1);
            switch (selector) {
            case 0:  // 005BBAAE .. 005BBACD
                vfx_billboard_quad_copy(&record->field_1BC, slot);
                slot += 0x18;
                break;
            case 1:  // 005BBACF .. 005BBAF5
                // EAX = context2.
                network__helper_005D9B00(&record->field_1BC, type, context1C, record);
                slot += 0x58;
                break;
            case 2:  // 005BBAF7 .. 005BBB1D
                // EAX = context2.
                vfx_particle_billboard_update(&record->field_1BC, slot, type, context1C,
                                              record);
                slot += 0x4C;
                break;
            case 3:  // 005BBB1F .. 005BBB43
                // EAX = record.
                vfx_particle_billboard_update_i(&record->field_1BC, type, record->field_00);
                slot += 0x38;
                break;
            case 4:  // 005BBB45 .. 005BBB69
                // EAX = record, ECX = type.
                network__helper_005DA0D0(&record->field_1BC, slot, record->field_00,
                                         context1C);
                slot += 0x14;
                break;
            case 5: {  // 005BBB6B .. 005BBC2B, x87 body
                // By push order (LIKELY after every pop; the lift's operands
                // rotate):
                //   m0 = src[0]*rec[0x28], m1 = rec[0x2C]*src[1],
                //   m2 = rec[0x30]*src[2]
                //   three fcom st(1)/fnstsw/jp/fchs sign fixups (negate when
                //     ordered, keep when unordered) -> -m2, -m1, -m0
                //   two fcomp/test-ah-1/fstp-st(1) keep-or-swap pairs
                //   survivor stored at [slot+0x50], left in ST0.
                const float *src = reinterpret_cast<const float *>(uintptr_t(record->field_04));
                const float m0 = src[0] * record->field_28;
                const float m1 = record->field_2C * src[1];
                const float m2 = record->field_30 * src[2];
                const float n2 = orderedNegate(m2, running);
                const float n1 = orderedNegate(m1, running);
                const float n0 = orderedNegate(m0, running);
                const float pair0 = keepSmaller(n0 - n1, n0);  // LIKELY pairing
                const float pair1 = keepSmaller(n0 - n2, pair0);  // LIKELY pairing
                *reinterpret_cast<float *>(slot + 0x50) = pair1;
                // ESI = record, EDI = record->field_00, ST0 = pair1.
                vfx_billboard_quad_build_005D6DA0(&record->field_1BC, slot, type);
                slot += 0x78;
                break;
            }
            case 6:  // 005BBC2D .. 005BBC4F
                // ECX = record, EDX = context2.
                network__helper_005D98A0(&record->field_1BC, type);
                slot += 0x20;
                break;
            case 7:  // 005BBC4F
                // fstp st(0): drop the running value, no call, no advance.
                break;
            default:
                break;
            }
        }
    }
}
namespace {

// Push one item into a slot node's array when the node owns one.
void pushSlot(NetSlotNode *node, uint32_t item)
{
    if (node->field_04 != nullptr) {
        node->field_04[node->field_08] = item;
        node->field_08 += 1;
    }
}

// Copy the 4-dword header pair shared by the three command blocks.
void copyCommandBlockTail(NetCommandBlock *block, NetCarRecord *record,
                          NetCarAuxRecord *aux, const NetCommandDescriptor *descriptor,
                          uint32_t kind, uint32_t sizeField, bool copyRecordFields,
                          bool tailVectorSource)
{
    const uint32_t *const auxVector = reinterpret_cast<const uint32_t *>(aux->vector_00);

    block->field_2C = kind;
    for (int k = 0; k < 0x13; ++k)
        block->payload_30[k] = record->payload_28[k];
    block->field_7C = record->field_1C;
    block->field_80 = record->field_1C;
    block->field_0C = 8;
    block->field_10 = sizeField;
    block->field_84 = record->field_24;

    // rep movsd 0x10 from *aux
    for (int k = 0; k < 0x10; ++k)
        block->field_88[k] = auxVector[k];

    // four dwords at [aux+4]
    const uint32_t *const auxHeader = reinterpret_cast<const uint32_t *>(
        reinterpret_cast<uint8_t *>(aux) + 4);
    block->field_C8 = auxHeader[0];
    block->field_CC = auxHeader[1];
    block->field_D0 = auxHeader[2];
    block->field_D4 = auxHeader[3];

    const uint32_t *const descVector =
        reinterpret_cast<const uint32_t *>(uintptr_t(descriptor->field_18));
    block->field_D8 = descVector[0];
    block->field_DC = descVector[1];
    block->field_E0 = descVector[2];
    block->field_E4 = descVector[3];

    // rep movsd 0x20: normally *aux + 0x10 dwords, in the tail block aux itself.
    const uint32_t *const tailSource = tailVectorSource ? reinterpret_cast<const uint32_t *>(aux)
                                                        : auxVector + 0x10;
    for (int k = 0; k < 0x20; ++k)
        block->field_E8[k] = tailSource[k];

    block->field_168 = descriptor->field_14;
    if (copyRecordFields) {
        block->field_16C = record->field_7C;
        block->field_170 = record->field_80;
        block->field_174 = record->field_84;
        block->field_178 = record->field_88;
        block->field_17C = record->field_8C;
        block->field_180 = record->field_90;
        block->field_184 = record->field_94;
        block->field_188 = record->field_98;
    }
}

}  // namespace
// @lift 005C7010
// @this ebx
// @class NetCarRecord
// @branches 11
// @indirect 0
// @extra 0x8, 0x28
// @delegated 0x1C, 0x7C, 0x80, 0x84, 0x88, 0x8C, 0x90, 0x94, 0x98
//
// Render command writer (ret 0x18). Arguments:
//   [ebp+8] record, [ebp+0xC] aux record, [ebp+0x10] slot index,
//   [ebp+0x14] slot holder, [ebp+0x18] descriptor, [ebp+0x1C] packet.
// It shrinks the record's +0x8 count against its +0x10 capacity into +0x14,
// then emits command blocks: state 0 writes blocks 0 and 2, state 1 writes
// blocks 1 and 2, each registered with the holder's +0x140/+0x148 lists.
void emitRenderCommands_005C7010(NetCarRecord *record, NetCarAuxRecord *aux,
                                 NetSlotIndex *slotIndex, NetSlotHolder *holder,
                                 NetCommandDescriptor *descriptor,
                                 NetCommandPacket *packet)
{
    // fild [ebx+8]; fmul [esi+0x24]; call __ftol2
    const float auxScale = *reinterpret_cast<float *>(reinterpret_cast<uint8_t *>(aux) + 0x24);
    const int32_t scaled = __ftol2((float)record->field_08 * auxScale);
    const int32_t capacity = (int32_t)record->field_10;

    // sets cl / dec ecx / and eax, ecx then a signed min against +0x10.
    int32_t value = scaled < 0 ? scaled : 0;
    record->field_14 = (uint32_t)value;
    value = (value - capacity < 0) ? value : capacity;
    record->field_14 = (uint32_t)value;

    NetCommandBlock *first;
    if (record->field_01 == 0) {
        first = reinterpret_cast<NetCommandBlock *>(packet);
        copyCommandBlockTail(first, record, aux, descriptor, 0, record->field_10, true,
                             false);

        // register first with list +0x140, then with list +0x148
        const uint32_t item = slotIndex->field_118 * 0x10 + record->field_74;
        *reinterpret_cast<uint32_t *>(uintptr_t(record->field_74) +
                                      slotIndex->field_118 * 0x10 + 0xC) = 1;

        NetSlotNode *const node = holder->field_148;
        holder->field_14C = node;
        holder->field_148 = reinterpret_cast<NetSlotNode *>(uintptr_t(item));
        pushSlot(holder->field_140, item);
        pushSlot(node, reinterpret_cast<uint32_t>(uintptr_t(packet)));
        holder->field_148 = holder->field_14C;
        record->field_01 = 1;
    } else {
        first = reinterpret_cast<NetCommandBlock *>(
            reinterpret_cast<uint8_t *>(packet) + 0x18C);
        copyCommandBlockTail(first, record, aux, descriptor, 1, record->field_14, false,
                             false);

        const uint32_t item = slotIndex->field_118 * 0x10 + record->field_74;
        *reinterpret_cast<uint32_t *>(uintptr_t(record->field_74) +
                                      slotIndex->field_118 * 0x10 + 0xC) = 2;

        NetSlotNode *const node = holder->field_148;
        holder->field_14C = node;
        holder->field_148 = reinterpret_cast<NetSlotNode *>(uintptr_t(item));
        pushSlot(holder->field_140, item);
        pushSlot(node, reinterpret_cast<uint32_t>(uintptr_t(first)));
        holder->field_148 = holder->field_14C;
    }

    // Common tail: the block at +0x318 is always written.
    NetCommandBlock *const tail = reinterpret_cast<NetCommandBlock *>(
        reinterpret_cast<uint8_t *>(packet) + 0x318);
    copyCommandBlockTail(tail, record, aux, descriptor, 2, record->field_14, true, true);
    pushSlot(holder->field_148, reinterpret_cast<uint32_t>(uintptr_t(tail)));
    holder->field_148 = holder->field_14C;

    if (aux->field_74 != 0)
        record->field_24 ^= 1;
}
    }
}
