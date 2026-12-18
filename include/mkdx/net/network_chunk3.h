#pragma once
// network_chunk3 - B17-net continuation slice 4c (chunk3 of the task
// remainder). Object views, IAT-slot pointers and guest globals used by the
// reconstructed functions in src/net/network_chunk3.cpp.
#include <stdint.h>
#include <wchar.h>
namespace mkdx {
    namespace net {
// --- guest data ------------------------------------------------------------
struct NetIndexEntry;
// --- import pointers (IAT slots) -------------------------------------------
extern int (*g_ioctlsocket)(uintptr_t s, long cmd, unsigned long *argp);  // 0x009436EC WS2_32!ioctlsocket
extern int (*g_sendto)(uintptr_t s, const void *buf, int len, int flags, const void *to, int tolen);  // 0x009436F0 WS2_32!sendto
extern int *(*g_errno)(void);  // 0x00943350 MSVCR100!_errno
extern uint32_t (*g_waitForSingleObject)(void *handle, uint32_t ms);  // 0x009431C0 KERNEL32!WaitForSingleObject
extern uint32_t (*g_releaseMutex)(void *mutex);  // 0x00943180 KERNEL32!ReleaseMutex
extern uint32_t g_secCookieSeed;  // 0x00A57ABC /GS cookie seed
extern NetIndexEntry g_indexTable[];   // 0x00998C68 0x12-byte index entries, first table
extern NetIndexEntry g_indexTable2[];  // 0x00998EA8 0x12-byte index entries, second table
// --- shared small structures ---------------------------------------------
struct Dword5 {
    uint32_t value[5];  // +0x0 five consecutive dwords
};
// Source object reached through VfxRecordQueue::source_34.
struct VfxInstanceSource {
    uint32_t reserved_00[0x24];  // +0x0 .. +0x8F
    uint32_t matrix_90[16];      // +0x90 4x4 matrix copied into the record
    uint32_t field_D0;          // +0xD0
    uint32_t field_D4;          // +0xD4
    uint32_t field_D8;          // +0xD8
    uint32_t field_DC;          // +0xDC
};
// One record of the 0x1D4-stride table filled by the 0x004D5xxx family.
struct VfxInstanceRecord {
    uint32_t matrix[16];  // +0x0
    uint32_t field_40;    // +0x40
    uint32_t field_44;    // +0x44
    uint32_t field_48;    // +0x48
    uint32_t field_4C;    // +0x4C
};
// Owner passed on the stack to the 0x004D5xxx family.
struct VfxRecordOwner {
    uint32_t *vtable_00;      // +0x0
    uint32_t field_08;        // +0x8
    uint32_t reserved_0C[4];  // +0xC .. +0x1B
    uint8_t *records_1C;      // +0x1C table base (stride 0xCC variant)
    uint8_t *records_20;      // +0x20 table base (stride 0x1D4/0x154/0x134 variant)
    uint32_t reserved_24[2];  // +0x24 .. +0x2B
    uint8_t *records_2C;      // +0x2C table base (stride 0x160 variant)
    uint32_t reserved_30[5];  // +0x30 .. +0x43
    uint8_t *recordArray_44;  // +0x44 record array (with records_1C)
    uint8_t *recordArray_48;  // +0x48 record array (with records_20)
    uint32_t reserved_4C[2];  // +0x4C .. +0x53
    uint8_t *recordArray_54;  // +0x54 record array (with records_2C)
};
// Object arriving in EAX for the 0x004D5xxx family, gate byte +0x5C.
struct VfxRecordQueueA {
    uint32_t reserved_00[13];     // +0x0 .. +0x33
    VfxInstanceSource *source_34; // +0x34
    uint32_t reserved_38[5];      // +0x38 .. +0x4B
    uint32_t firstIndex_4C;       // +0x4C
    uint32_t lastIndex_50;        // +0x50
    uint32_t reserved_54[2];      // +0x54 .. +0x5B
    uint8_t enabled_5C;           // +0x5C
};
// Same object with the gate byte at +0x5D.
struct VfxRecordQueueB {
    uint32_t reserved_00[13];     // +0x0 .. +0x33
    VfxInstanceSource *source_34; // +0x34
    uint32_t reserved_38[5];      // +0x38 .. +0x4B
    uint32_t firstIndex_4C;       // +0x4C
    uint32_t lastIndex_50;        // +0x50
    uint32_t reserved_54[2];      // +0x54 .. +0x5B
    uint8_t reserved_5C;          // +0x5C
    uint8_t enabled_5D;           // +0x5D
};
// Object receiving the two five-dword blocks in 0x005EE810.
struct NetMotionRecord {
    uint32_t reserved_00[0xA3];  // +0x0 .. +0x28B
    uint32_t field_28C;          // +0x28C
    uint32_t field_290;          // +0x290
    uint32_t block1_294;         // +0x294
    uint32_t block1_298;         // +0x298
    uint32_t block1_29C;         // +0x29C
    uint32_t block1_2A0;         // +0x2A0
    uint32_t block1_2A4;         // +0x2A4
    uint32_t block2_2A8;         // +0x2A8
    uint32_t block2_2AC;         // +0x2AC
    uint32_t block2_2B0;         // +0x2B0
    uint32_t block2_2B4;         // +0x2B4
    uint32_t block2_2B8;         // +0x2B8
};
// Node filled by 0x005C6A50 and appended to a list.
struct NetListEntry {
    uint32_t field_04;  // +0x4
    uint32_t field_08;  // +0x8
    uint32_t field_0C;  // +0xC
    uint32_t field_10;  // +0x10
    uint32_t field_14;  // +0x14
    uint32_t field_18;  // +0x18
    uint32_t field_1C;  // +0x1C
    uint32_t field_20;  // +0x20
    float field_24;     // +0x24
};
// Source object arriving in ECX for 0x005C6A50.
struct NetListEntrySource {
    uint32_t field_04;  // +0x4
    uint32_t reserved_08[1];  // +0x8
    uint32_t field_0C;  // +0xC
};
// Slot holder reached through NetEntryList::holder_148.
struct NetEntryListHolder {
    uint32_t reserved_00;  // +0x0
    uint32_t *base_04;     // +0x4 slot array
    uint32_t count_08;     // +0x8 next free slot
};
// List object reached through the third stack argument of 0x005C6A50.
struct NetEntryList {
    uint32_t reserved_00[0x52];        // +0x0 .. +0x147
    NetEntryListHolder *holder_148;  // +0x148
};
// Entry table copied by 0x005F71B0 (0x12-byte entries at 0x00998C68).
struct NetIndexEntry {
    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4
    uint32_t field_08;  // +0x8
    uint32_t field_0C;  // +0xC
    uint16_t field_10;  // +0x10
};
// Object arriving in EAX for 0x005F71B0.
struct NetIndexedTable {
    uint32_t field_24;  // +0x24
    uint32_t field_28;  // +0x28
    uint32_t field_2C;  // +0x2C
    uint32_t field_30;  // +0x30
    uint16_t field_34;  // +0x34
    uint32_t field_36;  // +0x36 (unaligned dword)
    uint32_t field_3A;  // +0x3A (unaligned dword)
    uint32_t field_3E;  // +0x3E (unaligned dword)
    uint32_t field_42;  // +0x42 (unaligned dword)
    uint16_t field_46;  // +0x46
    uint32_t field_48;  // +0x48
    uint32_t field_4C;  // +0x4C
    uint32_t field_50;  // +0x50
    uint32_t field_54;  // +0x54
    uint16_t field_58;  // +0x58
    uint16_t index_60;  // +0x60
};
// Palette object of 0x005F7310 / 0x005F7AF0.
struct NetPaletteObject {
    uint32_t field_1C;      // +0x1C timer
    uint16_t field_36[9];   // +0x36 nine packed palette words (reached by lea)
    uint32_t field_60;      // +0x60
    uint16_t field_64;      // +0x64
    uint16_t field_66;      // +0x66 base index
};
// Owner passed on the stack to 0x006AD500.
struct NetPriorityList {
    void *objects_00[8];  // +0x0 first eight object pointers
    void *objects_20[8];  // +0x20 next eight object pointers
};
// Object with a vtable, used by 0x006AD500.
struct NetDispatchObject {
    void **vtable_00;  // +0x0
};
struct NetPriorityNode {
    uint32_t field_CC;   // +0xCC
    uint32_t field_1D4;  // +0x1D4
};
// Fixed-size record arrays zeroed by 0x005FD290.
struct NetFixedArrayOwner {
    uint8_t entries_50[0x13 * 0x28];   // +0x50 19 records of 0x28 bytes
    uint8_t entries_458[0x13 * 0x28];  // +0x458 19 records of 0x28 bytes
};
// --- 0x006A2E20 sequence switch -------------------------------------------
struct NetSeqHelper {
    void **vtable_00;  // +0x0
};
struct NetSeqState {
    uint32_t field_0C;  // +0xC
    uint8_t field_28;   // +0x28
    uint32_t field_84;  // +0x84 object whose vtable slot 5 is called
    uint32_t field_A4;  // +0xA4
    uint32_t field_A8;  // +0xA8 (reached by lea)
};
// --- 0x006B7DE0 HUD effect bring-up ---------------------------------------
struct NetEffectSlot {
    uint32_t field_CC;   // +0xCC
    uint32_t field_1D4;  // +0x1D4
};
struct NetEffectInner {
    void **vtable_00;  // +0x0
};
struct NetEffectManager {
    void **vtable_00;  // +0x0
};
struct NetHudEffect {
    float field_04;     // +0x4
    uint8_t field_08;   // +0x8
    uint32_t field_64;  // +0x64 inner effect object address
    uint32_t field_AC;  // +0xAC
    uint32_t field_B0;  // +0xB0
    uint32_t field_2D8;  // +0x2D8
    uint32_t field_2E8;  // +0x2E8
};
// --- 0x005F84F0 locked per-frame update -----------------------------------
struct NetUpdateObject {
    uint8_t field_04;   // +0x4
    uint32_t field_10;  // +0x10
    uint32_t field_14;  // +0x14
    uint32_t field_18;  // +0x18
    uint32_t field_20;  // +0x20
    uint32_t field_24;  // +0x24 (reached by lea)
    uint16_t field_60;  // +0x60
    uint16_t field_62;  // +0x62
    uint16_t field_64;  // +0x64
    uint32_t field_74;  // +0x74 mutex object (reached by lea)
    uint32_t field_78;  // +0x78 mutex handle
};
// --- 0x006D9020 state dispatch --------------------------------------------
struct NetStateObject {
    void **vtable_00;   // +0x0
    uint32_t field_68;  // +0x68
    uint32_t field_1C0; // +0x1C0
};
// --- 0x006Fxxxx AMID request workers --------------------------------------
struct NetModuleRoot {
    uint32_t field_0C;  // +0xC inner object pointer
};
struct NetInnerObject {
    uint32_t field_00;  // +0x0
    uint32_t field_04;  // +0x4
    uint32_t field_08;  // +0x8
    uint32_t field_30;  // +0x30
    uint32_t field_44;  // +0x44
    uint32_t field_50;  // +0x50
};
struct NetPeerObject {
    uint32_t field_14;    // +0x14
    uint32_t field_18;    // +0x18
    uint32_t field_11C;   // +0x11C
    uint8_t field_A2;     // +0xA2
    uint8_t field_A3;     // +0xA3
    uint8_t field_A4;     // +0xA4
    uint32_t field_124;   // +0x124 handle
    uint32_t field_1148;  // +0x1148 worker object
    uint32_t field_1200;  // +0x1200 (reached by lea)
    uint32_t field_1310;  // +0x1310
    uint32_t field_1318;  // +0x1318
    uint32_t field_1328;  // +0x1328 guest string block
    uint32_t field_1344;  // +0x1344 guest string block
};
struct NetSessionObject {
    uint32_t field_DB0;  // +0xDB0
    uint32_t field_EE0;  // +0xEE0
};
// Object arriving on the stack for 0x006FE050.
struct NetGateObject {
    uint32_t field_0C;  // +0xC inner object pointer
};
struct NetGateInner {
    uint32_t field_20;  // +0x20
};
// --- globals of the 0x006Fxxxx AMID workers and their neighbours ----------
extern uint8_t g_stateFlag;          // 0x00EB739D state colour override
extern uint32_t g_effectMode;        // 0x00EB8F88 HUD effect mode
extern void *g_effectManager;        // 0x00EAEE90 effect manager singleton
extern void *g_netSession;           // 0x00EC2A0C network session object
extern void *g_allNetAuth;           // 0x00EC29FC All.Net auth object
extern const wchar_t g_amidGetAmidKitaiPath[];  // 0x009B0730 L"/case/getAmid_kitai"
extern const wchar_t g_amidUnLockPath[];        // 0x009B06F0 L"/amid/unLock"
extern const wchar_t g_amidSavePlayerPath[];    // 0x009B0680 L"/amid/savePlayer"
extern const wchar_t g_amidGetInfoBfPath[];     // 0x009B0788 L"/amid/getAmidInfo_bf"
extern const wchar_t g_amidGetInfoAfPath[];     // 0x009B075C L"/amid/getAmidInfo_af"
extern uint32_t g_animationIndexTable[];  // 0x00A918EC
extern uint32_t *g_sessionList;           // 0x00EAEEC4
extern void *g_sequenceManager;           // 0x00EAEE80
// --- 0x006A4B90 animation hash registration ------------------------------
struct NetHashObject {
    uint32_t field_114;  // +0x114 object whose vtable slot 5 is called
    uint32_t field_990;  // +0x990
    uint32_t field_98C;  // +0x98C (float, reached by wrf32)
    uint32_t field_D5C;  // +0xD5C
    uint32_t field_D60;  // +0xD60
    uint32_t field_DBC;  // +0xDBC
    uint32_t field_DBE;  // +0xDBE
};
// --- 0x006A6CE0 menu animation update -------------------------------------
struct NetAnimationObject {
    uint32_t field_90;  // +0x90 ready flag
    uint32_t field_91;  // +0x91 ready byte (read as byte)
    uint32_t field_A8;  // +0xA8 owner block pointer
};
struct NetMenuAnimationObject {
    uint32_t field_7C;    // +0x7C state word
    uint32_t field_248;   // +0x248 block bound into the animation object
    uint32_t field_95C;   // +0x95C
    uint8_t field_977;    // +0x977
    uint32_t field_F0C;   // +0xF0C
    uint32_t field_F10;   // +0xF10 lazily created animation object
    uint8_t field_F2C;    // +0xF2C
    uint32_t field_F34;   // +0xF34
};
struct NetAnimationSlot {
    uint32_t field_8C;  // +0x8C
};
// --- 0x006F9B10 slot selection --------------------------------------------
struct NetSlotTable {
    uint32_t field_10;       // +0x10 mutex handle
    uint8_t reserved_14[4];  // +0x14
    uint8_t field_18[16];    // +0x18 four 4-byte sub-slot flag records
    uint8_t reserved_28[0x14];  // +0x28
    uint8_t field_3C[4];     // +0x3C occupancy bytes (indexed)
    uint32_t reserved_40[6]; // +0x40
    uint32_t field_58[4];    // +0x58 category words (indexed)
    uint32_t field_68;       // +0x68 current selection
};
// --- 0x006A5F10 sequence state machine ------------------------------------
struct NetIfaceObject {
    void **vtable_00;  // +0x0
};
struct NetSeqObject {
    uint8_t field_47;    // +0x47
    uint32_t field_7C;   // +0x7C state word
    uint32_t field_114;  // +0x114 interface object
    uint32_t field_228;  // +0x228 registrar object
    uint32_t field_96C;  // +0x96C
    uint8_t field_970;   // +0x970
    uint32_t field_C4;   // +0xC4 slot owner
    uint8_t field_DC4;   // +0xDC4
};
struct NetManagerObject {
    uint32_t field_38;  // +0x38
    uint32_t field_44;  // +0x44
};
struct NetManager38 {
    uint32_t field_0C;  // +0xC
};
struct NetSlotOwner {
    uint32_t field_00;   // +0x0
    uint32_t field_10;   // +0x10
};
struct NetSlotHeader {
    uint32_t field_3C0;  // +0x3C0
};
struct NetSlotEntry {
    uint8_t field_40;  // +0x40
};
    }
}
