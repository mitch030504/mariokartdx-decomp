// asset_cont5.cpp - continuation of the `asset` group (see
// include/mkdx/core/asset_cont5.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept, and the comments name the guest labels of merged regions.
#include <cstring>
#include "mkdx/core/asset_cont5.h"
#include "mkdx/core/clLineManager.h"   // g_lineManager (0x00EC29D0)
namespace mkdx {
// Local view of the record filled by AssetBinLoadString (0x00433F80) at
// [ebp-0x74]. Same prefix shape as ItemCategoryRecord; the tail fields are
// the ones this function reads.
namespace {
class AssetParamRecord {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u32 field08;              // +0x08
    u8 field10;               // +0x10
    u32 field14;              // +0x14
    u32 field18;              // +0x18
    u32 field1C;              // +0x1C
    u32 field20;              // +0x20
    u8 pad24[4];
    u32 field28;              // +0x28
    u8 field2C[0x30];          // +0x2C..+0x5B (memset)
    u32 field5C;              // +0x5C
    u32 field60;              // +0x60
    u32 field3C;              // +0x3C
};
} // namespace
extern double g_cartParamScale;   // 0x00A177E0 (no header entry: only used here)
extern u32 (*g_iat9434D0)();      // 0x009434D0 (IAT slot, no header entry)
// Local view of the loaded rental-kart record ([ebp-0x78]).
namespace {
class RentalKartRecord {
public:
    u8 pad00[0x3C];
    u32 field3C;              // +0x3C count
    u8 pad40[0x1C];
    u32 field5C;              // +0x5C data pointer
};
class RentalKartEntry {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    s16 field06;              // +0x06 key
};
} // namespace
// 0x00744DE0 - frees the old record array of the decoration-list container,
// opens `decorationlist.bin` through 0x00433E10, allocates count*0x518 bytes
// (with the guest's mul/seto overflow guard) and copies every 0x518-byte
// record from the loaded source, then tears the temporary record down.
// @lift 00744DE0
// @this ebx   (ebx = [ebp+8] at entry)
// @class DecorationList
// @branches 4
// @indirect 1
// @extra 0x00 (accessed as bare [ebx], without a displacement)
void DecorationListLoad(DecorationList *self)
{
    // 00744E0B: release the previous array.
    if (self->field00 != 0) {
        g_liveBlockCount--;                  // 0x00EAF02C
        g_free((void *)(uintptr_t)self->field00);   // 0x00943480
        self->field00 = 0;
    }
    self->field04 = 0;                       // +0x04

    // 00744E28: temporary asset record at [ebp-0x60] (ItemCategoryRecord).
    ItemCategoryRecord rec;
    rec.field00 = 0;
    rec.field04 = 0;
    rec.field08 = 0;
    rec.field10 = 0;                        // byte at +0x10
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
    rec.field44 = nullptr;
    rec.field48 = 0;

    // 00744E64: open the asset named by the global at 0x009A8B9C, which the
    // PE holds as "RaceData/DecorationList.bin" (name in ECX, record in ESI).
    LoadItemCategoryRecord((const char *)0x009A8B9C, &rec);

    // 00744E71: count is the low byte at record+0x3C.
    u32 count = (u8)rec.field3C;
    self->field04 = count;

    // 00744E79: allocate count * 0x518. The guest does a 32x32 `mul` and
    // turns its overflow flag into the size (seto cl; neg ecx; or ecx, eax),
    // so an overflow asks for 0xFFFFFFFF bytes and the throwing new reports.
    u32 bytes = count * 0x518;
    bool overflow = (count != 0) && (bytes / 0x518 != count);
    void *memory = OperatorNew(overflow ? 0xFFFFFFFFu : bytes);  // 0x00830CA0
    self->field00 = (u32)(uintptr_t)memory;

    // 00744E92: source array = record+0x44 (+0x18) or null.
    u32 source = 0;
    if (rec.field44 != nullptr)
        source = (u32)(uintptr_t)rec.field44 + 0x18;

    // 00744EAB: copy count records of 0x518 bytes (rep movsd 0x146).
    u32 destination = self->field00;
    u32 index = 0;
    if ((s32)self->field04 > 0) {
        do {
            std::memcpy((void *)(uintptr_t)destination,
                        (void *)(uintptr_t)source, 0x518);
            source += 0x518;
            destination += 0x518;
            index++;
        } while ((s32)index < (s32)self->field04);
    }

    // 00744ED1: release the temporary record.
    WorkerThreadTeardown(&rec);              // 0x008494D0
}
// 0x00468E30 - builds "<name up to the last '_'>.bin" and opens it against
// "F:/income/". The scans walk the C string in ECX; the two std::string
// temporaries are GuestString objects on the stack.
// @lift 00468E30
// @this ecx   (the name argument at entry; later the first GuestString)
// @class GuestString
// @branches 6
// @indirect 0
void OpenAssetBin(char *name)
{
    // 00468E5E: first '.', then back to the previous '_'.
    char *dot = name;
    while (*dot != '.')
        dot++;
    char *under = dot;
    while (*under != '_')
        under--;
    u32 prefixLength = (u32)(dot - name);   // 00468E78: sub eax, esi

    // 00468E7C: clear a 0x100-byte buffer and copy the prefix.
    char buffer[0x100];
    Memset(buffer, 0, 0xFF);                // 0x008C6F7E
    buffer[0] = 0;
    Sub8C6E50(buffer, name, prefixLength);  // 0x008C6E50

    // 00468EB1: append the five bytes at [0x0099CBB4] (".bin" + NUL).
    char *end = buffer;
    while (*end != 0)
        end++;
    std::memcpy(end, ".bin", 5);            // [0x0099CBB4]

    // 00468ECA: first std::string from the buffer.
    GuestString path;
    path.data.sso[0] = 0;
    path.size = 0;                         // +0x10
    path.capacity = 0xF;                   // +0x14
    StringAssign(&path, buffer, (u32)(end - buffer + 5));

    // 00468F06: second std::string from "F:/income/" (10 bytes).
    GuestString directory;
    directory.data.sso[0] = 0;
    directory.size = 0;                   // +0x10
    directory.capacity = 0xF;             // +0x14
    StringAssign(&directory, "F:/income/", 0xA);   // [0x009B2284]

    // 00468F28: open the pair.
    FileOpenPair(&path, &directory);      // 0x00850B00
}
// 0x0069FCE0 - loads the parameter asset at [0x009D9FA8] through
// 0x00433F80 and folds its 8-byte entries into the singleton tables at
// [0x00EAEE5C]: entry type 1 touches the +0x670/+0x6AC u16 tables and the
// +0x2728 vector, entry type 2 counts into +0x760/+0x764 and the +0x273C
// vector. The loaded record is released with 0x008494D0.
// @lift 0069FCE0
// @this esi   (esi = [0x00EAEE5C] after the prologue)
// @class AssetParamManager
// @branches 6
// @indirect 0
void AssetParamTableUpdate()
{
    AssetParamManager *manager =
        (AssetParamManager *)(uintptr_t)g_assetParamManager;   // 0x00EAEE5C
    u8 *m = (u8 *)(uintptr_t)manager;

    // 0069FD0B: load the parameter asset into a local record.
    AssetParamRecord rec;
    rec.field00 = 0;
    rec.field04 = 0;
    rec.field08 = 0;
    rec.field10 = 0;
    rec.field14 = 0;
    rec.field18 = 0;
    rec.field1C = 0;
    rec.field20 = 0;
    rec.field28 = 0;
    rec.field5C = 0;
    rec.field60 = 0;
    Memset(rec.field2C, 0, 0x30);                   // 0x008C6F7E
    AssetBinLoadString((void *)0x009D9FA8, &rec);  // 0x00433F80 (ECX self, EDX record)

    // 0069FD54: entry array = record+0x5C (+0x30) or null.
    u32 entries = 0;
    if (rec.field5C != 0)
        entries = rec.field5C + 0x30;

    // 0069FD62: entry count at record+0x3C; signed loop.
    s32 count = (s32)rec.field3C;
    if (count > 0) {
        u8 *entry = (u8 *)(uintptr_t)(entries + 4); // 0069FD6D: add ebx, 4
        do {
            s16 type = *(s16 *)(entry - 4);          // 0069FD73: movsx [ebx-4]
            if (type == 1) {
                // ---- 0069FDBF ------------------------------------------------
                s16 index = *(s16 *)entry;           // [ebx]
                u32 idx = (u32)(s32)index;
                *(u16 *)(m + 0x670 + idx * 2) = 0x101;
                race_state_player_list_insert(&idx);       // 0x0047B310, vector at EDI=+0x2728
                s16 second = *(s16 *)(entry - 2);    // [ebx-2]
                u32 combined = (u32)(s32)second + idx * 2;
                *(u16 *)(m + 0x6AC + (idx + combined) * 2) = 0x101;
                race_state_player_list_insert(&idx);       // vector at EDI=+0x2728
                manager->field2738 = (u32)(s32)second;      // +0x2738
            } else if (type == 2) {
                // ---- 0069FD88 ------------------------------------------------
                s16 index = *(s16 *)entry;
                u32 idx = (u32)(s32)index;
                if (*(u8 *)(m + 0x760 + idx * 8) == 0) {
                    (*(u32 *)(m + 0x760 + idx * 8))++;
                    race_state_player_list_insert(&idx);   // vector at EDI=+0x273C
                } else {
                    *(u32 *)(m + 0x760 + idx * 8) = 1;
                    *(u8 *)(m + 0x764 + idx * 8) = 1;
                }
            }
            entry += 8;                             // 0069FE0A
            count--;
        } while (count != 0);
    }

    // 0069FE16: release the loaded record.
    WorkerThreadTeardown(&rec);                     // 0x008494D0
}
// 0x007BD440 - see include/mkdx/core/asset_cont5.h. The two 0x1C-byte
// stack strings are GuestString objects; the formatted buffer at [ebp-0x110]
// is 0x100 bytes.
// @lift 007BD440
// @this ecx   (the local GuestString temporaries; the function has no object argument)
// @class GuestString
// @branches 5
// @indirect 3
void RenderParamMenuLoad()
{
    if (g_renderParamMenuFlag == 0)           // 0x00EAD0B0
        return;

    // 007BD47C: base path "RenderParam/renderParam_Menu_" (0x1D bytes).
    GuestString base;
    base.data.sso[0] = 0;
    base.size = 0;                           // +0x10
    base.capacity = 0xF;                     // +0x14
    StringAssign(&base, (const char *)0x009FC628, 0x1D);

    // 007BD4A4: open the file from the base path (base in EDI, receiver in ECX).
    GuestString opened;
    file_open_with_base_path(&opened, &base);        // 0x00806010

    // 007BD4B8: take the data pointer (heap when capacity >= 0x10).
    const char *name = (opened.capacity >= 0x10) ? opened.data.heap
                                                 : opened.data.sso;
    char buffer[0x100];
    g_iat9434C4(buffer, 0x100, "%s%s%s", name, "Conquest", ".bin");  // [0x009434C4]

    // 007BD4E6: release the opened string.
    if (opened.capacity >= 0x10) {
        g_liveBlockCount--;                  // 0x00EAF02C
        g_free(opened.data.heap);            // 0x00943480
    }
    opened.capacity = 0xF;
    opened.size = 0;
    opened.data.sso[0] = 0;

    // 007BD509: release the base path.
    if (base.capacity >= 0x10) {
        g_liveBlockCount--;
        g_free(base.data.heap);
    }
    base.capacity = 0xF;
    base.size = 0;
    base.data.sso[0] = 0;

    // 007BD540: load the formatted path into the container.
    void *registry = g_lineManager;           // 0x00EC29D0 registry singleton
    u32 container[2] = {0, 0};                // [ebp-0x154]/[ebp-0x150]
    GuestString path;
    path.data.sso[0] = 0;
    path.size = 0;
    path.capacity = 0xF;
    char *end = buffer;
    while (*end != 0)
        end++;
    StringAssign(&path, buffer, (u32)(end - buffer));
    RecordContainerLoad(container, registry, &path);  // 0x004601E0
}
// 0x008507F0 - see include/mkdx/core/asset_cont5.h.
// @lift 008507F0
// @this esi   (incoming register; the two arguments are on the stack)
// @class FileObject
// @branches 6
// @indirect 2
u8 FileOpenKind(FileObject *self, u32 arg1, u32 arg2)
{
    // 0085081A: mode string "wb" at [ebp-0x2C].
    GuestString mode;
    mode.data.sso[0] = 0;
    mode.size = 0;                           // +0x10
    mode.capacity = 0xF;                     // +0x14
    StringAssign(&mode, "wb", 2);             // [0x009B0D94]

    // 00850857: the four probes. The guest pushes three words per call
    // (string, needle, count); the declared 0x0047BCE0 prototype has five
    // parameters, so pos and eaxArg are passed as zero and the mapping of the
    // two register parameters is not established.
    u32 flags = 0;
    if (StringFindChar(&mode, 0, "r", 1, 0) != -1)    // [0x009B2A28]
        flags = 1;
    if (StringFindChar(&mode, 0, "w", 1, 0) != -1)    // [0x009B2A08]
        flags = 2;
    if (StringFindChar(&mode, 0, "a", 1, 0) != -1)    // [0x009BA2F0]
        flags |= 8;
    if (StringFindChar(&mode, 0, "b", 1, 0) != -1)    // [0x00A1146C]
        flags |= 0x20;
    flags &= ~8u;                            // 008508B3
    flags |= 0x20;                           // 008508B6

    u8 result = 0;
    if ((flags & 2) != 0) {                   // 008508BB: test al, 2
        FileObjectVtable *vt = *(FileObjectVtable **)(void *)self;   // 008508C3
        self->fieldF1 = 1;                   // +0xF1
        result = vt->slot1(self, arg1, arg2, flags, 0);             // 008508D9
        self->fieldF2 = (result == 0) ? 1 : 0;                       // +0xF2
    }

    // 008508E8: release the mode string.
    if (mode.capacity >= 0x10) {
        g_liveBlockCount--;                  // 0x00EAF02C
        g_free(mode.data.heap);              // 0x00943480
    }
    return result;
}
// 0x00625760 - see include/mkdx/core/asset_cont5.h. The cursors are kept at
// the lift's granularity: `sp` is EDX (source + 4), `dp` is ECX (destination
// + 0x50); one iteration advances sp by 0x24 floats and dp by 0x67 floats.
// @lift 00625760
// @this none   (ECX = destination cursor, EDX = source cursor; count at [ebp+8])
// @branches 2
// @indirect 0
void CartBehaviorParamCopy(void *dst, const void *src, s32 count)
{
    if (count <= 0)                          // 00625767: test/jle
        return;
    const float *sp = (const float *)((const u8 *)src + 4);   // edx
    float *dp = (float *)((u8 *)dst + 0x50);                  // ecx
    double scale = g_cartParamScale;
    do {
        Sub87D630((u8 *)dp - 0x50);          // 00625778: record in EAX
        dp[-1] = sp[-1];
        dp[0] = sp[-1];
        dp[1] = sp[0];
        dp[2] = sp[0];
        dp[0xF] = sp[1];
        dp[0x10] = sp[2];
        dp[0x11] = sp[3];
        dp[0x1E] = sp[4];
        dp[0x1F] = sp[5];
        dp[0x20] = sp[6];
        dp[0x3B] = sp[7];
        dp[0x3C] = sp[8];
        dp[0x27] = (float)(sp[9] * scale);    // 006257CE: * [0xA177E0]
        dp[0x28] = 0.0f;                     // 006257DE: fldz
        dp[0x47] = (float)(sp[0xA] * scale);  // 006257E9
        dp[-0x10] = sp[0xB];
        dp[-0xF] = sp[0xC];
        dp[-0xE] = sp[0xD];
        dp[3] = sp[0xE];
        dp[4] = sp[0xE];
        dp[7] = sp[0xF];
        dp[8] = sp[0xF];
        dp[0xB] = sp[0x10];
        dp[0xC] = sp[0x10];
        dp[5] = sp[0x11];
        dp[6] = sp[0x11];
        dp[9] = sp[0x12];
        dp[0xA] = sp[0x12];
        dp[0xD] = sp[0x13];
        dp[0xE] = sp[0x13];
        dp[0x43] = sp[0x14];
        dp[0x44] = sp[0x15];
        dp[0x45] = sp[0x16];
        dp[0x46] = sp[0x17];
        dp[0x3F] = sp[0x18];
        dp[0x40] = sp[0x19];
        dp[0x41] = sp[0x1A];
        dp[0x42] = sp[0x1B];

        float tail = sp[0x1E];               // 00625899: before the advance
        dp += 0x67;                         // 00625893: ecx += 0x19C
        sp += 0x24;                         // 0062589C: edx += 0x90
        dp[-0x1D] = tail;
        dp[-0x1C] = sp[-6];
        dp[-0x1B] = sp[-5];
        dp[-0x1A] = sp[-5];
        dp[-0x19] = sp[-4];
        dp[-0x18] = sp[-8];
        dp[-0x17] = (float)(scale * sp[-7]);
        *(u32 *)&dp[-0x16] = *(const u32 *)&sp[-3];
        dp[-0x15] = sp[-2];
        count--;                            // 006258A2: dec esi
    } while (count != 0);                    // 006258D6: jne
}
// 0x007985F0 - see include/mkdx/core/asset_cont5.h.
// @lift 007985F0
// @this ecx   (owner; ecx is reused for the out handle at the end)
// @class AssetOwner
// @branches 9
// @indirect 1
u32 *CourseBgPacGet(AssetOwner *owner, u32 *out, u32 slot)
{
    // 00798627: entry cursor = owner + 4 + index*0x180, pair cursor +0x128.
    u32 index = owner->field304;             // +0x304
    u32 entryBase = (u32)(uintptr_t)owner + 4 + index * 0x180;
    AssetSlotPair *pair = (AssetSlotPair *)(uintptr_t)(entryBase + 0x128);

    // 00798652: the seven pac names, 0x2C bytes apart.
    static const u32 nameTable[7] = {
        0x009F69E0, 0x009F6A0C, 0x009F6A38, 0x009F6A64,
        0x009F6A90, 0x009F6ABC, 0x009F6AE8
    };

    GuestString name;
    bool stringLive = false;                 // [esp+0x10] bit 0
    for (u32 i = 0; i < 7; i++, pair++) {
        if (pair->field00 != 0)              // 00798694
            continue;
        if (i != slot)                      // 0079869D
            continue;
        if (owner->field308 != 0)            // 007986A6
            continue;

        // 007986B3: build the FileResource for this slot.
        void *block = OperatorNew(0x44);     // 0x00830CA0
        if (block != nullptr) {
            MsgFlashData((const char *)nameTable[i], &name);   // 0x00402890
            stringLive = true;
            const char *text = (name.capacity >= 0x10) ? name.data.heap
                                                      : name.data.sso;
            FileResource__vtable_init_00606B90(block, text);  // 0x00606B90
        }
        New8ByteBlock();                    // 0x00886910

        // 00798712: release the flashed string.
        if (stringLive) {
            stringLive = false;
            if (name.capacity >= 0x10) {
                g_liveBlockCount--;         // 0x00EAF02C
                g_free(name.data.heap);     // 0x00943480
            }
        }
    }

    // 0079874A: hand the requested pair to the out handle.
    AssetSlotPair *selected =
        (AssetSlotPair *)(uintptr_t)(entryBase + slot * 8 + 0x128);
    out[0] = selected->field00;
    out[1] = selected->field04;
    if (selected->field04 != 0)
        (*(u32 *)(uintptr_t)selected->field04)++;   // 0079876C
    return out;
}
// 0x0068BAC0 - see include/mkdx/core/asset_cont5.h. The byte table at
// 0x0068BC6C was read from the PE; it maps the +0x00 selector to the case
// index of the dword table at 0x0068BC40.
// @lift 0068BAC0
// @this esi   (the object; the selector arrives in EAX)
// @class KunaiObject
// @branches 27
// @indirect 0
// @extra 0x00 (switch operand read as bare [esi])
void KunaiSelectorDispatch(KunaiObject *self, u32 selector, u32 arg1, u32 arg2)
{
    if (selector == 0)                       // 0068BAC5: test eax, eax
        return;

    KunaiNode *node = (KunaiNode *)((u8 *)self + 8);   // edi = esi+8
    u32 one = 1;                             // ebx = ecx - 8
    u32 nine = 9;                            // ecx
    if (self->field24 == 0) {                 // 0068BACD
        node->field0C = selector;            // [edi+0xC]  = esi+0x14
        node->field18 = arg1;                // [edi+0x18] = esi+0x20
        node->field10 = nine;                // [edi+0x10] = esi+0x18
        node->field1C = one;                 // [edi+0x1C] = esi+0x24
    }

    // 0068BAED: selector dispatch (byte table 0x0068BC6C -> dword table
    // 0x0068BC40). Real cases store a vtable pair and then the shared tail.
    bool handled = true;
    switch (self->field00) {                  // +0x00
    case 0x00:
        if (self->field44 == 0) { self->field34 = 0x009D6F2C; self->field40 = 0x00A9033C; }
        break;
    case 0x10:
        if (self->field44 == 0) { self->field34 = 0x009D70CC; self->field40 = 0x00A905C0; }
        break;
    case 0x12:
        if (self->field44 == 0) { self->field34 = 0x009D6F5C; self->field40 = 0x00A9033C; }
        break;
    case 0x32:
        if (self->field44 == 0) { self->field34 = 0x009D6F8C; self->field40 = 0x00A90578; }
        break;
    case 0x55:
        if (self->field44 == 0) { self->field34 = 0x009D6FE0; self->field40 = 0x00A9033C; }
        break;
    case 0x58:
        if (self->field44 == 0) { self->field34 = 0x009D7010; self->field40 = 0x00A9033C; }
        break;
    case 0x5B:
        if (self->field44 == 0) { self->field34 = 0x009D6FB8; self->field40 = 0x00A9059C; }
        break;
    case 0x68:
        if (self->field44 == 0) { self->field34 = 0x009D709C; self->field40 = 0x00EAEDFC; }
        break;
    case 0x6C:
        if (self->field44 == 0) { self->field34 = 0x009D7040; self->field40 = 0x00A9033C; }
        break;
    case 0x74:
        if (self->field44 == 0) { self->field34 = 0x009D706C; self->field40 = 0x00A9033C; }
        break;
    default:
        handled = false;                     // 0068BC06
        break;
    }
    if (handled) {
        self->field44 = one;                 // 0068BC00
        self->field38 = nine;                // 0068BC03
    }

    // 0068BC06: second argument nonzero skips the two node runs.
    if (arg2 != 0)
        return;

    if (node->field1C == one)                 // 0068BC0C
        Sub68BDB0(node, 0);                  // 0x0068BDB0 (receiver in EDI)
    Sub68BE70(node, self);                   // 0x0068BE70 (receiver ECX=node)

    KunaiNode *node2 = (KunaiNode *)((u8 *)self + 0x28);   // 0068BC23
    if (self->field44 == one)                // 0068BC20
        Sub68BDB0(node2, 0);
    Sub68BE70(node2, self);
}
// 0x0077AF70 - see include/mkdx/core/asset_cont5.h.
// @lift 0077AF70
// @this edi   (incoming register; no stack arguments)
// @class KartParamObject
// @branches 5
// @indirect 1
void KartParamLoad(KartParamObject *self)
{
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
    rec.field44 = nullptr;
    rec.field48 = 0;

    // 0077AFD1: first asset.
    LoadItemCategoryRecord((const char *)0x009A4394, &rec);   // 0x00433E10
    u32 src = 0;
    if (rec.field44 != nullptr)
        src = (u32)(uintptr_t)rec.field44 + 0x18;

    // 0077AFEF: copy up to 0x3C dwords until a 0xFFFFFFFF is copied. The
    // guest has no bound exit once the sentinel is missing (the index keeps
    // growing), which is preserved here.
    u32 *dst = (u32 *)((u8 *)self + 0x19C);
    u32 i = 0;
    for (;;) {
        if ((s32)i < 0x3C) {
            dst[i] = ((const u32 *)(uintptr_t)src)[i];
            if (((const u32 *)(uintptr_t)src)[i] == 0xFFFFFFFF)
                break;
        }
        i++;
    }
    self->field2B4 = ((const u32 *)(uintptr_t)src)[i + 1];     // +0x2B4

    // 0077B017: second asset, slice from the two globals.
    u32 index0 = g_itemTableIndexB;           // 0x00EB8FA8
    u32 index1 = g_itemTableIndexA;           // 0x00EB8FA4
    LoadItemCategoryRecord((const char *)0x009A4314, &rec);
    u32 src2 = 0;
    if (rec.field44 != nullptr)
        src2 = (u32)(uintptr_t)rec.field44 + 0x18;
    const u32 *entry = (const u32 *)(uintptr_t)(src2 + index1 * 0x60);
    u32 slot = index0 * 4;
    self->field28C = entry[slot];              // +0x28C
    self->field290 = entry[slot + 1];          // +0x290
    self->field294 = entry[slot + 2];          // +0x294
    self->field298 = entry[slot + 3];          // +0x298

    // 0077B071: third asset, modulo of the IAT slot result.
    LoadItemCategoryRecord((const char *)0x009A43B8, &rec);
    u32 index = *(u32 *)((u8 *)(uintptr_t)g_assetParamManager + 0xD4);  // 0x00EAEE5C
    u32 src3 = 0;
    if (rec.field44 != nullptr)
        src3 = (u32)(uintptr_t)rec.field44 + 0x18;
    u32 lo = *(const u32 *)(uintptr_t)(src3 + index * 8);
    u32 hi = *(const u32 *)(uintptr_t)(src3 + index * 8 + 4);
    u32 value = g_iat9434D0();                  // 0x009434D0
    s32 divisor = (s32)(hi - lo + 1);
    s32 remainder = (s32)value % divisor;
    self->field29C = (u32)(remainder + (s32)lo);       // +0x29C

    WorkerThreadTeardown(&rec);                 // 0x008494D0
}
// 0x00797AE0 - see include/mkdx/core/asset_cont5.h. The two creation blocks
// differ only in the pair offset, the selected slot, the live bit and the
// flashed name.
// @lift 00797AE0
// @this ebx   (owner from [ebp+8])
// @class AssetOwner
// @branches 13
// @indirect 0
u32 *CourseBgPacGetSlot2(AssetOwner *owner, u32 *out, u32 slot)
{
    u32 index = owner->field304;             // +0x304
    u32 entryBase = (u32)(uintptr_t)owner + 4 + index * 0x180;
    u32 liveBits = 0;                        // [esp+0x14]

    // ---- slot 0 block (00797B3B) ----------------------------------------
    u32 *pair0 = (u32 *)(uintptr_t)(entryBase + 0x50);
    if (pair0[0] == 0 && slot == 0 && owner->field308 == 0) {
        GuestString text0;
        void *block = OperatorNew(0x44);      // 0x00830CA0
        if (block != nullptr) {
            MsgFlashData((const char *)0x009F6704, &text0);   // 0x00402890
            liveBits = 1;                    // [esp+0x14] bit 0
            const char *text = (text0.capacity >= 0x10) ? text0.data.heap
                                                       : text0.data.sso;
            FileResource__vtable_init_00606B90(block, text);  // 0x00606B90
        }
        New8ByteBlock();                     // 0x00886910
        if (liveBits & 1) {
            liveBits &= ~1u;
            StdStringDtor(&text0);           // 0x00404710
        }
    }

    // ---- slot 1 block (00797BD0) ----------------------------------------
    u32 *pair1 = (u32 *)(uintptr_t)(entryBase + 0x58);
    if (pair1[0] == 0 && slot == 1 && owner->field308 == 0) {
        GuestString text1;
        void *block = OperatorNew(0x44);
        if (block != nullptr) {
            MsgFlashData((const char *)0x009FA318, &text1);
            liveBits |= 2;                   // [esp+0x14] bit 1
            const char *text = (text1.capacity >= 0x10) ? text1.data.heap
                                                       : text1.data.sso;
            FileResource__vtable_init_00606B90(block, text);
        }
        New8ByteBlock();
        if (liveBits & 2) {
            liveBits &= ~2u;
            StdStringDtor(&text1);
        }
    }

    // ---- 00797C4B: hand the pair to the out handle ----------------------
    u32 *selected = (u32 *)(uintptr_t)(entryBase + slot * 8 + 0x50);
    out[0] = selected[0];
    out[1] = selected[1];
    if (selected[1] != 0)
        (*(u32 *)(uintptr_t)selected[1])++;
    return out;
}
// 0x00626E80 - see include/mkdx/core/asset_cont5.h.
// @lift 00626E80
// @this ecx   (the local GuestString temporaries; no object argument)
// @class GuestString
// @branches 5
// @indirect 3
void DriverScaleLoad()
{
    // 00626EAE: base path "ModelParam/driverScale.bin" (0x1A bytes).
    GuestString base;
    base.data.sso[0] = 0;
    base.size = 0;                           // +0x10
    base.capacity = 0xF;                     // +0x14
    StringAssign(&base, (const char *)0x009BC980, 0x1A);   // 0x00404BA0

    // 00626EF4: open it and format the opened name.
    GuestString opened;
    file_open_with_base_path(&opened, &base);        // 0x00806010
    const char *name = (opened.capacity >= 0x10) ? opened.data.heap
                                                 : opened.data.sso;
    char buffer[0x100];
    Memset(buffer, 0, 0xFF);                 // 0x008C6F7E
    buffer[0] = 0;
    g_iat9434C4(buffer, 0x100, "%s", name);  // [0x009434C4], [0x009B0F98]

    // 00626F2F: release the opened string.
    if (opened.capacity >= 0x10) {
        g_liveBlockCount--;                  // 0x00EAF02C
        g_free(opened.data.heap);            // 0x00943480
    }
    opened.capacity = 0xF;
    opened.size = 0;
    opened.data.sso[0] = 0;

    // 00626F4F: release the base path.
    if (base.capacity >= 0x10) {
        g_liveBlockCount--;
        g_free(base.data.heap);
    }
    base.capacity = 0xF;
    base.size = 0;
    base.data.sso[0] = 0;

    // 00626F83: look the record up through the line manager.
    GuestString path;
    path.data.sso[0] = 0;
    path.size = 0;
    path.capacity = 0xF;
    char *end = buffer;
    while (*end != 0)
        end++;
    StringAssign(&path, buffer, (u32)(end - buffer));
    void *found = g_lineManager->FindRecord(&path);  // 0x00460400 (this in ECX)
    u32 source = *(u32 *)((u8 *)found + 4);  // +0x04 data
    u32 size = *(u32 *)((u8 *)found + 8);    // +0x08 size

    // 00626FDA: fill the 0x50-byte matrix.
    if (size >= 0x50) {
        std::memcpy(g_scaleMatrix, (const void *)(uintptr_t)source, 0x50);
    } else {
        for (int i = 0; i < 0x14; i++)
            g_scaleMatrix[i] = 1.0f;         // 0x3F800000
        Sub8C6E50((char *)g_scaleMatrix, (const char *)(uintptr_t)source, size);
    }
}
// 0x007AC880 - see include/mkdx/core/asset_cont5.h.
// @lift 007AC880
// @this esi   (esi = ecx at entry; the vector)
// @class RentalKartVector
// @branches 13
// @indirect 0
// @extra 0x00 (vector begin read as bare [esi])
void RentalKartLoad(RentalKartVector *self)
{
    RentalKartRecord rec;
    Memset((u8 *)&rec + 0x2C, 0, 0x30);      // 007AC8AD: memset [ebp-0x4C], 0x30
    rec.field3C = 0;
    rec.field5C = 0;
    AssetBinLoadString((void *)0x009A4C30, &rec);   // 0x00433F80 (ECX self, EDX record)

    // 007AC8F0: source entry array = record+0x5C (+0x30) or null.
    u32 entries = 0;
    if (rec.field5C != 0)
        entries = rec.field5C + 0x30;

    // 007AC8FE: clear the vector. The guest then has an element-copy loop,
    // but it starts with EAX = EDX so it is never entered; only end = begin
    // is ever observable.
    if (self->field00 != self->field04)
        self->field04 = self->field00;

    // 007AC929: append the filtered entries.
    s32 count = (s32)rec.field3C;            // [ebp-0x3C]
    if (count > 0) {
        RentalKartEntry *entry = (RentalKartEntry *)(uintptr_t)entries;
        do {
            if ((s32)entry->field06 != *(s32 *)0x00A785F8) {   // [0xA785F8] = -1
                u32 end = self->field04;
                if ((u32)(uintptr_t)entry < end && self->field00 <= (u32)(uintptr_t)entry) {
                    // 007AC94C: in-range branch: copy the existing element,
                    // then fall into the append which overwrites it.
                    u32 index = ((u32)(uintptr_t)entry - self->field00) >> 3;
                    if (self->field04 == self->field08)
                        Sub779F70(self);            // 0x00779F70
                    u32 slot = self->field04;
                    if (slot != 0) {
                        *(u32 *)(uintptr_t)slot = *(u32 *)(uintptr_t)(self->field00 + index * 8);
                        *(u32 *)(uintptr_t)(slot + 4) = *(u32 *)(uintptr_t)(self->field00 + index * 8 + 4);
                    }
                }
                // 007AC97C: append path.
                end = self->field04;
                if (end == self->field08)
                    Sub779F70(self);
                u32 slot = self->field04;
                if (slot != 0) {
                    *(u32 *)(uintptr_t)slot = entry->field00;
                    *(u32 *)(uintptr_t)(slot + 4) = entry->field04;
                }
                self->field04 += 8;
            }
            entry++;
            count--;
        } while (count != 0);
    }

    // 007AC9A5: release the loaded record.
    WorkerThreadTeardown(&rec);              // 0x008494D0
}
}
