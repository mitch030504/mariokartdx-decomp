// ---------------------------------------------------------------------------
// vertex_batch.h - 0x00513300, the 67 KB vertex-batch processor
//
// The guest function consumes an array of 0x1D4-byte records (index list ->
// record array), writes a packed per-record output stream (the output cursor
// advances by 6 * (*arg1) bytes per record), and installs up to two attribute
// writer callbacks per call.
//
// Names here are descriptive unless the comment says otherwise. The record and
// context layouts list only the offsets the lift actually touches; every field
// carries its guest offset so the self-check can match it.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>
#include "runtime_support.h"

namespace mkdx {

// Security cookie (0x00A57ABC) and the float->byte scale read at 0x00A176C8
// (the PE holds the double 255.0 there - CONFIRMED from the image).
extern uint32_t g_gsCookie;                 // 0x00A57ABC
extern const double g_floatToByteScale;     // 0x00A176C8

// Filename: the checker only sees "g_" globals declared in a header of the
// batch tree; both are defined in the host translation unit.

// Attribute writer signature, recovered from the six stack arguments pushed
// before `call dword ptr [ebp - 0x160]`:
//   [esp+4]  = record + 0x10 (destination sub-block)
//   [esp+8]  = record
//   [esp+0xC]  = context (ebx)
//   [esp+0x10] = destination base ([ebp - 0x140])
//   [esp+0x14] = 0 or 1 (which slot)
//   [esp+0x18] = *arg1 (stride count)
typedef void (*VertexAttributeWriter)(void *vertex, const void *record,
                                      void *context, void *dest,
                                      int slot, int strideCount);

// One 0x1D4-byte input record. LIKELY a vfx vertex: the function is fed by the
// vfx_* helpers and writes a packed colour/attribute stream. Only the offsets
// the lift touches are named.
struct VertexRecord {
    uint8_t  pad00[0x28];
    float    field28;            // +0x28
    float    field2C;            // +0x2C
    float    field30;            // +0x30
    uint8_t  pad34[0x2C];
    float    field60;            // +0x60  weight consumed by 0x008990F0
    uint8_t  pad64[0xD8];
    float    matrix13C[16];       // +0x13C..+0x178  (4x4 float block)
};

// The object behind ebx. Its +0x358 vertex format indexes the attribute-count
// table at 0x009B3E48 = {1,2,2,2,2,2,...}; +0x380/+0x3B8 select one of five
// writers through the 0x00523AA4 jump table.
struct VertexBatchContext {
    uint8_t  pad00[0x34];
    uint32_t flags34;           // +0x34  dispatch key (low bits, bit 4 masked)
    uint8_t  pad38[0x30];
    uint32_t field68;           // +0x68  selects the alternate per-record block
    uint8_t  pad6C[0x4];
    uint32_t field70;           // +0x70  fade mode (compared with 1)
    float    weight74;          // +0x74
    float    weight78;          // +0x78
    uint8_t  pad7C[0x2A0];
    uint32_t field31C;          // +0x31C second dispatch key
    uint8_t  pad320[0x38];
    uint32_t format358;         // +0x358 vertex format (indexes 0x009B3E48)
    uint8_t  pad35C[0x24];
    uint32_t selector380;       // +0x380 used when ...
    uint8_t  pad384[0x34];
    uint32_t selector3B8;       // +0x3B8 ... this one is used instead
    uint8_t  pad3BC[0x28];
    float    field3E4;          // +0x3E4
    float    field3E8;          // +0x3E8
    float    field3EC;          // +0x3EC
    float    field3F0;          // +0x3F0
};

// 0x00513300. ABI: 7 stack arguments plus the record array in ECX; the callee
// pops the arguments (ret 0x1C).
void ProcessVertexBatch(VertexRecord *records, const uint32_t *arg1,
                        int32_t count, const int32_t *indexList,
                        void *destBase, void *source, VertexBatchContext *ctx,
                        void *arg7);

} // namespace mkdx
