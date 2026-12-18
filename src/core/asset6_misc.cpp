// asset6_misc.cpp - cont-asset6 miscellaneous asset functions (see
// include/mkdx/core/asset_cont6.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept, and the comments name the guest labels of merged regions.
#include <cstring>
#include "mkdx/core/asset_cont6.h"
#include "mkdx/core/clBackGroundLoadTask.h"
#include "mkdx/core/clLineManager.h"
#include "mkdx/core/pimpl_cont5.h"
#include "mkdx/core/shared_file_resource_cont2.h"
#include "mkdx/core/thread.h"
namespace mkdx {
// 0x00EC3758 - owner passed to the pair init in 007A5EF0 (role not
// established; it is the ECX value at 007A5F49).
extern u32 g_popupAssetOwner;   // 0x00EC3758
void ASPSettingsInit(void *self);      // 0x00600B50 (ASPSettings::Init)
void Sub4B6870(u32 a, void *b);        // 0x004B6870
void Sub600C30(void *object);          // 0x00600C30
void Sub600D10(void *object, void *arg);   // 0x00600D10
void Sub850A20(void *a, u32 b, u32 c, void *d);   // 0x00850A20
// 0x00AAB680 - 0x86-dword table filled once from the record opened at
// 0x009A459C (role not established; indexed by the first argument).
extern u32 g_itemRemapTable[0x86];   // 0x00AAB680
// 0x00EAEF61 - "table loaded" byte (set after the first copy).
extern u8 g_itemRemapReady;          // 0x00EAEF61
// 0x00A90960 - 0x14-float kart-scale matrix written by 00627090.
extern float g_kartScaleMatrix[0x14];   // 0x00A90960
// 0x00AAAC64 - network object (0x170 bytes) created at the end of 0071B300.
extern u32 g_networkObject;        // 0x00AAAC64
// 0x00EAEED4 - network config enable byte.
extern u8 g_netConfigEnabled;      // 0x00EAEED4
// 0x00EAEF1D - first-run byte.
extern u8 g_netConfigFirstRun;     // 0x00EAEF1D
// 0x00EAEEDC - retry timeout in frames.
extern u32 g_netConfigTimeout;     // 0x00EAEEDC
// 0x00EAEEE4 - NET_GROUP table present.
extern u32 g_netGroupPresent;      // 0x00EAEEE4
// 0x00EAEF2C - armed timer.
extern u32 g_netConfigTimer;       // 0x00EAEF2C
// 0x00943470 - CRT-ish string init called with (object+0x40, text, length).
extern void (*g_iat943470)(void *dst, const char *text, u32 length);   // 0x00943470
void Sub71C3C0();                 // 0x0071C3C0
void Sub71B2A0();                 // 0x0071B2A0
void Sub833870(GuestString *out, u32 text);       // 0x00833870
s32 Sub8342B0(GuestString *out, GuestString *key); // 0x008342B0
void Sub8359A0(void *owner, u32 *value, u32 index); // 0x008359A0
void Sub716B50(void *owner, u32 value);           // 0x00716B50
void Sub71D560();                 // 0x0071D560
void Sub720190();                 // 0x00720190
void Sub8338F0();                 // 0x008338F0
void Sub887110(void *block);          // 0x00887110
void Sub798230(void *owner, void *pair);   // 0x00798230
void Sub606C50(void *object);         // 0x00606C50
// [cont-asset6: next function]
// 0x007A5EF0 - popup background asset constructor (symbol map
// asset_popup_bg_pac_007A5EF0). See asset_cont6.h.
// @lift 007A5EF0
// @this ebx   (ebx = [ebp+8] at entry)
// @class PopupBgObject
// @branches 9
// @indirect 1
// @extra 0x00 0x08 0x0C (bare [ebx], and [edi]/[edi+4] with edi = ebx+8)
void PopupBgPacLoad(PopupBgObject *self)
{
    // 007A5F26: clear the leading words (the second pair through EDI = EBX+8).
    self->field00 = 0;                    // +0x00
    self->field04 = 0;                    // +0x04
    self->field08 = 0;                    // +0x08
    self->field0C = 0;                    // +0x0C

    // 007A5F36: debug tag "MatchingPopup LoadScene" at 0x009FA8F4.
    LogPrintfVa((const char *)0x009FA8F4);

    // 007A5F49: initialise the refcounted temporary at [ebp-0x38] against the
    // owner at [0x00EC3758] (ECX), prime the object, then release the pair.
    u32 pair = 0;                                       // [ebp-0x38]
    Sub796BE0((void *)(uintptr_t)g_popupAssetOwner, &pair);
    self->field14 = 1;                                  // +0x14
    self->field11 = 0;                                  // +0x11
    self->field1C = 0;                                  // +0x1C (word)
    Sub60D960(self);                                    // ESI = EBX
    RefcountReleaseObject(&pair);                       // ECX = &pair

    // 007A5F83: load one of the two pac names into a 0x44-byte FileResource.
    GuestString text;                    // [ebp-0x2C]; capacity at [ebp-0x18]
    u32 textFlag = 0;                    // [ebp-0x30]
    u32 block = 0;                      // [ebp-0x34]
    if (g_dongleModeByte == 1) {                        // 0x00EAD0D0
        block = (u32)(uintptr_t)OperatorNew(0x44);      // 0x00830CA0
        if (block != 0) {
            MsgFlashData((const char *)0x009F71C4, &text);   // popup_bg.pac
            textFlag = 1;
            // 007A5FB5: use the heap buffer when the capacity is >= 0x10,
            // otherwise the SSO buffer at the object itself.
            const char *source = (text.capacity >= 0x10)
                                     ? text.data.heap
                                     : text.data.sso;
            FileResource__vtable_init_00606B90((void *)(uintptr_t)block, source);
        }
    } else {
        block = (u32)(uintptr_t)OperatorNew(0x44);      // 0x00830CA0
        if (block != 0) {
            MsgFlashData((const char *)0x009FA90C, &text);   // popup_vs.pac
            textFlag = 2;
            const char *source = (text.capacity >= 0x10)
                                     ? text.data.heap
                                     : text.data.sso;
            FileResource__vtable_init_00606B90((void *)(uintptr_t)block, source);
        }
    }

    // 007A5FD2 / 007A6034: register the 8-byte block, then release the text
    // when it was heap allocated (checked in this order, as in the guest).
    New8ByteBlock();                                   // 0x00886910
    if ((textFlag & 1) != 0 && text.capacity >= 0x10) {
        g_liveBlockCount--;                            // 0x00EAF02C
        g_free(text.data.heap);                        // 0x00943480
    }
    if ((textFlag & 2) != 0 && text.capacity >= 0x10) {
        g_liveBlockCount--;                            // 0x00EAF02C
        g_free(text.data.heap);                        // 0x00943480
    }

    // 007A605F: clear the loading flag of the render sub-object and two
    // object fields.
    u8 *render = (u8 *)(uintptr_t)g_renderManager;      // 0x00EAEE6C
    u8 *inner = *(u8 **)(render + 0x14);
    inner[0xEC0] = 0;
    self->field10 = 0;                                 // +0x10
    self->field18 = 0;                                 // +0x18
}
// 0x007BF400 - lazily loads the 0x86-entry table from the asset record at
// 0x009A459C and remaps one table value through a per-selector switch
// (symbol map asset_itemcategoryparameter_bin_007BF400). The record is an
// ItemCategoryRecord; the table source is record+0x44 (+0x18) as in the other
// asset loaders. Selector 0..4 chooses one of four value mappings (4 repeats
// 1); any other selector returns 0. Index 0x83 returns 6 without a lookup.
// @lift 007BF400
// @this none
// @branches 25
// @indirect 0
u32 ItemCategoryRemap(u32 index, u32 selector)
{
    // 007BF42D: one-time table load.
    if (g_itemRemapReady == 0) {
        ItemCategoryRecord rec;
        rec.field00 = 0;                    // [ebp-0x60]
        rec.field04 = 0;                    // [ebp-0x5C]
        rec.field08 = 0;                    // [ebp-0x58]
        rec.field10 = 0;                     // [ebp-0x50] (byte store in the lift)
        rec.field14 = 0;                    // [ebp-0x4C]
        rec.field18 = 0;                    // [ebp-0x48]
        rec.field1C = 0;                    // [ebp-0x44]
        rec.field20 = 0;                    // [ebp-0x40]
        rec.field28 = 0;                    // [ebp-0x38]
        rec.field2C = 0;                    // [ebp-0x34]
        rec.field30 = 0;                    // [ebp-0x30]
        rec.field34 = 0;                    // [ebp-0x2C]
        rec.field38 = 0;                    // [ebp-0x28]
        rec.field3C = 0;                    // [ebp-0x24]
        rec.field40 = 0;                    // [ebp-0x20]
        rec.field44 = 0;                    // [ebp-0x1C]
        rec.field48 = 0;                    // [ebp-0x18]

        // 007BF46A: open the asset (name in ECX, record in ESI).
        AssetMapLookupOrOpen((void *)0x009A459C, &rec);   // 0x00433E10

        // 007BF47A: source = record+0x44 (+0x18) or null.
        u32 source = 0;
        if (rec.field44 != nullptr)
            source = (u32)(uintptr_t)rec.field44 + 0x18;
        // 007BF488: copy 0x86 dwords (rep movsd).
        for (u32 i = 0; i < 0x86; i++)
            g_itemRemapTable[i] = ((u32 *)(uintptr_t)source)[i];
        g_itemRemapReady = 1;               // 007BF497

        // 007BF494: release the temporary record.
        WorkerThreadTeardown(&rec);         // 0x008494D0
    }

    // 007BF4A3: index 0x83 is special-cased.
    if (index == 0x83)
        return 6;

    u32 value = g_itemRemapTable[index];    // 007BF4BA
    switch (selector) {                     // jump table at 0x007BF560
    case 0:                                 // 0x007BF4CD
        switch (value) {
        case 0: return 2;
        case 1: return 0;
        case 2: return 1;
        case 3: return 3;
        case 4: return 4;
        default: return 0;
        }
    case 1:                                 // 0x007BF4F3 (also selector 4)
    case 4:
        switch (value) {
        case 0: return 2;
        case 1: return 0;
        case 2: return 1;
        default: return 0;
        }
    case 2:                                 // 0x007BF508
        switch (value) {
        case 0: return 2;
        case 1: return 0;
        case 2: return 1;
        case 3: return 3;
        default: return 0;
        }
    case 3:                                 // 0x007BF522
        switch (value) {
        case 0: return 3;
        case 1: return 1;
        case 2: return 2;
        case 3: return 4;
        case 4: return 5;
        default: return 0;
        }
    default:                                // 007BF541: selector > 4
        return 0;
    }
}
// 0x00627090 - kart-scale asset loader (symbol map asset_kartscale_bin):
// "ModelParam/kartScale.bin" (0x009BC99C) is opened through 0x00806010,
// formatted with "%s" (0x009B0F98) into a 0x100-byte buffer, looked up in the
// line manager [0x00EC29D0] with clLineManager::FindRecord (0x00460400) and
// the record's first 0x50 bytes are copied into the matrix at 0x00A90960.
// When the record is shorter than 0x50 bytes the matrix is prefilled with
// 1.0f and only the record bytes overwrite it.
// @lift 00627090
// @this ecx   (the local GuestString at [ebp-0x148]; the function has no object argument)
// @class GuestString
// @branches 5
// @indirect 3
// @extra 0x00 (bare [ecx] stores)
void KartScaleLoad()
{
    // 006270C0: zero the 0x100-byte path buffer at [ebp-0x110].
    char buffer[0x100];
    buffer[0] = 0;
    Memset(buffer + 1, 0, 0xFF);                       // 0x008C6F7E

    // 006270DB: name = "ModelParam/kartScale.bin" (0x18 bytes).
    GuestString name;
    name.capacity = 0xF;                    // [ebp-0x118]
    name.size = 0;                         // [ebp-0x11C]
    name.data.sso[0] = 0;                   // [ebp-0x12C]
    StringAssign(&name, (const char *)0x009BC99C, 0x18);

    // 0062710A: open the file (receiver in ECX, base path in EDI).
    GuestString opened;
    file_open_with_base_path(&opened, &name);          // 0x00806010

    // 00627118: format the opened name into the buffer.
    const char *openedText = (opened.capacity >= 0x10) ? opened.data.heap
                                                      : opened.data.sso;
    g_iat9434C4(buffer, 0x100, "%s", openedText);      // 0x009434C4

    // 0062713F: release the opened string.
    if (opened.capacity >= 0x10) {
        g_liveBlockCount--;                            // 0x00EAF02C
        g_free(opened.data.heap);                      // 0x00943480
    }
    opened.capacity = 0xF;
    opened.size = 0;
    opened.data.sso[0] = 0;

    // 0062715F: release the name.
    if (name.capacity >= 0x10) {
        g_liveBlockCount--;
        g_free(name.data.heap);
    }
    name.capacity = 0xF;
    name.size = 0;
    name.data.sso[0] = 0;

    // 00627193: look the formatted path up in the line manager.
    GuestString path;
    path.capacity = 0xF;
    path.size = 0;
    path.data.sso[0] = 0;
    u32 length = 0;
    while (buffer[length] != 0)                        // 006271C7
        length++;
    StringAssign(&path, buffer, length);
    clLineManager *manager = (clLineManager *)(uintptr_t)g_lineManager;  // 0x00EC29D0
    LineRecord *record = (LineRecord *)manager->FindRecord(&path);      // 0x00460400

    // 006271E4: copy the record into the matrix.
    s32 size = record->field08;                        // +0x08
    const char *data = (const char *)record->field04;  // +0x04
    if ((u32)size >= 0x50) {
        // 00627269: full 0x14-dword copy (rep movsd).
        std::memcpy(g_kartScaleMatrix, data, 0x50);
    } else {
        // 006271EF: prefill with 1.0f, then copy `size` bytes.
        for (u32 i = 0; i < 0x14; i++)
            g_kartScaleMatrix[i] = 1.0f;
        Sub8C6E50((char *)g_kartScaleMatrix, data, (u32)size);   // 0x008C6E50
    }
}
// 0x0071B300 - network configuration boot step (symbol map
// asset_netconfig_csv_0071B300): reads "System/Config/NetConfig.csv"
// (0x009B0EFC), looks up the "Value" entry (0x0099C96C) of the NET_GROUP
// (0x009EE374) and publishes the network defaults, creates the 0x170-byte
// network object and initialises its +0x40 string with "192.168.112.254"
// (0x009B0800). Returns AL=1 when the subsystem is disabled or fully set up,
// AL=0 when it has to be retried (timeout 0xB4; a successful pass arms 0x258).
// @lift 0071B300
// @this none
// @branches 9
// @indirect 1
bool NetConfigLoad()
{
    // 0071B337: release the previous network object.
    if (g_networkObject != 0) {
        FreeThreadHandle((ThreadObject *)(uintptr_t)g_networkObject);   // 0x0046A560 (argument in ESI)
        g_networkObject = 0;
    }

    // 0071B34E: subsystem disabled -> arm the timer and report success.
    if (g_netConfigEnabled == 0) {
        g_netConfigTimer = 0x258;           // 0x00EAEF2C
        return true;
    }

    // 0071B35B: first call arms the retry timer; later calls re-run the parse.
    if (g_netConfigFirstRun == 0) {
        g_netConfigFirstRun = 1;            // 0x00EAEF1D
        g_netConfigTimeout = 0xB4;          // 0x00EAEEDC
        return false;
    }
    Sub71C3C0();                           // 0x0071C3C0
    Sub71B2A0();                           // 0x0071B2A0
    if (g_netGroupPresent == 0) {           // 0x00EAEEE4
        g_netConfigTimeout = 0xB4;          // 0x00EAEEDC
        return false;
    }

        // ---- 0071B38E: read the CSV and resolve the NET_GROUP value --------
        u8 *manager = (u8 *)(uintptr_t)g_glyphManager;   // 0x00EC29C8
        u32 value = 0;                                  // [esp+0x10]
        if (manager[3] == 0) {
            GuestString path;                           // [esp+0x1C]
            StringHelper404CA0(&path, 0x009B0EFC);      // 0x00404CA0
            GuestString opened;                         // [esp+0x54]
            file_open_with_base_path(&opened, &path);   // 0x00806010
            u32 text = (opened.capacity >= 0x10)
                           ? (u32)(uintptr_t)opened.data.heap
                           : (u32)(uintptr_t)opened.data.sso;
            GuestString entry;                          // [esp+0x18]
            Sub833870(&entry, text);                    // 0x00833870
            StdStringDtor(&opened);                     // 0x00404710
            StdStringDtor(&path);                       // 0x00404710
            if (((entry.capacity >= 0x10) ? entry.data.heap[0] : entry.data.sso[0]) != 0) {
                GuestString key;                        // [esp+0x3C]
                StringHelper404CA0(&key, 0x0099C96C);   // "Value"
                GuestString out;                        // [esp+0x38]
                s32 found = Sub8342B0(&out, &key);       // 0x008342B0
                StdStringDtor(&key);                    // 0x00404710
                if (found >= 0) {
                    Sub8359A0((void *)0x009EE374, &value, (u32)found);  // NET_GROUP
                    // 0071B452: the looked-up value is kept in EBX.
                }
            }
            // 0071B459: release the entry string.
            Sub8338F0();                               // 0x008338F0
        }

        // ---- 0071B46F: publish the defaults --------------------------------
        Sub716B50((void *)(uintptr_t)0x00A7AF18, value);   // 0x00716B50
        *(u32 *)(uintptr_t)0x00EAEED8 = 1;              // net state
        *(u32 *)(uintptr_t)0x00A7AF24 = 1;
        *(u32 *)(uintptr_t)0x00A7AF1C = value;
        *(u32 *)(uintptr_t)0x00EAEF18 = 0;
        *(u8  *)(uintptr_t)0x00EAEED7 = 0;
        *(u32 *)(uintptr_t)0x00A7AF08 = 0x1E;
        *(u32 *)(uintptr_t)0x00A7AF0C = 0x1E;
        *(u32 *)(uintptr_t)0x00A7AF10 = 0x1E;
        *(u32 *)(uintptr_t)0x00A7AF14 = 0x1E;
        Sub71D560();                                   // 0x0071D560

        // 0071B4BB: create the 0x170-byte network object.
        void *object = OperatorNew(0x170);              // 0x00830CA0
        if (object != 0)
            Sub720190();                               // 0x00720190 (constructor, object in ESI)
        g_networkObject = (u32)(uintptr_t)object;       // 0x00AAAC64
        g_iat943470((u8 *)object + 0x40, "192.168.112.254", 0xF);   // 0x00943470

    // 0071B4F1: success carries the 0x258 timer.
    g_netConfigTimer = 0x258;               // 0x00EAEF2C
    return true;
}
// 0x006F34F0 - loads the four common character pac resources
// (symbol map asset_chara_p00_pac_006F34F0). Object in ECX, guard byte at
// +0x20. Unrolled four times in the guest (chara_p00.pac, avatar_l.pac,
// frame.pac, avatar_hf.pac); each pass allocates a 0x44-byte FileResource,
// initialises its vtable with the pac name, creates the 8-byte block for the
// handle slot at +i*8, and releases the temporary string when it was heap
// allocated. The FileResource blocks are never stored in the object (the
// exact ownership is not established).
// @lift 006F34F0
// @this esi   (esi = ecx at entry)
// @class CharaPacOwner
// @branches 17
// @indirect 4
void CharaPacLoad(CharaPacOwner *self)
{
    if (self->field20 != 0)               // 006F3533
        return;

    const u32 names[4] = {0x009DA1DC, 0x009DB7D0, 0x009ECA20, 0x009DB80C};
    GuestString text;
    u32 flags = 0;                       // [esp+0x10]
    for (u32 i = 0; i < 4; i++) {
        u32 bit = 1u << i;
        void *block = OperatorNew(0x44);  // 0x00830CA0
        if (block != nullptr) {
            MsgFlashData((const char *)(uintptr_t)names[i], &text);   // 0x00402890
            flags |= bit;
            const char *name = (text.capacity >= 0x10)
                                   ? text.data.heap
                                   : text.data.sso;
            FileResource__vtable_init_00606B90(block, name);   // 0x00606B90
        }
        // 006F3594 etc.: the 8-byte block destination is EDI = self + i*8.
        New8ByteBlock();                 // 0x00886910
        if ((flags & bit) != 0) {
            flags &= ~bit;
            if (text.capacity >= 0x10) {
                g_liveBlockCount--;      // 0x00EAF02C
                g_free(text.data.heap);  // 0x00943480
            }
        }
    }
    self->field20 = 1;                   // 006F374E
}
// 0x007836E0 - item-help pac state machine (symbol map
// asset_item_help_pac_007836E0). Object at [ebp+8] -> EBX (ret 4).
//
// State +0x34: 4 and 5 take the release path. Otherwise three pac resources
// ("item_help.pac" 0x009F71A4, "popup_bg.pac" 0x009F71C4,
// "item_type_name_s.pac" 0x009F71E0) are loaded into the 8-byte slots at
// +0x08, +0x10 and +0x20; while the state is not 1 the +0x18 and +0x20 slots
// are released (at most one release of each, then the exit).
// @lift 007836E0
// @this ebx
// @class ItemHelpOwner
// @branches 33
// @indirect 8
void ItemHelpPacUpdate(ItemHelpOwner *self)
{
    // One refcounted 8-byte slot pair: decrement the first word, run the
    // second word's vtable slot 0 with (this, 1) when it reached zero, and
    // free the block when both words are zero.
    auto releasePair = [](u32 &firstSlot, u32 &secondSlot) {
        u32 second = secondSlot;
        u32 first = firstSlot;
        firstSlot = 0;
        secondSlot = 0;
        if (first == 0)
            return;
        if (--*(u32 *)(uintptr_t)first != 0)
            return;
        if (second != 0) {                            // call vtable slot 0
            void **vtable = *(void ***)(uintptr_t)second;
            ((void (*)(void *, u32))vtable[0])((void *)(uintptr_t)second, 1);
        }
        if (firstSlot == 0 && secondSlot == 0) {
            g_liveBlockCount--;                      // 0x00EAF02C
            g_free((void *)(uintptr_t)first);         // 0x00943480
        }
    };

    u32 flags = 0;                       // [esp+0x10]
    GuestString text;

    if (self->field34 == 4 || self->field34 == 5) {   // 00783723
        releasePair(self->field08, self->field0C);
        releasePair(self->field10, self->field14);
    } else {
        // 00783735: first pac (0x44-byte FileResource).
        void *block = OperatorNew(0x44);              // 0x00830CA0
        if (block != nullptr) {
            MsgFlashData((const char *)0x009F71A4, &text);   // 0x00402890
            flags |= 1;
            FileResource__vtable_init_00606B90(
                block, (text.capacity >= 0x10) ? text.data.heap : text.data.sso);   // 0x00606B90
        }
        New8ByteBlock();                             // 0x00886910 (destination EDI = self+8)
        if ((flags & 1) != 0) {
            flags &= ~1u;
            StdStringDtor(&text);                    // 0x00404710
        }

        // 007837A1: second pac.
        block = OperatorNew(0x44);
        if (block != nullptr) {
            MsgFlashData((const char *)0x009F71C4, &text);
            flags |= 2;
            FileResource__vtable_init_00606B90(
                block, (text.capacity >= 0x10) ? text.data.heap : text.data.sso);
        }
        New8ByteBlock();                             // destination EDI = self+0x10
        if ((flags & 2) != 0) {
            flags &= ~2u;
            StdStringDtor(&text);                    // 0x00404710
        }
    }

    // 0078381A: wait for state 1, releasing the two remaining slots.
    for (;;) {
        if (self->field34 == 1) {
            // 00783824: third pac and its owner pair.
            u32 pair[2] = {0, 0};                     // [esp+0x14]
            Sub798230((void *)(uintptr_t)g_popupAssetOwner, pair);   // 0x00798230
            Sub887110(&self->field18);               // 0x00887110
            Sub606C50(pair);                         // 0x00606C50

            void *block = OperatorNew(0x44);          // 0x00830CA0
            if (block != nullptr) {
                MsgFlashData((const char *)0x009F71E0, &text);   // 0x00402890
                flags |= 4;
                FileResource__vtable_init_00606B90(
                    block, (text.capacity >= 0x10) ? text.data.heap : text.data.sso);
            }
            // 0078392E: the third 8-byte block (destination EDI = self+0x20).
            New8ByteBlock();                         // 0x00886910
            if ((flags & 4) != 0 && text.capacity >= 0x10) {
                g_liveBlockCount--;
                g_free(text.data.heap);
            }
            break;
        }

        releasePair(self->field18, self->field1C);
        if (self->field34 == 1)                      // back to the test
            continue;
        releasePair(self->field20, self->field24);
        break;                                       // L_007839CD
    }
}
}
