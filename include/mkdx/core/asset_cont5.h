// ---------------------------------------------------------------------------
// asset_cont5.h - continuation of the `asset` group.
//
// The asset records, resource containers and asset-file loaders of this
// continuation. Each class documents the fields its function reaches; the
// offset comments are the link between name and guest byte layout used by
// tools/selfcheck.py.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/resource_cont2.h"
#include "mkdx/core/asset_cont2.h"   // FileOpenPair
#include "mkdx/core/asset_cont4.h"   // g_iat9434C4

namespace mkdx {

// ---------------------------------------------------------------------------
// 0x00744DE0 - decoration-list container (asset decorationlist.bin, symbol
// map asset_decorationlist_bin_00744DE0).
//
// +0x00 is the record array (0x518 bytes per record), +0x04 the record count.
// The function frees the old array, loads the asset record through
// 0x00433E10 and re-copies the records from the loaded source.
// ---------------------------------------------------------------------------
class DecorationList {
public:
    u32 field00;              // +0x00 record array (bare [ebx], no displacement)
    u32 field04;              // +0x04 record count
};

// 0x00744DE0 - see above (this on the stack, [ebp+8] -> EBX).
void DecorationListLoad(DecorationList *self);

// ---------------------------------------------------------------------------
// 0x008C6E50 - copies at most n bytes into a zeroed buffer (dst, src, n).
void Sub8C6E50(char *dst, const char *src, u32 n);

// 0x00468E30 - asset-name to file-name helper (this in ECX, a C string).
//
// It finds the first '.', scans back to the previous '_', copies that prefix
// into a 0x100-byte buffer, appends ".bin" ([0x0099CBB4]), builds two
// std::string objects from the buffer and from "F:/income/" ([0x009B2284])
// and hands both to FileOpenPair (0x00850B00). LIKELY a resource-file opener;
// the exact file semantics are not established.
// ---------------------------------------------------------------------------
void OpenAssetBin(char *name);   // this in ECX



// ---------------------------------------------------------------------------
// 0x0069FCE0 - asset-parameter table update (symbol map
// asset_distributeitem_bin_0069FCE0).
//
// The singleton at [0x00EAEE5C] owns the tables updated here: a u16 table at
// +0x670, another at +0x6AC, 8-byte entries at +0x760/+0x764 and two 4-byte
// vectors at +0x2728 and +0x273C. Only +0x2738 is reached with a plain
// displacement; the tables are indexed by a register and stay raw offsets.
// ---------------------------------------------------------------------------
class AssetParamManager {
public:
    u8 pad0000[0x2738];
    u32 field2738;            // +0x2738
};

// 0x00EAEE5C - the parameter-table singleton.
extern u32 g_assetParamManager;  // 0x00EAEE5C

// 0x0047B310 - appends a 4-byte value through the vector end pointer held
// in EDI (symbol map: race_state_player_list_insert).
void race_state_player_list_insert(u32 *value);

// 0x0069FCE0 - see above.
void AssetParamTableUpdate();



// ---------------------------------------------------------------------------
// 0x007BD440 - render-parameter menu asset loader (symbol map
// asset_bin_007BD440). Guarded by the flag at [0x00EAD0B0].
//
// It builds "RenderParam/renderParam_Menu_" + <name> + "Conquest" + ".bin"
// through the file-open helper 0x00806010 and sprintf_s ([0x009434C4]),
// then loads the result into a record container with 0x004601E0.
// ---------------------------------------------------------------------------
extern u32 g_renderParamMenuFlag;  // 0x00EAD0B0

// 0x00806010 - opens a file from the base path in EDI into the object in ECX
// and returns a std::string-like object (capacity at +0x14, data at +0x00).
void file_open_with_base_path(void *self, void *basePath);

// 0x007BD440 - see above.
void RenderParamMenuLoad();



// ---------------------------------------------------------------------------
// 0x008507F0 - opens a guest file through vtable slot 1 (this in ESI, two
// stack arguments, ret 8).
//
// It builds the mode string "wb" ([0x009B0D94]), probes it for 'r'/'w'/'a'/'b'
// with StringFindChar (0x0047BCE0) to derive a flag mask, and - when bit 1 of
// the mask is set - calls slot 1 of the object's vtable with
// (arg1, arg2, mask, 0), marking +0xF1 before the call and +0xF2 when the call
// returned 0. Returns the low byte of the slot result.
// ---------------------------------------------------------------------------
class FileObject {
public:
    u8 pad00[0xF1];
    u8 fieldF1;               // +0xF1
    u8 fieldF2;               // +0xF2
};

class FileObjectVtable {
public:
    void *slot0;              // +0x00
    u8 (*slot1)(FileObject *self, u32 a, u32 b, u32 flags, u32 zero); // +0x04
};

// 0x008507F0 - see above.
u8 FileOpenKind(FileObject *self, u32 arg1, u32 arg2);   // this in ESI



// ---------------------------------------------------------------------------
// 0x00625760 - bulk constructor of an array of 0x19C-byte cart-behaviour
// records from 0x90-byte source records (symbol map
// cart_behavior_param_helper_00625760).
//
// count at [ebp+8] (ret 4); the destination cursor arrives in ECX (already
// advanced by 0x50 in the guest) and the source cursor in EDX (advanced by 4).
// The body duplicates most source fields into adjacent destination words,
// multiplies two of them by the double at [0x00A177E0], zeroes one and copies
// one dword. There is no single `this`, so no @this is claimed.
// ---------------------------------------------------------------------------
// 0x0087D630 - initialises one destination record (record pointer in EAX).
void Sub87D630(void *record);

void CartBehaviorParamCopy(void *dst, const void *src, s32 count);



// ---------------------------------------------------------------------------
// 0x007985F0 - gets one of the seven texture slots of the course-background
// pac set (symbol map asset_course_bg_p00_g00_ca00_pac_007985F0).
//
// The owner object (this in ECX) holds a current entry index at +0x304 and an
// in-progress byte at +0x308. Entry #index is 0x180 bytes at owner+4; within
// it seven {pointer, owner} pairs start at +0x128. For the requested slot,
// when the pair is empty and no load is in progress, the matching
// "common_tex/tex/course_bg_p00_g00_caNN.pac" name is flashed into a
// GuestString, a 0x44-byte FileResource is built and the 8-byte block is
// registered. The pair is then copied to the out handle ([ebp+8]) and its
// owner refcount incremented. Returns the out handle.
//
// ECX is reused for the out handle at the end, so +0x04 is documented here
// even though it belongs to the handle, not the owner.
// ---------------------------------------------------------------------------
class AssetOwner {
public:
    u32 field04;              // +0x04  (out handle: first word, ECX reuse)
    u8 pad08[0x2FC];
    u32 field304;             // +0x304 current entry index
    u8 field308;              // +0x308 load-in-progress flag
};

// One {resource, owner} pair.
class AssetSlotPair {
public:
    u32 field00;              // +0x00
    u32 field04;              // +0x04  refcounted owner
};

// 0x00606B90 - FileResource vtable init (block, text).
void FileResource__vtable_init_00606B90(void *block, const char *text);

// 0x007985F0 - see above.
u32 *CourseBgPacGet(AssetOwner *owner, u32 *out, u32 slot);   // ret 8



// ---------------------------------------------------------------------------
// 0x0068BAC0 - selector dispatch of the 0x74-entry object (symbol map
// asset_koura_crash_bin_0068BAC0).
//
// Incoming: selector in EAX, object in ESI, two stack arguments (ret 8).
// Selector 0 returns immediately. When +0x24 is clear the object is primed
// (+0x14 = selector, +0x20 = arg1, +0x18 = 9, +0x24 = 1). A 0x75-entry byte
// table at 0x0068BC6C (read from the PE) maps +0x00 to one of 11 targets of
// the dword table at 0x0068BC40: ten cases set a vtable pair at +0x34/+0x40,
// the eleventh is the shared tail. Every real case then stores +0x44 = 1 and
// +0x38 = 9. With arg2 == 0 the object's two nodes (+0x08 and +0x28) are run
// through 0x0068BDB0 / 0x0068BE70.
// ---------------------------------------------------------------------------
class KunaiObject {
public:
    u32 field00;              // +0x00 selector (bare [esi], no displacement)
    u8 pad04[0x20];
    u32 field24;              // +0x24 primed flag
    u8 pad28[0x0C];
    u32 field34;              // +0x34 vtable A
    u32 field38;              // +0x38
    u8 pad3C[4];
    u32 field40;              // +0x40 vtable B
    u32 field44;              // +0x44
};

// The node view at object+8 (EDI): +0x0C/+0x10/+0x18/+0x1C relative to it.
class KunaiNode {
public:
    u8 pad00[0x0C];
    u32 field0C;              // +0x0C
    u32 field10;              // +0x10
    u8 pad14[4];
    u32 field18;              // +0x18
    u32 field1C;              // +0x1C
};

// 0x0068BDB0 - one stack argument, receiver in EDI.
void Sub68BDB0(void *receiver, u32 arg);
// 0x0068BE70 - one stack argument, receiver in ECX.
void Sub68BE70(void *receiver, void *arg);

// 0x0068BAC0 - see above.
void KunaiSelectorDispatch(KunaiObject *self, u32 selector, u32 skip);  // ret 8



// ---------------------------------------------------------------------------
// 0x0077AF70 - kart-parameter loader (symbol map asset_clonelvupparam_bin).
//
// Reads three assets (0x009A4394, 0x009A4314, 0x009A43B8) into one
// ItemCategoryRecord and fills the object (this in EDI):
//   +0x19C..      up to 0x3C dwords copied until the source holds 0xFFFFFFFF
//                 (that value is copied too), then +0x2B4 = the next dword;
//   +0x28C..+0x298 a 4-dword slice of the second asset at
//                 [0xEB8FA4]*0x60 + [0xEB8FA8]*4 dwords;
//   +0x29C        [0x9434D0]() % (hi - lo + 1) + lo from the third asset's
//                 entry [0xEAEE5C]+0xD4.
// ---------------------------------------------------------------------------
class KartParamObject {
public:
    u8 pad000[0x28C];
    u32 field28C;             // +0x28C
    u32 field290;             // +0x290
    u32 field294;             // +0x294
    u32 field298;             // +0x298
    u32 field29C;             // +0x29C
    u8 pad2A0[0x14];
    u32 field2B4;             // +0x2B4
};

// 0x0077AF70 - see above.
void KartParamLoad(KartParamObject *self);



// ---------------------------------------------------------------------------
// 0x00797AE0 - the two-slot variant of 0x007985F0 (symbol map
// asset_class_01_pac_00797AE0): owner at [ebp+8], out handle at [ebp+0xC],
// slot (0 or 1) at [ebp+0x10], ret 0xC.
//
// Entry #owner+0x304 is 0x180 bytes at owner+4; its two {resource, owner}
// pairs are at +0x50/+0x54 and +0x58/+0x5C. When the requested pair is empty
// and no load is in progress, the matching name ("common_tex/tex/...class_01"
// family: 0x009F6704 for slot 0, 0x009FA318 for slot 1) is flashed, a
// 0x44-byte FileResource is built and the 8-byte block is registered; then
// the pair is copied to the out handle and its owner refcount incremented.
// ---------------------------------------------------------------------------
u32 *CourseBgPacGetSlot2(AssetOwner *owner, u32 *out, u32 slot);   // ret 0xC



// ---------------------------------------------------------------------------
// 0x00626E80 - driver-scale parameter loader (symbol map
// asset_driverscale_bin_00626E80).
//
// Opens "ModelParam/driverScale.bin" ([0x009BC980]) through 0x00806010,
// formats the opened name with "%s" ([0x009B0F98]), looks the record up with
// clLineManager::FindRecord on [0x00EC29D0], and copies its first 0x50 bytes
// into the float matrix at [0x00A91870]: when the record is shorter than 0x50
// bytes the matrix is first filled with 1.0f and the record bytes overwrite
// the prefix; otherwise the 0x14 dwords are copied verbatim.
// ---------------------------------------------------------------------------
extern float g_scaleMatrix[0x14];   // 0x00A91870

// 0x00626E80 - see above.
void DriverScaleLoad();

// ---------------------------------------------------------------------------
// 0x007AC880 - rental-kart parameter loader (symbol map
// asset_rentalkart_bin_007AC880).
//
// Loads "MenuParam/data/RentalKart.bin" ([0x009A4C30]) with 0x00433F80 into
// a local record, clears the 8-byte-element vector at ESI (this) and appends
// every source entry whose key (signed +0x06) differs from [0x00A785F8]
// (=-1), growing the vector through 0x00779F70 when end == capacity. The
// in-range branch duplicates an existing element before overwriting it; it is
// kept as the guest has it. The local record is released with 0x008494D0.
// ---------------------------------------------------------------------------
class RentalKartVector {
public:
    u32 field00;              // +0x00 begin (bare [esi])
    u32 field04;              // +0x04 end
    u32 field08;              // +0x08 capacity
};

// 0x00779F70 - vector grow helper (vector in ECX).
void Sub779F70(void *vector);

// 0x007AC880 - see above.
void RentalKartLoad(RentalKartVector *self);   // this in ECX -> ESI

} // namespace mkdx
