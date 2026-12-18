// clTaskBaseCont7.cpp - see include/mkdx/core/clTaskBaseCont7.h.
//
// Continuation of the clTaskBase group (cont-task7-cltask, B09-core). Each
// function carries its @lift VA and the measured shape annotations; the
// reconstruction keeps the guest's exact compare signedness, field widths and
// uninitialised values.
#include "mkdx/core/clTaskBaseCont7.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// 008ACF50 - decodes the packed lobby configuration stream into the 0x638-byte
// record at [0x00EC6700 + index*0x638] (symbol map: member of clTaskBase,
// cdecl, no role recovered; no `this` in the lift).
#
// 0x8AFBF0 is asked first; a non-positive answer is returned unchanged. The
// selector pair [0xEC5F34]/[0xEC5F35] must both be 1, otherwise a negative
// error code is returned (the exact per-value codes are the guest's).
#
// The stream starts at 0xEC5F36 and is a chain of 4-byte records
// {opcode at -1, three parameter bytes, continue byte at +3}. The opcode is
// dispatched through the 0x8AD188 jump table (21 entries; only some are
// handled) and writes option bytes of the record at +0x75..+0x88. Two opcodes
// consult 0x8AF050 with the lobby index first.
#
// ---------------------------------------------------------------------------
// 0089B220 / 0089B7B0 - adjust the offset block (symbol map: clTaskBase member,
// stdcall with two arguments, no role recovered).
//
// The first delta arrives in eax, the second in ecx; [ebp+8] is the block and
// [ebp+0xC] the second delta again. Every listed dword becomes 0 when it is
// -1, otherwise it grows by one of the two deltas. 0x89A690 is refreshed with
// the +0x58 sub-object first, and the tail call 0x89C2C0 receives both deltas
// plus the block and its result is returned biased by the block's +0x04.
// The two functions are the same routine with a different field set.
// ---------------------------------------------------------------------------
static u32 AdjustOffset(u32 value, u32 delta)
{
    return (value == 0xFFFFFFFF) ? 0 : value + delta;
}
// ---------------------------------------------------------------------------
// 00635E60 - fills a slot record and drives the render-object update
// (symbol map: member of clTaskBase, stdcall with two arguments, no role
// recovered).
//
// [ebp+8] is the node and [ebp+0xC] a float; a second object arrives in edi
// and is kept as `this`. A negative node+0xC8 ends the function. The first
// zero of the 16-entry table at node+0xDC receives a freshly allocated
// 0x27C-byte object (0x943374; 0x6EB810 pairs it with edi): its +0x218 takes
// node+0xD0 with the remainder mod 3 at +0x21C, and slot+4 takes its +0x50.
// The slot's vtable +0x20 is called with 1.0f and the [edi+0xD0] chain's
// +0x340 table is consulted with node+0xC8.
#
// ---------------------------------------------------------------------------
// 00625AB0 - builds the asset-slot table (symbol map: clTaskBase member, cdecl,
// no role recovered; the lift shows no `this` register, so it is reconstructed
// as a free function).
//
// Five 0x4C-byte records are constructed over the element constructor
// 0x433DC0 (0x433E00 is the element destructor handed to the unwind). For each
// record i the i-th path pointer of the table at 0xAA1BE8 is looked up in the
// asset map (0x433E10). The eight bytes of the record's name field at +0x3C
// are then expanded into eight dwords holding the running byte sum, stopping
// at the first zero byte.
//
// The 0x140-byte descriptor table at 0x9BC7F0 (pairs {record index, name
// index}) then walks the array pointed to by 0xEAEDA4: each pair releases the
// dword at the cursor, allocates name[index]*12 bytes, copies that many
// 12-byte elements from the record's +0x44 (or +0x18 past it when non-null)
// plus the running-sum slot, and stores the count in the parallel dword array
// at +0xA0. The guest counts descriptors in pairs of two (a loop counter is
// reset every second descriptor); the walk is written flat. The +0x140 byte
// of the array owner is set when the table is complete.
//
// 0x943374 / 0x94365C / 0x9434CC / 0x943658 are the allocator and the
// allocation-failure handler slots; 0x943480 releases an element.
// ---------------------------------------------------------------------------
// @lift 00625AB0
// @branches 8
// @indirect 5
void BuildAssetSlotTable()
{
    u8 records[5][0x4C];       // [ebp-0x230]
    u32 nameSums[5][8];        // [ebp-0xb0]

    // [ebp-0xb0] plus the 0x9C bytes after it are zeroed.
    nameSums[0][0] = 0;
    Memset((u8 *)nameSums + 4, 0, 0x9C);
    ArrayConstruct(records, 0x4C, 5, (void (*)(void *))0x00433DC0, (void *)0x00433E00);

    for (u32 i = 0; i < 5; ++i) {
        asset_map_lookup_or_open(*(void **)(0x00AA1BE8 + i * 4));
        u32 sum = 0;
        for (s32 j = 0; j < 8; ++j) {
            u8 b = records[i][0x3C + j];
            nameSums[i][j] = sum;
            sum += b;
            if (b == 0)
                break;
        }
    }

    u32 *dest = (u32 *)g_assetSlotArray;
    for (u32 *desc = (u32 *)0x009BC7F0; desc < (u32 *)0x009BC930; desc += 2) {
        u32 slot = *dest;
        if (slot != 0) {
            --g_objectCount;
            ((void (*)(u32))g_freeObjectFn)(slot);
            *dest = 0;
        }

        u32 index = desc[0];
        u32 sub = desc[1];
        u8 *record = (u8 *)records + index * 0x4C;
        u32 count = record[0x3C + sub];
        u32 bytes = count * 12;
        // mul sets OF when the product leaves 32 bits; the guest then passes
        // -1 to the allocator (the standard size-overflow guard).
        u32 allocArg = (count > 0x15555555) ? 0xFFFFFFFF : bytes;

        ++g_objectCount;
        u32 mem = ((u32 (*)(u32))g_allocFn)(allocArg);
        if (mem == 0) {
            // Allocation-failure path through the handler slots (roles of the
            // arguments are not established; the constants are the guest's).
            ((void (*)(u32, u32))g_freeListFn)(0, 0);
            ((void (*)(void *, void *, u32, u32))g_insertFn)(
                (void *)0xEAB8A0, (void *)0xA10178, allocArg, g_objectCount);
            ((void (*)(u32, void *, void *, u32))g_registerFn)(
                0, (void *)0xEAB8A0, (void *)0xA10168, 0x51000);
        }
        *dest = mem;

        u32 src = *(u32 *)(record + 0x44);
        if (src != 0)
            src += 0x18;
        Memcpy((void *)mem, (void *)(src + nameSums[index][sub] * 12), bytes);
        dest[0xA0 / 4] = count;
        ++dest;
    }
    *(u8 *)(g_assetSlotArray + 0x140) = 1;
    ArrayUnwind(records, 0x4C, 5, (void (*)(void *))0x00433E00);
}
// ---------------------------------------------------------------------------
// 006A6880 - effect gate / handle update (symbol map: clTaskBase member,
// thiscall, no role recovered).
//
// The guest receives `this` in ecx and immediately copies it to ebx, so the
// @this annotation is ecx (the register the ABI uses) and the offsets reached
// through the copy are listed in @extra.
//
// Two latches: +0x97A is set once the +0x964 sub-object's first pointer and
// its +4 byte are live, 0x6CAF80 accepts the boot manager and the +0x984
// timer has reached 120.0. The same conditions (without 0x6CAF80) arm the
// device flags +0x16C/+0x165. Past 600.0 (0xA17D18) or with +0xF00 set the
// node is torn down: 0x725070 starts the request, the handle's vtable +0x14
// is dispatched with (0x2126088E, 2), and the +0x884 sub-object is closed
// (state 0x0D, +0x975 set, +0x988 clear) unless 0x725450 vetoes it. The
// normal path dispatches the +0x54 object of the render device and the
// 12-entry handle table indexed by [0xEB8FA8] + 2*result of 0x6A32B0.
// ---------------------------------------------------------------------------
// @lift 006A6880
// @this ecx
// @class clTaskBase
// @branches 30
// @indirect 2
// @extra 0x7C,0x964,0x975,0x97A,0x97C,0x984,0x988,0xF00
// @delegated 0x114 (reached through the +0x964 sub-object, not through this)
void clTaskBase::UpdateEffectGate()
{
    DeviceContext *device = (DeviceContext *)g_deviceContext;

    if (field97Ab == 0 && field964 != 0) {
        u32 *sub = (u32 *)field964;
        if (sub[0] != 0 && *(u8 *)((u8 *)sub + 4) != 0 &&
            Sub6CAF80((void *)g_bootManagerA) != 0 && field984f >= g_angleScale120)
            field97Ab = 1;
    }

    if (field97Ab == 0 && field964 != 0) {
        u32 *sub = (u32 *)field964;
        if (sub[0] != 0 && *(u8 *)((u8 *)sub + 4) != 0 && field984f >= g_angleScale120) {
            device->deviceWord16C = 1;
            device->deviceFlag165 = 1;
        }
    }

    // 0x006A691C: a NaN timer fails both float tests, as the guest's C0/C3
    // checks do.
    if (!(g_effectGateLimit > field984f) && fieldF00b == 0)
        goto teardown;    // L_006A6A63
    if (field97Ab != 0)
        goto teardown;

    {
        u32 *request = (u32 *)field964;
        u32 *sub = request ? (u32 *)*request : 0;
        if (sub == 0 || *(u8 *)((u8 *)sub + 0x114) == 0 ||
            (sub != 0 && *((u8 *)request + 4) != 0))
            return;    // L_006A6AF0

        StartIfReady(request);
        sub = (u32 *)*((u32 *)field964);
        if (sub != 0)
            *(u8 *)((u8 *)sub + 0x39) = 1;

        if (g_renderDevice != 0) {
            u32 *dev = (u32 *)g_renderDevice;
            if (dev[0x58 / 4] != 0) {
                u32 *link = (u32 *)((u8 *)dev + 0x54);
                u32 *owner = (u32 *)link[1];
                u32 *obj = (u32 *)owner[0];
                u8 (*fn)(void) = (u8 (*)(void))obj[2];
                if (fn() == 0 && Sub8F0B00() != 0)
                    Sub8F0E60(0);
            }
        }

        u32 index = g_handleIndex;
        // [ebp-0x38] is never written by the guest: slot 0 stays uninitialised.
        u32 handles[13];
        handles[1] = 0x6C3;
        handles[2] = 0x6C4;
        handles[3] = 0x6C5;
        handles[4] = 0x6C6;
        handles[5] = 0x6C7;
        handles[6] = 0x6C8;
        handles[7] = 0xFFFFFFFF;
        handles[8] = 0xFFFFFFFF;
        handles[9] = 0xFFFFFFFF;
        handles[10] = 0xFFFFFFFF;
        handles[11] = 0x12;
        handles[12] = 0x13;

        u32 result = Sub6A32B0((void *)field97C);
        if (g_renderDevice != 0)
            ForwardToSub4B75D0((void *)g_renderDevice, 0x22, 0, 8); // ecx=0, edx=8
        u32 handle = handles[result + index * 2];
        if (handle == 0xFFFFFFFF)
            return;
        // ecx carries 0x10 when the index is 5, 0 otherwise.
        CHandleInit76A3F0(handle, 0);
        return;
    }

teardown:    // L_006A6A63
    {
        u32 *node = (u32 *)field964;
        if (*node != 0 && *((u8 *)node + 4) != 0) {
            u32 *sub = (u32 *)*node;
            if (sub != 0) {
                if (*(u8 *)((u8 *)sub + 0x114) != 0) {
                    u32 *owner = (u32 *)((u8 *)sub + 0xD4);
                    u32 *obj = (u32 *)*owner;
                    void (*fn)(u32, u32) = (void (*)(u32, u32))obj[0x14 / 4];
                    fn(0x2126088E, 2);
                }
                *((u8 *)node + 4) = 0;
            }
            u32 *live = (u32 *)*((u32 *)field964);
            if (live != 0)
                *(u8 *)((u8 *)live + 0x39) = 0;
            return;
        }

        u32 *sub = (u32 *)*node;
        if (sub != 0 && Sub725450((u8 *)sub + 0x7C) != 0)
            return;

        Sub6BCA30((u8 *)this + 0x884);
        field7C = 0x0D;
        field975b = 1;
        field988b = 0;
    }
}
// ---------------------------------------------------------------------------
// 006027D0 - appends menu-slot records to the array at +0x7C (symbol map:
// clTaskBase member, thiscall, no role recovered).
//
// The count at +0xA7C is pre-incremented for every record; a record is 0x14
// bytes {vtable/buffer, flags, param, size, tail}. The first record is always
// the 0x9B58EC entry with flags 3, param 0x1F4, size 0x9C and tail -1. When
// +0x44 is 2 (the menu is already staged) two more records point at the
// embedded buffers +0xA84 and +0xA8C and the function reports true. Otherwise
// 0x608640 is asked for a result: on result 3 it clamps the +0x70 counter of
// the device table entry to [0,3], hands the selected 0x9B58FC..0x9B5914
// string through the 0x9433D4 dispatcher, converts the digit run of the
// +0xA8C text and stages the node (+0x48 = 1, +0x44 = 2, +0x70 = 0). The
// fallback appends the 0x9B58A4/0x9B58D0 records and reports false.
// ---------------------------------------------------------------------------
// @lift 006027D0
// @this edi
// @class clTaskBase
// @branches 6
// @indirect 2
bool clTaskBase::AppendMenuEntries()
{
    u32 *device = (u32 *)g_deviceContext;
    u32 *table = (u32 *)(device[0x190 / 4] + 0x30);   // [ebp-4]

    auto appendSlot = [&](u32 vt, u32 flags, u32 param, u32 size, u32 next) {
        ++fieldA7C;
        MenuSlot *slot = (MenuSlot *)((u8 *)this + 0x7C + fieldA7C * 0x14);
        slot->slotParam = param;
        slot->slotSize = size;
        slot->slotVtable = vt;
        slot->slotFlags = flags;
        slot->slotNext = next;
    };

    appendSlot(0x009B58EC, 3, 0x1F4, 0x9C, 0xFFFFFFFF);

    if (field44 == 2) {
        appendSlot((u32)((u8 *)this + 0xA84), 0xFFFFFFFF, 0x1F4, 0xB6, 0xFFFFFFFF);
        appendSlot((u32)((u8 *)this + 0xA8C), 0xFFFFFFFF, 0x1F4, 0xD0, 0xFFFFFFFF);
        return true;
    }

    u32 result = Sub608640();    // [0xEC2A04] arrives in eax
    if (result == 3 && field44 != 2) {
        s32 level = (s32)*(u32 *)(*(u32 *)(table[1]) + 0x70);
        if (level > 3)
            level = 3;
        else if (level < 0)
            level = 0;

        static const u32 handlers[4] = {0x009B58FC, 0x009B5904, 0x009B590C, 0x009B5914};
        ((void (*)(u32, u32, u32, u32))0x009433D4)(
            (u32)((u8 *)this + 0xA84), 4, 0x009B591C, handlers[level]);

        u32 count = Sub6087C0((u8 *)this + 0xA8C);
        u32 converted = Sub608740(count);
        ((void (*)(u32, u32, u32, u32))0x009433D4)(
            (u32)((u8 *)this + 0xA8C), 0x24, 0x009B5924, converted);

        u16 *text = (u16 *)((u8 *)this + 0xA8C);
        u16 *end = text;
        while (*end != 0)
            ++end;
        ConvertDigitRun(text, (s32)(end - text));

        field48 = 1;
        field44 = 2;
        field70 = 0;
        return true;
    }

    appendSlot(0x009B58A4, 0x13, 0x1F4, 0x270, 0xFFFF0000);
    thread_wait_and_release_006085D0(g_deviceContextAlt);
    appendSlot(0x009B58D0, 0xFFFFFFFF, 0x1F4, 0xB6, 0xFFFFFFFF);
    appendSlot(0x009B58D0, 0xFFFFFFFF, 0x1F4, 0xD0, 0xFFFFFFFF);
    return false;
}
// ---------------------------------------------------------------------------
// 006F53A0 - copies the configuration of [0xEAEE5C] into [0xEAEEB8] and
// derives its gate bytes (symbol map: clTaskBase member, cdecl, no role
// recovered; the lift shows no `this` register).
//
// The copy is block-wise: 0x86 dwords from +0x231C to the target's +0x56C,
// the +0xBC/+0xC0/+0xC4 triplet to +0x940, the +0xD4 word to +0x93C, the
// +0x22C8/+0xE4/+0xE8/+0x2270 words to +0x4C0..+0x4BC, two 0x14-dword arrays
// from +0x2278/+0x22CC to +0x4CC/+0x51C, 0x50 dwords from +0x25AC to +0x7FC,
// the +0x9C word to +0x950 and 0x1E dwords from +0x2534 to +0x784.
//
// Derived words: +0x4B8 counts the rows of the +0x760 table (8-byte stride)
// selected by the byte table 0x6F5610 (only selector 5 has a non-zero byte)
// whose first byte is set, minus 3; +0x94C counts the non-zero even bytes of
// the five +0x672 records, minus 1. Ten 5-byte gate records at +0x954 compare
// the array behind [0xEAEEC4] with 100 (signed), and for each of the ten
// -1-terminated index lists at 0xA918EC a byte at +0x986 records whether every
// listed array element is >= 100.
// ---------------------------------------------------------------------------
// @lift 006F53A0
// @branches 21
// @indirect 0
void SyncConfigState()
{
    ConfigSource *src = (ConfigSource *)g_configSource;
    ConfigTarget *dst = (ConfigTarget *)g_configTarget;

    for (int i = 0; i < 0x86; ++i)
        dst->field56C[i] = src->field231C[i];

    dst->field940 = src->fieldBC;
    dst->field944 = src->fieldC0;
    dst->field948 = src->fieldC4;
    dst->field93C = src->fieldD4;
    dst->field4C0 = src->field22C8;
    dst->field4C4 = src->fieldE4;
    dst->field4C8 = src->fieldE8;
    dst->field4BC = src->field2270;

    for (int i = 0; i < 0x14; ++i) {
        dst->field4CC[i] = src->field2278[i];
        dst->field51C[i] = src->field22CC[i];
    }

    // Selector loop over the 0x86 rows of the +0x760 table: the selector
    // starts at -117 and the 17-entry byte table only applies to 0..0x10.
    static const u8 selectorCase[17] = {
        0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
    };  // 0x6F5610, jump table 0x6F5608 = {0x6F54AC, 0x6F54A4}
    u32 present = 0;
    u32 selector = 0xFFFFFF8B;
    u8 *row = src->field760;
    for (u32 n = 0x86; n != 0; --n) {
        if (selector <= 0x10 && selectorCase[selector] != 0 && row[0] > 0)
            ++present;
        row += 8;
        ++selector;
    }
    dst->field4B8 = present - 3;

    // Non-zero even bytes of five 12-byte records, minus one.
    u32 evenNonZero = 0;
    const u8 *rec = src->field672[0];
    for (int k = 0; k < 5; ++k) {
        for (int j = 0; j < 6; ++j) {
            if (rec[2 * j - 2] != 0)
                ++evenNonZero;
        }
        rec += 0xC;
    }
    dst->field94C = evenNonZero - 1;

    for (int k = 0; k < 0x14; ++k) {
        for (int j = 0; j < 4; ++j)
            dst->field7FC[k * 4 + j] = src->field25AC[k * 4 + j];
    }

    dst->field950 = src->field9C;

    for (int k = 0; k < 0x1E; ++k)
        dst->field784[k] = src->field2534[k];

    // Five comparisons per record against the array behind [0xEAEEC4].
    const u32 *gateArray = (const u32 *)*(const u32 *)g_gateSourceC;
    u32 index = 0xC;
    u8 *gate = dst->field954;
    for (int k = 0; k < 0xA; ++k) {
        for (int j = 0; j < 5; ++j)
            gate[j] = (s32)gateArray[index - 2 + j] >= 100;
        index += 0x14;
        gate += 5;
    }

    // One pass byte per -1-terminated index list (each entry checks the
    // element one past the index it names, as the lift does).
    for (u32 slot = 0; slot < 0xA; ++slot) {
        const u32 *list = (const u32 *)((const u32 *)g_gateIndexTable)[slot];
        u32 elem = list[0];
        u8 pass = 1;
        if (elem != 0xFFFFFFFF) {
            do {
                if ((s32)gateArray[elem + 1] < 100) {
                    pass = 0;
                    break;
                }
                elem = list[1];
                ++list;
            } while (elem != 0xFFFFFFFF);
        }
        dst->field986[slot] = pass;
    }
}
// ---------------------------------------------------------------------------
// 00652D63 - adjusts the effect parameter at owner+0x3CC and writes a 3-word
// vector into a slot reached through owner+0xCC (symbol map: clTaskBase
// member, cdecl, no role recovered).
//
// This is a continuation entry: the lift starts at a label, not a prologue,
// so the incoming x87 st(0), the caller stack qword at [esp+0x48] and the
// dword at [esp+0x60] are modelled as parameters. The ambiguous x87 stack
// model was settled by disassembling the PE bytes (notes/f00652D63.bin):
//
//   r  = clamp08012(stack48)                    (x87 min/max sequence)
//   p  = fmod(r, 2.0) * inSt0
//   y  = p + 1.0
//   f  = owner[0x3CC]
//   delta = (y == 1.0) ? y - f : fmod(clamp08012(stack48), 2.0) * 0.01
//   f  = f + delta; owner[0x3CC] = f
//   v  = (f > 5.0) ? 5.0 : f; owner[0x3CC] = v
//   vec = {0.0 * v, stack60 * v, 0.0 * v}
//   absE = (gate[0x20] < 0) ? -gate[0x20] : gate[0x20]
//   Sub40F960(converted, vec, absE)             (out in eax, source in ecx)
//   slot = [[owner+0xCC] + 0x6C] + 0x4C
//   Sub40F9C0(converted, vec, slot)             (self in ecx, out in eax)
//   slot[0..2] = vec[0..2]; tail call 0x652F6A
//
// The clamp sequence returns the value itself for NaN: an unordered compare
// never selects a constant.
// ---------------------------------------------------------------------------
// @lift 00652D63
// @branches 8
// @indirect 0
void AdjustEffectParam(u32 *owner, u32 *gate, float inSt0, double stack48,
                       float stack60)
{
    auto clamp08012 = [](double v) {
        if (v < g_clampLow08)
            return g_clampLow08;
        if (v > g_clampHigh12)
            return g_clampHigh12;
        return v;
    };

    float value = inSt0;                          // [esp+0x10]
    float r = (float)clamp08012(stack48);
    float scaled = (float)CrtFmod(r, g_modTwo) * value;
    float y = scaled + 1.0f;

    float f = *(float *)((u8 *)owner + 0x3CC);
    float delta = y - f;                          // [esp+0x20]
    if (y != 1.0f)
        delta = (float)CrtFmod((float)clamp08012(stack48), g_modTwo) * (float)g_scale001;

    f += delta;
    *(float *)((u8 *)owner + 0x3CC) = f;
    float v = (f > g_limitFive) ? g_limitFive : f;
    *(float *)((u8 *)owner + 0x3CC) = v;

    float zeroScaled = (float)(g_zeroDoubleA176A0 * (double)v);
    float vec[3];
    vec[0] = zeroScaled;                          // [esp+0x5C]
    vec[1] = stack60 * v;                         // [esp+0x60]
    vec[2] = zeroScaled;                          // [esp+0x64]

    float e = *(float *)((u8 *)gate + 0x20);
    float absE = (e < 0.0f) ? -e : e;             // fchs only taken for 0 > e

    u8 converted[0x158];                         // out buffer [esp+0x1B8]
    Sub40F960(converted, vec, absE);
    u32 *chain = (u32 *)*(u32 *)((u8 *)owner + 0xCC);
    u32 *slot = (u32 *)(chain[0x6C / 4] + 0x4C);
    Sub40F9C0(converted, vec, slot);
    slot[0] = ((u32 *)vec)[0];
    slot[1] = ((u32 *)vec)[1];
    slot[2] = ((u32 *)vec)[2];
    Sub652F6A();    // eax/ecx/edx carry vec[0..2], esi the slot
}
// ---------------------------------------------------------------------------
// 006CF1B0 - menu-binding table updater (symbol map: helper of clTaskBase,
// stdcall with one stack argument; the argument points at the node, which the
// guest keeps in edi).
//
// The node's +0x964 owner is notified (0x6727E0) and polled (0x671F10); when
// the poll fails the function returns that false result. Otherwise the
// counter at +0xBC is decremented, a ready query (0x672750) selects the
// +0xC44 sub-object (or null), and the +0xB4 float is refreshed from the id at
// +0xC4: 12.0 for 0x6D, for 0x83 either the +0x160 float of [0xEAEE9C] or
// 0.5, times the 60.0 double at 0xA17738, and 30.0 for every other id. When
// the counter ran out, the sub-object's vtable +0x6C is called and a match
// with +0x2B4 hands (sub->+0x50, 0) to 0x6CF730.
//
// The tail maintains the 10-entry 0x10-byte binding table at [0xEAEE5C]+0x2F0
// ({key0, key1, count, extra}): a (key, value) pair from the sub-object's
// +0x48/+0x44 (or -1) and 0x6CECD0's result is counted, a free slot (-1 key)
// is filled, and the extra count of the entries whose key is 8 or 0x48/0x4B/
// 0x66/0x67 (the zero bytes of the 0x6CF3EC selector table) is bumped. The
// +0x83 state increments the counter again on exit.
// ---------------------------------------------------------------------------
// @lift 006CF1B0
// @this edi
// @class clTaskBase
// @branches 33
// @indirect 1
// @extra 0xB4 (float store through x87)
// @delegated 0xFFFFFFFC (table cursor [edi-4], not this)
bool clTaskBase::UpdateMenuBinding(void *arg)
{
    clTaskBase *node = (clTaskBase *)arg;   // edi
    u32 *sub = (u32 *)*(u32 *)node;         // esi

    Sub6727E0(sub);
    if (!Sub671F10(sub))
        return false;

    sub = (u32 *)*(u32 *)node;
    u32 count = --node->fieldBC;
    if (Sub672750())
        sub = (u32 *)sub[0xC44 / 4];
    else
        sub = 0;

    if ((s32)count > 0) {
        u32 id = node->fieldC4;
        float v;
        if (id == 0x6D) {
            v = g_const9916A8;          // 12.0
        } else if (id == 0x83) {
            v = g_scaleStepThreshold;   // 0.5
            if (g_eventOwner + 0x160 != 0)
                v = *(float *)(g_eventOwner + 0x160);
            v *= (float)g_effectScaleD;  // 60.0
        } else {
            v = g_const98CF10;          // 30.0
        }
        *(float *)&node->fieldB4 = v;
    } else {
        u32 *obj = (u32 *)sub[0];
        bool (*fn)(void *) = (bool (*)(void *))obj[0x6C / 4];
        if (fn(sub) && node->field2B4 == (u32)sub)
            Sub6CF730(node, sub[0x50 / 4], 0);
    }

    u32 *vt = (u32 *)*(u32 *)node;      // [edi]
    if (*(u8 *)((u8 *)vt + 0x348) == 0) {
        if (node->fieldC4 == 0x83)
            ++node->fieldBC;
        if (*(u8 *)((u8 *)vt + 0x348) == 0)
            return true;
    }
    if (node->fieldC4 == 0x6D && node->fieldBC == 1)
        goto state83;

    {
        u32 *counter = (u32 *)g_arenaRoot;
        ++counter[0x24 / 4];

        u32 *cfg = (u32 *)g_configSource;   // ebx
        if ((s32)cfg[0x280 / 4] < 0xFF)
            ++cfg[0x280 / 4];

        u32 key;
        if (sub != 0) {
            s32 h = (s32)sub[0x48 / 4];
            key = (h >= 0) ? (u32)h : sub[0x44 / 4];
        } else {
            key = 0xFFFFFFFF;
        }

        u32 esi = Sub6CECD0(node);      // this in ecx
        if ((s32)esi <= 0)
            goto state83;

        MenuBindEntry *table = (MenuBindEntry *)((u8 *)cfg + 0x2F0);
        u32 i;
        for (i = 0; i < 10; ++i) {
            if (table[i].key0 == key && table[i].key1 == esi)
                break;
        }
        if (i != 10) {
            if ((s32)table[i].count < 0xFF)
                ++table[i].count;
        } else {
            u32 slot;
            for (slot = 0; slot < 10; ++slot) {
                if (table[slot].key0 == 0xFFFFFFFF)
                    break;
            }
            if (slot != 10) {
                u32 old = table[slot].count;
                table[slot].key0 = key;
                table[slot].key1 = esi;
                if ((s32)old < 0xFF)
                    table[slot].count = old + 1;
            }
        }

        for (i = 0; i < 10; ++i) {
            if (table[i].key0 == key && table[i].key1 == esi)
                break;
        }
        if (i != 10) {
            u32 idx = key - 8;
            // 0x6CF3E4 = {0x6CF3AD, 0x6CF3C3}; 0x6CF3EC[idx] == 0 selects
            // the first case (idx 0, 0x48, 0x4B, 0x66, 0x67).
            static const u8 selector[0x60] = {
                0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0
            };
            if (idx <= 0x5F && selector[idx] == 0) {
                if ((s32)table[i].extra < 0xFF)
                    ++table[i].extra;
            }
        }
    }

state83:    // L_006CF3C6
    if (node->fieldC4 == 0x83)
        ++node->fieldBC;
    return true;
}
// ---------------------------------------------------------------------------
// 00806260 - constructor of the clTaskBase-derived node with vtable 0xA0E12C
// (the base vtable 0xA101D0 is installed first, then replaced).
//
// The node is linked into the task-manager list at [[0xEC3740]+8]+0xC/+0x10,
// its front words are cleared, an 8-byte pair is allocated into +0x38, the
// +0x84 and +0x170 sub-objects are initialised (0x78BA10, 0x7A34A0) and the
// device/queue globals are reset. A 0x1C-byte update record
// {0x1E, 0, 0, 0, this, 0x806C00, 0} is appended to the +0xF00/+0xF04 list of
// [[0xEAF4B4]+4] and kept at +0x80. The tail resets the render/device
// singletons, mirrors [0xEAEE5C]+0x26F4 into +0x204 (arming +0x208), and
// rotates the two 0x180-byte slots of [0xEC3758] through 0x799550.
// ---------------------------------------------------------------------------
// @lift 00806260
// @this edi
// @class clTaskBase
// @branches 15
// @indirect 1
// @extra 0x00 (zero-offset vtable stores have no offset literal in the lift)
clTaskBase *clTaskBase::Init_A0E12C()
{
    u32 *manager = (u32 *)g_taskManager;
    u32 *listRoot = (u32 *)manager[2];      // [[0xEC3740]+8]

    this->vtable = (void *)0x00A101D0;
    field04 = 1;
    field08 = 0;
    field0C = 0;
    field10 = 0;
    field18w = 0;
    field14 = 0;

    if (listRoot[3] == 0)
        listRoot[3] = (u32)this;
    u32 prev = listRoot[4];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)this;
        field0C = prev;
    }
    listRoot[4] = (u32)this;

    this->vtable = (void *)0x00A0E12C;
    field30 = 0xF;
    field2C = 0;
    field1Cb = 0;

    void *pair = OperatorNew(8);
    if (pair != 0) {
        ((u32 *)pair)[0] = 0;
        ((u32 *)pair)[1] = 0;
    }
    field38 = (u32)pair;

    field60 = 0;
    field64 = 0;
    field44 = 0;
    field48 = 0;
    field4C = 0;
    field54b = 0;
    field58 = 0;
    field5C = 0;
    field6C = 0;
    field70 = 0;
    field74 = 0;
    field78 = 0;

    // The +0x84 sub-object arrives as an argument (moved to esi by the callee).
    ((clTaskBase *)((u8 *)this + 0x84))->Init_9F9814();
    Sub7A34A0((u8 *)this + 0x170);
    field204b = 0;
    field208 = 0;
    field20C = 0;
    field210b = 0;
    *(u8 *)0x00A5C33E = 0;
    Sub71D560();
    Sub71D340(0xC);
    field3C = 0;
    field40 = 0;
    Sub806760(this);

    *(u8 *)((u8 *)g_deviceContext + 0x1AC) = 0;
    Sub464670((void *)0x009B5068);

    u32 *record = (u32 *)OperatorNew(0x1C);
    if (record != 0) {
        u32 *root = (u32 *)g_updateQueueRoot;
        record[0] = 0x1E;
        record[1] = 0;
        record[2] = 0;
        record[3] = 0;
        record[4] = (u32)this;
        record[5] = 0x00806C00;
        record[6] = 0;
        if (root != 0) {
            u32 *container = (u32 *)root[1];
            if (container[0xF00 / 4] == 0)
                container[0xF00 / 4] = (u32)record;
            u32 tail = container[0xF04 / 4];
            if (tail != 0) {
                *(u32 *)(tail + 0x0C) = (u32)record;
                record[2] = container[0xF04 / 4];
            }
            container[0xF04 / 4] = (u32)record;
        }
    } else {
        record = 0;
    }
    field80 = (u32)record;

    {
        u32 *devSub = (u32 *)g_deviceSub;
        if (*(u8 *)devSub != 0) {
            u32 *owner = (u32 *)devSub[1];
            u32 *obj = (u32 *)*owner;
            void (*fn)(void *, void *) = (void (*)(void *, void *))*(u32 *)((u8 *)obj + 0x78);
            fn(owner, obj);    // this = owner (ecx), argument = obj (pushed)
        }
    }

    if (g_devicePending != 0) {
        Sub4645B0((void *)g_devicePending);
        Sub463E20((void *)g_devicePending);
    }

    u32 nextOwner = *(u32 *)0x00EC2A28;
    if (nextOwner != 0) {
        ReleaseOwnerArrays((void *)*(u32 *)(nextOwner + 0x0C));
        u8 *dev = (u8 *)g_deviceContext;
        *(u32 *)(dev + 0x1C0) = 3;
        *(u8 *)(dev + 0x1AC) = 0;
        *(u32 *)(dev + 0x1B0) = 0;
        *(u32 *)(dev + 0x1BC) = 0;
        Sub464670((void *)0x009B508C);
    }

    u8 state = *(u8 *)(g_configSource + 0x26F4);
    field204b = state;
    if (state != 0)
        field208 = 1;

    u32 scene = g_sceneRoot;
    if (scene != 0) {
        u32 obj = *(u32 *)(scene + 0x4498);
        if (obj != 0)
            *(float *)(obj + 0x384) = 0.0f;
    }

    u32 minusOne = 0xFFFFFFFF;
    *(u32 *)0x00A7AEE4 = minusOne;
    *(u32 *)0x00A7AEDC = minusOne;
    *(u32 *)0x00A7AF28 = minusOne;
    u32 holder = g_uiManager;
    *(u8 *)0x00A7AEEA = 0;
    *(u8 *)0x00A7AED8 = 0;
    *(u16 *)0x00A7AEE8 = 0;
    *(u32 *)0x00A7AEE0 = 0x4650;
    *(u8 *)0x00EB924B = 0;
    if (holder != 0) {
        Sub79A310((void *)holder);
        u32 *h = (u32 *)holder;
        u32 index = h[0x304 / 4];
        u32 nextIndex = index + 1;
        h[0x304 / 4] = nextIndex;
        if ((s32)nextIndex >= 2)
            h[0x304 / 4] = 1;
        void *first = (u8 *)h + ((index * 3) << 7) + 4;
        void *second = (u8 *)h + ((h[0x304 / 4] * 3) << 7) + 4;
        Sub799550(first, second);   // second argument in esi
    }
    return this;
}
// ---------------------------------------------------------------------------
// 00680F70 - per-channel dispatch over the ten 0x7C-byte records at +0xB8
// (symbol map: member of clTaskBase, stdcall with two stack arguments).
//
// Channels 1 and 2 run the same walk: each record's +0x40 payload is handed to
// 0x4188E0 (owner +0x52C), the three sub-pointers of the +0x28 node get their
// vtable slots +0xE8/+0xE8/+0x5C called with the same buffer, the record's
// leading float is stored into the first node's +0x148, two more slots +0x54
// are called, and when the node's +0x18 byte is set the +0x30/+0x3C slot is
// dispatched with the channel number (plus the [0xEAF4B0] argument when
// [0xEAF4C4] is null).
// ---------------------------------------------------------------------------
// @lift 00680F70
// @this ebx
// @class clTaskBase
// @branches 26
// @indirect 14
// @extra 0x52C (address only: passed to 0x4188E0 via lea)
void clTaskBase::ChannelDispatch(u32 channel)
{
    if (channel != 1 && channel != 2)
        return;

    u8 *rec = (u8 *)this + 0xB8;
    for (int i = 0; i < 10; ++i, rec += 0x7C) {
        u32 buffer[0x12];    // [ebp-0x48], 0x48 bytes
        Sub4188E0((u32)(u8 *)&field52C, buffer, rec - 0x40);

        u32 *node = (u32 *)field28;
        if (node[0] != 0) {
            u32 p = node[0];
            ((void (*)(u32, u32 *))*(u32 *)(*(u32 *)p + 0xE8))(p, buffer);
        }
        if (node[1] != 0) {
            u32 p = node[1];
            ((void (*)(u32, u32 *))*(u32 *)(*(u32 *)p + 0xE8))(p, buffer);
        }
        if (node[2] != 0) {
            u32 p = node[2];
            ((void (*)(u32, u32 *))*(u32 *)(*(u32 *)p + 0x5C))(p, buffer);
        }

        u32 *first = (u32 *)((u32 *)field28)[0];
        if (first != 0)
            *(float *)((u8 *)first + 0x148) = *(float *)rec;

        node = (u32 *)field28;
        if (node[0] != 0) {
            u32 p = node[0];
            ((void (*)(u32))*(u32 *)(*(u32 *)p + 0x54))(p);
        }
        if (node[1] != 0) {
            u32 p = node[1];
            ((void (*)(u32))*(u32 *)(*(u32 *)p + 0x54))(p);
        }

        u32 *h = (u32 *)field28;
        if (*(u8 *)((u8 *)h + 0x18) != 0) {
            u32 target = h[0];
            if ((g_extraGate & 1) != 0) {
                u32 alt = h[1];
                if (alt != 0)
                    target = alt;
            }
            if (target != 0) {
                if (g_extraDispatch != 0) {
                    ((void (*)(u32, u32))*(u32 *)(*(u32 *)target + 0x3C))(
                        channel, g_extraDispatch);
                } else {
                    // The guest also pushes 0 and [0xEAF4B0] here.
                    ((void (*)(u32, u32, u32))*(u32 *)(*(u32 *)target + 0x30))(
                        channel, g_extraDispatch, g_extraOwner);
                }
            }
        }
    }
}
// ---------------------------------------------------------------------------
// 00867840 - erases the refcounted nodes of an intrusive list (symbol map:
// helper of clTaskBase, stdcall with one stack argument, no role recovered).
//
// The container is [ebp+8] (kept in ebx): +0x00 is the list sentinel, +0x04
// the element count and +0x0C/+0x10 the link pair of the first element. Each
// node is {next, prev, payload, refA, refB}: refB is incremented while the node
// is inspected, the payload's slot +0x20 may decide to drop the node, and the
// payload's +0x14 slot is called with ((*payload)[+0xC], byte +0x20) of the
// +0x08 sub-object. The node is then unlinked, its reference pair released,
// and it is freed through 0x943480. The tail lookup (0x867BE0) erases the
// container key (string-like, capacity at +0x14) when the element was the last
// reference (0x867E90).
// ---------------------------------------------------------------------------
// @lift 00867840
// @branches 30
// @indirect 6
void EraseRefCountedNodes(void *container)
{
    u32 *c = (u32 *)container;     // ebx
    u32 *link = c + 3;             // esi = ebx + 0xC

    Sub868940(c, (void *)c[0], (void *)*(u32 *)c[3], (void *)c[3], c);
    Sub7722D0(link);

    u32 *root = (u32 *)c[0];
    u32 *node = (u32 *)root[0];    // edi
    if (node == root)
        return;

    do {
        u32 *payload = (u32 *)node[3];
        u32 *refB = (u32 *)node[4];
        u32 savedPayload = (u32)payload;
        u32 savedRefB = (u32)refB;
        if (refB != 0)
            ++*refB;

        u32 *obj = (u32 *)*payload;
        if (obj != 0 && ((u8 (*)(u32)) * (u32 *)(*obj + 0x20))((u32)obj)) {
            node = (u32 *)*node;
        } else {
            u32 *sub = (u32 *)node[2];
            if (sub != 0 && sub[1] != 0) {
                u32 *subObj = (u32 *)sub[1];
                if (subObj != 0 && (u32 *)*subObj != 0 && ((u32 *)*subObj)[3] != 0) {
                    u8 flag = *(u8 *)((u8 *)subObj + 0x20);
                    u32 arg = ((u32 *)*subObj)[3];
                    u8 result = ((u8 (*)(u32, u32, u32)) * (u32 *)(*sub + 0x14))(
                        (u32)sub, arg, flag);
                    *(u8 *)((u8 *)sub + 0x28) = result;
                    if (flag == 0 && result != 0) {
                        u32 *owner = (u32 *)sub[1];
                        *(u8 *)((u8 *)owner + 0x20) = 1;
                    }
                }
            }

            u32 *next = (u32 *)*node;
            if (node != (u32 *)c[0]) {
                *(u32 *)node[1] = (u32)next;
                ((u32 *)*node)[1] = node[1];

                u32 *r = (u32 *)node[4];
                if (r != 0) {
                    --*r;
                    r = (u32 *)node[4];
                    if (*r == 0) {
                        u32 *a = (u32 *)node[3];
                        if (a != 0)
                            Sub772A50(a);
                        u32 *b = (u32 *)node[4];
                        node[3] = 0;
                        if (*b == 0 && b[1] == 0) {
                            --g_objectCount;
                            ((void (*)(u32))g_freeObjectFn)((u32)b);
                        }
                        node[4] = 0;
                    }
                }
                --g_objectCount;
                ((void (*)(u32))g_freeObjectFn)((u32)node);
                --c[1];
            }
            node = next;
        }

        // L_00867985: release the saved pair.
        {
            u32 refBv = savedRefB;
            u32 payloadV = savedPayload;
            if (refBv != 0) {
                --*(u32 *)refBv;
                if (*(u32 *)refBv == 0) {
                    if (payloadV != 0)
                        Sub772A50((void *)payloadV);
                    if (*(u32 *)refBv == 0 && *(u32 *)(refBv + 4) == 0) {
                        --g_objectCount;
                        ((void (*)(u32))g_freeObjectFn)(refBv);
                    }
                }
            }
        }

        // L_008679C2: erase the container key when the element was last.
        {
            u32 *key = (u32 *)(savedPayload + 4);   // [ebp-0x14]
            u32 keyString = (u32)key;
            if (*(u32 *)(keyString + 0x14) >= 0x10)
                keyString = *(u32 *)keyString;

            u32 slot24 = 0;
            u32 slot20 = 0;    // second out slot: filled by the callee
            Sub867BE0((void *)c, (void *)keyString, &slot24, &slot20);

            bool eraseKey = (*(u32 *)slot20 == 0);
            if (slot20 != 0 && --*(u32 *)slot20 == 0) {
                if (slot24 != 0)
                    Sub772A50((void *)slot24);
                slot24 = 0;
                if (*(u32 *)slot20 == 0 && *(u32 *)(slot20 + 4) == 0) {
                    --g_objectCount;
                    ((void (*)(u32))g_freeObjectFn)(slot20);
                }
                slot20 = 0;
            }
            if (eraseKey) {
                u32 k = (u32)key;
                if (*(u32 *)(k + 0x14) >= 0x10)
                    k = *(u32 *)k;
                Sub867E90((void *)c, (void *)k);
            }
        }
    } while (node != (u32 *)c[0]);
}
// Post-pass: clears +0xCB/+0xE7/+0x103/+0x11F, marks up to four base slots
// (+0xCB, stride 0x1C) for the +0x77 count, then marks up to four more slots
// for the +0x7C count. Returns 1.
// ---------------------------------------------------------------------------
// @lift 008ACF50
// @branches 35
// @indirect 0
s32 DecodeLobbyConfig()
{
    s32 result = Sub8AFBF0();
    if (result <= 0)
        return result;

    u8 sel = *(u8 *)0x00EC5F34;
    if (sel != 1) {
        switch (sel) {
        case 2: return -27;
        case 3: return -28;
        case 4: return -29;
        default: return -30;
        }
    }
    u8 sub = *(u8 *)0x00EC5F35;
    if (sub != 1) {
        switch (sub) {
        case 2: return -31;
        case 3: return -32;
        case 4: return -50;
        default: return -33;
        }
    }

    LobbyEntry *entry = (LobbyEntry *)(0x00EC6700 + g_lobbyIndex * 0x638);

    if (*(u8 *)0x00EC5F36 != 0) {
        const u8 *rec = (const u8 *)0x00EC5F37;
        for (;;) {
            u32 opcode = rec[-1];
            switch (opcode) {
            case 1:
                entry->field75 = rec[0];
                entry->field76 = rec[1];
                break;
            case 2:
                entry->field77 = rec[0];
                break;
            case 3:
                entry->field78 = rec[0];
                if (ClassifyLobbyEntry(g_lobbyIndex) >= 3)
                    entry->field85 = rec[1];
                else
                    entry->field85 = 0;
                break;
            case 4:
                entry->field79 = rec[0];
                break;
            case 5:
                entry->field7A = 1;
                break;
            case 6:
                entry->field86 = rec[0];
                entry->field87 = rec[1];
                entry->field7B = rec[2];
                break;
            case 7:
                if (ClassifyLobbyEntry(g_lobbyIndex) >= 3)
                    entry->field80w = (u16)((rec[0] << 8) | rec[1]);
                break;
            case 16:
                entry->field7C = rec[0];
                break;
            case 17:
                entry->field7D = rec[0];
                break;
            case 18:
                entry->field7E = rec[0];
                break;
            case 19:
                entry->field7F = rec[0];
                break;
            case 20:
                entry->field83 = rec[0];
                entry->field84 = rec[1];
                if (ClassifyLobbyEntry(g_lobbyIndex) >= 3)
                    entry->field88 = rec[2];
                else
                    entry->field88 = 0;
                break;
            case 21:
                entry->field82 = 1;
                break;
            default:
                break;
            }
            u8 more = rec[3];
            rec += 4;
            if (more == 0)
                break;
        }
    }

    u8 *slot = (u8 *)entry + 0xCB;
    *slot = 0;
    entry->fieldE7 = 0;
    entry->field103 = 0;
    entry->field11F = 0;

    u32 index = 0;
    if (entry->field77 != 0) {
        do {
            if ((s32)index >= 4)
                break;
            *slot = 1;
            slot += 0x1C;
            ++index;
        } while ((s32)index < (s32)entry->field77);
    }

    u32 limit = entry->field7C + entry->field77;
    if ((s32)index < (s32)limit) {
        slot = (u8 *)entry + index * 0x1C + 0xCB;
        do {
            if ((s32)index >= 4)
                break;
            *slot = 2;
            u32 total = entry->field7C + entry->field77;
            ++index;
            slot += 0x1C;
            if ((s32)index >= (s32)total)
                break;
        } while (true);
    }
    return 1;
}
// ---------------------------------------------------------------------------
// 008216D0 - allocates the +0x20 sub-object and registers its update record
// (symbol map: helper of clTaskBase, stdcall with one argument).
//
// The node's +0x20 pointer is cleared and, when the [0xEC29EC] singleton has
// a live +4 byte, the previous owner is detached (0x871E60) and a 0x20-byte
// object is created (0x42A3E0). Two dimensions of the [0xEC29EC] object
// (+0x3C/+0x40, unsigned, scaled by the 0.85 double at 0xA180B0 and truncated
// through the x87 round-to-zero control word) are halved against the
// [0xEC29C0] pair and handed to 0x42A4F0 together with the unscaled values;
// 0x42A5E0 then receives the four floats (0, 0, 1, 1) and the object's +0x18
// dword is set to 1. The [0xEC29F0] singleton is released twice through the
// 0x9431C0/0x943180 slots while 0xA94C04 takes 0.1f then 1/60, and the +0xD15/
// +0xD16 bytes are set. The tail appends a {0x1E, handler 0x821A60} update
// record to the [[0xEAF4B4]+4] list and stores it at +0x1C.
// ---------------------------------------------------------------------------
// @lift 008216D0
// @this ebx
// @class clTaskBase
// @branches 11
// @indirect 6
void clTaskBase::AttachRenderObject()
{
    field20 = 0;

    u32 *owner = (u32 *)g_renderSingletonB;
    if (*(u8 *)((u8 *)owner + 4) != 0) {
        if (owner[0] != 0)
            Sub871E60((void *)owner[0]);

        void *mem = OperatorNew(0x20);
        u32 sub = (mem != 0) ? (u32)Sub42A3E0(mem) : 0;
        field20 = sub;

        if (sub != 0) {
            u32 *src = (u32 *)*(u32 *)g_renderSingletonB;
            u32 dimA = src[0x3C / 4];
            u32 dimB = src[0x40 / 4];
            // Unsigned -> extended conversion (a negative fild is corrected
            // by 2^32), scaled by 0.85 and truncated to a qword.
            double extA = (double)(s32)dimA;
            if ((s32)dimA < 0)
                extA += g_constA17688;
            double extB = (double)(s32)dimB;
            if ((s32)dimB < 0)
                extB += g_constA17688;
            s64 scaledA = (s64)(extA * g_constA180B0);
            s64 scaledB = (s64)(extB * g_constA180B0);

            u32 *cfg = (u32 *)g_renderSingletonA;
            u32 halfA = (cfg[1] - (u32)scaledA) >> 1;
            u32 halfB = (cfg[2] - (u32)scaledB) >> 1;

            Sub42AA40(1);    // argument in eax
            Sub42A4F0(halfA, halfB, (u32)scaledA, (u32)scaledB); // self in eax = field20
            Sub42A5E0(field20, 0.0f, 0.0f, 1.0f, 1.0f);           // self in esi
            *(u32 *)(field20 + 0x18) = 1;
        }
    }

    {
        u32 *dev = (u32 *)g_renderSingletonC;
        if (dev != 0) {
            u32 *slot = (u32 *)((u8 *)dev + 0xCFC);
            ((void (*)(u32, u32))g_releaseTwo)(slot[0], 0xFFFFFFFF);
            *(float *)0x00A94C04 = 0.1f;                  // 0x996C30
            *(u8 *)((u8 *)dev + 0xD16) = 1;
            ((void (*)(u32))g_releaseOne)(slot[0]);
            ((void (*)(u32, u32))g_releaseTwo)(slot[0], 0xFFFFFFFF);
            *(float *)0x00A94C04 = 1.0f / 60.0f;          // 0x99A710
            *(u8 *)((u8 *)dev + 0xD15) = 1;
            ((void (*)(u32))g_releaseOne)(slot[0]);
        }
    }

    field34b = 0;
    u32 *record = (u32 *)OperatorNew(0x1C);
    if (record != 0) {
        u32 *root = (u32 *)g_updateQueueRoot;
        record[0] = 0x1E;
        record[1] = 0;
        record[2] = 0;
        record[3] = 0;
        record[4] = (u32)this;
        record[5] = 0x00821A60;
        record[6] = 0;
        if (root != 0) {
            u32 *container = (u32 *)root[1];
            if (container[0xF00 / 4] == 0)
                container[0xF00 / 4] = (u32)record;
            u32 tail = container[0xF04 / 4];
            if (tail != 0) {
                *(u32 *)(tail + 0x0C) = (u32)record;
                record[2] = container[0xF04 / 4];
            }
            container[0xF04 / 4] = (u32)record;
        }
    } else {
        record = 0;
    }
    field30 = 0;
    field1C = (u32)record;
}
// ---------------------------------------------------------------------------
// 00781720 - constructor of the clTaskBase-derived UI node with vtable
// 0x9F709C (symbol map: vtable init, confirmed; object at [ebp+8], kept in edi).
//
// The base vtable 0xA101D0 is installed and the node linked into
// [[0xEC3740]+8] at +0x00/+0x04. The derived table replaces it, the +0x3C
// sub-object is initialised (0x402A20) and the front pointers are zeroed.
// +0xF8..+0x100 become -1, +0x104 a word 1, and +0x105 is set when the
// [0xEAEE58] companion has 0x1F at +0x3C. The +0xB4 asset is created lazily
// (0x78 bytes, 0x9F6344) when +0x105 is clear, the [0xEC3758] pair is
// exchanged at +0xC0/+0xC4 with a refcount release, and a 0x1E record with
// handler 0x7821F0 goes into the +0xF18 list of [[0xEAF4B4]+4].
// ---------------------------------------------------------------------------
// @lift 00781720
// @this edi
// @class clTaskBase
// @branches 20
// @indirect 4
// @extra 0x00 (zero-offset vtable stores), 0x3C (lea only), 0xC8,0xCC (through esi), 0xEC (x87 store)
clTaskBase *clTaskBase::Init_9F709C(void *mem)
{
    clTaskBase *self = (clTaskBase *)mem;
    u32 *manager = (u32 *)g_taskManager;
    u32 *list = (u32 *)manager[2];      // [[0xEC3740]+8]

    self->vtable = (void *)0x00A101D0;
    self->field04 = 0;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;

    if (list[0] == 0)
        list[0] = (u32)self;
    u32 prev = list[1];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)self;
        self->field0C = prev;
    }
    list[1] = (u32)self;

    self->vtable = (void *)0x009F709C;
    self->field30 = 0xF;
    self->field2C = 0;
    self->field1Cb = 0;
    Sub402A20(&self->field3C);
    self->field38 = 0;

    self->fieldB4 = 0;
    self->fieldB8 = 0;
    self->fieldBC = 0;
    self->fieldC0 = 0;
    self->fieldC4 = 0;
    self->fieldC8 = 0;
    self->fieldCC = 0;    // written through esi = &fieldC8
    self->fieldEC = 0.0f;
    self->fieldD0 = 0xFFFFFFFF;
    self->fieldD4 = 0;
    self->fieldE8 = 0;
    self->fieldF3b = 0;
    self->fieldF4 = 0;
    self->fieldF8 = 0xFFFFFFFF;
    self->fieldFC = 0xFFFFFFFF;
    self->field100 = 0xFFFFFFFF;
    self->field104w = 1;

    if (*(u32 *)(g_bootManagerC + 0x3C) == 0x1F)
        self->field105b = 1;

    UiAssetLoader(&self->field3C, (void *)0x009F708C);

    if (self->field105b == 0) {
        void *asset = OperatorNew(0x78);
        if (asset != 0)
            Sub402A20(asset);
        self->fieldB4 = (u32)asset;
        UiAssetLoader(asset, (void *)0x009F6344);

        u32 temp = 0;    // [ebp-0x14]
        Sub798410(g_uiManager, &temp);
        Sub887110();
        Sub606C50(&temp);
    }

    {
        u32 pairData = 0;    // [ebp-0x1C]
        u32 pairRef = 0;     // [ebp-0x18], filled by the callee
        u32 *pair = (u32 *)Sub797900(g_uiManager, &pairData);
        u32 newA = pair[0];
        u32 newB = pair[1];
        if (newB != 0)
            ++*(u32 *)newB;

        u32 oldA = fieldC0;
        u32 oldB = fieldC4;
        fieldC0 = newA;
        fieldC4 = newB;
        if (oldB != 0) {
            --*(u32 *)oldB;
            if (*(u32 *)oldB == 0) {
                if (oldA != 0) {
                    u32 vt = *(u32 *)oldA;
                    void (*fn)(u32) = (void (*)(u32))*(u32 *)vt;
                    fn(1);
                }
                if (*(u32 *)oldB == 0 && *(u32 *)(oldB + 4) == 0) {
                    --g_objectCount;
                    ((void (*)(u32))g_freeObjectFn)(oldB);
                }
            }
        }

        if (pairRef != 0) {
            --*(u32 *)pairRef;
            if (*(u32 *)pairRef == 0) {
                if (pairData != 0) {
                    u32 vt = *(u32 *)pairData;
                    void (*fn)(u32) = (void (*)(u32))*(u32 *)vt;
                    fn(1);
                }
                pairData = 0;
                if (*(u32 *)pairRef == 0 && *(u32 *)(pairRef + 4) == 0) {
                    --g_objectCount;
                    ((void (*)(u32))g_freeObjectFn)(pairRef);
                }
            }
            pairRef = 0;
        }
    }

    u32 *record = (u32 *)OperatorNew(0x1C);
    if (record != 0) {
        u32 *root = (u32 *)g_updateQueueRoot;
        record[0] = 0x1E;
        record[1] = 3;
        record[2] = 0;
        record[3] = 0;
        record[4] = (u32)self;
        record[5] = 0x007821F0;
        record[6] = 0;
        if (root != 0) {
            u32 *container = (u32 *)root[1];
            if (container[0xF18 / 4] == 0)
                container[0xF18 / 4] = (u32)record;
            u32 tail = container[0xF1C / 4];
            if (tail != 0) {
                *(u32 *)(tail + 0x0C) = (u32)record;
                record[2] = container[0xF1C / 4];
            }
            container[0xF1C / 4] = (u32)record;
        }
    } else {
        record = 0;
    }
    self->field38 = (u32)record;

    self->fieldF0w = 0;
    self->fieldF2b = 0;
    self->fieldD8 = 0;
    self->fieldDC = 0x49;
    self->fieldE0 = 0x91;
    self->fieldE4 = 0xD9;
    return self;
}
// ---------------------------------------------------------------------------
// 0060EF90 - flushes the task nodes and hands out update records (symbol map:
// member of clTaskBase, thiscall; the guest moves ecx to edx and keeps it
// there, so @this is edx).
//
// With the +0x29 byte set, the scene root's +0x4468/+0x447C objects are told
// 0x10 at +0x111FC/+0x10814. When +0x255C is live, the five +0x2578 entries
// get their +0x3C sub-object released (0x5E5CB0); then for every index below
// +0x2558 (filtered by the +0xC78EC/+0xC7880 pair): a free +0x3C slot whose
// +0x40 equals the index receives a 0x1C update record {kind 7, owner, handler
// 0x76DF60} linked into [[0xEAF4B4]+4]+0x380, the +0x255C element's vtable
// +0x7C is called with its +0x2568 handle (twice: 0 then 1), and the +0x30/
// +0x3C slot is dispatched when the element's +0x18 byte is set. +0x25A4 is
// finally told 1 (0x7460B0).
// ---------------------------------------------------------------------------
// @lift 0060EF90
// @this edx
// @class clTaskBase
// @branches 35
// @indirect 8
// @delegated 0xC,0x30,0x3C,0x7C (reached through edx after it stops being this)
void clTaskBase::FlushTaskNodes()
{
    if (field29b == 0)
        return;

    u32 *scene = (u32 *)g_sceneRoot;
    u32 obj = scene[0x4468 / 4];
    if (obj != 0)
        *(u32 *)(obj + 0x111FC) = 0x10;
    obj = scene[0x447C / 4];
    if (obj != 0)
        *(u32 *)(obj + 0x10814) = 0x10;

    if (field255C == 0)
        goto done;

    {
        u8 *addr = 0;    // [ebp-8]
        if (fieldC78ECb != 0) {
            if (fieldC7880 != 0)
                addr = (u8 *)this + 0xC7884;
        }

        for (int i = 0; i < 5; ++i) {
            u32 entry = *(u32 *)((u8 *)this + 0x2578 + i * 4);
            if (entry != 0 && *(u32 *)(entry + 0x3C) != 0) {
                Sub5E5CB0((void *)*(u32 *)(entry + 0x3C));
                *(u32 *)(entry + 0x3C) = 0;
            }
        }

        u32 index = 0;    // esi
        u32 flushCount = 0;    // [ebp-0xC]
        if ((s32)field2558 <= 0)
            goto tail;
        do {
            if (fieldC78ECb != 0 && addr[index + 4] == 0)
                goto nextEntry;

            for (int i = 0; i < 5; ++i) {
                u32 entry = *(u32 *)((u8 *)this + 0x2578 + i * 4);
                if (entry != 0 && *(u32 *)(entry + 0x40) == index &&
                    *(u32 *)(entry + 0x3C) == 0) {
                    ++g_objectCount;
                    u32 record = ((u32 (*)(u32))g_allocFn)(0x1C);
                    if (record == 0) {
                        // Allocation-failure handler slots (roles not
                        // established; constants are the guest's).
                        u32 *container = (u32 *)g_updateQueueRoot;
                        ((void (*)(u32, u32))g_freeListFn)(0, 0);
                        ((void (*)(void *, void *, u32, u32))g_insertFn)(
                            (void *)0xEAB8A0, (void *)0xA10178, 0x1C, g_objectCount);
                        ((void (*)(u32, void *, void *, u32))g_registerFn)(
                            0, (void *)0xEAB8A0, (void *)0xA10168, 0x51000);
                        record = 0;
                        (void)container;
                    } else {
                        u32 *root = (u32 *)g_updateQueueRoot;
                        ((u32 *)record)[0] = 7;
                        ((u32 *)record)[1] = 0;
                        ((u32 *)record)[2] = 0;
                        ((u32 *)record)[3] = 0;
                        ((u32 *)record)[4] = entry;
                        ((u32 *)record)[5] = 0x0076DF60;
                        ((u32 *)record)[6] = 0;
                        if (root != 0) {
                            u32 *container = (u32 *)root[1];
                            if (container[0x380 / 4] == 0)
                                container[0x380 / 4] = record;
                            u32 tail = container[0x384 / 4];
                            if (tail != 0) {
                                *(u32 *)(tail + 0x0C) = record;
                                ((u32 *)record)[2] = container[0x384 / 4];
                            }
                            container[0x384 / 4] = record;
                        }
                    }
                    *(u32 *)(entry + 0x3C) = record;
                }
            }

            {
                u32 *slot = (u32 *)((u8 *)this + 0x255C);
                u32 element = slot[index];
                if (element == 0)
                    goto nextEntry;
                if (fieldC78ECb != 0 && addr[index + 4] == 0)
                    goto nextEntry;

                u32 *handleArray = &field2568;
                u32 handle = handleArray[index];
                u32 first = *(u32 *)element;
                if ((s32)handle >= 0 && first != 0) {
                    ((void (*)(u32, u32, u32)) * (u32 *)(*(u32 *)first + 0x7C))(
                        first, handle, 0);
                }

                element = slot[index];
                if (*(u8 *)(element + 0x18) != 0) {
                    u32 target = *(u32 *)element;
                    if ((g_extraGate & 1) != 0) {
                        u32 alt = *(u32 *)(element + 4);
                        if (alt != 0)
                            target = alt;
                    }
                    if (target != 0) {
                        if (g_extraDispatch != 0) {
                            ((void (*)(u32)) * (u32 *)(*(u32 *)target + 0x3C))(1);
                        } else {
                            // The guest pushes 1 and then [0xEAF4B0].
                            ((void (*)(u32, u32)) * (u32 *)(*(u32 *)target + 0x30))(1, g_extraOwner);
                        }
                    }
                }

                handle = handleArray[index];
                if ((s32)handle >= 0) {
                    u32 p = slot[index];
                    u32 q = *(u32 *)p;
                    if (q != 0) {
                        ((void (*)(u32, u32, u32)) * (u32 *)(*(u32 *)q + 0x7C))(q, handle, 1);
                    }
                }
            }

            ++flushCount;
            if (fieldC78ECb != 0 && flushCount == (u32)addr)
                break;
nextEntry:
            ++index;
        } while ((s32)index < (s32)field2558);
    }

tail:
    Sub7460B0(field25A4, 1);
done:
    ;
}
// ---------------------------------------------------------------------------
// 00740AA0 - constructor of the clTaskBase-derived node with vtable 0x9F08BC
// (symbol map: vtable init, confirmed; object at [ebp+8], kept in esi).
//
// The base vtable 0xA101D0 is installed (kind 0x0D), the node is linked into
// [[0xEC3740]+8]+0x9C/+0xA0, a 0x18CD54-byte sub-object is created at +0x38
// (0x73AEF0), and five 0x1C-byte update records are appended to the +0x180/
// +0x480/+0x580/+0x680/+0xF00 lists of [[0xEAF4B4]+4] and stored in the five
// dwords of the +0x38 sub-object.
// ---------------------------------------------------------------------------
// @lift 00740AA0
// @this esi
// @class clTaskBase
// @branches 23
// @indirect 0
// @extra 0x00 (zero-offset vtable stores have no offset literal in the lift)
clTaskBase *clTaskBase::Init_9F08BC(void *mem)
{
    clTaskBase *self = (clTaskBase *)mem;
    u32 *manager = (u32 *)g_taskManager;
    u32 *list = (u32 *)manager[2];      // [[0xEC3740]+8]

    self->vtable = (void *)0x00A101D0;
    self->field04 = 0x0D;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;

    if (list[0x9C / 4] == 0)
        list[0x9C / 4] = (u32)self;
    u32 prev = list[0xA0 / 4];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)self;
        self->field0C = prev;
    }
    list[0xA0 / 4] = (u32)self;

    self->vtable = (void *)0x009F08BC;
    self->field30 = 0xF;
    self->field2C = 0;
    self->field1Cb = 0;

    u32 *big = (u32 *)OperatorNew(0x18CD54);
    self->field38 = big ? (u32)Sub73AEF0(big) : 0;

    // One update record appended to the given list of [[0xEAF4B4]+4].
    auto registerRecord = [](u32 kind, u32 owner, u32 handler, u32 tail,
                             u32 listOffset) -> u32 {
        u32 *rec = (u32 *)OperatorNew(0x1C);
        if (rec == 0)
            return 0;
        rec[0] = kind;
        rec[1] = 0;
        rec[2] = 0;
        rec[3] = 0;
        rec[4] = owner;
        rec[5] = handler;
        rec[6] = tail;
        u32 *root = (u32 *)g_updateQueueRoot;
        if (root != 0) {
            u32 *container = (u32 *)root[1];
            if (container[listOffset / 4] == 0)
                container[listOffset / 4] = (u32)rec;
            u32 last = container[listOffset / 4 + 1];
            if (last != 0) {
                *(u32 *)(last + 0x0C) = (u32)rec;
                rec[2] = container[listOffset / 4 + 1];
            }
            container[listOffset / 4 + 1] = (u32)rec;
        }
        return (u32)rec;
    };

    u32 *table = (u32 *)self->field38;
    table[0] = registerRecord(3, (u32)self, 0x00740F70, 3, 0x180);
    table[1] = registerRecord(9, (u32)self, 0x00740F80, 3, 0x480);
    table[2] = registerRecord(0xB, (u32)self, 0x00740F90, 3, 0x580);
    table[3] = registerRecord(0xD, (u32)self, 0x00741050, 3, 0x680);
    table[4] = registerRecord(0x1E, (u32)self, 0x00625D90, 0, 0xF00);
    return self;
}
// ---------------------------------------------------------------------------
// 00878FB0 - recomputes an effect rate (symbol map: member of clTaskBase,
// stdcall with one argument; the object at [ebp+8] stays in ebx).
//
// The scaled component of [[ebx+0x78]+0x14] is taken twice; when the first
// value is below the 0.0f constant at 0x946774 the second is negated. A
// selector value is then picked from the node's float pairs:
//    [0x4E0] != 0 : [0x578] == [0x57C] ? |[0x94]| : |[0x90]|
//    [0x4E0] == 0 : [0x578] == [0x580] ? |[0x98]| : |[0x90]|
// (the guest computes both |[0x98]| and |[0x9C]| and keeps the first unless
// they compare equal; the reconstruction keeps the same observable value).
// rate = | value * 60.0 / (2 * [0x4EC] * pi) * saved | * [ [ebx+0x74]+0x1C ]
// and is stored at [[ebx+0x74]+4]. Fifteen dwords of [[ebx+0x78]+8] are
// copied to a stack block handed to 0x64B550, then 0x882AF0 refreshes
// [ebx+0x74].
// ---------------------------------------------------------------------------
// @lift 00878FB0
// @this ebx
// @class clTaskBase
// @branches 12
// @indirect 0
// @extra 0x90,0x94,0x98,0x9C,0x4EC,0x578,0x57C,0x580 (float reads through x87)
void clTaskBase::UpdateEffectRate()
{
    auto absF = [](float v) -> float {
        // fchs is taken only when the compare against 0 says "not greater".
        return (v > 0.0f) ? v : -v;
    };

    u32 *sub = (u32 *)field78;
    u32 arg = sub[0x14 / 4];

    float first = GetScaledComponent(arg);
    bool below = first < g_const946774;
    float second = GetScaledComponent(arg);
    float saved = below ? -second : second;    // [ebp-8]

    float p = field578f;
    float value;
    if (field4E0 != 0)
        value = (p == field57Cf) ? absF(*(float *)&field94) : absF(*(float *)&field90);
    else
        value = (p == field580f) ? absF(*(float *)&field98) : absF(*(float *)&field90);

    float x = value * (float)g_effectScaleD;          // 60.0
    float denom = field4ECf * (float)g_constA17730;   // pi
    denom += denom;
    x = x / denom;
    x = x * saved;
    x = absF(x);
    x = x * *(float *)(field74 + 0x1C);

    *(float *)(field74 + 4) = x;

    // The guest also loads field6C and adds 4 without using the result.
    u32 block[0xF];
    u32 *src = (u32 *)(field78 + 8);
    for (int i = 0; i < 0xF; ++i)
        block[i] = src[i];
    Sub64B550(block);
    Sub882AF0((void *)field74);
}
// @lift 0089B220
// @this ebx
// @class OffsetTable
// @branches 24
// @indirect 0
u32 AdjustOffsetBlockA(OffsetTable *t, u32 deltaB, u32 deltaA)
{
    Sub89A690((u32)((u8 *)t + 0x58));
    t->f18 = AdjustOffset(t->f18, deltaA);
    t->f6C = AdjustOffset(t->f6C, deltaA);
    t->fAC = AdjustOffset(t->fAC, deltaB);
    t->fB8 = AdjustOffset(t->fB8, deltaA);
    t->fBC = AdjustOffset(t->fBC, deltaA);
    t->f12C = AdjustOffset(t->f12C, deltaB);
    t->f154 = AdjustOffset(t->f154, deltaB);
    t->f1A0 = AdjustOffset(t->f1A0, deltaB);
    t->f1C8 = AdjustOffset(t->f1C8, deltaB);
    t->f218 = AdjustOffset(t->f218, deltaB);
    t->f240 = AdjustOffset(t->f240, deltaB);
    t->f290 = AdjustOffset(t->f290, deltaB);
    t->f2A8 = AdjustOffset(t->f2A8, deltaB);
    t->f2C8 = AdjustOffset(t->f2C8, deltaA);
    t->f2CC = AdjustOffset(t->f2CC, deltaA);
    t->f2E8 = AdjustOffset(t->f2E8, deltaA);
    t->f2EC = AdjustOffset(t->f2EC, deltaA);
    t->f31C = AdjustOffset(t->f31C, deltaB);
    t->f320 = AdjustOffset(t->f320, deltaA);
    t->f324 = AdjustOffset(t->f324, deltaA);
    t->f354 = AdjustOffset(t->f354, deltaB);
    t->f364 = AdjustOffset(t->f364, deltaA);
    t->f368 = AdjustOffset(t->f368, deltaA);
    t->f14 = AdjustOffset(t->f14, deltaB);

    u32 biased = t->f04;
    return Sub89C2C0(t, deltaB, deltaA) + biased;
}
// @lift 0089B7B0
// @this ebx
// @class OffsetTable
// @branches 24
// @indirect 0
u32 AdjustOffsetBlockB(OffsetTable *t, u32 deltaB, u32 deltaA)
{
    Sub89A690((u32)((u8 *)t + 0x58));
    t->f18 = AdjustOffset(t->f18, deltaA);
    t->f6C = AdjustOffset(t->f6C, deltaA);
    t->fAC = AdjustOffset(t->fAC, deltaB);
    t->fB8 = AdjustOffset(t->fB8, deltaA);
    t->fBC = AdjustOffset(t->fBC, deltaA);
    t->f12C = AdjustOffset(t->f12C, deltaB);
    t->f154 = AdjustOffset(t->f154, deltaB);
    t->f1A0 = AdjustOffset(t->f1A0, deltaB);
    t->f1C8 = AdjustOffset(t->f1C8, deltaB);
    t->f218 = AdjustOffset(t->f218, deltaB);
    t->f240 = AdjustOffset(t->f240, deltaB);
    t->f290 = AdjustOffset(t->f290, deltaB);
    t->f2A8 = AdjustOffset(t->f2A8, deltaB);
    t->f2C8 = AdjustOffset(t->f2C8, deltaA);
    t->f2CC = AdjustOffset(t->f2CC, deltaA);
    t->f2D0 = AdjustOffset(t->f2D0, deltaA);
    t->f2D4 = AdjustOffset(t->f2D4, deltaA);
    t->f2DC = AdjustOffset(t->f2DC, deltaA);
    t->f2E0 = AdjustOffset(t->f2E0, deltaA);
    t->f2F4 = AdjustOffset(t->f2F4, deltaA);
    t->f2F8 = AdjustOffset(t->f2F8, deltaA);
    t->f320 = AdjustOffset(t->f320, deltaA);
    t->f324 = AdjustOffset(t->f324, deltaA);
    t->f14 = AdjustOffset(t->f14, deltaB);

    u32 biased = t->f04;
    return Sub89C2C0(t, deltaB, deltaA) + biased;
}
// ---------------------------------------------------------------------------
// 005E9BB0 - builds a 0x100-entry curve table (symbol map: clTaskBase member,
// no role recovered; the sample object is [esi] and the destination arrives
// in ecx).
//
// Mode +0x154 == 0: the byte at +0x158 times 255.0, truncated, fills the
// 0x100-byte destination (memset). Mode 1: for each of the 0x100 positions
// (n/256) the piecewise table at +0x160 is searched: below the row bound
// (+0x10) the row's own value (+0x0C) is taken, inside a row the segment is
// interpolated between [node-4] and [node+0x10] through 0x4D4400, and the
// node's element type ([node-0x14], selector table 0x5E9DF4 with five
// entries 0,1,2,2,4) decides how the normalised position maps back:
// type 0 picks one of the node's two values by comparing span-1.0 with the
// ratio, type 1 lerps, types 2/3 and 4 hand five floats to 0x4BEF00 /
// 0x4BEF70. Each sample is scaled by 255.0 and truncated to a byte.
//
// LIKELY: the x87 leftovers across the selector cases are not fully modelled
// by the lift; the ratio is the segment normalisation the division computes.
// ---------------------------------------------------------------------------
// @lift 005E9BB0
// @this esi
// @class clTaskBase
// @branches 12
// @indirect 0
// @extra 0x158 (float read through x87)
void clTaskBase::BuildCurveTable(u32 dest)
{
    if (field154 == 0) {
        float scaled = (float)field158 * g_byteScale255;
        u32 byteValue = (u32)(s32)scaled;    // fistp with round-to-zero
        Memset((void *)dest, (s32)(u8)byteValue, 0x100);
        return;
    }
    if (field154 != 1)
        return;

    u32 count = 0;          // ebx
    float sample = 0.0f;    // [ebp-0x1C]
    do {
        sample = (float)count * (float)g_constA18020;    // 1/256
        u32 row = field15C;
        if (row != 0) {
            u32 table = field160;
            u32 entry = table + row * 0x14 - 0x14;
            float bound = *(float *)(table + 0x10);
            if (bound <= sample) {
                sample = *(float *)(table + 0x0C);
            } else if (*(float *)(entry + 0x10) <= sample) {
                sample = *(float *)(entry + 0x0C);
            } else {
                u32 local18 = 1;
                u32 node = Sub4D4400((void *)entry, 0, &local18);
                float span = *(float *)(node + 0x10) - *(float *)(node - 4);
                float rel = sample - *(float *)(node - 4);
                float ratio = 0.0f;
                if (span != 0.0f)
                    ratio = rel / span;    // LIKELY normalised position

                switch (*(u32 *)(node - 0x14)) {
                case 0:
                    if ((span - (float)g_constA176D0) >= ratio)
                        sample = *(float *)(node + 0x0C);
                    else
                        sample = *(float *)(node - 8);
                    break;
                case 1:
                    sample = *(float *)(node - 8) +
                             (*(float *)(node + 0x0C) - *(float *)(node - 8)) * ratio;
                    break;
                case 2:
                case 3:
                    sample = Sub4BEF00(ratio, *(float *)(node - 8),
                                       *(float *)(node + 0x0C),
                                       *(float *)(node - 0x10),
                                       *(float *)(node + 8));
                    break;
                case 4:
                    sample = Sub4BEF70(ratio, *(float *)(node - 8),
                                       *(float *)(node - 0xC),
                                       *(float *)(node + 4),
                                       *(float *)(node + 0x0C));
                    break;
                default:
                    break;
                }
            }
        }
        // Store: scale by 255.0 and truncate to a byte at dest[count].
        float scaled = sample * g_byteScale255;
        ((u8 *)dest)[count] = (u8)(s32)scaled;
        ++count;
    } while ((s32)count < 0x100);
}
// The vector tail assembles a 3-component value through 0x61EE60, 0x658EB0,
// 0x837340, 0x837CA0, 0x40FA40, 0x410140, 0x433D40, 0x40F960 and 0x40F9C0,
// takes its length (0x8F1C06), scales it by 0.5 and stores into the node's
// +0x36C/+0x378 records. LIKELY: the guest keeps the intermediates in stack
// slots; the reconstruction names them and keeps the call order, but the slot
// aliasing between the helpers is not fully modelled.
// ---------------------------------------------------------------------------
// @lift 00635E60
// @this edi
// @class clTaskBase
// @branches 8
// @indirect 7
// @extra 0xB08,0x36C,0x378 (address only: lea)
void clTaskBase::FillSlotRecords(u32 nodeArg, float value)
{
    u32 *node = (u32 *)nodeArg;      // ebx
    if ((s32)node[0xC8 / 4] < 0)
        return;

    u32 *slot = (u32 *)((u8 *)node + 0xDC);
    u32 index = 0;
    while (*slot != 0) {
        ++index;
        slot += 2;
        if (index >= 0x10)
            return;
    }

    ++g_objectCount;
    u32 obj = ((u32 (*)(u32))g_allocFn)(0x27C);
    if (obj == 0) {
        ((void (*)(u32, u32))g_freeListFn)(0, 0);
        ((void (*)(void *, void *, u32, u32))g_insertFn)(
            (void *)0xEAB8A0, (void *)0xA10178, 0x27C, g_objectCount);
        ((void (*)(u32, void *, void *, u32))g_registerFn)(
            0, (void *)0xEAB8A0, (void *)0xA10168, 0x51000);
    }

    u32 sub = (obj != 0) ? (u32)Sub6EB810((void *)obj, (void *)this) : 0;
    if (sub == 0)
        return;

    u32 *subObj = (u32 *)sub;
    subObj[0x218 / 4] = node[0xD0 / 4];
    subObj[0x21C / 4] = (u32)((s32)subObj[0x218 / 4] % 3);
    slot[0] = sub;
    slot[1] = subObj[0x50 / 4];

    ((void (*)(u32, float)) * (u32 *)(*(u32 *)sub + 0x20))(sub, 1.0f);

    u32 chain = *(u32 *)(fieldD0 + 4);
    if (chain != 0)
        chain = *(u32 *)(chain + 8);
    chain = *(u32 *)(chain + 0x340);
    u32 key = node[0xC8 / 4];
    u32 elem = *(u32 *)chain;
    if (elem != 0)
        Sub76A420(key, elem);    // element in the second stack slot

    float vec[3];
    float out[3];

    Sub61EE60(vec, (void *)nodeArg);
    Sub658EB0((void *)this);
    u32 t0 = (u32)Sub837340(out, vec, vec);
    Sub837CA0(out, &vec[1], (void *)t0);

    vec[0] = out[0];
    vec[1] = 0.0f;    // the guest stores edx then overwrites it with fstp 0.0
    vec[2] = out[2];
    Sub40FA40(vec);

    Sub658EB0((void *)this);
    u32 t1 = (u32)Sub837CA0(out, vec, (void *)t0);
    (void)t1;

    Sub410140(out, (void *)((u8 *)this + 0x378), (void *)((u8 *)this + 0x36C));
    Sub433D40(vec, (u32)out);    // self in ecx

    (void)value;    // [ebp+0xC] is the float argument of the second 0x837CA0 block
    float v4 = *(float *)((u32)vec + 4);    // LIKELY: scaled component
    Sub40F960(vec, vec, v4);
    Sub40F9C0(vec, vec, (void *)0);

    float sum = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
    float len = SqrtF(sum);    // 0x8F1C06
    Sub40F960(vec, vec, len);
    Sub40F960(vec, vec, (float)g_scaleStepThreshold);    // 0.5f
    Sub410140(vec, vec, (void *)((u8 *)node + 0x60));    // LIKELY: ebx = node+0x60
}
// ---------------------------------------------------------------------------
// 00733CF0 - walks the 0x50-byte slot records and releases or activates them
// (symbol map: member of clTaskBase, thiscall with four stack arguments, no
// role recovered; this is ecx, kept in ebx).
//
// The record array starts at +0x3D4 (cursor edi = +0x3F0) with count +0x3B0.
// When the [0xEAEE90] root is live, each record's +0x00 object is released
// through 0x847D10 (float argument from [ebp+8]), its counter at [edi] is
// decremented, and when it reaches zero the record is activated: the +0x08
// node is queried through vtable +0xF0, its 0x30/0x34/0x38 words are saved,
// the +0x560 table entry's vtable +0x10 is called, a 0x690940 record is taken
// from the [ebp+0x14] table, and 0x5E3D40 links it at +0xC0. A record whose +4
// byte is already set only gets the release call. The [ebx] vtable +0x3C is
// finally called with ([ebp+0x10], float).
// ---------------------------------------------------------------------------
// @lift 00733CF0
// @this ebx
// @class clTaskBase
// @branches 15
// @indirect 15
void clTaskBase::ReleaseSlotRecords(float value, u32 argC, u32 arg10, u32 arg14)
{
    if (field08 == 0)
        return;

    if (g_eventBitsRoot == 0 || (s32)field3B0 <= 0)
        goto tail;

    {
        u32 index = 0;          // [ebp-8]
        u32 tableArg = arg10;   // [ebp-0xC]
        u32 *entry = (u32 *)((u8 *)this + 0x3F0);    // edi
        do {
            u32 owner = entry[-0x1C / 4];
            if (owner != 0) {
                if (*(u8 *)((u8 *)entry + 4) != 0) {
                    // L_00733F2C: already staged, just release.
                    Sub847D10(argC, argC, value);
                } else {
                    Sub847D10(argC, argC, value);
                    --*entry;
                    if ((s32)*entry <= 0)
                        *entry = 0;

                    // Resolve the key (string-like at [ebp+0xC]) and the node.
                    u32 key = (*(u32 *)(tableArg + 0x14) >= 0x10)
                                  ? *(u32 *)tableArg : tableArg;
                    u32 handle = 0xFFFFFFFF;
                    u32 node = 0;
                    owner = entry[-0x1C / 4];
                    if (owner != 0) {
                        handle = ((u32 (*)(u32)) * (u32 *)(*(u32 *)owner + 0x5C))(key);
                        node = ((u32 (*)(u32)) * (u32 *)(*(u32 *)owner + 0x6C))(handle);
                    }

                    u32 *sub = (u32 *)entry[-0x1C / 4];
                    if (*sub != 0)
                        ((void (*)(u32, u32)) * (u32 *)(*(u32 *)*sub + 0xE8))(*sub, node);
                    if (sub[1] != 0)
                        ((void (*)(u32, u32)) * (u32 *)(*(u32 *)sub[1] + 0xE8))(sub[1], node);
                    if (sub[2] != 0)
                        ((void (*)(u32, u32)) * (u32 *)(*(u32 *)sub[2] + 0x5C))(sub[2], node);

                    u32 vt = *(u32 *)this;
                    if (((bool (*)(u32, u32)) * (u32 *)(vt + 0x4C))(index, handle)) {
                        if ((s32)*entry <= 0) {
                            *(u8 *)((u8 *)entry + 4) = 1;
                            u32 p1 = entry[-0x1C / 4];
                            u32 p2 = *(u32 *)p1;
                            u32 p3 = *(u32 *)p2;
                            u32 r = ((u32 (*)(u32)) * (u32 *)(p3 + 0xF0))(p2);
                            entry[-0x18 / 4] = *(u32 *)(r + 0x30);
                            entry[-0x14 / 4] = *(u32 *)(r + 0x34);
                            entry[-0x10 / 4] = *(u32 *)(r + 0x38);

                            p1 = entry[-0x1C / 4];
                            p2 = *(u32 *)p1;
                            p3 = *(u32 *)p2;
                            u32 r2 = ((u32 (*)(u32)) * (u32 *)(p3 + 0xF0))(p2);
                            Sub41D9C0();
                            *(float *)(r2 + 0x30) = *(float *)&entry[-0x18 / 4];
                            *(float *)(r2 + 0x34) = *(float *)&entry[-0x14 / 4];
                            *(float *)(r2 + 0x38) = *(float *)&entry[-0x10 / 4];

                            u32 vt2 = *(u32 *)this;
                            ((void (*)(u32, u32, float)) * (u32 *)(vt2 + 0x48))(
                                index, 0, 0.0f);

                            entry[-2] = 0;    // [edi-8] = 0.0f
                            entry[-1] = 0x3F800000;    // [edi-4] = 1.0f
                            u32 table = field560 + tableArg;
                            u32 obj = *(u32 *)table;
                            ((void (*)(u32, float)) * (u32 *)(*(u32 *)obj + 0x10))(
                                table, value);

                            Sub847D10(handle, 0, 0.0f);

                            u32 q1 = entry[-0x1C / 4];
                            u32 q2 = *(u32 *)(q1 + 8);
                            u32 q3 = *(u32 *)q2;
                            u32 rec = ((u32 (*)(void)) * (u32 *)(q3 + 0x48))();
                            u32 saved = rec;    // [ebp-4]

                            q1 = entry[-0x1C / 4];
                            q2 = *(u32 *)q1;
                            q3 = *(u32 *)q2;
                            ((void (*)(u32)) * (u32 *)(q3 + 0xF0))(q2);

                            u32 arg = ((u32 *)arg14)[index];
                            u32 record = Sub690940(arg, (void *)saved, 0);
                            entry[0x10 / 4] = record;
                            *(u8 *)(record + 0x23C) = 1;

                            u32 arrayObj = *(u32 *)record;
                            u32 span = *(u32 *)(arrayObj + 0x4C);
                            u32 bit = (span != 0) ? (1u % span) : 0;
                            u32 word = *(u32 *)(arrayObj + 0x48) + bit * 4;
                            *(u32 *)word &= ~(1u << bit);

                            q1 = entry[-0x1C / 4];
                            q2 = *(u32 *)q1;
                            q3 = *(u32 *)q2;
                            u32 r3 = ((u32 (*)(u32)) * (u32 *)(q3 + 0xF0))(q2);
                            Sub5E3D40((void *)entry[0x10 / 4], r3,
                                      (void *)((u8 *)this + 0xC0), 0);
                        }
                    }
                }
            }
            ++index;
            entry += 0x50 / 4;
            tableArg += 0x1C;
        } while ((s32)index < (s32)field3B0);
    }

tail:
    ((void (*)(u32, float)) * (u32 *)(*(u32 *)this + 0x3C))(arg10, value);
}
// ---------------------------------------------------------------------------
// 007734E0 - constructor of the 0x60-byte slot object (symbol map: helper of
// clTaskBase, stdcall with one argument; the object at [ebp+8] stays in edi).
//
// Front words are cleared, a 0x144-byte texture child (0x836AD0) goes to
// +0x3C, a 0x14-byte block to +0x40, and the +0x54/+0x58 string-like pair is
// reset. Two refcounted pairs are exchanged at +0x2C/+0x30 and +0x34/+0x38
// through the 0x797540/0x797630 temporaries (with the vtable-slot-0 release
// of the old data object). The [0xEC3754] singleton is created lazily
// (0x406C bytes, 0x805790), its +0x404C lock is taken around a +0x0C release,
// and 0x8058F0 refreshes it; its +8/+0xA bytes are staged and the 0x943478
// event pair is initialised through the 0x9431B8/0x9431BC slots.
// ---------------------------------------------------------------------------
// @lift 007734E0
// @this edi
// @class clTaskBase
// @branches 28
// @indirect 14
// @extra 0x00 (zero-offset stores), 0x24,0x28 (written through esi = this+0x24)
clTaskBase *clTaskBase::InitSlotObject(void *mem)
{
    clTaskBase *self = (clTaskBase *)mem;

    self->field00 = 0;       // fstp of 0.0
    self->field04w = 0;
    self->field08 = 0;
    self->field0Cb = 0;
    self->field10 = 0xE;
    self->field14 = 0xE;
    self->field18w = 0;
    self->field1C = 0;
    self->field20w = 0;
    self->field24 = 0;
    self->field28 = 0;
    self->field2C = 0;
    self->field30 = 0;
    self->field34 = 0;
    self->field38 = 0;

    void *texture = OperatorNew(0x144);
    self->field3C = texture ? (u32)TextureChildInit(texture) : 0;
    void *block = OperatorNew(0x14);
    if (block != 0)
        *(u32 *)block = 0;
    self->field40 = (u32)block;
    self->field54 = 0;
    self->field58 = 0xF;
    self->field44b = 0;

    // Releases a refcounted pair: count down, run the data object's first
    // vtable slot with 1 when the count reaches zero, then free the holder.
    auto releasePair = [](u32 holder, u32 data) {
        if (holder == 0)
            return;
        --*(u32 *)holder;
        if (*(u32 *)holder != 0)
            return;
        if (data != 0) {
            u32 vt = *(u32 *)data;
            ((void (*)(u32, u32)) * (u32 *)vt)(data, 1);
        }
        if (*(u32 *)holder == 0 && *(u32 *)(holder + 4) == 0) {
            --g_objectCount;
            ((void (*)(u32))g_freeObjectFn)(holder);
        }
    };

    u32 temp[9] = {0};      // [ebp-0x24]
    u32 tmpA = 0;          // [ebp-0x18]
    u32 tmpB = 0;          // [ebp-0x1C]
    u32 tmpC = 0;          // [ebp-0x20]

    Sub796BE0(g_uiManager, temp);
    Sub60D960();
    Sub60D900(temp);

    {
        u32 *pair = Sub797540(g_uiManager, temp);
        u32 newA = pair[0];
        u32 newB = pair[1];
        if (newB != 0)
            ++*(u32 *)newB;
        u32 oldA = self->field2C;
        u32 oldB = self->field30;
        self->field2C = newA;
        self->field30 = newB;
        releasePair(oldB, oldA);
        releasePair(tmpA, tmpB);
    }

    {
        u32 *pair = Sub797630(g_uiManager, temp);
        u32 newA = pair[0];
        u32 newB = pair[1];
        if (newB != 0)
            ++*(u32 *)newB;
        u32 oldA = self->field34;
        u32 oldB = self->field38;
        self->field34 = newA;
        self->field38 = newB;
        releasePair(oldB, oldA);
        releasePair(tmpA, tmpC);
    }

    if (g_slotManager == 0) {
        void *obj = OperatorNew(0x406C);
        g_slotManager = obj ? (u32)Sub805790(obj) : 0;
    }
    u32 lock = g_slotManager + 0x404C;
    ((void (*)(u32))g_enterLock)(lock);
    if (*(u32 *)(g_slotManager + 0x0C) != 0) {
        ((void (*)(u32))0x00943528)(*(u32 *)(g_slotManager + 0x0C));
        *(u32 *)(g_slotManager + 0x0C) = 0;
    }
    ((void (*)(u32))g_leaveLock)(lock);
    Sub8058F0((void *)g_slotManager);

    u32 manager = g_slotManager;
    if (*(u8 *)(manager + 8) == 0) {
        *(u8 *)(manager + 8) = 1;
        *(u8 *)(manager + 0x0A) = 0;
        ((void (*)(u32, u32, u32, u32, u32, u32))0x00943478)(
            0, 0, 0x00805D90, manager, 4, 0);
        u32 handle = ((u32 (*)(u32, u32))0x009431B8)(0, 0xFFFFFFFE);
        *(u32 *)(manager + 4) = handle;
        ((void (*)(u32))0x009431BC)(*(u32 *)(manager + 4));
    }
    return self;
}
// ---------------------------------------------------------------------------
// 008D9050 - identifies the audio container/codec of a buffer (symbol map:
// member of clTaskBase, cdecl, no role recovered).
//
// The arguments arrive as eax = length, edx = data, ebx = out pointer. The
// magic dwords are compared against the guest's little-endian constants
// ('FORM' is 0x4D524F46 in memory order, and so on). Success returns 0 with
// the four-CC written to *out; failure returns 0x80000001 (null argument),
// 0x80000004 (truncated) or 0x80000002 (DSP header mismatch). The RIFF path
// walks the chunk list for 'fmt ' / 'XMA2' and decodes the format word; the
// 0x948508/0x94850C table pair maps a WAVE_FORMAT_EXTENSIBLE sub-format to a
// four-CC.
// ---------------------------------------------------------------------------
// @lift 008D9050
// @branches 34
// @indirect 0
s32 IdentifyFormat(u32 length, const u8 *data, u32 *outFormat)
{
    if (data == 0 || outFormat == 0)
        return (s32)0x80000001;
    if (length < 0xC)
        return (s32)0x80000004;

    u32 magic = *(const u32 *)data;

    // Rebuilds the extended header word and checks it against the DSP
    // header: quotient and remainder of the packed value by 7.
    auto decodeXma = [&]() -> s32 {
        u32 ecx = (magic << 16) | ((magic << 8) & 0xFF00) | ((magic >> 8) & 0xFF00) | data[3];
        u32 v = *(const u32 *)(data + 4);
        u32 esi = (v << 16) | ((v << 8) & 0xFF00) | ((v >> 8) & 0xFF00) | data[7];
        u32 q = ecx / 7;
        u32 rem = ecx - q * 14;
        u32 expect = rem + q * 16 + 2;
        if (rem == 0)
            expect -= 2;
        if (esi != expect) {
            *outFormat = 0;
            return (s32)0x80000002;
        }
        *outFormat = 0x20505344;    // "DSP "
        return 0;
    };

    auto riffScan = [&]() -> s32 {
        u32 offset = 0xC;
        if (length <= 0xC) {
            *outFormat = 0;
            return (s32)0x80000004;
        }
        for (;;) {
            u32 tag = *(const u32 *)(data + offset);
            if (tag == 0x20746D66) {    // "fmt "
                if (offset >= length) {
                    *outFormat = 0;
                    return (s32)0x80000004;
                }
                u32 fmt = *(const u16 *)(data + offset + 8);
                if (fmt > 0x166) {
                    if (fmt == 0x270) {
                        *outFormat = 0x20335441;    // "AT3 "
                        return 0;
                    }
                    if (fmt != 0xFFFE)
                        return decodeXma();
                    u32 codec = *(const u32 *)(data + offset + 0x20);
                    u32 slot = 0;
                    for (; slot < 0x3C; slot += 0x14) {
                        if (*(const u32 *)(0x0094850C + slot) == codec)
                            break;
                    }
                    if (slot >= 0x3C)
                        return decodeXma();
                    u32 name = *(const u32 *)(0x00948508 + slot);
                    if (name == 0)
                        return decodeXma();
                    *outFormat = name;
                    return 0;
                }
                if (fmt == 0x166) {
                    *outFormat = 0x32414D58;    // "XMA2"
                    return 0;
                }
                if (fmt == 1) {
                    *outFormat = 0x20564157;    // "WAV "
                    return 0;
                }
                if (fmt == 0x11) {
                    *outFormat = 0x34414D49;    // "IMA4"
                    return 0;
                }
                if (fmt == 0x165) {
                    *outFormat = 0x20414D58;    // "XMA "
                    return 0;
                }
                return decodeXma();
            }
            if (tag == 0x32414D58) {    // "XMA2"
                *outFormat = 0x32414D58;
                return 0;
            }
            offset += *(const u32 *)(data + offset + 4) + 8;
            if (offset >= length) {
                *outFormat = 0;
                return (s32)0x80000004;
            }
        }
    };

    if (magic <= 0x4D524F46) {           // up to "FORM"
        if (magic == 0x4D524F46) {       // "FORM"
            *outFormat = 0x46464941;     // "AIFF"
            return 0;
        }
        if (magic > 0x47415649) {        // above "IVAG"
            if (magic != 0x4D435049)    // "IPCM"
                return decodeXma();
            *outFormat = magic;
            return 0;
        }
        if (magic == 0x47415649) {       // "IVAG"
            *outFormat = magic;
            return 0;
        }
        if (magic == 0x46464952)         // "RIFF"
            return riffScan();
        if (magic != 0x46534E42)         // "BNSF"
            return decodeXma();
        {
            u32 kind = *(const u32 *)(data + 8);
            if (kind == 0x34315349 || kind == 0x47415649 || kind == 0x50534449) {
                *outFormat = kind;      // "IS1 4", "IVAG", "IDSP"
                return 0;
            }
            return decodeXma();
        }
    }

    if (magic == 0x50534449) {           // "IDSP"
        *outFormat = magic;
        return 0;
    }
    if (magic == 0x66666163) {           // "caff"
        *outFormat = 0x20464143;        // "CAF "
        return 0;
    }
    if (magic == 0x70474156) {           // "VAGp"
        *outFormat = 0x20474156;        // "VAG "
        return 0;
    }
    return decodeXma();
}
// ---------------------------------------------------------------------------
// 007CDBC0 - constructor of the clTaskBase-derived node with vtable 0xA048D0
// (symbol map: vtable init, confirmed; object at [ebp+8], kept in esi).
//
// The base table 0xA101D0 is installed, the node linked into
// [[0xEC3740]+8], then the derived table replaces it. A 0xB98-byte sub-object
// is created at +0x38 (0x7C6DF0) and seven 0x1C-byte update records are
// appended to the +0x480/+0x200/+0xF80/+0x1000/+0xF00/+0x1180/+0x680 lists of
// [[0xEAF4B4]+4]; the sub-object keeps them at +0xB70,+0xB6C,+0xB74,+0xB78,
// +0xB7C,+0xB80,+0xB84.
// ---------------------------------------------------------------------------
// @lift 007CDBC0
// @this esi
// @class clTaskBase
// @branches 31
// @indirect 0
// @extra 0x00 (zero-offset vtable stores have no offset literal in the lift)
clTaskBase *clTaskBase::Init_A048D0(void *mem)
{
    clTaskBase *self = (clTaskBase *)mem;
    u32 *list = (u32 *)(g_taskManager + 8);

    self->vtable = (void *)0x00A101D0;
    self->field04 = 0;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;

    if (list[0] == 0)
        list[0] = (u32)self;
    u32 prev = list[1];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)self;
        self->field0C = prev;
    }
    list[1] = (u32)self;

    self->vtable = (void *)0x00A048D0;
    self->field30 = 0xF;
    self->field2C = 0;
    self->field1Cb = 0;

    void *big = OperatorNew(0xB98);
    self->field38 = (big != 0) ? (u32)Sub7C6DF0(big) : 0;

    auto registerRecord = [](u32 kind, u32 handler, u32 tail, u32 listOffset) -> u32 {
        u32 *rec = (u32 *)OperatorNew(0x1C);
        if (rec == 0)
            return 0;
        rec[0] = kind;
        rec[1] = 0;
        rec[2] = 0;
        rec[3] = 0;
        rec[4] = 0;    // owner filled by the caller below
        rec[5] = handler;
        rec[6] = tail;
        u32 *root = (u32 *)g_updateQueueRoot;
        if (root != 0) {
            u32 *container = (u32 *)root[1];
            if (container[listOffset / 4] == 0)
                container[listOffset / 4] = (u32)rec;
            u32 last = container[listOffset / 4 + 1];
            if (last != 0) {
                *(u32 *)(last + 0x0C) = (u32)rec;
                rec[2] = container[listOffset / 4 + 1];
            }
            container[listOffset / 4 + 1] = (u32)rec;
        }
        return (u32)rec;
    };

    // The owner word is the node itself in every record.
    auto makeRecord = [&](u32 kind, u32 handler, u32 tail, u32 listOffset) -> u32 {
        u32 rec = registerRecord(kind, handler, tail, listOffset);
        if (rec != 0)
            ((u32 *)rec)[4] = (u32)self;
        return rec;
    };

    u32 *slot = (u32 *)self->field38;
    slot[0xB70 / 4] = makeRecord(9, 0x007CE0D0, 0, 0x480);
    slot[0xB6C / 4] = makeRecord(4, 0x007CE0C0, 0, 0x200);
    slot[0xB74 / 4] = makeRecord(0x1F, 0x007CE0E0, 0, 0xF80);
    slot[0xB78 / 4] = makeRecord(0x20, 0x007CE0F0, 0, 0x1000);
    slot[0xB7C / 4] = makeRecord(0x1E, 0x007CE100, 0, 0xF00);
    slot[0xB80 / 4] = makeRecord(0x23, 0x007CE120, 0, 0x1180);
    slot[0xB84 / 4] = makeRecord(0x0D, 0x007CE0B0, 1, 0x680);
    return self;
}
// ---------------------------------------------------------------------------
// 006BFA10 - constructor of the clTaskBase-derived node with vtable 0x9DB578
// (symbol map: vtable init, confirmed; object arrives in esi).
//
// The base table 0xA101D0 is installed, the node linked into
// [[0xEC3740]+8], then the derived table replaces it. The +0x5C and +0xC4
// sub-objects are constructed (0x405EF0) and the remaining members are
// constant-initialised: every float store is an x87 store (invisible to the
// integer field facts), so those are written through the guest offset with the
// image constant beside them. Two update records {0x1F, handler 0x6BFF70} and
// {0xD, handler 0x6BFF50, tail 1} are appended to the +0xF80/+0x680 lists of
// [[0xEAF4B4]+4] and kept at +0x34/+0x3C.
// ---------------------------------------------------------------------------
// @lift 006BFA10
// @this esi
// @class clTaskBase
// @branches 14
// @indirect 0
// @extra 0x00 (zero-offset vtable stores have no offset literal in the lift)
// @delegated 0x40,0x44,0x48,0x4C,0x50,0x54,0x58,0x60,0x64,0x68,0x6C,0x70,0x74,0x78,0x7C,0x80,0x84,0x88,0x8C,0x90,0x94,0x98,0xA0,0xA4,0xA8,0xAC,0xB0,0xB4,0xB8,0xBC,0xC0,0xC8,0xCC,0xD0,0xD4,0xD8,0xDC,0xE0,0xE4,0xE8,0xEC,0xF0,0xF4,0xF8,0xFC,0x100,0x108,0x10C,0x110,0x114,0x118,0x11C,0x120,0x124 (float stores through x87, written via the float view)
clTaskBase *clTaskBase::Init_9DB578(void *mem)
{
    clTaskBase *self = (clTaskBase *)mem;
    u32 *list = (u32 *)(g_taskManager + 8);
    float *f = (float *)self;

    self->vtable = (void *)0x00A101D0;
    self->field04 = 0;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;
    if (list[0] == 0)
        list[0] = (u32)self;
    u32 prev = list[1];
    if (prev != 0) {
        *(u32 *)(prev + 0x10) = (u32)self;
        self->field0C = prev;
    }
    list[1] = (u32)self;

    self->vtable = (void *)0x009DB578;
    self->field1C = 0;
    self->field20 = 0;
    self->field24 = 0;
    *(u8 *)&self->field28 = 0;
    self->field2C = 0;
    self->field30 = 0;

    f[0x48 / 4] = 0.0f;
    f[0x44 / 4] = 0.0f;
    f[0x40 / 4] = 0.0f;
    f[0x54 / 4] = 0.0f;
    f[0x50 / 4] = 0.0f;
    f[0x4C / 4] = 0.0f;

    Sub405EF0((void *)((u8 *)self + 0x5C));
    Sub405EF0((void *)((u8 *)self + 0xC4));

    // Constant block 1 (0x40..0x58): the x87 temporaries of the guest
    // collapse to these stores.
    f[0x40 / 4] = 0.0f;
    f[0x44 / 4] = 4.0000038f;      // 0xA17EFC
    f[0x48 / 4] = 23.0f;           // 0xA17EF8
    f[0x4C / 4] = 0.0f;
    f[0x50 / 4] = g_const946780;   // 2.0f
    f[0x54 / 4] = 15.0f;           // 0xA17788
    f[0x58 / 4] = 58.85f;          // 0xA17EF4

    // Block 2 (0x60..0x84).
    f[0x60 / 4] = 1.0f;
    f[0x64 / 4] = 0.97f;           // 0xA185CC
    f[0x68 / 4] = 0.86f;           // 0xA185C8
    f[0x70 / 4] = 1.0f;
    f[0x6C / 4] = 1.0f;
    f[0x74 / 4] = 0.9f;            // 0xA17774
    f[0x78 / 4] = 1.0f;
    f[0x7C / 4] = 1.0f;
    f[0x80 / 4] = 1.0f;
    f[0x84 / 4] = 1.0f;

    // Block 3 (0x88..0xB4).
    f[0x88 / 4] = 1.0f;
    f[0x8C / 4] = 1.0f;
    f[0x90 / 4] = -0.42f;          // 0xA185C4
    f[0x94 / 4] = -0.46f;          // 0xA185C0
    f[0x98 / 4] = g_constA17B94;           // 0xA17B94
    f[0xA0 / 4] = g_constA17CF8;   // 0.68f
    f[0xA4 / 4] = g_constA18458;    // 0.47f
    f[0xA8 / 4] = g_constA17EE4;           // 0xA17EE4
    f[0xB0 / 4] = 0.66f;           // 0xA17768
    f[0xAC / 4] = 1.0f;
    f[0xB4 / 4] = 0.33f;           // 0xA17D94

    // Block 4 (0xB8..0x128).
    *(u16 *)&self->field128 = 1;
    f[0xB8 / 4] = g_constA17ED4;           // 0xA17ED4
    f[0xBC / 4] = g_constA17ED8;           // 0xA17ED8
    f[0xC8 / 4] = g_const946784;            // 0x946784
    f[0xCC / 4] = g_const946784;
    f[0xD0 / 4] = g_const946784;
    f[0xD8 / 4] = g_const946784;
    f[0xD4 / 4] = 1.0f;
    f[0xDC / 4] = g_const946784;
    f[0xE0 / 4] = g_const946784;
    f[0xE8 / 4] = 0.0f;
    f[0xE4 / 4] = 1.0f;
    f[0xEC / 4] = 0.0f;
    f[0xF0 / 4] = 0.0f;
    f[0xF4 / 4] = 1.0f;
    f[0xF8 / 4] = 1.0f;
    f[0xFC / 4] = g_constA17ED0;          // 0xA17ED0
    f[0x100 / 4] = 1.0f;
    f[0x108 / 4] = 0.0f;
    f[0x10C / 4] = 0.0f;
    f[0x118 / 4] = 0.0f;
    f[0x110 / 4] = g_constA17ECC;          // 0xA17ECC
    f[0x11C / 4] = 0.0f;
    f[0x120 / 4] = 0.0f;
    f[0x114 / 4] = 1.0f;
    f[0x124 / 4] = g_constA17EC8;          // 0xA17EC8
    *(u16 *)&self->field128 = 1;
    *(u16 *)((u8 *)self + 0xC0) = 0x101;

    auto registerRecord = [&](u32 kind, u32 handler, u32 tail, u32 listOffset) -> u32 {
        u32 *rec = (u32 *)OperatorNew(0x1C);
        if (rec == 0)
            return 0;
        rec[0] = kind;
        rec[1] = 0;
        rec[2] = 0;
        rec[3] = 0;
        rec[4] = (u32)self;
        rec[5] = handler;
        rec[6] = tail;
        u32 *root = (u32 *)g_updateQueueRoot;
        if (root != 0) {
            u32 *container = (u32 *)root[1];
            if (container[listOffset / 4] == 0)
                container[listOffset / 4] = (u32)rec;
            u32 last = container[listOffset / 4 + 1];
            if (last != 0) {
                *(u32 *)(last + 0x0C) = (u32)rec;
                rec[2] = container[listOffset / 4 + 1];
            }
            container[listOffset / 4 + 1] = (u32)rec;
        }
        return (u32)rec;
    };

    self->field34 = registerRecord(0x1F, 0x006BFF70, 0, 0xF80);
    self->field38 = registerRecord(0x23, 0x006C00B0, 0, 0x1180);
    self->field3C = registerRecord(0x0D, 0x006BFF50, 1, 0x680);
    return self;
}
// ---------------------------------------------------------------------------
// 00796380 - releases the child objects of one 0x180-byte block (symbol map:
// member of clTaskBase, thiscall, no role recovered).
//
// The block base is this + (field304 * 3) << 7; the header word at +4 leads
// the child pointer array. Each child pointer is handled the same way: the
// +0x75 byte is set, and when the child has a +0x08 object that object is
// first detached (0x402DE0, only when +0x74 is clear), then notified with 1.0
// (0x884F90) and its own +0x58 vtable slot 2 is called. Ten pointers at
// header+0x18/0x68/0x98/0xC8/0xD0/0xD8/0xE8/0xF0/0xF8/0x100 are handled,
// then a five-entry loop over header+0x70 with an 8-byte stride.
// ---------------------------------------------------------------------------
// @lift 00796380
// @this ecx
// @class clTaskBase
// @branches 53
// @indirect 13
void clTaskBase::ReleaseChildObjects()
{
    u32 *header = (u32 *)((u8 *)this + ((field304 * 3) << 7) + 4);

    auto releaseChild = [](u32 *parent, u32 offset) {
        u32 child = *(u32 *)((u8 *)parent + offset);
        if (child == 0)
            return;
        *(u8 *)(child + 0x75) = 1;
        if (*(u32 *)(child + 0x08) == 0)
            return;
        if (*(u8 *)(child + 0x74) == 0)
            Sub402DE0((void *)child);
        u32 h = *(u32 *)(child + 0x08);
        if (h == 0)
            return;
        Sub884F90(h, 1.0f);
        u32 vt = *(u32 *)(child + 0x58);
        ((void (*)(u32)) * (u32 *)(vt + 8))(child + 0x58);
    };

    releaseChild(header, 0x18);
    releaseChild(header, 0x68);
    releaseChild(header, 0xC8);
    releaseChild(header, 0xD0);
    releaseChild(header, 0xD8);
    releaseChild(header, 0x98);
    releaseChild(header, 0xE8);
    releaseChild(header, 0xF0);
    releaseChild(header, 0xF8);
    releaseChild(header, 0x100);

    for (u32 i = 0; i < 5; ++i)
        releaseChild((u32 *)((u8 *)header + 0x70), i * 8);
}
// ---------------------------------------------------------------------------
// 00802EC0 - boot/loading state machine step (symbol map: helper of
// clTaskBase, no role recovered; the object is edi, never saved).
//
// [0xEC29FC] must be live. While its +0x20 counter and the [0xEAEE58]
// companion are in the 4..8 range the +0x1640 tick is divided by 0x78 and
// 0x2A30 to pace 0x803CE0 and the 0x803D70 poll. 0x4015C0 gates the
// 0x802B80/0x71DAA0 hand-off, the tick is bumped, 0x802D50 runs and the
// +0x30 counter decides the next state. The +0x00 selector (0..5, jump table
// 0x803264) then runs one of six states: 0 initialises (sub-state +0x04:
// 1/2/3/4/5/6/8/9), 1 waits for 0x401270, 2 polls 0x4012F0, 3 counts +0x58
// down, 4 is a no-op and 5 resets the queue.
// ---------------------------------------------------------------------------
// @lift 00802EC0
// @this edi
// @class clTaskBase
// @branches 58
// @indirect 5
// @extra 0x00 (zero-offset state reads/writes have no offset literal in the lift)
void clTaskBase::StepBootState()
{
    u32 device = g_deviceSub;    // ebx, [0x00EC29FC]
    if (device == 0)
        return;

    auto callSlot = [](u32 obj, u32 slot) {
        if (obj == 0)
            return;
        u32 p = *(u32 *)(obj + 4);
        u32 q = *(u32 *)p;
        ((void (*)(u32)) * (u32 *)(q + slot))(p);
    };

    if (g_bootManagerC != 0 && *(u32 *)(g_bootManagerC + 0x3C) <= 8) {
        u32 tick = field1640;
        if (tick % 0x78 == 0)
            Sub803CE0();
        u32 mode = *(u32 *)(g_bootManagerC + 0x3C);
        if (mode - 4 <= 4) {
            if (Sub803D70(this)) {
                tick = field1640;
                if (tick % 0x2A30 == 0 && field04 == 0) {
                    field04 = 4;
                    field5Eb = 0;
                }
            }
        }
    }

    if (!Sub4015C0((void *)device)) {
        if (g_devicePending != 0 && *(u8 *)(g_devicePending + 0xDB0) == 0 &&
            g_bootManagerC != 0 && *(u32 *)(g_bootManagerC + 0x3C) - 4 <= 4) {
            if (Sub802B80())
                Sub71DAA0(1);    // argument in ecx
        }
    }

    ++field1640;
    Sub802D50();

    if (--*(u32 *)&field30 == 0) {
        u32 mode = *(u32 *)(device + 0x20);
        if (mode == 6 || mode == 4 || mode == 5) {
            field30 = 2;
            if (field04 == 0) {
                field04 = 4;
                field5Eb = 0;
            }
        }
    }

    switch (field00) {
    case 0:    // L_00802FE4
        field35b = 0;
        switch (field04) {
        case 2:
        case 3:
        case 5:
            goto checkPair;
        case 1:
            goto notify;
        case 6:
            Sub4011B0((void *)device);
            field04 = 7;
            field00 = 5;
            return;
        case 4:
            FlushActiveSub();
            field35b = 1;
            field04 = 7;
            field00 = 2;
            field54 = 0;
            return;
        case 9: {
            field04 = 0;
            if (*(u8 *)device != 0)
                callSlot(device, 0x54);
            if (field38 != 0 || field3C != 0) {
                u32 h = *(u32 *)this;
                if (h != 0)
                    ((void (*)(u32, u32)) * (u32 *)(h + 0x5C))(field38, field3C);
            }
            field00 = 2;
            field04 = 8;
            field5Eb = 0;
            return;
        }
        case 8:
            if (*(u8 *)device != 0)
                callSlot(device, 0x58);
            field00 = 0;
            field04 = 0;
            ((CompactQueue *)this)->TakeFirst();
            return;
        default:
            break;
        }
checkPair:
        if (field04 == 1)
            goto notify;
        if (field04 != 5)
            goto afterNotify;
notify:
        if (*(u8 *)device != 0)
            callSlot(device, 0x44);
afterNotify:
        if (field04 == 5)
            field5Eb = 1;
        if (field04 == 3)
            field35b = 1;
        if (*(u8 *)device != 0) {
            callSlot(device, 0x40);
            *(u32 *)(device + 0x14) = 0x12C;
        }
        field04 = 7;
        field00 = 1;
        field54 = 0;
        return;

    case 1:    // L_00803125
        Sub401270((void *)device);
        if (field04 == 1 && (u8)field04 == 1) {
            // the guest tests the call result (al) against 1
        }
        if ((u8)field04 == 1) {
            FlushActiveSub();
            if (field5Eb == 0) {
                field00 = 2;
                field54 = 0;
                return;
            }
            field00 = 0;
            field04 = 0;
            ((CompactQueue *)this)->TakeFirst();
            return;
        }
        EnableOnceAndQuery((OnceQuery *)(void *)device);
        if ((u8)field04 != 1)
            return;
        Sub4018A0((void *)device);
        Sub401BA0((void *)device);
        return;

    case 2:    // L_00803176
        Sub4012F0((void *)device);
        if ((u8)field04 != 0) {
            ((void (*)(u32)) * (u32 *)0x009433AC)(device);
            if (field163Fb == 1) {
                field1408b = 1;
                field163Fb = 0;
            }
            field38 = field00;
            field3C = field04;
            if (field30 != 2)
                return;
            field00 = 3;
            field58 = 0x78;
            field34b = 1;
            field30 = 0;
            return;
        }
        EnableOnceAndQuery((OnceQuery *)(void *)device);
        if ((u8)field04 == 0) {
            ++field54;
            if (field54 <= 0x1C20) {
                Sub401360((void *)device);
                if ((u8)field04 == 0)
                    return;
            }
        }
        field163Fb = 0;
        Sub4018A0((void *)device);
        if (field30 == 2) {
            field34b = 1;
            field30 = 0;
        }
        field00 = 0;
        field04 = 0;
        ((CompactQueue *)this)->TakeFirst();
        return;

    case 3:    // L_00803213
        --field58;
        if ((s32)field58 > 0)
            return;
        field00 = 0;
        if (field35b != 0) {
            field04 = 6;
            field35b = 0;
            field58 = 0x78;
            return;
        }
        field04 = 0;
        ((CompactQueue *)this)->TakeFirst();
        field58 = 0x78;
        return;

    case 4:    // L_0080325E
        return;

    case 5:    // L_0080324E
        field04 = 0;
        field00 = 0;
        ((CompactQueue *)this)->TakeFirst();
        field40b = 1;
        return;
    }
}
}
