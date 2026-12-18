// asset6_analog.cpp - cont-asset6 analog-operate parameter constructor (see
// include/mkdx/core/asset_cont6.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept.
#include "mkdx/core/asset_cont6.h"
namespace mkdx {
void *Sub78BA10(void *object);     // 0x0078BA10
void *Sub78C6C0(void *object);     // 0x0078C6C0
void *Sub7AD940(void *object);     // 0x007AD940
// [cont-asset6: next function]
// 0x007BD5E0 - analog-operate parameter constructor (symbol map
// asset_analogoperateparameter_bin_007BD5E0). Object in EDI, returned in EAX.
// @lift 007BD5E0
// @this edi
// @class AnalogParamObject
// @branches 6
// @indirect 6
// @extra 0x00 0x94 0xC8 0xCC (bare [edi] store, the +0x94 array reached via ESI = EDI+0x94, and the two x87 float stores)
AnalogParamObject *AnalogParamInit(AnalogParamObject *self)
{
    void (*pairFetch)(u32 *) = (void (*)(u32 *))g_iat943190;   // 0x00943190

    // 007BD612: seed the object.
    self->field10 = 0xFFFFFFFF;            // +0x10
    self->field78 = 0xFFFFFFFF;            // +0x78
    u32 pair[2] = {0, 0};                  // [ebp-0x68]
    self->field14 = 0;
    self->field18 = 0;
    self->field1C = 0;
    self->field20 = 0;
    self->field24 = 0;
    self->field28 = 0;
    self->field2C = 0;
    self->field30 = 0;
    self->field34 = 0;
    self->field38 = 3;
    self->field3C = 0;
    self->field40 = 0;
    self->field5E = 0;
    self->field60 = 0;
    self->field64 = 0;
    self->field68 = 1;
    self->field70 = 0;
    self->field74 = 0;
    self->field7C = 0;
    self->field80 = 0;
    self->field84 = 0;
    self->field88 = 0x100;
    self->field8C = 0;
    self->field90 = 0;

    // 007BD686: first {begin, end} pair.
    pairFetch(pair);
    self->fieldB0 = pair[0];               // +0xB0
    self->fieldB4 = pair[1];               // +0xB4

    // 007BD6A4: second pair.
    pair[0] = 0;
    pair[1] = 0;
    pairFetch(pair);
    self->fieldB8 = pair[0];               // +0xB8
    self->fieldBC = pair[1];               // +0xBC

    self->fieldC0 = 0xD;                   // +0xC0
    self->fieldC4 = 0x100;                 // +0xC4 (word)
    self->fieldC6 = 0;                     // +0xC6
    self->fieldCC = 0.0f;                  // +0xCC (fst)
    self->fieldC8 = 0.0f;                  // +0xC8 (fstp)

    // 007BD6DF: clear the remaining words.
    self->fieldD8 = 0;                    // +0xD8 (word)
    self->fieldDC = 0;
    self->fieldE0 = 0;
    self->field44 = 0;
    self->field48 = 0;
    self->field4C = 0;
    self->field50 = 0;
    self->field54 = 0;
    self->field58 = 0;
    self->field5C = 0;                    // +0x5C (word)
    *(u32 *)self->field69 = 0;            // +0x69 (dword store)
    self->field6D = 0;                   // +0x6D
    for (u32 i = 0; i < 4; i++)
        self->field94[i] = 0;             // +0x94..+0xA0

    // 007BD71E: three sub-objects.
    void *block = OperatorNew(0xEC);       // 0x00830CA0
    if (block != nullptr)
        block = Sub78BA10(block);         // 0x0078BA10
    self->field20 = (u32)(uintptr_t)block; // +0x20

    block = OperatorNew(0xC4);
    if (block != nullptr)
        block = Sub78C6C0(block);         // 0x0078C6C0
    self->field1C = (u32)(uintptr_t)block; // +0x1C

    block = OperatorNew(0x148);
    if (block != nullptr)
        block = Sub7AD940(block);         // 0x007AD940
    self->field24 = (u32)(uintptr_t)block; // +0x24

    // 007BD7B0: four 0x14-byte records at +0x94.
    u32 *cursor = self->field94;           // [ebp-0x6C]
    u32 remaining = 4;                    // [ebp-0x64]
    do {
        g_liveBlockCount++;               // 0x00EAF02C
        void *record = g_malloc(0x14);     // 0x00943374
        if (record == nullptr) {
            g_iat94365C(nullptr, nullptr);  // 0x0094365C
            g_iat9434CC((void *)0x00EAB8A0, (void *)0x14,
                        (int)0x00A10178, g_liveBlockCount);   // 0x009434CC
            g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168,
                        0x51000);         // 0x00943658
            record = nullptr;             // 007BD7FF: xor eax, eax
        } else {
            // 007BD89F: zero the record.
            u32 *words = (u32 *)record;
            words[0] = 0;
            float zero = 0.0f;
            ((float *)record)[1] = zero;   // +0x04
            ((float *)record)[2] = zero;   // +0x08
            ((float *)record)[3] = zero;   // +0x0C
            ((float *)record)[4] = zero;   // +0x10
        }
        // 007BD801: store into the array.
        *cursor = (u32)(uintptr_t)record;
        cursor++;
        remaining--;
    } while (remaining != 0);

    // 007BD811: load the record at 0x009A3F78.
    ItemCategoryRecord rec;
    rec.field00 = 0;
    rec.field04 = 0;
    rec.field08 = 0;
    rec.field10 = 0;
    rec.field14 = 0;
    rec.field18 = 0;
    rec.field1C = 0;
    rec.field20 = 0;
    rec.field28 = 0;
    rec.field2C = 0;
    rec.field30 = 0;
    rec.field34 = 0;
    rec.field38 = 0;
    rec.field3C = 0;
    rec.field40 = 0;
    rec.field44 = 0;
    rec.field48 = 0;
    AssetMapLookupOrOpen((void *)0x009A3F78, &rec);   // 0x00433E10

    // 007BD85A: copy four dwords of the record's data block.
    u32 source = 0;
    if (rec.field44 != nullptr)
        source = (u32)(uintptr_t)rec.field44 + 0x18;
    self->field00 = *(u32 *)(uintptr_t)(source + 0x00);   // +0x00
    self->field04 = *(u32 *)(uintptr_t)(source + 0x04);   // +0x04
    self->field08 = *(u32 *)(uintptr_t)(source + 0x08);   // +0x08
    self->field0C = *(u32 *)(uintptr_t)(source + 0x0C);   // +0x0C

    WorkerThreadTeardown(&rec);            // 0x008494D0
    return self;                          // 007BD882: eax = edi
}
}
