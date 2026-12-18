// ---------------------------------------------------------------------------
// asset_cont4.h - continuation of the `asset` group.
//
// asset.h (batch) and asset_cont2.h cover the earlier asset functions. This
// continuation adds the small leaf/formatting helpers reconstructed here.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/asset.h"
#include "mkdx/core/update.h"

namespace mkdx {

// sprintf_s slot.
extern int (*g_iat9434C4)(char *buffer, size_t size, const char *format, ...);  // 0x009434C4

// 0x0074C320 - format a container view into a 0x100-byte text buffer and
// submit it to the file-save system's log.
void FormatContainerDebugText(u32 a0, u32 a1, u32 a2, u32 a3);

// 0x0074DAD0 - fills begin/end of the range from the container at [0xEBBF88]
// (this in EAX).
void Sub74DAD0(void *range);
// 0x0074E0A0 - advances the range cursor (this in EAX).
void Sub74E0A0(void *cursor);
// 0x0074CF50 - consumes the range: cursor in ECX, begin/end on the stack.
void Sub74CF50(u32 *cursor, u32 begin, u32 end);
// 0x00853220 - submits text to the file-save system's log.
void Sub853220(void *fileSaveSystem, void *range, const char *tag,
               const char *text, u32 level);

// 0x00608130 - flush the dongle save state: build two guest strings, hand
// them to the file-save system and release the heap buffers.
void DongleSaveSystemFlush(void *dongle);


// ---------------------------------------------------------------------------
// 0x006B74C0 - copies six table dwords into the owner at EDI.
//
// The table is selected by [0x00EB8F88] == 8 (0x009DADC4 vs 0x009A8DC4), the
// two indices come from [0x00EB8FA4] / [0x00EB8FA8], and a local 0x48-byte
// loader object (filled by 0x00433E10) supplies the row base at its +0x44.
// ---------------------------------------------------------------------------
class ItemTableOwner {
public:
    u8 pad00[0x22C];
    u32 field22C;             // +0x22C
    u32 field230;             // +0x230
    u32 field234;             // +0x234
    u32 field238;             // +0x238
    u32 field23C;             // +0x23C
    u32 field240;             // +0x240
};

// Item-table selection globals (roles inferred from 0x006B74C0 only).
extern u32 g_itemTableSelector;  // 0x00EB8F88
extern u32 g_itemTableIndexA;    // 0x00EB8FA4
extern u32 g_itemTableIndexB;    // 0x00EB8FA8

// 0x006B74C0 - refresh the six-dword item entry of the owner (this in EDI).
void ItemTableRefresh(ItemTableOwner *self);

// 0x009494D0 name is the symbol map's WorkerThreadTeardown; the local loader
// object is passed in ESI.
void WorkerThreadTeardown(void *object);

// ---------------------------------------------------------------------------
// 0x007C3D90 - builds a path string ("..." + a mode-dependent 3-char tag) and
// hands it to the asset loader, then fills two fields of the owner at ESI.
// ---------------------------------------------------------------------------
class MenuStringHost {
public:
    u8 pad00[0x78];
    u32 field78;              // +0x78
    u32 field7C;              // +0x7C
};

// 0x00EAEC58 - selector choosing the 3-char tag appended to the path (0, 1
// or 2; other values append nothing). Role LIKELY.
extern u32 g_menuState;         // 0x00EAEC58

// 0x007C3D90 - build and submit the path, then set the owner fields.
void MenuPathSubmit(MenuStringHost *self);

// 0x00403860 - std::string append(const char *, size_t).
void StringAppend(void *dst, const char *text, size_t length);
// 0x004B8AB0 - receiver in ECX, argument in EDX.
void Sub4B8AB0(void *self, void *arg);
// 0x004B9EB0 - two stack arguments, extra register argument ECX = -1.
void Sub4B9EB0(u32 first, u32 second);

// ---------------------------------------------------------------------------
// 0x0062E1D0 - constructor of an asset object (this in EDI): stores the float
// argument at +0x04, clears the floats, installs 1.0 at +0x1C/+0x30/+0x44/
// +0x58, releases the old +0x00 object, allocates a 0x228-byte sub-object and
// derives +0x08/+0x0C/+0x10 from +0x04 times three double constants.
// ---------------------------------------------------------------------------
class AssetObject {
public:
    u32 field00;              // +0x00 (only written through a raw cast)
    float field04;            // +0x04
    float field08;            // +0x08
    float field0C;            // +0x0C
    float field10;            // +0x10
    u32 field14;              // +0x14
    float field18;            // +0x18
    float field1C;            // +0x1C
    float field20;            // +0x20
    float field24;            // +0x24
    float field28;            // +0x28
    float field2C;            // +0x2C
    float field30;            // +0x30
    float field34;            // +0x34
    float field38;            // +0x38
    float field3C;            // +0x3C
    float field40;            // +0x40
    float field44;            // +0x44
    float field48;            // +0x48
    float field4C;            // +0x4C
    float field50;            // +0x50
    float field54;            // +0x54
    float field58;            // +0x58
    u32 field5C;              // +0x5C
};

// The 0x228-byte sub-object allocated by 0x0062E1D0.
class PimplSubObject228 {
public:
    u32 f00;                  // +0x00
    u32 f04;                  // +0x04
    u32 f08;                  // +0x08
    u32 f0C;                  // +0x0C
    u8 pad10[8];
    u16 f18;                  // +0x18
    u16 pad1A;
    u32 f1C;                  // +0x1C
};

// Double constants applied to the +0x04 value (roles not established).
extern double g_angleScaleA;   // 0x00A18248
extern double g_angleScaleB;   // 0x00A17CE8
extern double g_angleScaleC;   // 0x00A18240

// 0x0062E1D0 - constructor (this in EDI, float argument at [ebp+8]).
AssetObject *AssetObjectCtor(AssetObject *self, float value);

// 0x00847CA0 - releases the old +0x00 object (this in ESI).
void Sub847CA0(void *object);
// 0x00847AC0 - container setup: sub-object in ESI, six stack arguments.
void Sub847AC0(void *object, void *vtable, u32 arg, u32 a, u32 b, u32 c, u32 d);

// ---------------------------------------------------------------------------
// 0x006201C0 - fills `out` with three 0x208-byte objects: for i = 0..2 the
// name is formatted into a local buffer from the name table at [0x00A919B0]
// indexed by [0x00EB8FA4] + i (format 0x009BC6B8), the object is allocated
// with [0x00943374] and constructed by 0x0061FB70, its +0x204 byte is the
// second argument, and `out[i]` receives it. Returns `out`.
// ---------------------------------------------------------------------------
u32 *InitAssetObjectTable(u32 *out, u8 mode);

// 0x0061FB70 - constructs one table object from its formatted name.
void Sub61FB70(void *object, const char *name);

// 0x00A919B0 - table of name strings indexed by the item-table index.
extern const char *g_assetNameTable[];   // 0x00A919B0

// MSVC allocation-failure report slots (same entities as in
// condition_resource_cont2.h / pimpl_cont4.h; exact CRT roles not
// established).
extern int (*g_iat94365C)(void *, void *);             // 0x0094365C
extern int (*g_iat9434CC)(void *, void *, int, int);   // 0x009434CC
extern int (*g_iat943658)(int, void *, void *, int);   // 0x00943658

// 0x00EAD0D0 - mode byte copied into the +0xA0 byte of the object at owner+4.
extern u8 g_dongleModeByte;    // 0x00EAD0D0

// Owner object of 0x00600F20 (this in ECX -> ESI): its +0x04 field points to
// the object whose +0xA0 byte receives the mode.
class DongleOwner {
public:
    u32 field04;              // +0x04
};
class DongleStateObject {
public:
    u8 pad00[0xA0];
    u8 fieldA0;               // +0xA0
};

// 0x00600F20 - submit the dongle state to the file-save system.
bool DongleSubmitState(DongleOwner *self);

// ---------------------------------------------------------------------------
// 0x0072D690 - per-selector render parameter setup (this in EAX, selector in
// EDX, table object at [ebp+8]). Cases 0..2 write the parameter block and copy
// a 0x20-byte constant table into the object; case 3 skips. When the table's
// +0x160 byte is set the per-selector arrays update the object, otherwise,
// with [0x00EAEEA4] non-null, a 0x9C-byte record is copied and its +0x170
// float is clamped to [0x00A178A0] when it is not >= [0x00A178A8].
// ---------------------------------------------------------------------------
class RenderParamObject {
public:
    u8 pad00[0x40];
    u32 field40;              // +0x40
    u32 field48;              // +0x48
    u32 field50;              // +0x50
    u32 field54;              // +0x54
    u32 field58;              // +0x58
    u32 field60;              // +0x60
    u32 field64;              // +0x64
    u32 field68;              // +0x68
    u32 field70;              // +0x70
    u32 field74;              // +0x74
    u32 field78;              // +0x78
};

class RenderTable {
public:
    u8 pad00[0x114];
    u32 field114[6];          // +0x114
    u32 field12C[6];          // +0x12C
    u32 field144[6];          // +0x144
    u32 field15C;             // +0x15C
    u8 field160;              // +0x160
};

extern u32 g_renderTable;      // 0x00EAEEA4
extern float g_defaultFloat;   // 0x00A178A0
extern double g_compareFloat;  // 0x00A178A8

void RenderParamSelect(RenderParamObject *self, u32 selector, RenderTable *table);

// ---------------------------------------------------------------------------
// 0x007865E0 - lazy asset entry table access.
// ---------------------------------------------------------------------------
// Loader object used to populate the table (0x60 bytes, base [ebp-0x78]).
class AssetLoadObject {
public:
    u8 pad00[0x2C];
    u8 field2C[0x30];          // +0x2C zeroed before the load
    u32 field3C;              // +0x3C entry count
    u32 field5C;              // +0x5C row pointer
};

extern u8 g_assetTableReady;    // 0x00EAEF4B
extern u32 g_assetEntryTable[]; // 0x00AAB4A0

// 0x007865E0 - returns entry `index` of the table, initialising the table on
// first use (asset file 0x009A43DC loaded with 0x00433F80 into a 0x60-byte
// object, its +0x5C row and +0x3C count copied into 0x00AAB4A0, then the
// loader torn down with 0x008494D0). The `table` argument is a byte offset
// added to the index; out-of-range/absent entries return `index`.
u32 GetAssetEntry(u32 index, u32 *table);

// ---------------------------------------------------------------------------
// 0x007D4BF0 - builds the render node stored in *out and its two 0x228-byte
// companions.
// ---------------------------------------------------------------------------
class RenderNode {
public:
    u8 pad00[0x108];
    u32 field108;             // +0x108
    u32 field134;             // +0x134
};

class RenderNodeOut {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04
    u8 pad08[0xCC];
    u32 fieldD4;              // +0xD4 (float)
    u32 fieldD8;              // +0xD8 (float)
    u32 fieldDC;              // +0xDC (float)
};

// 0x007D4BF0 - build the node (argument [ebp+8] is the output pointer).
void CreateRenderNode(RenderNodeOut *out);

// 0x0068C940 - node constructor (object in EAX).
void *Sub68C940(void *object);
// 0x0068CC30 - registers the temporary at ECX with argument 1 in EAX.
void Sub68CC30(void *temporary, u32 one);

// ---------------------------------------------------------------------------
// 0x00785540 - fills one render entry from the manager table.
// The owner object arrives at [ebp+8] (never in a fixed register) and the
// index at [ebp+0xC].
// ---------------------------------------------------------------------------
class RenderOwner {
public:
    u8 pad00[0x20];
    u32 field20;              // +0x20
    u8 pad24[0x20];
    u32 field44;              // +0x44
    u32 field48[0x40];         // +0x48 (indexed by the clamped index)
    u8 pad148[0];
    u32 field138;             // +0x138
};
extern u32 g_renderManager;    // 0x00EAEE6C
void FillRenderEntry(void *owner, u32 index);

// 0x005FD3A0 - second dongle save-state submit (owner at [ebp+8]).
bool DongleSubmitStateB(void *owner);

// 0x00EC2A04 - global pointer whose first dword is the dongle state object.
extern void *g_dongleStateOwner;   // 0x00EC2A04
} // namespace mkdx
