// vfx10.h - B14-fx continuation 10, group `vfx`.
// Layouts reached by this slice's reconstructions. Field offsets are the ones
// the lifted bodies prove; names are by role and marked LIKELY where no
// corpus class exists.
#pragma once

#include "common.h"
#include "guest/vfx.h"
#include "types.h"
#include "vfx3.h"
#include "vfx6.h"
#include "vfx9.h"

namespace mkdx::fx {

// ---------------------------------------------------------------------------
// 004CC740: owner of the draw dispatch (EAX -> EDI). The 4-dword blocks at
// +0x38 and +0xCC are alternate matrix sources selected by the state pair at
// [arg0+0x48C]/[arg0+0x490]; +0x114 is the render-slot value and +0x118 the
// per-instance scale of the draw offset.
// ---------------------------------------------------------------------------
struct VfxDrawDispatchOwnerA {
    uint8_t _reserved_00[0x38];   // +0x00
    float matrix_38[4];          // +0x38 alternate 1, copied when state pair = (2,1)
    uint8_t _reserved_48[0x84];   // +0x48
    float matrix_CC[4];          // +0xCC alternate 2, copied when state pair = (2,2)
    uint8_t _reserved_DC[0x38];   // +0xDC
    uint32_t slot_114;           // +0x114 render-slot value
    int32_t scale_118;           // +0x118 multiplied by the record's +0x74
};

// LIKELY: the flag block reached through sub_04->+0xF8 (004CC740, 004CD260,
// 004DACA0). The visibility byte is flags[offset_8C + offset_9C].
struct VfxFlagBlock {
    uint8_t _reserved_00[0x8C];   // +0x00
    uint32_t offset_8C;         // +0x8C
    uint8_t _reserved_90[0xC];    // +0x90
    uint32_t offset_9C;         // +0x9C
};

// LIKELY: sub-object at owner+0x04 of both dispatch owners.
struct VfxDrawSub04 {
    uint8_t _reserved_00[0xF8];   // +0x00
    VfxFlagBlock *flags_F8;     // +0xF8
    uint8_t field_100;          // +0x100
};

// LIKELY: sub-object at owner+0x08 of both dispatch owners.
struct VfxDrawSub08 {
    uint8_t _reserved_00[0x2C];   // +0x00
    uint32_t field_2C;          // +0x2C
    uint8_t _reserved_30[0xD0];   // +0x30
    uint8_t field_100;          // +0x100
    uint8_t _reserved_101[0x38B]; // +0x101
    int32_t state_48C;          // +0x48C
    int32_t substate_490;       // +0x490
};

// ---------------------------------------------------------------------------
// 004CD260: the same dispatch over a second owner view (EDI is the incoming
// owner). +0x00 is its vtable, +0x04/+0x08 two sub-object pointers, +0x2C the
// 0x60-stride record list and +0x40 its count.
// ---------------------------------------------------------------------------
struct VfxDrawDispatchOwnerB {
    uintptr_t *vtable_00;         // +0x00
    VfxDrawSub04 *sub_04;        // +0x04 0xF8-sub-object read by the dispatcher
    VfxDrawSub08 *sub_08;        // +0x08 0x100-sub-object read by the dispatcher
    uint8_t _reserved_0C[0x8];    // +0x0C
    uint32_t field_14;           // +0x14 passed through to the submit call
    uint8_t _reserved_18[0x8];    // +0x18
    void *array_20;              // +0x20 pushed to 004D99B0
    void *array_24;              // +0x24 pushed to 004D99B0 (indexed by a counter)
    int32_t limit_28;            // +0x28 loop guard
    uint8_t *records_2C;         // +0x2C 0x60-stride records, first +0x34
    uint8_t _reserved_30[0x10];   // +0x30
    int32_t count_40;            // +0x40 record count (times 0x60)
    uint8_t _reserved_44[0x2C];   // +0x44
    int32_t base_70;             // +0x70
    int32_t scale_74;            // +0x74
};

// ---------------------------------------------------------------------------
// 004CC740 / 004CD260: the record list passed in [ebp+8]. +0x2C heads the
// 0x60-stride records (first at +0x34) and +0x40 counts them; +0x00 is a
// vtable, +0x04/+0x08 sub-objects, +0x20/+0x24 the per-record arrays, +0x70/
// +0x74 the draw offset pair.
// ---------------------------------------------------------------------------
struct VfxDrawRecordList {
    uintptr_t *vtable_00;         // +0x00
    VfxDrawSub04 *sub_04;        // +0x04
    VfxDrawSub08 *sub_08;        // +0x08
    uint8_t _reserved_0C[0x8];    // +0x0C
    int32_t count_14;           // +0x14 per-record count (record +0x14)
    uint8_t _reserved_18[0x8];    // +0x18
    void *array_20;              // +0x20
    void *array_24;              // +0x24
    int32_t limit_28;            // +0x28
    uint8_t *records_2C;         // +0x2C
    uint8_t _reserved_30[0x10];   // +0x30
    int32_t record_count_40;     // +0x40
    uint8_t _reserved_44[0x2C];   // +0x44
    int32_t base_70;             // +0x70
    int32_t scale_74;            // +0x74
};

// LIKELY: the frame-state object passed as [ebp+0xC] to 004CD260: +0x00 is
// the index counter and +0x114/+0x118 the draw slot and scale.
struct VfxDrawFrameState {
    uint32_t index_00;          // +0x00
    uint8_t _reserved_04[0x110];  // +0x04
    uint32_t slot_114;          // +0x114
    int32_t scale_118;          // +0x118
};

// LIKELY: one 0x60-stride record of VfxDrawRecordList. Only +0x14 (element
// count) and +0x34 (payload base) are reached by the dispatchers.
struct VfxDrawRecord60 {
    uint8_t _reserved_00[0x14];   // +0x00
    int32_t count_14;           // +0x14 number of elements
    uint8_t _reserved_18[0x1C];   // +0x18
    uint32_t field_34;          // +0x34
    uint8_t _reserved_38[0x28];   // +0x38
};

// ---------------------------------------------------------------------------
// 004DACA0: the submit record (ESI, live-in). +0x04 is the queued flag and
// +0x10 the render-slot value copied into the caller's record.
// ---------------------------------------------------------------------------
struct VfxSubmitRecord {
    uint8_t _reserved_00[0x4];    // +0x00
    uint32_t queued_04;          // +0x04 cleared when the instance is submitted
    uint8_t _reserved_08[0x8];    // +0x08
    uint32_t slot_10;            // +0x10 render-slot value
};

// ---------------------------------------------------------------------------
// 005E70F0: clVfx asset-map node (EBX = [ebp+8]). +0x04 is the key and +0x28/
// +0x40 the two sub-records the insert walks.
// ---------------------------------------------------------------------------
struct VfxAssetNode {
    void *field_00;              // +0x00
    uint32_t key_04;             // +0x04 compared with the looked-up key
    uint8_t _reserved_08[0x20];   // +0x08
    uint8_t field_28;            // +0x28 first sub-record (address taken)
    uint8_t _reserved_29[0x17];   // +0x29
    uint8_t field_40;            // +0x40 second sub-record (address taken)
};

// Registry alias: notes/call_registry.tsv names 005E49C0
// calls_only_clVfx__dtor_005E49C0 while guest/vfx.h carries the other alias.
namespace guest {
inline AnyFn calls_only_clVfx__dtor_005E49C0;  // guest 0x005E49C0
} // namespace guest

// ---------------------------------------------------------------------------
// Reconstructed functions
// ---------------------------------------------------------------------------

// 005DBAE0: selector-driven billboard frame build.
void vfx_curve_billboard_frame(VfxCurveQuadOwner *owner, float *out);

// 004CC740 / 004CD260: per-record draw dispatchers.
void vfx_draw_dispatch_004CC740(VfxDrawDispatchOwnerA *self,
                                VfxDrawRecordList *list, uint32_t *index);
void vfx_draw_dispatch_004CD260(VfxDrawDispatchOwnerB *self,
                                uint32_t *elementPtr, VfxDrawFrameState *state);

// 004DACA0: visible/invisible submit split.
void vfx_submit_dispatch_004DACA0(uint8_t *owner, int32_t arg08,
                                  int32_t count, int32_t arg10,
                                  uint8_t *arg14, int32_t arg18,
                                  VfxDrawSub04 *arg1C, uint8_t *arg20,
                                  VfxSubmitRecord *out);

// 005E70F0: asset-map insert.
uint8_t *vfx_asset_map_insert_005E70F0(uint8_t *table, uint32_t value,
                                       uint8_t *owner);

} // namespace mkdx::fx
