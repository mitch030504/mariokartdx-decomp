// asset9_giants.cpp - cont-asset9 structure-first reconstructions of the four
// largest remaining asset functions.
//
// For these the reconstruction stops at the structural level: ABI, owner
// object, direct call edges, jump tables read from the PE and the loop
// skeletons (every backward edge in the lift). The case tails are declared as
// remainders with their label range and what is still open. Nothing is
// invented to fill them; the exact per-row arithmetic stays in the immutable
// lift under ../lift/<VA>.c.
//
// The SEH frames and /GS cookie epilogues are compiler scaffolding and are
// not rebuilt.
#include <cstring>
#include "mkdx/core/asset_cont9.h"
namespace mkdx {
// Direct helpers called by the skeletons.
void Sub6F4410(void *a);                   // 0x006F4410
void Sub7865E0(void *a, u32 b);            // 0x007865E0
void Sub7A0520(void *a);                   // 0x007A0520
void Sub7A2E00(void *a);                   // 0x007A2E00
u32 *Sub891070(u32 *keyObject, const u32 *key); // 0x00891070
void Sub4032E0(void *name, void *record);  // 0x004032E0
u32 Sub403340(void *a);                    // 0x00403340
u32 Sub403390(void *a);                    // 0x00403390
void Sub606A80(void *a);                   // 0x00606A80
void Sub6CB330(void *a);                   // 0x006CB330
u32 Sub6D0BF0(void *a);                    // 0x006D0BF0
void Sub6F3F20(void *a);                   // 0x006F3F20
void Sub6F4210(void *a);                   // 0x006F4210
u32 Sub6F4640(void *a);                    // 0x006F4640
void Sub71D700(void *a);                   // 0x0071D700
void Sub7295F0(void *a);                   // 0x007295F0
void Sub7B8780(void *a);                   // 0x007B8780
void Sub7B87D0(void *a);                   // 0x007B87D0
void Sub7BE800(void *a);                   // 0x007BE800
void Sub7BF400(void *a);                   // 0x007BF400
void Sub8048A0(void *a);                   // 0x008048A0
void Sub81EA60(void *a);                   // 0x0081EA60
void Sub830EB0(void *a);                   // 0x00830EB0
void Sub885CC0(void *a);                   // 0x00885CC0
void Sub8864F0(void *a);                   // 0x008864F0
void Sub891470(void *a);                   // 0x00891470
void Sub891530(void *a);                   // 0x00891530
// ---------------------------------------------------------------------------
// 0x006228C0 - car-lib setting parameter build (symbol map
// asset_carlibsettingparam_bin_006228C0). ret 4.
//
// Opens the setting resource (0x00433E10), fills the 0x60-byte records and
// releases (0x008494D0). Globals touched: 0x009A8954 0x009A8978 0x009A89A4
// 0x009A89CC 0x00A10168 0x00A10178 0x00A176C0 0x00A17730 0x00A17738
// 0x00A177E0 0x00A17908 0x00A179B0 0x00A17AC0 0x00A18318 0x00A18530
// 0x00A18538 0x00EAB8A0 0x00EAED9C 0x00EAF02C (plus the IAT slots
// 0x00943374 0x00943480 0x009434CC 0x00943658 0x0094365C).
// ---------------------------------------------------------------------------
// @lift 006228C0
// @branches 43
// @indirect 10
// @check manual
// @note structure-first: 18 loop heads (0x622977 0x622B01 0x622D63 0x622EEA
// @note 0x62316B 0x623788 0x623836 0x623A60 0x623B22 0x623D3C 0x623E2C
// @note 0x623F40 0x623FC1 0x6241D5 0x62428F 0x6244A1 0x62459E 0x6246AD and
// @note the tails after them); the record fill is not transcribed.
void CarLibSettingParamBuild(void *self)
{
    (void)self;
    ItemCategoryRecord record = {};
    AssetMapLookupOrOpen((void *)0x009A459C, &record);     // 0x00433E10
    // Remainder: the 0x60-byte record fill over the 18 loop heads above.
    WorkerThreadTeardown(&record);                         // 0x008494D0
}
// ---------------------------------------------------------------------------
// 0x007B88A0 - egg-slot item build (symbol map
// asset_eggslotitem_bin_007B88A0). ret 4.
//
// A highly repetitive record copier: 87 loop heads between 0x7B8992 and
// 0x7BAA30, all of the form "for each of N entries copy a fixed-size record
// field by field". Calls 0x00433E10, 0x00830CA0 (OperatorNew), 0x008C6F7E
// (Memset) and 0x008494D0.
// ---------------------------------------------------------------------------
// @lift 007B88A0
// @branches 159
// @indirect 120
// @check manual
// @note structure-first: 87 loop heads; the per-record copy fields are the
// @note repetitive part and are left to the lift.
void EggSlotItemBuild(void *self)
{
    (void)self;
    ItemCategoryRecord record = {};
    AssetMapLookupOrOpen((void *)0x009A459C, &record);     // 0x00433E10
    void *alloc = OperatorNew(0);                           // 0x00830CA0
    Memset(alloc, 0, 0);                                    // 0x008C6F7E
    // Remainder: 87 record-copy loops (heads 0x7B8992 .. 0x7BAA30) and the
    // 120 indirect sites.
    WorkerThreadTeardown(&record);                         // 0x008494D0
}
// ---------------------------------------------------------------------------
// 0x006C7AC0 - item-category parameter build D (symbol map
// asset_itemcategoryparameter_bin_006C7AC0). Owner at [ebp+8] in EBX, ret 4.
//
// Opens two records (0x00433E10), reads costume/kart-colour tables
// (0x007865E0, 0x007A0520, 0x007A2E00), inserts map entries (0x00891070),
// calls 0x006F4410 and releases (0x008494D0). Fields through EBX:
// +0x2BC..+0x31x (the 0x14-byte row array), +0x620, +0x621.
// ---------------------------------------------------------------------------
// @lift 006C7AC0
// @this ebx
// @branches 179
// @indirect 54
// @check manual
// @note structure-first: 29 loop heads (0x6C7B50 0x6C7BC0 0x6C8B30 0x6C90C0
// @note 0x6C9124 0x6C89E0 0x6C90EB 0x6C9308 0x6C90D3 0x6C9360 0x6C93B3
// @note 0x6C9406 0x6C9460 0x6C94B3 0x6C9506 0x6C9560 0x6C95B7 0x6C9158
// @note 0x6C9640 0x6C9137 0x6C9169 0x6C9698 0x6C96F0 0x6C9748 0x6C97A0
// @note 0x6C97F8 0x6C9850 0x6C98A8 0x6C9904); not transcribed.
void ItemCategoryParamBuildD(void *self)
{
    u8 *owner = (u8 *)self;
    ItemCategoryRecord recordA = {};
    ItemCategoryRecord recordB = {};
    AssetMapLookupOrOpen((void *)0x009A459C, &recordA);    // 0x00433E10
    AssetMapLookupOrOpen((void *)0x009A459C, &recordB);    // 0x00433E10
    Sub7865E0((void *)0, 0);                               // 0x007865E0
    Sub7A0520((void *)0);                                  // 0x007A0520
    Sub7A2E00((void *)0);                                  // 0x007A2E00
    Sub6F4410((void *)0);                                  // 0x006F4410
    u32 key = 0;
    Sub891070((u32 *)(owner + 0x114), &key);               // 0x00891070
    // Remainder: the 29 recorded loops and the 54 indirect sites.
    WorkerThreadTeardown(&recordA);                        // 0x008494D0
    WorkerThreadTeardown(&recordB);                        // 0x008494D0
}
// ---------------------------------------------------------------------------
// 0x00729740 - item-category parameter build E (symbol map
// asset_itemcategoryparameter_bin_00729740). Object at [ebp+8], ret 4.
//
// The largest remaining body. The EDI jump table 0x0072D670 (PE) has six
// entries: 0 -> 0x0072A459, 1 -> 0x0072A4C6, 2 -> 0x0072B314,
// 3 -> 0x0072BD3B, 4 -> 0x0072C04C, 5 -> 0x0072CCAE (6/7 are 0xCC padding).
// Eight loop heads: 0x72A470 0x72B09C 0x72B0CF 0x72B360 0x72B730 0x72C54F
// 0x72C5AF 0x72CCE0. Calls 0x004032E0, 0x00403340, 0x00403390, 0x00433E10,
// 0x00606A80, 0x006CB330, 0x006D0BF0, 0x006F3F20, 0x006F4210, 0x006F4410,
// 0x006F4640, 0x0071D700, 0x007295F0, 0x0072D690, 0x007865E0, 0x007B8780,
// 0x007B87D0, 0x007BE800, 0x007BF400, 0x008048A0, 0x0081EA60, 0x00830E90,
// 0x00830EB0, 0x008494D0, 0x00885CC0, 0x008864F0, 0x00886730, 0x00891070,
// 0x00891470, 0x00891530, 0x008C6F7E.
// ---------------------------------------------------------------------------
// @lift 00729740
// @branches 212
// @indirect 95
// @check manual
// @note structure-first: the six jump-table blocks and the eight loops are
// @note mapped by address; their bodies are not transcribed.
void ItemCategoryParamBuildE(void *self)
{
    u8 *owner = (u8 *)self;
    ItemCategoryRecord record = {};
    AssetMapLookupOrOpen((void *)0x009A459C, &record);     // 0x00433E10
    Sub4032E0((void *)0, &record);                          // 0x004032E0
    Sub403340((void *)0);                                  // 0x00403340
    Sub403390((void *)0);                                  // 0x00403390
    Sub6D0BF0((void *)0);                                  // 0x006D0BF0
    Sub6F4640((void *)0);                                  // 0x006F4640
    Sub7BF400((void *)0);                                  // 0x007BF400
    Sub885CC0((void *)0);                                  // 0x00885CC0
    Memset(owner, 0, 0);                                   // 0x008C6F7E
    WorkerThreadTeardown(&record);                         // 0x008494D0
}
}
