// asset6_records.cpp - cont-asset6 asset-record loaders (see
// include/mkdx/core/asset_cont6.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept, and the comments name the guest labels of merged regions.
#include "mkdx/core/asset_cont6.h"
#include <cstring>
#include "mkdx/core/update.h"
#include "mkdx/core/clAbnmlHandleVirus.h"
namespace mkdx {
bool Sub74E890(void *node, void *frame, void *extra);   // 0x0074E890
void *Sub74C890(void *ranking, void *key);              // 0x0074C890
// 0x00AAB680 / 0x00EAEF61 - the lazily loaded 0x86-entry table (filled by
// 007BF400 and 006AE480).
extern u32 g_itemRemapTable[0x86];   // 0x00AAB680
extern u8 g_itemRemapReady;          // 0x00EAEF61
u8 Sub6CF520();                   // 0x006CF520
u8 get_field_0x4_006A7690();       // 0x006A7690
u32 asset_itemcategoryparameter_bin__helper_006A76C0(u32 a, u32 b);   // 0x006A76C0
void Sub4032E0(void *record, u32 value, u32 object);   // 0x004032E0
// [cont-asset6: next function]
// 0x00780790 - clone-battle course parameter loader (symbol map
// asset_clonebattlecourseparam_bin_00780790). Object in EDI.
// @lift 00780790
// @this edi
// @class CloneBattleParamOwner
// @branches 7
// @indirect 4
void CloneBattleParamLoad(CloneBattleParamOwner *self)
{
    // 007807BA: selection limit from the parameter singleton.
    u32 limit = *(u32 *)((u8 *)(uintptr_t)g_assetParamManager + 0xD4);  // 0x00EAEE5C

    // 007807C9: local record, the standard ItemCategoryRecord shape.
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

    // 00780802: open the asset (name in ECX, record in ESI).
    AssetMapLookupOrOpen((void *)0x009A42E8, &rec);    // 0x00433E10

    // 00780812: source = record+0x44 (+0x18) or null.
    u32 source = 0;
    if (rec.field44 != nullptr)
        source = (u32)(uintptr_t)rec.field44 + 0x18;

    // 00780820: walk the 0x28-byte entries, keeping the last index whose
    // +0x00 is <= the limit (signed compare).
    u32 count = (u8)rec.field3C;
    u32 selected = 0;
    if ((s32)count > 0) {
        u32 entry = source + 0x20;
        for (u32 i = 0; i < count; i++) {
            if ((s32)limit >= (s32)*(u32 *)(uintptr_t)entry)
                selected = i;
            entry += 0x28;
        }
    }

    // 0078084B: copy two fields of the selected entry.
    u32 entryBase = source + 0x20 + selected * 0x28;
    self->field90 = *(u32 *)(uintptr_t)(entryBase + 0x1C);   // +0x90
    self->field98 = *(u32 *)(uintptr_t)(entryBase + 0x24);   // +0x98

    // 00780867: allocate field98*8 bytes; the guest's 32x32 mul + seto turns
    // an overflow into 0xFFFFFFFF.
    u32 size = self->field98 * 8;
    bool overflow = (self->field98 != 0) && (size / 8 != self->field98);
    g_liveBlockCount++;                                 // 0x00EAF02C
    void *memory = g_malloc(overflow ? 0xFFFFFFFFu : size);   // 0x00943374
    if (memory == 0) {
        g_iat94365C(nullptr, nullptr);                   // 0x0094365C
        g_iat9434CC((void *)0x00EAB8A0, (void *)(uintptr_t)size,
                    (int)0x00A10178, g_liveBlockCount);  // 0x009434CC
        g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168,
                    0x51000);                           // 0x00943658
    }
    self->field94 = (u32)(uintptr_t)memory;              // +0x94

    // 007808D7: eight dwords of the selected entry into locals.
    u32 local[8];
    local[0] = *(u32 *)(uintptr_t)(entryBase + 0x00);
    local[1] = *(u32 *)(uintptr_t)(entryBase + 0x04);
    local[2] = *(u32 *)(uintptr_t)(entryBase + 0x08);
    local[3] = *(u32 *)(uintptr_t)(entryBase + 0x0C);
    local[4] = *(u32 *)(uintptr_t)(entryBase + 0x10);
    local[5] = *(u32 *)(uintptr_t)(entryBase + 0x14);
    local[6] = *(u32 *)(uintptr_t)(entryBase + 0x18);
    local[7] = *(u32 *)(uintptr_t)(entryBase + 0x1C);

    // 00780908: copy them into the array and duplicate each after the first
    // field98 slots (the guest stores at index count+i as well).
    if ((s32)self->field98 > 0) {
        for (u32 i = 0; i < self->field98; i++) {
            u32 *array = (u32 *)(uintptr_t)self->field94;
            array[i] = local[i];
            u32 value = *(u32 *)(uintptr_t)(self->field94 + i * 4);
            *(u32 *)(uintptr_t)(self->field94 + (self->field98 + i) * 4) = value;
        }
    }

    // 0078093A: the entry count doubles.
    self->field98 = self->field98 * 2;                   // +0x98

    // 00780942: release the temporary record.
    WorkerThreadTeardown(&rec);                         // 0x008494D0
}
// 0x0074BC90 - ranking record load/submit (symbol map
// asset_recordranking_02d_01d_02d__0074BC90). Six stack arguments.
// @lift 0074BC90
// @this none
// @branches 7
// @indirect 3
bool RecordRankingLoad(void *source, s32 v0, s32 v1, s32 v2, s32 v3,
                       s32 v4)
{
    // 0074BCD0: 0x1F8-byte frame, zeroed, then the 0x1E0-byte source record
    // copied in at +0x18 (the guest copies it in 0x30-byte chunks).
    u8 frame[0x1F8];
    Memset(frame, 0, 0x1F8);                  // 0x008C6F7E
    std::memcpy(frame + 0x18, source, 0x1E0);

    // 0074BD13: five-dword ranking key.
    AssetRankingKey key;
    key.k0 = (u32)v0;
    key.k1 = (u32)v1;
    key.k2 = (u32)v2;
    key.k3 = (u32)v3;
    key.k4 = (u32)v4;

    // 0074BD69: look the key up in the ranking container at [0x00EBBF88].
    AssetRecordRanking *ranking =
        (AssetRecordRanking *)(uintptr_t)0x00EBBF88;
    AssetRankingNode *out = nullptr;          // [ebp-0x35C]
    ranking->Find(&key, &out);                // 0x0074C980
    if (out != ranking->end) {                // +0x04
        // 0074BD8E: a found node asks the extra-record helper first.
        u32 extra[0x40] = {0};                // [ebp-0x160]
        if (Sub74E890((u8 *)out + 0x38, frame, extra) != 0)   // 0x0074E890
            return false;                    // 0074BDAA
        ranking = (AssetRecordRanking *)(uintptr_t)0x00EBBF88;
    }

    // 0074BDB7: create the node for the key and copy the frame into it.
    AssetRankingNode *node = (AssetRankingNode *)Sub74C890(ranking, &key);  // 0x0074C890
    std::memcpy(node, frame, 0x1F8);          // rep movsd 0x7E

    // 0074BDC3: build the ranking file name.
    char name[0x100];                        // [ebp-0x110]
    g_iat9434C4(name, 0x100, (const char *)0x009F4228,
                v0, v1, v2, v3, v4);          // 0x009434C4

    // 0074BE00: path string from the buffer, base string "F:/RecordRanking/".
    GuestString path;
    path.capacity = 0xF;
    path.size = 0;
    path.data.sso[0] = 0;
    u32 length = 0;
    while (name[length] != 0)                 // 0074BE22
        length++;
    StringAssign(&path, name, length);       // 0x00404BA0

    GuestString base;
    base.capacity = 0xF;
    base.size = 0;
    base.data.sso[0] = 0;
    StringAssign(&base, (const char *)0x009F4250, 0x11);   // 0x00404BA0

    // 0074BE6A: submit through the file-save system (EDX = the source
    // record, ECX = the path string).
    u32 result = 0;                          // [ebp-0x360]
    ClFileSaveSystemUpdate(&result, g_fileSaveSystem, &path, &base,
                           0xA, 0x30, 6);    // 0x00852F20 / 0x00EC29F8

    // 0074BE9B: release the base string.
    if (base.capacity >= 0x10) {
        g_liveBlockCount--;                  // 0x00EAF02C
        g_free(base.data.heap);              // 0x00943480
    }
    base.capacity = 0xF;
    base.size = 0;
    base.data.sso[0] = 0;

    // 0074BED1: release the path string.
    if (path.capacity >= 0x10) {
        g_liveBlockCount--;
        g_free(path.data.heap);
    }
    return true;                             // 0074BEEB: al = 1
}
// 0x006AE480 - item-category parameter apply (symbol map
// asset_itemcategoryparameter_bin_006AE480). Object at [ebp+8] -> EBX (ret 4).
//
// It resolves the current category pair from [[self+0x08]+0xC40] (+0xC4 /
// +0xBC), skips when nothing changed, and otherwise asks 0x006CF520 whether the
// pair is usable, maps the first value through the 0x86-entry table at
// 0x00AAB680 (loading it from 0x009A459C when needed - the same table as
// 007BF400), runs a vtable call on the +0x58 sub-object and stores the pair at
// +0x6C/+0x70. A -1 first value runs a deselect call instead.
// @lift 006AE480
// @this ebx
// @class ItemCategoryOwner
// @branches 15
// @indirect 3
void ItemCategoryParamApply(ItemCategoryOwner *self)
{
    // 006AE4AE: 0x34-byte entry from the (signed) +0x10 index.
    u32 entry = (u32)(uintptr_t)(0x00A9AC50 +
                                (u32)((s32)self->field10 * 0x34));

    // 006AE4B1: current source object.
    u8 *manager = (u8 *)(uintptr_t)self->field08;
    u32 source = *(u32 *)(manager + 0xC40);
    if (source == 0)
        return;

    u32 value1 = *(u32 *)(source + 0xC4);    // [ebp-0x64] (ESI)
    u32 value2 = *(u32 *)(source + 0xBC);    // [ebp-0x60]
    if (self->field6C == value1 &&          // +0x6C
        self->field70 == value2)            // +0x70
        return;

    if (value1 == 0xFFFFFFFF)
        goto deselect;

    if (Sub6CF520() == 0)                   // 0x006CF520
        return;

    {
        u32 index;
        if (get_field_0x4_006A7690() != 0)  // 0x006A7690
            index = asset_itemcategoryparameter_bin__helper_006A76C0(value1, value2);  // 0x006A76C0
        else
            index = *(u32 *)(uintptr_t)(0x00A8EBA0 + value1 * 4);

        // 006AE521: 0x14-byte record and one vtable call.
        u8 *owner20 = (u8 *)(uintptr_t)self->field20;
        u8 *record = *(u8 **)(owner20 + 0x40) + index * 0x14;
        Sub4032E0(record, *(u32 *)(entry + 0x2C), self->field0C);   // 0x004032E0
    }

    // 006AE53A: lazily load the shared 0x86-entry table.
    if (g_itemRemapReady == 0) {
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
        AssetMapLookupOrOpen((void *)0x009A459C, &rec);   // 0x00433E10
        u32 tableSource = 0;
        if (rec.field44 != nullptr)
            tableSource = (u32)(uintptr_t)rec.field44 + 0x18;
        for (u32 i = 0; i < 0x86; i++)
            g_itemRemapTable[i] = ((u32 *)(uintptr_t)tableSource)[i];
        g_itemRemapReady = 1;               // 006AE5A8
        WorkerThreadTeardown(&rec);         // 0x008494D0
    }

    {
        // 006AE5C1: map the value to the parameter index.
        u32 mapped;
        if (value1 == 0x83) {
            mapped = value1 - 0x7D;                    // 6
        } else {
            u32 value = g_itemRemapTable[value1];
            if (value == 0)
                mapped = value + 3;
            else if (value == 1)
                mapped = value;
            else if (value == 2)
                mapped = value;
            else if (value == 3)
                mapped = value + 1;
            else if (value == 4)
                mapped = value + 1;
            else
                mapped = 0;
        }

        // 006AE606: vtable call on the +0x58 sub-object.
        u8 *object = (u8 *)(uintptr_t)self->field0C;
        u32 sub = *(u32 *)(object + 0x58);
        void (*fn)(void *, u32, u32) =
            *(void (**)(void *, u32, u32))(uintptr_t)(sub + 0x14);
        fn((u8 *)(uintptr_t)object + 0x58, *(u32 *)(entry + 0x24), mapped);

        // 006AE619: the previous pair was empty - prime it.
        if (self->field6C == 0xFFFFFFFF) {
            u8 *object2 = (u8 *)(uintptr_t)self->field0C;
            u32 sub2 = *(u32 *)(object2 + 0x58);
            void (*fn2)(void *, u32, u32) =
                *(void (**)(void *, u32, u32))(uintptr_t)(sub2 + 0x14);
            fn2((u8 *)(uintptr_t)object2 + 0x58, *(u32 *)(entry + 0x20), 1);
        }
        self->field6C = value1;
    }
    self->field70 = value2;                 // 006AE656
    return;

deselect:                                  // 006AE63B
{
    u8 *object = (u8 *)(uintptr_t)self->field0C;
    u32 sub = *(u32 *)(object + 0x58);
    void (*fn)(void *, u32, u32) =
        *(void (**)(void *, u32, u32))(uintptr_t)(sub + 0x14);
    fn((u8 *)(uintptr_t)object + 0x58, *(u32 *)((u32)(uintptr_t)0x00A9AC50 +
                                (u32)((s32)self->field10 * 0x34) + 0x20), 2);
    self->field6C = 0xFFFFFFFF;
    self->field70 = value2;
}
}
// 0x0076A800 - one-time fill of the shape table from the asset record at
// 0x009A0518 (symbol map asset_carsteereffectparam_bin_0076A800). Object in
// EDI from [0x00EAEF50] (g_shapeTable); +0x948 is the "loaded" byte. The
// record's byte counts at +0x3C..+0x43 drive six array copies into the object
// at +0x00 / +0x21C / +0x358 / +0x470 / +0x6F0 / +0x768 / +0x7B8 / +0x858;
// the +0x21C block scales each entry's float by the double at 0x00A17CD8.
// @lift 0076A800
// @this edi
// @class ShapeTableOwner
// @branches 18
// @indirect 0
void ShapeTableLoad(ShapeTableOwner *self)
{
    u8 *object = (u8 *)(uintptr_t)g_shapeTable;   // 0x00EAEF50 (the singleton)
    if (self->field948 != 0)              // 0076A831
        return;

    // 0076A841: load the record at 0x009A0518.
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
    AssetMapLookupOrOpen((void *)0x009A0518, &rec);   // 0x00433E10

    // 0076A888: source = record+0x44 (+0x18) or null.
    u32 source = 0;
    if (rec.field44 != nullptr)
        source = (u32)(uintptr_t)rec.field44 + 0x18;
    u32 cursor = source;
    u8 *bytes = (u8 *)&rec;

    // 0076A896: count at +0x3C: dwords into the object itself.
    u32 count = bytes[0x3C];
    for (u32 i = 0; i < count; i++) {
        *(u32 *)(object + i * 4) = *(u32 *)(uintptr_t)cursor;
        cursor += 4;
    }

    // 0076A8AD: count at +0x3D: 8-byte entries into +0x21C, each pair's second
    // dword scaled by the double at 0x00A17CD8.
    count = bytes[0x3D];
    if ((s32)count > 0) {
        double scale = *(double *)(uintptr_t)0x00A17CD8;   // fld qword
        u8 *destination = object + 0x21C;
        do {
            *(u32 *)(destination - 4) = *(u32 *)(uintptr_t)cursor;
            *(u32 *)destination = *(u32 *)(uintptr_t)(cursor + 4);
            float value = *(float *)destination * (float)scale;   // fmul st(1)
            cursor += 8;
            destination += 8;
            count--;
            *(float *)(destination - 8) = value;          // fstp [ecx-8]
        } while (count != 0);
    }

    // 0076A8DD: count at +0x3E: 7-dword blocks into +0x358.
    count = bytes[0x3E];
    if ((s32)count > 0) {
        u8 *destination = object + 0x358;
        do {
            for (u32 i = 0; i < 7; i++)
                *(u32 *)(destination + i * 4) = *(u32 *)(uintptr_t)(cursor + i * 4);
            cursor += 0x1C;
            destination += 0x1C;
            count--;
        } while (count != 0);
    }

    // 0076A907: count at +0x3F: 4-dword blocks into +0x470.
    count = bytes[0x3F];
    if ((s32)count > 0) {
        u8 *destination = object + 0x470;
        do {
            for (u32 i = 0; i < 4; i++)
                *(u32 *)(destination + i * 4) = *(u32 *)(uintptr_t)(cursor + i * 4);
            cursor += 0x10;
            destination += 0x10;
            count--;
        } while (count != 0);
    }

    // 0076A934: count at +0x40: 3-dword blocks into +0x6F0.
    count = bytes[0x40];
    if ((s32)count > 0) {
        u8 *destination = object + 0x6F0;
        do {
            for (u32 i = 0; i < 3; i++)
                *(u32 *)(destination + i * 4) = *(u32 *)(uintptr_t)(cursor + i * 4);
            cursor += 0x0C;
            destination += 0x0C;
            count--;
        } while (count != 0);
    }

    // 0076A95B: count at +0x41: 2-dword blocks into +0x768.
    count = bytes[0x41];
    if ((s32)count > 0) {
        u8 *destination = object + 0x768;
        do {
            for (u32 i = 0; i < 2; i++)
                *(u32 *)(destination + i * 4) = *(u32 *)(uintptr_t)(cursor + i * 4);
            cursor += 8;
            destination += 8;
            count--;
        } while (count != 0);
    }

    // 0076A983: count at +0x42: 4-dword blocks into +0x7B8.
    count = bytes[0x42];
    if ((s32)count > 0) {
        u8 *destination = object + 0x7B8;
        do {
            for (u32 i = 0; i < 4; i++)
                *(u32 *)(destination + i * 4) = *(u32 *)(uintptr_t)(cursor + i * 4);
            cursor += 0x10;
            destination += 0x10;
            count--;
        } while (count != 0);
    }

    // 0076A9B0: count at +0x43: 6-dword blocks into +0x858.
    count = bytes[0x43];
    if ((s32)count > 0) {
        u8 *destination = object + 0x858;
        do {
            for (u32 i = 0; i < 6; i++)
                *(u32 *)(destination + i * 4) = *(u32 *)(uintptr_t)(cursor + i * 4);
            cursor += 0x18;
            destination += 0x18;
            count--;
        } while (count != 0);
    }

    // 0076A9EB: release the record and mark the table loaded.
    WorkerThreadTeardown(&rec);          // 0x008494D0
    self->field948 = 1;                  // 0076A9F3
}
}
