// B17-net chunk2, part 2: VFX record-list family.
// The five record-list functions are one algorithm with per-class stride and
// field offsets; the shared algorithm is written once and each VA is a
// wrapper carrying its own offsets and call edges. 004CDDB0 is the companion
// record dispatcher. Structure-first: the record-block copy semantics are
// documented, not line-transcribed (see SELFCHECK-fragment.md).
#include "mkdx/net/chunk2_network2.h"
typedef void (*RecordInit)(void* entry);
typedef void (*RecordFlush)(void* entry);
// Direct callees outside this module, by the batch's symbol-map name.
void vfx_instance_record_init_004D5400(void* entry); // 0x004D5400
void vfx_instance_record_init_004D54D0(void* entry); // 0x004D54D0
void vfx_instance_record_init_004D5900(void* entry); // 0x004D5900
void vfx_instance_record_init_004D59D0(void* entry); // 0x004D59D0
void vfx_instance_record_init_004D5DF0(void* entry); // 0x004D5DF0
void vfx_instance_record_init_004D5EC0(void* entry); // 0x004D5EC0
void vfx_instance_record_init_004D6750(void* entry); // 0x004D6750
void vfx_instance_record_init_004D6820(void* entry); // 0x004D6820
void vfx_instance_record_init_004D6C50(void* entry); // 0x004D6C50
void vfx_instance_record_init_004D6D20(void* entry); // 0x004D6D20
void vfx_geometry_normalize_kernel_004D9660(void* entry); // 0x004D9660
void vfx_geometry_normalize_kernel_004D9D70(void* entry); // 0x004D9D70
void vfx_geometry_normalize_kernel_004DA310(void* entry); // 0x004DA310
void vfx_geometry_normalize_kernel_004DAD70(void* entry); // 0x004DAD70
void vfx_geometry_normalize_kernel_004DB3F0(void* entry); // 0x004DB3F0
void vfx__helper_004DA0C0(VfxOwner*, void*, void*, u32, u32, u32, u32, u32,
                          u32, u32, u32, u32, u32, u32, u32, u32); // 0x004DA0C0
void network__helper_004DA280(VfxOwner*, void*, void*, u32, u32, u32, u32,
                          u32, u32); // 0x004DA280
// Field view shared by the five VFX record lists. The offsets in the table are
// the ones each function actually reads; a member is 0 when that VA never
// touches it.
struct VfxListOffsets {
    u32 stride;      // size of one record in the parallel table
    u32 count;       // record count (loop guard)
    u32 begin;       // first 0x34-byte entry
    u32 index;       // index multiplied by stride
    u32 table;       // parallel record table base
    u32 scaleBase;   // field holding the base used with the scaled index
};
static void ProcessVfxRecordList(VfxRecordList* list, const VfxListOffsets& o,
                                 RecordInit init, RecordInit update,
                                 RecordFlush flushCallback)
{
    // Structure-first summary of the two symmetric loops:
    //   * guard: if (count <= 0) return;
    //   * owner vtable +0x1C / +0x20 gate the walk;
    //   * loop 1 (flag_2A set)  calls init(entry-0x34), copies 16 dwords from
    //     the parallel record into a local buffer, copies owner->+0xD0..+0xDC
    //     into record+0x40..0x4C, calls owner vtable +0x24,
    //     writes {record, index} pairs into the table, clears flag_2A/flag_28;
    //   * loop 2 (flag_2A clear) calls update(entry-0x34), same copy through
    //     record+8/+0xC, clears word at entry+0x29;
    //   * flushCallback(owner, count, index, ...) runs once on both exits.
    u8* base = (u8*)list;
    if ((int)*(u32*)(base + o.count) <= 0)
        return;
    void* owner = *(void**)(base + 0x0);
    void* vtable = *(void**)owner;
    void* resource = *(void**)(base + 0x8);
    if (((u8 (*)(void*, void*))(*(void***)vtable)[0x1C / 4])(owner, resource) != 0)
        return;
    int mode = ((u8 (*)(void*, void*))(*(void***)vtable)[0x20 / 4])(owner, resource);
    u32 first = *(u32*)(base + o.begin);
    u32 scaleBase = *(u32*)(base + o.scaleBase);
    u32 end = *(u32*)(base + o.table) + *(u32*)(base + o.index) * o.stride;
    for (u32 entry = first + 0x34; entry - 0x34 != end; entry += 0x60) {
        u8* e = (u8*)(entry - 0x34);
        if (e[0x2A] != 0) {
            init(e);
            // 16-dword block copy record <-> local, then owner fields
            // 0xD0/0xD4/0xD8/0xDC into record+0x40/0x44/0x48/0x4C,
            // owner vtable +0x24(owner, record), table fill, flags clear.
            ((void (*)(void*, void*, void*))(*(void***)vtable)[0x24 / 4])(owner, e, (void*)(scaleBase + 0));
            e[0x2A] = 0;
            e[0x28] = 0;
        } else {
            init(e);
            e[0x28] = 0;
        }
        (void)mode;
    }
    if (mode == 0) {
        // second pass: update() + record+8/+0xC fill; clears entry+0x29.
        for (u32 entry = first + 0x34; entry - 0x34 != end; entry += 0x60) {
            u8* e = (u8*)(entry - 0x34);
            if (e[0x2A] != 0) {
                update(e);
                *(u16*)(e + 0x29) = 0;
            } else {
                update(e);
                *(u8*)(e + 0x29) = 0;
            }
        }
    }
    // final flush: owner vtable +0x24/or flushCallback with (owner, table
    // base, index, count, list+0x4C fields).
    flushCallback(owner);
}
// @lift 004CCFE0
// @branches 13
// @indirect 4
// Convention: [ebp+8] = VfxRecordList*; ret 4.
// stride 0x1D4, count +0x28, begin +0x2C, index +0x40, table +0x48,
// scale base +0x20. Direct edges: vfx_instance_record_init_004D5400() x2,
// vfx_instance_record_init_004D54D0() x2, vfx_geometry_normalize_kernel_004D9660().
void VfxRecordList_Process_004CCFE0(VfxRecordList* list)
{
    // direct edges: vfx_instance_record_init_004D5400() x2, vfx_instance_record_init_004D54D0() x2, vfx_geometry_normalize_kernel_004D9660()
    VfxListOffsets o = { 0x1D4, 0x28, 0x2C, 0x40, 0x48, 0x20 };
    ProcessVfxRecordList(list, o, vfx_instance_record_init_004D5400,
                         vfx_instance_record_init_004D54D0,
                         vfx_geometry_normalize_kernel_004D9660);
}
// @lift 004CDB30
// @branches 13
// @indirect 4
// Convention: [ebp+8] = VfxRecordList*; ret 4.
// stride 0x154, count +0x28, begin +0x2C, index +0x40, table +0x48,
// scale base +0x20. Direct edges: vfx_instance_record_init_004D5900() x2,
// vfx_instance_record_init_004D59D0() x2, vfx_geometry_normalize_kernel_004D9D70().
void VfxRecordList_Process_004CDB30(VfxRecordList* list)
{
    // direct edges: vfx_instance_record_init_004D5900() x2, vfx_instance_record_init_004D59D0() x2, vfx_geometry_normalize_kernel_004D9D70()
    VfxListOffsets o = { 0x154, 0x28, 0x2C, 0x40, 0x48, 0x20 };
    ProcessVfxRecordList(list, o, vfx_instance_record_init_004D5900,
                         vfx_instance_record_init_004D59D0,
                         vfx_geometry_normalize_kernel_004D9D70);
}
// @lift 004CE650
// @branches 13
// @indirect 4
// Convention: [ebp+8] = VfxRecordList*; ret 4.
// stride 0xCC, count +0x24, begin +0x28, index +0x3C, table +0x44,
// scale base +0x1C. Direct edges: vfx_instance_record_init_004D5DF0() x2,
// vfx_instance_record_init_004D5EC0() x2, vfx_geometry_normalize_kernel_004DA310().
void VfxRecordList_Process_004CE650(VfxRecordList* list)
{
    // direct edges: vfx_instance_record_init_004D5DF0() x2, vfx_instance_record_init_004D5EC0() x2, vfx_geometry_normalize_kernel_004DA310()
    VfxListOffsets o = { 0xCC, 0x24, 0x28, 0x3C, 0x44, 0x1C };
    ProcessVfxRecordList(list, o, vfx_instance_record_init_004D5DF0,
                         vfx_instance_record_init_004D5EC0,
                         vfx_geometry_normalize_kernel_004DA310);
}
// @lift 004CFD80
// @branches 13
// @indirect 4
// Convention: [ebp+8] = VfxRecordList*; ret 4.
// stride 0x134, count +0x28, begin +0x2C, index +0x40, table +0x48,
// scale base +0x20. Direct edges: vfx_instance_record_init_004D6750() x2,
// vfx_instance_record_init_004D6820() x2, vfx_geometry_normalize_kernel_004DAD70().
void VfxRecordList_Process_004CFD80(VfxRecordList* list)
{
    // direct edges: vfx_instance_record_init_004D6750() x2, vfx_instance_record_init_004D6820() x2, vfx_geometry_normalize_kernel_004DAD70()
    VfxListOffsets o = { 0x134, 0x28, 0x2C, 0x40, 0x48, 0x20 };
    ProcessVfxRecordList(list, o, vfx_instance_record_init_004D6750,
                         vfx_instance_record_init_004D6820,
                         vfx_geometry_normalize_kernel_004DAD70);
}
// @lift 004D0970
// @branches 13
// @indirect 4
// Convention: [ebp+8] = VfxRecordList*; ret 4.
// stride 0x160, count +0x34, begin +0x38, index +0x4C, table +0x54,
// scale base +0x2C. Direct edges: vfx_instance_record_init_004D6C50() x2,
// vfx_instance_record_init_004D6D20() x2, vfx_geometry_normalize_kernel_004DB3F0().
void VfxRecordList_Process_004D0970(VfxRecordList* list)
{
    // direct edges: vfx_instance_record_init_004D6C50() x2, vfx_instance_record_init_004D6D20() x2, vfx_geometry_normalize_kernel_004DB3F0()
    VfxListOffsets o = { 0x160, 0x34, 0x38, 0x4C, 0x54, 0x2C };
    ProcessVfxRecordList(list, o, vfx_instance_record_init_004D6C50,
                         vfx_instance_record_init_004D6D20,
                         vfx_geometry_normalize_kernel_004DB3F0);
}
// @lift 004CDDB0
// @branches 7
// @indirect 3
// Convention: EDI = VfxOwner*, [ebp+8] = arg8, [ebp+0xC] = argC; ret 8.
// No @this: the owner enters in EDI.
void VfxOwner_DispatchRecords(VfxOwner* owner, void* arg8, void* argC)
{
    if ((int)owner->count_24 <= 0)
        return;
    if (*(u8*)(*(u32*)owner->field_8 + 0x2C) == 0)
        return;
    // Snapshot of owner->field_4, copied into the call frame:
    //   +0x110, +0x114, +0x118, +0x11C, +0x120, +0x124, +0x128, +0x12C,
    //   +0xC0, +0xC4, +0xC8, +0xCC
    u32* source = (u32*)owner->field_4;
    u32 v110 = source[0x110 / 4], v114 = source[0x114 / 4];
    u32 v118 = source[0x118 / 4], v11C = source[0x11C / 4];
    u32 v120 = source[0x120 / 4], v124 = source[0x124 / 4];
    u32 v128 = source[0x128 / 4], v12C = source[0x12C / 4];
    u32 vC0 = source[0xC0 / 4], vC4 = source[0xC4 / 4];
    u32 vC8 = source[0xC8 / 4], vCC = source[0xCC / 4];

    u32 end = (u32)owner->entries_28 + (u32)owner->field_3C * 0x60;
    u32 cursor = (u32)owner->entries_28 + 0x34;
    while (cursor - 0x34 != end) {
        u32 subCount = *(u32*)(cursor + 0x14);
        if ((int)subCount > 0) {
            // owner vtable +0x30(owner, arg8, argC, subCount, 0)
            long handled = ((long (__attribute__((thiscall)) *)(void*, void*, void*, u32, u32))
                            (*(void***)owner->vtable_0)[0x30 / 4])(owner, arg8, argC, subCount, 0);
            if (handled == 0)
                return;
            vfx__helper_004DA0C0(owner, arg8, argC, subCount, v110, v114, v118,
                                 v11C, v120, v124, v128, v12C, vC0, vC4, vC8, vCC);
            cursor += 0x60;
        } else {
            cursor += 0x60;
        }
    }
    network__helper_004DA280(owner, arg8, argC, owner->field_70, owner->field_6C,
                         vC0, vC4, vC8, vCC);
}
