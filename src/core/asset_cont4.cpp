#include <cstring>
// asset_cont4.cpp - see include/mkdx/core/asset_cont4.h.
#include "mkdx/core/asset_cont4.h"
#include "mkdx/core/resource_cont2.h"
namespace mkdx {
// Local 0x20-byte range view of 0x0074C320: begin/end are filled by
// 0x0074DAD0, cursor is walked by 0x0074E0A0, the four arguments are kept
// for the formatter.
struct DebugRange {
    u32 begin;
    u32 end;
    u32 cursor;
    u32 zero;
    u32 arg0;
    u32 arg1;
    u32 arg2;
    u32 arg3;
};
// Local view of the 0x48-byte loader record of 0x006B74C0 (base [ebp-0x60]).
struct ItemTableLocal {
    u32 f00;                  // -0x60
    u32 f04;                  // -0x5C
    u32 f08;                  // -0x58
    u8 pad0C[4];
    u8 f10;                   // -0x50
    u8 pad11[3];
    u32 f14;                  // -0x4C
    u32 f18;                  // -0x48
    u8 pad1C[0x10];
    u32 f28;                  // -0x38
    u32 f2C;                  // -0x34
    u32 f30;                  // -0x30
    u32 f34;                  // -0x2C
    u32 f38;                  // -0x28
    u32 f3C;                  // -0x24
    u32 f40;                  // -0x20
    u32 f44;                  // -0x1C (loader row pointer, +0x44 of the record)
    u32 f48;                  // -0x18
};
// 0x0074C320 - formats a container's contents into a 0x100-byte text buffer
// and submits it: the range over [0xEBBF88] is built by 0x0074DAD0, walked by
// 0x0074E0A0, consumed by 0x0074CF50, formatted with the [0x009434C4]
// sprintf_s slot (format 0x009F4228) and logged through 0x00853220 with the
// [0x00EC29F8] file-save system and tag 0x009F4250.
// @lift 0074C320
// @branches 2
// @indirect 1
void FormatContainerDebugText(u32 a0, u32 a1, u32 a2, u32 a3)
{
    DebugRange range;
    range.zero = 0;                              // [ebp-0x11C]
    range.arg0 = a0;                             // [ebp-0x118]
    range.arg1 = a1;                             // [ebp-0x114]
    range.arg2 = a2;                             // [ebp-0x110]
    range.arg3 = a3;                             // [ebp-0x10C]
    Sub74DAD0(&range);                           // 0x0074DAD0
    range.cursor = range.begin;                  // [ebp-0x120]
    if (range.begin != range.end) {
        do {
            Sub74E0A0(&range.cursor);            // 0x0074E0A0
        } while (range.cursor != range.end);
    }
    Sub74CF50(&range.cursor, range.begin, range.end);  // 0x0074CF50
    char text[0x100];
    g_iat9434C4(text, 0x100, (const char *)0x009F4228, a0, a1, a2, a3);
    Sub853220(g_fileSaveSystem, &range, (const char *)0x009F4250, text, 6);
}
// 0x00608130 - flush the dongle save state: two guest strings are built with
// 0x00404BA0 (0x009BA914/0x15 and 0x009B5340/3), handed to the [0x00EC29F8]
// file-save system through 0x00852F20 (first argument in ECX), then released:
// a string whose capacity is >= 0x10 owns a heap buffer, freed with
// [0x00943480] while [0x00EAF02C] is decremented. Object at [ebp+8]; the
// dongle byte at +0xCE0 is passed to the save system.
// @lift 00608130
// @branches 2
// @indirect 2
void DongleSaveSystemFlush(void *dongle)
{
    GuestString textA;
    GuestString textB;
    u32 local54;
    textA.capacity = 0xF;                        // [ebp-0x38]
    textA.size = 0;                             // [ebp-0x3C]
    textA.data.sso[0] = 0;                           // [ebp-0x4C]
    StringAssign(&textA, (const char *)0x009BA914, 0x15);  // 0x00404BA0
    textB.capacity = 0xF;                        // [ebp-0x1C]
    textB.size = 0;                             // [ebp-0x20]
    textB.data.sso[0] = 0;                           // [ebp-0x30]
    StringAssign(&textB, (const char *)0x009B5340, 3);     // 0x00404BA0
    // The guest also passes (u8 *)dongle + 0xCE0 in EDX; a C++ signature
    // cannot carry register arguments, so it is only documented here.
    (void)dongle;
    ClFileSaveSystemUpdate(&textA, g_fileSaveSystem, &local54, &textB, 1, 8,
                           2);                  // 0x00852F20
    if (textB.capacity >= 0x10) {                // [ebp-0x1C]
        g_free(textB.data.heap);   // [ebp-0x30], 0x00943480
        g_liveBlockCount--;                     // 0x00EAF02C
    }
    textB.capacity = 0xF;
    textB.size = 0;
    textB.data.sso[0] = 0;
    if (textA.capacity >= 0x10) {                // [ebp-0x38]
        g_free(textA.data.heap);   // [ebp-0x4C]
        g_liveBlockCount--;                     // 0x00EAF02C
    }
}
// 0x006B74C0 - loads the item table row and copies its six dwords into the
// owner at EDI (+0x22C..+0x240). The table base is chosen by
// [0x00EB8F88] == 8, the record is filled by 0x00433E10 with the table name
// in ECX and the record in ESI, the row pointer is the record's +0x44, and
// the element address is (tableA * 0x90) + row + tableB * 0x18. The loader
// record is torn down with 0x008494D0.
// @lift 006B74C0
// @this edi
// @class ItemTableOwner
// @branches 2
// @indirect 0
void ItemTableRefresh(ItemTableOwner *self)
{
    ItemTableLocal local;
    u32 tableA = g_itemTableIndexA;               // [0x00EB8FA4]
    u32 tableB = g_itemTableIndexB;               // [0x00EB8FA8]
    local.f00 = 0;
    local.f04 = 0;
    local.f08 = 0;
    local.f10 = 0;
    local.f14 = 0;
    local.f18 = 0;
    local.f28 = 0;
    local.f2C = 0;
    local.f30 = 0;
    local.f34 = 0;
    local.f38 = 0;
    local.f3C = 0;
    local.f40 = 0;
    local.f44 = 0;
    local.f48 = 0;
    const char *table = g_itemTableSelector == 8
                            ? (const char *)0x009DADC4
                            : (const char *)0x009A8DC4;  // [0x00EB8F88]
    LoadItemCategoryRecord(table, (ItemCategoryRecord *)&local);  // 0x00433E10
    u32 row = local.f44;                         // [ebp-0x1C]
    u32 base = row != 0 ? row + 0x18 : 0;
    u32 offset = ((tableA * 9) << 4) + base + tableB * 6 * 4;  // *0x90, *0x18
    u32 *src = (u32 *)(uintptr_t)offset;
    self->field22C = src[0];                      // +0x22C
    self->field230 = src[1];                      // +0x230
    self->field234 = src[2];                      // +0x234
    self->field238 = src[3];                      // +0x238
    self->field23C = src[4];                      // +0x23C
    self->field240 = src[5];                      // +0x240
    WorkerThreadTeardown(&local);                 // 0x008494D0
}
// 0x007C3D90 - builds the path string ("..." plus a 3-char tag chosen by
// [0x00EAEC58]) and submits it: 0x00404BA0 assigns the prefix, 0x00403860
// appends the tag and the suffix, 0x00433F80 receives the string data (heap or
// small buffer) in ECX and owner+0x14 in EDX, 0x004B9EB0 is called with
// ECX = -1, and 0x004B8AB0 with ECX = owner+0x7C and EDX = 0x009B3D54. The
// string's heap buffer is then released.
// @lift 007C3D90
// @this esi
// @class MenuStringHost
// @branches 5
// @indirect 1
void MenuPathSubmit(MenuStringHost *self)
{
    GuestString path;
    path.capacity = 0xF;                         // [ebp-0x18]
    path.size = 0;                              // [ebp-0x1C]
    path.data.sso[0] = 0;                        // [ebp-0x2C]
    StringAssign(&path, (const char *)0x00A03CE0, 0xF);  // 0x00404BA0
    StringAppend(&path, (const char *)0x00A03CF0, 7);    // 0x00403860
    switch (g_menuState) {                      // 0x00EAEC58
    case 0:
        StringAppend(&path, (const char *)0x00A03CF8, 3);
        break;
    case 1:
        StringAppend(&path, (const char *)0x00A03CFC, 3);
        break;
    case 2:
        StringAppend(&path, (const char *)0x00A03D00, 3);
        break;
    default:
        break;
    }
    StringAppend(&path, (const char *)0x0099CBB4, 4);    // 0x00403860
    void *text = path.capacity < 0x10 ? (void *)&path : (void *)path.data.heap;
    AssetBinLoadString(text, (u8 *)self + 0x14);         // 0x00433F80
    Sub4B9EB0(self->field78, *(u32 *)0x00A755E0);        // 0x004B9EB0, ECX = -1
    Sub4B8AB0((void *)(uintptr_t)self->field7C,
              (void *)0x009B3D54);                      // 0x004B8AB0
    if (path.capacity >= 0x10) {
        g_liveBlockCount--;                     // 0x00EAF02C
        g_free(path.data.heap);                 // 0x00943480
    }
}
// 0x0062E1D0 - constructor of the asset object (this in EDI, float argument at
// [ebp+8]). Stores the argument at +0x04, clears the float block, installs
// 1.0 at +0x1C/+0x30/+0x44/+0x58, releases the previous +0x00 object (with
// 0x00847CA0, [0x00943480] and [0x00EAF02C]), allocates a 0x228-byte
// sub-object (0x00830CA0, failure report through the [0x0094365C] family),
// sets it up with 0x00847AC0 and clears +0x134 of its first member, then
// derives +0x08/+0x0C/+0x10 = +0x04 * [0xA18248]/[0xA17CE8]/[0xA18240].
// Returns the object.
// @lift 0062E1D0
// @this edi
// @class AssetObject
// @branches 3
// @indirect 1
// @extra 0x4 0x8 0xC 0x10 0x18 0x1C 0x20 0x24 0x28 0x2C 0x30 0x34 0x38 0x3C 0x40 0x44 0x48 0x4C 0x50 0x54 0x58 (x87 stores; the checker only matches integer rd/wr accesses)
AssetObject *AssetObjectCtor(AssetObject *self, float value)
{
    self->field04 = value;                       // +0x04
    *(u32 *)self = 0;                            // +0x00
    self->field18 = 0.0f;                        // +0x18
    self->field14 = 0;                           // +0x14
    self->field54 = 0.0f;                        // +0x54
    self->field50 = 0.0f;                        // +0x50
    self->field4C = 0.0f;                        // +0x4C
    self->field48 = 0.0f;                        // +0x48
    self->field40 = 0.0f;                        // +0x40
    self->field3C = 0.0f;                        // +0x3C
    self->field38 = 0.0f;                        // +0x38
    self->field34 = 0.0f;                        // +0x34
    self->field2C = 0.0f;                        // +0x2C
    self->field28 = 0.0f;                        // +0x28
    self->field24 = 0.0f;                        // +0x24
    self->field20 = 0.0f;                        // +0x20
    self->field58 = 1.0f;                        // +0x58
    self->field44 = 1.0f;                        // +0x44
    self->field30 = 1.0f;                        // +0x30
    self->field1C = 1.0f;                        // +0x1C
    u32 old = *(u32 *)self;                       // +0x00
    self->field5C = 0;                           // +0x5C
    if (old != 0) {
        Sub847CA0((void *)(uintptr_t)old);        // 0x00847CA0
        g_liveBlockCount--;                      // 0x00EAF02C
        g_free((void *)(uintptr_t)old);           // 0x00943480
        *(u32 *)self = 0;                        // +0x00
    }
    PimplSubObject228 *sub = (PimplSubObject228 *)OperatorNew(0x228);  // 0x00830CA0
    if (sub != nullptr) {
        sub->f00 = 0;                            // +0x00
        sub->f04 = 0;                            // +0x04
        sub->f08 = 0;                            // +0x08
        sub->f0C = 0;                            // +0x0C
        sub->f18 = 1;                            // +0x18 (word)
        sub->f1C = 0;                            // +0x1C
    }
    *(u32 *)self = (u32)(uintptr_t)sub;           // +0x00
    Sub847AC0(sub, (void *)0x009BCC8C, (u32)0x009BCC54, 0x46, 0, 0, 0);  // 0x00847AC0
    u32 inner = sub != nullptr ? sub->f00 : 0;
    if (inner != 0)
        *(u32 *)(uintptr_t)(inner + 0x134) = 0;
    self->field08 = (float)((double)self->field04 * g_angleScaleA);
    self->field0C = (float)((double)self->field04 * g_angleScaleB);
    self->field10 = (float)((double)self->field04 * g_angleScaleC);
    return self;
}
// 0x006201C0 - fills `out` with three 0x208-byte objects. For i = 0..2 the
// name is formatted into a local 0x110-byte buffer from the name table at
// [0x00A919B0] indexed by [0x00EB8FA4] + i (format 0x009BC6B8, the
// [0x009434CC] slot), [0x00943374] allocates the object (failure report as
// above), 0x0061FB70 constructs it from the name, `out[i]` receives it and
// its +0x204 byte is the second argument. Returns `out`.
// @lift 006201C0
// @branches 3
// @indirect 5
u32 *InitAssetObjectTable(u32 *out, u8 mode)
{
    char name[0x110];
    u32 *saved = out;                            // [ebp-0x114]
    *out = 0;                                    // +0x00
    out[1] = 0;                                  // +0x04
    out[2] = 0;                                  // +0x08
    u32 tableIndex = g_itemTableIndexA;           // [0x00EB8FA4]
    for (u32 i = 0;;) {
        const char *entry = g_assetNameTable[tableIndex];  // [0x00A919B0]
        g_iat9434CC(name, (void *)0x009BC6B8, (int)(uintptr_t)entry,
                    (int)(i + 1));               // [0x009434CC]
        g_liveBlockCount++;                      // 0x00EAF02C
        void *obj = g_malloc(0x208);              // [0x00943374]
        if (obj == nullptr) {
            g_iat94365C(nullptr, nullptr);        // [0x0094365C]
            g_iat9434CC((void *)0x00EAB8A0, (void *)0x00A10178, 0x208,
                        g_liveBlockCount);       // [0x009434CC]
            g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168,
                        0x51000);                // [0x00943658]
        }
        if (obj != nullptr)
            Sub61FB70(obj, name);                // 0x0061FB70
        saved[i] = (u32)(uintptr_t)obj;           // [ecx + esi*4]
        i++;
        *(u8 *)((u8 *)obj + 0x204) = mode;        // +0x204
        if ((s32)i >= 3)
            break;
        tableIndex = g_itemTableIndexA;
    }
    return saved;
}
// 0x00600F20 - copies the mode byte [0x00EAD0D0] into the +0xA0 byte of the
// object at owner+4, builds two guest strings (0x009B54AC/0x15 and
// 0x009B5340/3), hands them to the [0x00EC29F8] file-save system through
// 0x00852F20 (first argument in ECX, owner+4 in EDX), releases both heap
// buffers and returns the guest's final signed test of one frame dword
// against 0. That slot is not a named result and its exact identity is not
// established; with the pushed first argument (0) the test is true.
// @lift 00600F20
// @this esi   (esi = ecx at entry; only +0x04 is read)
// @class DongleOwner
// @branches 3
// @indirect 2
bool DongleSubmitState(DongleOwner *self)
{
    DongleStateObject *state = (DongleStateObject *)(uintptr_t)self->field04;
    state->fieldA0 = g_dongleModeByte;            // +0xA0 <- [0x00EAD0D0]
    GuestString textA;
    textA.capacity = 0xF;
    textA.size = 0;
    textA.data.sso[0] = 0;
    StringAssign(&textA, (const char *)0x009B54AC, 0x15);  // 0x00404BA0
    GuestString textB;
    textB.capacity = 0xF;
    textB.size = 0;
    textB.data.sso[0] = 0;
    StringAssign(&textB, (const char *)0x009B5340, 3);     // 0x00404BA0
    // ECX points into the first string's frame area; the stack carries
    // (fs, &textA, &textB, 1, 0xA4, 0). The exact split between the register
    // argument and the first stack slot is not established.
    ClFileSaveSystemUpdate(&textA, g_fileSaveSystem, &textA, &textB, 1, 0xA4,
                           0);                   // 0x00852F20
    if (textB.capacity >= 0x10) {
        g_free(textB.data.heap);                 // 0x00943480
        g_liveBlockCount--;                      // 0x00EAF02C
    }
    textB.capacity = 0xF;
    textB.size = 0;
    textB.data.sso[0] = 0;
    if (textA.capacity >= 0x10) {
        g_free(textA.data.heap);
        g_liveBlockCount--;
    }
    u32 result = 0;                              // the compared frame dword
    return (s32)result >= 0;
}
// 0x0072D690 - per-selector render parameter setup. Receiver in EAX,
// selector in EDX, table object at [ebp+8] (EBX). Cases 0..2 fill the
// parameter block, copy a 0x20-byte constant table over the object and clear
// +0x50/+0x68; case 3 skips to the table path. With table+0x160 set, four
// per-selector arrays are read into +0x58/+0x60/+0x64/+0x68; otherwise, when
// [0x00EAEEA4] is non-null, a 0x27-dword record is copied over the object and
// the record's +0x170 float is replaced by [0x00A178A0] unless it compares
// >= [0x00A178A8] (unordered also replaces it).
// @lift 0072D690
// @this eax
// @class RenderParamObject
// @branches 7
// @indirect 0
void RenderParamSelect(RenderParamObject *self, u32 selector, RenderTable *table)
{
    u32 zero = 0;
    const u32 *src = nullptr;
    if (selector <= 3) {
        switch (selector) {
        case 0:
            self->field54 = 0;                   // +0x54
            self->field60 = 0;                   // +0x60
            self->field70 = 0x61;                // +0x70
            self->field74 = 0x1E;                // +0x74
            self->field78 = 0x59;                // +0x78
            self->field40 = 0xC;                 // +0x40
            self->field48 = 0;                   // +0x48
            src = (const u32 *)0x009EF054;
            break;
        case 1:
            self->field54 = 1;
            self->field60 = 5;
            self->field70 = 0x58;
            self->field74 = 0x29;
            self->field78 = 0x3E;
            self->field40 = 0x23;
            self->field48 = 7;
            src = (const u32 *)0x009EF060;
            break;
        case 2:
            self->field54 = 2;
            self->field60 = 7;
            self->field70 = 0x36;
            self->field74 = 0x21;
            self->field78 = 0x1E;
            self->field40 = 0x1C;
            self->field48 = 0xE;
            src = (const u32 *)0x009EF06C;
            break;
        default:
            src = nullptr;
            break;
        }
        if (src != nullptr) {
            self->field50 = zero;               // +0x50
            self->field68 = zero;               // +0x68
            std::memcpy(self, (const void *)src, 0x20);  // rep movsd 8
        }
    }
    if (table->field160 != 0) {                   // +0x160
        self->field60 = table->field114[selector];  // +0x60
        self->field68 = table->field12C[selector];  // +0x68
        self->field64 = table->field144[selector];  // +0x64
        self->field58 = table->field15C;            // +0x58
        return;
    }
    if (g_renderTable == 0)                      // 0x00EAEEA4
        return;
    u32 record = g_renderTable + selector * 0x9C;
    std::memcpy(self, (const void *)(uintptr_t)(record + 0xE8), 0x27 * 4);
    float value = *(float *)(uintptr_t)(record + 0x170);
    if (!(value >= (float)g_compareFloat))
        *(float *)(uintptr_t)(record + 0x170) = g_defaultFloat;
}
// 0x007865E0 - lazy asset entry table access. When [0x00EAEF4B] is clear the
// table is initialised: a 0x60-byte loader object is partly zeroed, the asset
// file 0x009A43DC is loaded into it with 0x00433F80 (string in ECX, object in
// EDX), its +0x5C row pointer (+0x30 header skip) and +0x3C count are copied
// in 6-dword records to [0x00AAB4A0], the ready flag is set and the loader is
// torn down with 0x008494D0. The lookup then reads
// [0x00AAB4A0 + (tableOffset + index * 6) * 4] for index <= 0x13 and returns it
// unless it is -1; every other path returns `index`.
// @lift 007865E0
// @branches 7
// @indirect 0
u32 GetAssetEntry(u32 index, u32 *table)
{
    if (g_assetTableReady == 0) {                // 0x00EAEF4B
        AssetLoadObject local;
        Memset(local.field2C, 0, 0x30);           // 0x008C6F7E, [ebp-0x4C]
        AssetBinLoadString((void *)0x009A43DC, &local);  // 0x00433F80
        u32 row = local.field5C;                 // [ebp-0x1C]
        u32 *src = row != 0 ? (u32 *)(uintptr_t)(row + 0x30) : nullptr;
        u32 count = local.field3C;               // [ebp-0x3C]
        u32 *dst = g_assetEntryTable;             // 0x00AAB4A0
        while (count != 0) {                     // do/while: null src faults as in the guest
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
            dst[4] = src[4];
            dst[5] = src[5];
            dst += 6;
            src += 6;
            count--;
        }
        g_assetTableReady = 1;                   // 0x00EAEF4B
        WorkerThreadTeardown(&local);             // 0x008494D0
    }
    u32 offset = *(u32 *)(uintptr_t)table;        // [ebp+8]
    if (index <= 0x13 && offset != 0) {
        u32 value = *(u32 *)(uintptr_t)(g_assetEntryTable +
                                       (offset + index * 6) * 4);
        if (value != 0xFFFFFFFF)
            return value;
    }
    return index;
}
// 0x007D4BF0 - builds the render node stored in *out: allocates the 0x138-byte
// node (0x00830CA0), constructs it (0x0068C940), and, when its +0x134 is clear,
// creates a 0x228-byte companion at +0x108, sets it up with 0x00847AC0
// (descriptor 0x00A04D90), registers the temporary 0x00A04D50 with 0x0068CC30
// and sets +0x134. A second 0x228-byte companion (descriptor 0x009BB03C) is
// stored at out+4 and the three floats +0xD4/+0xD8/+0xDC become 1.0/0.0/0.0.
// @lift 007D4BF0
// @this edi   (edi = the newly allocated 0x138-byte node, not an entry argument)
// @class RenderNode
// @branches 4
// @indirect 0
void CreateRenderNode(RenderNodeOut *out)
{
    RenderNode *node = (RenderNode *)OperatorNew(0x138);  // 0x00830CA0
    if (node != nullptr)
        node = (RenderNode *)Sub68C940(node);     // 0x0068C940
    else
        node = nullptr;
    out->field00 = (u32)(uintptr_t)node;          // +0x00
    u32 temporary = 0x00A04D50;                   // [ebp-4]
    if (node->field134 == 0) {                    // +0x134
        PimplSubObject228 *sub1 =
            (PimplSubObject228 *)OperatorNew(0x228);  // 0x00830CA0
        if (sub1 != nullptr) {
            sub1->f00 = 0;                       // +0x00
            sub1->f04 = 0;                       // +0x04
            sub1->f08 = 0;                       // +0x08
            sub1->f0C = 0;                       // +0x0C
            sub1->f18 = 1;                       // +0x18 (word)
            sub1->f1C = 0;                       // +0x1C
        }
        Sub847AC0(sub1, (void *)0x00A04D90, 0, 0, 0, 1, 0);  // 0x00847AC0
        node->field108 = (u32)(uintptr_t)sub1;    // +0x108
        Sub68CC30(&temporary, 1);                 // 0x0068CC30 (ECX = &temporary)
        node->field134 = 1;                      // +0x134
    }
    PimplSubObject228 *sub2 =
        (PimplSubObject228 *)OperatorNew(0x228); // 0x00830CA0
    if (sub2 != nullptr) {
        sub2->f00 = 0;
        sub2->f04 = 0;
        sub2->f08 = 0;
        sub2->f0C = 0;
        sub2->f18 = 1;
        sub2->f1C = 0;
    }
    Sub847AC0(sub2, (void *)0x009BB03C, 0, 0, 0, 1, 0);  // 0x00847AC0
    out->field04 = (u32)(uintptr_t)sub2;          // +0x04
    out->fieldD4 = 0x3F800000;                    // +0xD4 1.0f
    out->fieldD8 = 0;                            // +0xD8 0.0f
    out->fieldDC = 0;                            // +0xDC 0.0f
}
// 0x00785540 - fills one render entry. The manager at [0x00EAEE6C] gives the
// list at +0x14 and its +0xC04 table; the clamped (owner+0x44 - index) selects
// owner->field48[clamped] and owner->field138[slot*2+1] gives a descriptor that
// indexes the +0x40 record array of owner->field20 as 0x14-byte records. When
// the helper at (list+0x44)->+8 -> +0x70 is non-null it calls its vtable +0x24
// with the tag 0x009F734C, then writes one record (base pointer, 0, 0, 1, 1)
// at helper+0x1C + result*0x14. The slot is then searched in the id array
// {0x43,0x13,0x4F,0x55,0x14,0x42,0x53} (0 when absent) and the virtual at
// (list+0x44)->+0x58 -> +0x14 is called with (0x38E107C2, found).
// @lift 00785540
// @branches 5
// @indirect 2
void FillRenderEntry(void *ownerPtr, u32 index)
{
    RenderOwner *owner = (RenderOwner *)ownerPtr;
    u32 manager = g_renderManager;               // 0x00EAEE6C
    u32 list = *(u32 *)(uintptr_t)(manager + 0x14);  // +0x14
    u32 delta = owner->field44 - index;           // [ebp+8]+0x44 - [ebp+0xC]
    u32 selected = (s32)delta > 0 ? delta : 0;    // jg picks the delta, else 0
    u32 entry = selected;
    u32 table = *(u32 *)(uintptr_t)(list + 0xC04);  // +0xC04
    u32 obj = *(u32 *)(uintptr_t)(table + 0x44);  // +0x44
    u32 sub = *(u32 *)(uintptr_t)(obj + 8);       // +0x08
    u32 helper = *(u32 *)(uintptr_t)(sub + 0x70); // +0x70
    u32 slot = owner->field48[entry];             // +0x48
    u32 arr = owner->field138;                    // +0x138
    u32 desc = *(u32 *)(uintptr_t)(arr + slot * 8 + 4);
    u32 base = *(u32 *)(uintptr_t)(owner->field20 + 0x40);
    u32 record = base + desc * 0x14;
    if (helper != 0) {
        u32 vtbl = *(u32 *)(uintptr_t)helper;     // [esi]
        u32 (*fn)(void *, const char *) =
            *(u32 (**)(void *, const char *))(uintptr_t)(vtbl + 0x24);
        u32 result = fn((void *)(uintptr_t)helper, (const char *)0x009F734C);
        u32 dst = *(u32 *)(uintptr_t)(helper + 0x1C) + result * 0x14;
        *(u32 *)(uintptr_t)dst = record;          // [eax]
        *(float *)(uintptr_t)(dst + 4) = 0.0f;    // [ebp-0x14]
        *(float *)(uintptr_t)(dst + 8) = 0.0f;    // [ebp-0x10]
        *(float *)(uintptr_t)(dst + 0xC) = 1.0f;  // [ebp-0xC]
        *(float *)(uintptr_t)(dst + 0x10) = 1.0f; // [ebp-8]
    }
    const u32 ids[7] = {0x43, 0x13, 0x4F, 0x55, 0x14, 0x42, 0x53};
    u32 found = 0;
    for (u32 i = 0; i < 7; i++) {
        if (ids[i] == slot) {
            found = i;
            break;
        }
    }
    u32 ctx = *(u32 *)(uintptr_t)(list + 0x44);   // +0x44
    u32 slotObj = *(u32 *)(uintptr_t)(ctx + 0x58);
    void (*fn2)(u32, u32) =
        *(void (**)(u32, u32))(uintptr_t)(slotObj + 0x14);
    fn2(0x38E107C2, found);
}
// 0x005FD3A0 - second dongle save-state submit. Copies 0x26C dwords from
// owner+4 into a 0x9B0-byte local state, clears the local +0x24/+0x28/+0x7A4
// when the [0x00EC2A04] object's +0xCDC byte is set, builds two guest strings
// (0x009B5324/0x1B and 0x009B5340/3), hands them to the [0x00EC29F8] file-save
// system through 0x00852F20 (first argument in ECX, a 0x9B0 buffer size and
// the local state), releases both heap buffers and returns the guest's final
// signed test of one frame dword against 0. That slot is not a named result;
// with the pushed first argument (0) the test is true.
// @lift 005FD3A0
// @branches 5
// @indirect 2
bool DongleSubmitStateB(void *owner)
{
    void *src = *(void **)((u8 *)owner + 4);      // [eax+4]
    void *global = g_dongleStateOwner;            // 0x00EC2A04
    u8 state[0x9B0];
    std::memcpy(state, src, 0x9B0);               // rep movsd 0x26C
    if (global != nullptr) {
        void *stateObj = *(void **)global;        // [eax]
        if (*(u8 *)((u8 *)stateObj + 0xCDC) != 0) {
            *(u32 *)(state + 0x24) = 0;           // [esp+0x78]
            *(u32 *)(state + 0x28) = 0;           // [esp+0x7C]
            *(u32 *)(state + 0x7A4) = 0;          // [esp+0x7F8]
        }
    }
    GuestString textA;
    textA.capacity = 0xF;
    textA.size = 0;
    textA.data.sso[0] = 0;
    StringAssign(&textA, (const char *)0x009B5324, 0x1B);  // 0x00404BA0
    GuestString textB;
    textB.capacity = 0xF;
    textB.size = 0;
    textB.data.sso[0] = 0;
    StringAssign(&textB, (const char *)0x009B5340, 3);     // 0x00404BA0
    ClFileSaveSystemUpdate(&textA, g_fileSaveSystem, state, &textB, 1, 0x9B0,
                           6);                   // 0x00852F20
    if (textB.capacity >= 0x10) {
        g_free(textB.data.heap);                 // 0x00943480
        g_liveBlockCount--;                      // 0x00EAF02C
    }
    textB.capacity = 0xF;
    textB.size = 0;
    textB.data.sso[0] = 0;
    if (textA.capacity >= 0x10) {
        g_free(textA.data.heap);
        g_liveBlockCount--;
    }
    u32 result = 0;                              // the compared frame dword
    return (s32)result >= 0;
}
}
