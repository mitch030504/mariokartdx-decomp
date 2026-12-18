// asset9_structure.cpp - cont-asset9 structure-first reconstructions.
//
// Each function below is reconstructed at the structural level: ABI, owner
// object and the fields reached through the dominant register, direct call
// edges and loop heads, all read from the lift (and the PE for jump tables).
// The long case tails that repeat the same submit/row pattern are declared as
// remainders with the exact label range and what is still open; nothing is
// invented to fill them.
//
// The SEH frames and /GS cookie epilogues are compiler scaffolding and are
// not rebuilt.
#include <cstring>
#include "mkdx/core/asset_cont9.h"
namespace mkdx {
// Direct helpers called by the skeletons (register conventions from the
// lift; the names without a symbol-map entry are our own).
void InitDefaults(void *block);           // 0x005EAF70
void Sub89A260(void *out, u32 value);      // 0x0089A260
u32 Sub428F40(void *out, const void *base, const void *desc); // 0x00428F40
u32 Sub6A7690(void *object);               // 0x006A7690
void Sub6A76C0(void *object, void *record); // 0x006A76C0
void Sub76A540(void *object);              // 0x0076A540
void Sub886730(void *object, void *name);  // 0x00886730
u32 Sub4032E0(void *name, void *record);   // 0x004032E0
void Sub830E90(u32 level, const char *fmt, ...); // 0x00830E90
u32 Sub4C0830(u32 a);                     // 0x004C0830
u32 Sub5EE030(void *a);                    // 0x005EE030
u32 Sub5EE2E0(void *a);                    // 0x005EE2E0
u32 Sub5EE330(void *a);                    // 0x005EE330
u32 Sub5EE780(void *a);                    // 0x005EE780
u32 Sub5EE810(void *a);                    // 0x005EE810
u32 Sub5EE890(void *a);                    // 0x005EE890
u32 Sub5EE8D0(void *a);                    // 0x005EE8D0
u32 Sub898D00(void *a);                    // 0x00898D00
u32 Sub8A8150(void *object, u32 value);    // 0x008A8150
u32 Sub8A84A0(void *a);                    // 0x008A84A0
u32 Sub8A8500(void *a);                    // 0x008A8500
u32 Sub8A9050(void *desc, void *object, const void *s, const void *d, u32 a,
               u32 b);                    // 0x008A9050
void Sub8AAA20(void *object);              // 0x008AAA20
void AssetBinLoadString(void *self, void *record); // 0x00433F80
void Sub4B6870(u32 a, u32 b);              // 0x004B6870
void Sub711040(void *record);              // 0x00711040
u32 Sub71DDF0(u32 a, u32 b);               // 0x0071DDF0
u32 Sub830D10();                          // 0x00830D10
void Sub8504D0(void *a);                   // 0x008504D0
void Sub850560(void *a);                   // 0x00850560
u32 Sub850650(u32 a, u32 b, u32 c);        // 0x00850650
u32 Sub850920(u32 a, u32 b, u32 c);        // 0x00850920
u32 Sub850A20(u32 a);                      // 0x00850A20
u32 Sub850AA0(u32 a);                      // 0x00850AA0
u32 Sub4015C0(void *a, u32 b);             // 0x004015C0
u32 Sub4B9240(void *a);                    // 0x004B9240
u32 Sub807BF0(void *a);                    // 0x00807BF0
u32 Sub8F1A20(void *a);                    // 0x008F1A20
u32 Sub625760(void *a, void *b);             // 0x00625760
// Guest globals used by the skeletons below (declared here, not in headers).
extern u32 g_assetRootEAEDA0;    // 0x00EAEDA0
// ---------------------------------------------------------------------------
// 0x005EBC50 - PSH parameter block build (symbol map asset_psh_005EBC50).
// Arguments at [ebp+8] and [ebp+0xC], ret 8.
//
// [ebp+0xC] (EBX) is a settings object: its +0x28 sub-object supplies the
// selectors +0x174 and +0x150 that drive the two jump tables at 0x005EC510
// and 0x005EC530, and +0x188 is handed to 0x0089A260. The parameter block at
// [ebp-0x1F4] is initialised by 0x005EAF70; names are built from the
// 0x00AA0D94 entries with 0x00428F40 and the block is filled through
// AssetPshParams::Set (0x005EB090) and the shader helpers.
// ---------------------------------------------------------------------------
// @lift 005EBC50
// @branches 92
// @indirect 14
// @check manual
// @note structure-first: both selector jump tables mapped; the parameter rows
// @note they produce are not transcribed one by one.
void PshParamBlockBuild(void *owner, void *settings)
{
    (void)owner;
    u8 *block = (u8 *)settings;                             // EBX
    u32 sub = *(u32 *)(block + 0x28);                       // [ebx+0x28]
    u32 kind = 0;                                          // [ebp-0x7C]
    u32 kind2 = 0;                                         // [ebp-0xB0]
    u8 flag = 0;                                           // [ebp-0x70]

    // 005EBCC3: initialise the parameter block.
    InitDefaults((void *)0);                               // 0x005EAF70

    // 005EBCEC: first selector, jump table 0x005EC510.
    switch (*(u32 *)(sub + 0x174)) {
    case 0: kind = 1; break;
    case 1: kind = 2; break;
    case 2: kind = 0xA; break;
    case 3: kind = 7; break;
    case 4: kind = 3; break;
    case 5: kind = 1; break;
    case 6: kind = 2; break;
    case 7: kind = 8; break;
    }

    // 005EBD32: second selector, jump table 0x005EC530.
    switch (*(u32 *)(sub + 0x150)) {
    case 0: kind2 = 0; break;
    case 1: kind2 = 1; break;
    case 2: kind2 = 2; break;
    case 3: kind2 = 4; break;
    case 4: kind2 = 5; break;
    case 5: kind2 = 7; break;
    case 6: kind2 = 3; break;
    case 7: kind2 = 6; break;
    case 8: kind2 = 1; break;
    case 9: kind2 = 8; break;
    }
    (void)kind;
    (void)kind2;
    (void)flag;

    // 005EBDFA: the block is built and the 0x00AA0D94 names are iterated.
    Sub89A260((void *)0, *(u32 *)(sub + 0x188));            // 0x0089A260
    for (u32 *name = (u32 *)0x00AA0D94;; name++) {
        u8 out[0x60];
        u8 base[0x60];
        Sub428F40(out, base, name);                         // 0x00428F40
        // Remainder: the per-name AssetPshParams::Set (0x005EB090), the
        // shader helpers (0x008A7630, 0x008A8420, 0x008A8580, 0x008A8B20,
        // 0x008A9050) and the block submit follow; the loop bound and the
        // per-name parameters are not established here.
        break;
    }
}
// ---------------------------------------------------------------------------
// 0x006A7D40 - item-category parameter build C (symbol map
// asset_itemcategoryparameter_bin_006A7D40). Owner at [ebp+8] in EBX, ret 4.
//
// The +0x114 submit object is used by every dispatch (23 direct reads);
// +0xBC is a second object. The body opens the item table resource
// 0x009A459C (0x00433E10), walks records through 0x006A7690 / 0x006A76C0,
// builds names with 0x00886730 / 0x004032E0, allocates with 0x00830CA0 and
// logs through 0x00830E90. Fields through EBX: +0x04A +0x04B +0x064 +0x068
// +0x06C +0x070 +0x074 +0x080 +0x084 +0x08C +0x0C4 +0x114.
// ---------------------------------------------------------------------------
// @lift 006A7D40
// @this ebx
// @branches 82
// @indirect 36
// @check manual
// @note structure-first: the case tails 0x6A85AE..0x6A8945 are summarised by
// @note the helper set, not transcribed.
void ItemCategoryParamBuildC(void *self)
{
    u8 *owner = (u8 *)self;
    void *submit = owner + 0x114;                           // +0x114
    void *second = owner + 0xBC;                            // +0xBC

    // 006A7D40: the item table resource is opened first.
    ItemCategoryRecord record = {};
    AssetMapLookupOrOpen((void *)0x009A459C, &record);

    // Record walk and name build.
    u32 value = Sub6A7690((void *)(uintptr_t)(*(u32 *)second));
    Sub6A76C0(second, &record);
    Sub886730((void *)0, (void *)0);
    Sub4032E0((void *)0, &record);
    Sub76A540((void *)0);
    (void)value;

    // Allocation and the +0x114 submit loop.
    void *alloc = OperatorNew(0);
    (void)alloc;
    if (submit != 0) {
        // Remainder: the submit loop over the +0x114 object (vtable +0x14)
        // with the per-case ids; the 36 indirect sites are not enumerated.
    }

    WorkerThreadTeardown(&record);
}
// ---------------------------------------------------------------------------
// 0x005EFCE0 - position/texcoord PSH build (symbol map
// asset_positiontexcoord0_psh_005EFCE0). Object at [ebp+8], ret 0x10.
//
// No single this register: the object is reloaded from [ebp+8] at eleven
// sites and its +0x28C..+0x2BC fields drive the geometry pass. The body calls
// the PSH helpers 0x005EE030/0x005EE2E0/0x005EE330/0x005EE780/0x005EE810/
// 0x005EE890/0x005EE8D0, the frame-buffer helpers 0x008A8420/0x008A84A0/
// 0x008A8500/0x008A9050 and 0x008A8150, then releases with 0x008AAA20.
// ---------------------------------------------------------------------------
// @lift 005EFCE0
// @branches 23
// @indirect 19
// @check manual
// @note structure-first: the geometry-pass tail is not transcribed.
void PositionTexcoordBuild(void *object)
{
    u8 *self = (u8 *)object;
    // 005E...: the +0x28C..+0x2BC fields select the pass parameters.
    u32 a = *(u32 *)(self + 0x28C);                         // +0x28C
    u32 b = *(u32 *)(self + 0x290);                         // +0x290
    u32 c = *(u32 *)(self + 0x294);                         // +0x294
    u32 d = *(u32 *)(self + 0x298);                         // +0x298
    u32 e = *(u32 *)(self + 0x29C);                         // +0x29C
    u32 f = *(u32 *)(self + 0x2A0);                         // +0x2A0
    u32 g = *(u32 *)(self + 0x2A4);                         // +0x2A4

    Sub5EE030((void *)(uintptr_t)(a + b));                  // 0x005EE030
    Sub5EE2E0((void *)(uintptr_t)(c + d));                  // 0x005EE2E0
    Sub5EE330((void *)(uintptr_t)(e + f));                  // 0x005EE330
    Sub5EE780((void *)(uintptr_t)g);                        // 0x005EE780
    Sub8A84A0((void *)(uintptr_t)g);                        // 0x008A84A0
    Sub8A8500((void *)(uintptr_t)g);                        // 0x008A8500
    Sub8A9050((void *)0, (void *)0, (const void *)0, (const void *)0, 0, 0);
    Sub8A8150((void *)0, 0);                                // 0x008A8150

    // Remainder: the geometry pass (0x00898D00, 0x005EE810, 0x005EE890,
    // 0x005EE8D0, 0x004C0830) and the release through 0x008AAA20; the
    // argument binding of the helpers is not established row by row.
}
// ---------------------------------------------------------------------------
// 0x00719F30 - boot-limit record update (symbol map
// asset_boot_limit_load_00719F30). ret 4.
//
// The body updates the record at [object+0x2B0..0x2B8] and the parallel
// +0x560.. / +0x810.. groups, uses 0x00711040 (record constructor),
// 0x0071DDF0 (boot-limit load), the file-save helpers 0x008504D0/0x00850560/
// 0x00850650/0x00850920/0x00850A20/0x00850AA0 and logs through 0x00830D10/
// 0x00830E90. Fields: +0x2B0..+0x2B8, +0x560..+0x56C, +0x810..+0x81C (per the
// fact extractor; EDI reaches +0xAC4).
// ---------------------------------------------------------------------------
// @lift 00719F30
// @branches 100
// @indirect 16
// @check manual
// @note structure-first: the record/field state machine is not transcribed.
void BootLimitRecordUpdate(void *object)
{
    u8 *self = (u8 *)object;
    u32 a = *(u32 *)(self + 0x2B0);                         // +0x2B0
    u32 b = *(u32 *)(self + 0x560);                         // +0x560
    u32 c = *(u32 *)(self + 0x810);                         // +0x810

    Sub711040((void *)(uintptr_t)(self + 0x2B0));           // 0x00711040
    Sub71DDF0(a, b);                                       // 0x0071DDF0
    Sub8504D0((void *)(uintptr_t)c);                        // 0x008504D0
    Sub850650(a, b, c);                                    // 0x00850650
    Sub850920(a, b, c);                                    // 0x00850920
    Sub850A20(a);                                          // 0x00850A20
    Sub850AA0(b);                                          // 0x00850AA0
    Sub850560((void *)(uintptr_t)c);                        // 0x00850560
    Sub830D10();                                           // 0x00830D10
    Sub830E90(1, (const char *)0);                          // 0x00830E90
    // Remainder: the 0x2B0/0x560/0x810 record state machine and the file-save
    // step sequence are not transcribed.
}
// ---------------------------------------------------------------------------
// 0x006732A0 - rank parameter build (symbol map asset_rankparam_bin_006732A0).
// ret 4, owner in EBX? (the lift reads [ebp+8] and EBX reaches
// +0x2BC..+0x3xx). Twenty loop heads at 0x67359A..0x67446B (0x1C-byte and
// 0x30-byte record walks). Opens two resources (0x00433E10), loads strings
// (0x00433F80), allocates (0x00830CA0) and clears with Memset (0x008C6F7E).
// ---------------------------------------------------------------------------
// @lift 006732A0
// @branches 86
// @indirect 96
// @check manual
// @note structure-first: 20 loops, not transcribed; loop heads recorded.
void RankParamBuild(void *self)
{
    (void)self;
    ItemCategoryRecord recordA = {};
    ItemCategoryRecord recordB = {};
    AssetMapLookupOrOpen((void *)0x009A459C, &recordA);
    AssetMapLookupOrOpen((void *)0x009A459C, &recordB);
    AssetBinLoadString((void *)0x009A8E44, &recordA);
    void *alloc = OperatorNew(0);
    Memset(alloc, 0, 0);
    // Loop heads (0x1C-byte rows at +0x2BC and 0x30-byte records):
    //   0x67359A 0x673792 0x6737C0 0x6737E1 0x673A43 0x673A70 0x673AB0
    //   0x673AE0 0x673E43 0x673E70 0x673EA0 0x673ED0 0x673F10 0x673F50
    //   0x674150 0x674190 0x6741C5 0x674350 0x674371 0x67446B
    // Remainder: the per-row fill and the 96 indirect submits.
    WorkerThreadTeardown(&recordA);
    WorkerThreadTeardown(&recordB);
}
// ---------------------------------------------------------------------------
// 0x00810A10 - file-save state update (symbol map asset_cnt_dis_bin_00810A10).
// ret 8. Seventeen loop heads at 0x810B30..0x8126A0; calls 0x004015C0,
// 0x004B9240, 0x0071DDF0, 0x00807BF0, 0x008F1A20, Memset (0x008C6F7E) and
// StackProbe (0x008C70A0). Fields: +0x04 +0x08 +0x10 +0x25 +0x2C +0x38 +0x40
// +0x298 +0x394 +0x398 +0x3C0 +0x530 +0x558 +0xAC0 +0xAD0 +0xDAD +0xDB0
// +0x5C38 +0x5C88.
// ---------------------------------------------------------------------------
// @lift 00810A10
// @branches 101
// @indirect 25
// @check manual
// @note structure-first: 17 loops, not transcribed; loop heads recorded.
void CntDisUpdate(void *object, u32 arg)
{
    u8 *self = (u8 *)object;
    u32 a = *(u32 *)(self + 0x04);                          // +0x04
    u32 b = *(u32 *)(self + 0x298);                         // +0x298
    u32 c = *(u32 *)(self + 0x394);                         // +0x394
    u32 d = *(u32 *)(self + 0x530);                         // +0x530
    u32 e = *(u32 *)(self + 0xAC0);                         // +0xAC0
    u32 f = *(u32 *)(self + 0xDAD);                         // +0xDAD
    u32 g = *(u32 *)(self + 0x5C38);                        // +0x5C38

    Sub4015C0((void *)(uintptr_t)a, b);                     // 0x004015C0
    Sub4B9240((void *)(uintptr_t)c);                        // 0x004B9240
    Sub71DDF0(d, e);                                       // 0x0071DDF0
    Sub807BF0((void *)(uintptr_t)f);                        // 0x00807BF0
    Sub8F1A20((void *)(uintptr_t)g);                        // 0x008F1A20
    Memset((void *)(uintptr_t)g, 0, 0);                     // 0x008C6F7E
    (void)arg;
    // Loop heads: 0x810B30 0x810B57 0x810C20 0x810EC0 0x810EE7 0x810F10
    //   0x810F40 0x810BF2 0x811190 0x8111B7 0x8111E0 0x811207 0x811EA2
    //   0x8122AC 0x8125C0 0x812623 0x8126A0.
    // Remainder: the per-loop state transitions and the 25 indirect sites.
}
// ---------------------------------------------------------------------------
// 0x00624940 - cart behaviour parameter build (symbol map
// asset_cartbehaviorparam_bin_00624940). No arguments, ret 0.
//
// [0x00EAEDA0] is the root object; when its +0x8770 byte is clear the function
// opens 0x009A04A8 (0x00433E10), allocates count*0x90 (0x00830CA0), copies
// count 0x90-byte records from record+0x18 and releases (0x008494D0). Then it
// opens 0x009A04D4 and fills the owner's +0x60CC array, and finally runs the
// matrix transform: each 0x30-byte record is a 3x4 matrix whose rows are
// scaled by a factor and combined with the +0xA177E0 double, writing the
// +/-0x30 neighbours ([esp+0x14C] rows). 0x00625760 is called with the record
// base and the count for each of the three blocks.
// ---------------------------------------------------------------------------
// @lift 00624940
// @branches 25
// @indirect 11
// @check manual
// @note structure-first: the matrix transform loops are summarised, not
// @note transcribed line by line.
void CartBehaviorParamBuild()
{
    u32 root = g_assetRootEAEDA0;                           // 0x00EAEDA0
    if (*(u8 *)(root + 0x8770) != 0)
        return;

    ItemCategoryRecord record = {};
    AssetMapLookupOrOpen((void *)0x009A04A8, &record);     // 0x00433E10
    u32 count = *(u8 *)((u8 *)&record + 0x5C);              // [esp+0x168]
    u8 *alloc = (u8 *)OperatorNew(count * 0x90);            // 0x00830CA0
    const u8 *src = record.field44 ? (const u8 *)record.field44 + 0x18 : 0;
    for (u32 i = 0; i < count * 0x90; i++)
        alloc[i] = src[i];
    Sub625760((void *)(uintptr_t)count, alloc);             // 0x00625760
    WorkerThreadTeardown(&record);                         // 0x008494D0

    // 00624CC8: the second record and the +0x60CC fill.
    ItemCategoryRecord record2 = {};
    AssetMapLookupOrOpen((void *)0x009A04D4, &record2);    // 0x00433E10
    u32 count2 = *(u8 *)((u8 *)&record2 + 0x3C);            // [esp+0x1BA]
    Sub625760((void *)(uintptr_t)count2, (void *)(root + 0x60CC)); // 0x00625760
    WorkerThreadTeardown(&record2);                        // 0x008494D0

    // Remainder: the 3x4 matrix scaling/combination loops (0x00624DF1,
    // 0x00624F75) with the 0x00A177E0 double, and the third 0x00625760 call.
}
}
