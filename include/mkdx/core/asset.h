// ---------------------------------------------------------------------------
// asset.h - boot-asset record views and the helpers of the `asset` group.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Offsets are guest byte offsets, kept in comments as `// +0xNN`.
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
#include "mkdx/core/HandleBase.h"   // shared GuestString view
namespace mkdx {
// 0x005ED030 - PSH shader bind (asset group; body deferred).
class PshSetupOwner;
// The boot asset record: one flat blob the boot-limit loader fills from the
// cnt_* / dst_inf_* files. Each region below is written by exactly one loader
// (see the @lift sites in asset.cpp); the region sizes come from the load
// calls, not from the type corpus.
class AssetBootRecord {
public:
    u8 pad000[0x2B0];
    u32 cntDstInfM[0xAC];        // +0x2B0  cnt_dst_inf_m.bin
    u32 cntDstInfC[0xAC];        // +0x560  cnt_dst_inf_c.bin
    u32 cntDstInfO[0xAC];        // +0x810  cnt_dst_inf_o.bin
    u32 cntVerCl;               // +0xAC0  cnt_ver_cl.bin
    u32 cntVerSv;               // +0xAC8  cnt_ver_sv.bin
};
// The context the asset registration callbacks receive in EAX. Only its first
// member is ever touched; it points at the boot asset record (LIKELY - the
// single access is `mov ecx, [eax]`).
class AssetBootContext {
public:
    AssetBootRecord *record;    // +0x00
};
// 0x0071DDF0 (group update): loads one asset table from
// "F:/system/<file>" into the boot record through the file-system singleton
// at [0x00EC29F8]. `id` selects the table slot inside that loader.
void AssetBootLimitLoad(const char *file, const char *basePath,
                        void *dest, u32 size, u32 id);
// Host of the 0x00403390 dispatch: +0x58 is an object whose +0x14 slot is
// called with ECX = &field58, EDX = the [ebp+8] argument and two stack
// arguments.
class AssetSlot58Host {
public:
    void CallSlot(void *edxArg, void *stackArg);  // 0x00403390 (this in ECX)
    u8 pad00[0x58];
    void *field58;              // +0x58
};
// Shape record reached from MassParticleSetup::shape (only +0x80 is read by
// the setup dispatch; the rest is not touched by this group).
class MassParticleShape {
public:
    u8 pad00[0x80];
    u32 field80;                // +0x80  shape selector for 0x005EC570
};
// MassParticle shader-setup object (the 0x005EC5xx family, this in ECX).
// Field roles are LIKELY: the routines only read them.
class MassParticleSetup {
public:
    void SetupByShape(void *shaderSet, void *arg8);      // 0x005EC570
    void SetupSphere(void *shaderSet, void *arg8);       // 0x005EC810
    void SetupCylinder(void *shaderSet, void *arg8);     // 0x005EC880
    void SetupCube(void *shaderSet, void *arg8);         // 0x005EC8F0
    void SetupVelocity(void *shaderSet, void *arg8);     // 0x005ECFE0

    u8 pad00[0x28];
    MassParticleShape *shape;   // +0x28
    void *field30;              // +0x30
    u8 pad34[0x28];
    void *field5C;              // +0x5C
    void *field60;              // +0x60
    void *field64;              // +0x64
    void *field68;              // +0x68
    u8 pad6C[0x100];
    u8 field16C[4];             // +0x16C
};
// 0x0047BCE0 - STL string find helper (see tools/externals.tsv:
// StringFindChar; string in ECX, needle in EDX).
s32 StringFindChar(GuestString *self, u32 pos, const char *needle,
                   u32 count, u32 eaxArg);
// 0x0047B0C0 - needle search wrapper (string in ECX inherited from the
// caller, needle in EDX, two stack arguments).
s32 FindNeedle(const char *needle, u32 arg8, u32 argC);
// Destination record of 0x005EE330: eight dwords filled from two source
// arrays. Roles are LIKELY (the function only copies).
class AssetStreamDest {
public:
    u8 pad000[0x10C];
    u32 field10C;              // +0x10C
    u32 field110;              // +0x110
    u32 field114;              // +0x114
    u32 field118;              // +0x118
    u32 field11C;              // +0x11C
    u32 field120;              // +0x120
    u32 field124;              // +0x124
    u32 field128;              // +0x128
};
// Asset-state singleton chain read by 0x00772070 ([0x00EC2A18] -> [+0x00]
// -> [+0x394]).
class AssetStateInner {
public:
    u8 pad000[0x394];
    u8 field394;               // +0x394
};
class AssetState {
public:
    AssetStateInner *inner;    // +0x00
};
extern void *g_assetState;     // 0x00EC2A18
// One 0x70-byte record of the slot table scanned by 0x00744BA0.
class AssetSlotRecord {
public:
    void *field00;             // +0x00
    u8 pad04[0x18];
    void *field1C;             // +0x1C
    u8 pad20[0x18];
    void *field38;             // +0x38
    u8 pad3C[0x18];
    void *field54;             // +0x54
};
// Slot table host of 0x00744BA0: 16 records of 0x70 bytes start at +0x80.
class AssetSlotTable {
public:
    s32 FindFreeSlot();        // 0x00744BA0 (this in ECX)
};
// Object created by 0x007C1880 (0x64 bytes): the +0x2C sub-block is zeroed
// with a 0x30-byte memset after the scalar fields are initialised.
class AssetGpIncentiveReward {
public:
    u32 field00;               // +0x00
    u32 field04;               // +0x04
    u32 field08;               // +0x08
    u8 field10;                // +0x10
    u8 pad11[3];
    u32 field14;               // +0x14
    u32 field18;               // +0x18
    u32 field1C;               // +0x1C
    u32 field20;               // +0x20
    u32 field28;               // +0x28
    u8 sub2C[0x30];            // +0x2C
    u32 field5C;               // +0x5C
    u32 field60;               // +0x60
};
// Event record reached from 0x0071F4C0 through ESI: first member points at
// the data block whose +0x50/+0x54 qword receives the reset time.
class AssetEventData {
public:
    u32 field50;               // +0x50
    u32 field54;               // +0x54
};
class AssetEventRecord {
public:
    AssetEventData *data;      // +0x00
};
// 0x0071F4C0 - refreshes the event reset time and reloads its asset. The
// time source is the CRT (_time64/_localtime64/_mktime64 through the IAT).
void RefreshEventResetTime(AssetEventRecord *record);
// 0x0071F2A0 - clock-normalising CRT helper; returns the low byte of EAX.
bool CrtTimeHelper();
// 0x0071F380 - record-ranking parser (logs and throws on a bad field).
void RecordRankingParse();
// 0x00830E90 - log_printf_va: printf-style logger (cdecl, va_list).
void LogPrintfVa(const char *format, ...);
// 0x00433F80 - asset_bin_load_string: appends the base path, opens the asset
// and returns the std::string contents (thiscall, second arg in EDX).
void AssetBinLoadString(void *self, void *edxArg);
// One 0x10-byte record of the MassParticle weight table.
class MassParticleWeightRecord {
public:
    float weight;              // +0x00
    u8 pad04[0xC];
};
// MassParticle kernel object of 0x005EE780: six weight records at +0x218,
// the live count at +0x278 and four scalars after it.
class MassParticleKernel {
public:
    void SetWeights(float f0C, float f10, float sigma, s32 count); // 0x005EE780
    u8 pad000[0x218];
    MassParticleWeightRecord weightTable[6];  // +0x218
    u32 weightCount;           // +0x278
    float field27C;            // +0x27C
    float field280;            // +0x280
    float field284;            // +0x284
    float field288;            // +0x288
};
// 0x008AAB40 - Gaussian position weights normalised to 1; already
// reconstructed in asset_positiontexcoord0_psh.cpp of this batch.
void BuildPositionWeights(float spread, float *out, int count);
// Loader object of 0x00850AA0: the +0xE8 dword holds descriptor bits, the
// +0xF0 byte is the ready flag.
class AssetLoaderObject {
public:
    u32 GetStreamBase();       // 0x00850AA0 (the object arrives in EAX)
    u8 pad000[0xE8];
    u32 flagsE8;               // +0xE8
    u8 padEC[4];
    u8 readyF0;                // +0xF0
};
// 0x004B68E0 - stream buffer init (repo symbol map: streambuf_init).
u32 *StreamBufInit(void *self, void *out);
// 0x00852770 - shared resource init (repo symbol map: clFileSaveSystem helper).
u32 *SharedResourceInit(void *self, void *out);
// Two-dword lookup key used by 0x008A84A0.
class AssetKey {
public:
    u32 lo;                    // +0x00
    u32 hi;                    // +0x04
};
// Key cache of 0x008A84A0: the two cached dwords sit at +0x1F4/+0x1F8.
class AssetKeyCache {
public:
    void CheckAndNotify(const AssetKey *key);  // 0x008A84A0 (cache in EDI)
    u8 pad000[0x1F4];
    u32 cachedLo;              // +0x1F4
    u32 cachedHi;              // +0x1F8
};
class AssetManagerVtable {
public:
    u8 pad00[0x68];
    void *slot68;              // +0x68
};
class AssetManager {
public:
    AssetManagerVtable *vtable; // +0x00
};
extern AssetManager *g_assetManager;   // 0x00EC337C
// 0x008A7630 - FrameBuffer helper (repo symbol map).
void *FrameBufferHelper8A7630(void *self);
// Refcounted handle stored in one pac slot: the object and its refcount
// block.
class PacHandleRef {
public:
    void *object;              // +0x00
    u32 *ref;                  // +0x04
};
// Owner of the 0x180-byte pac slot array: slot index at +0x304, an
// "already set up" byte at +0x308.
class PacAssetOwner {
public:
    u8 pad000[0x304];
    u32 field304;              // +0x304
    u8 field308;               // +0x308
};
// 0x00402890 - UI asset loader (repo symbol map: msg_flash_data): builds the
// named asset string into `out`.
void MsgFlashData(const char *name, GuestString *out);
// 0x00404710 - std::string destructor (repo symbol map: std_string_dtor).
void StdStringDtor(GuestString *string);
// 0x00606B90 - FileResource vtable init (stdcall, 2 args).
void FileResourceVtableInit(void *object, const char *name);
// 0x00886910 - new 8-byte refcount block.
void *New8ByteBlock();
// Owner object of 0x00684B20 (normal-kart asset): selector fields and two
// index tables.
class NormalKartOwner {
public:
    u8 pad000[0x21C];
    u8 field21C;               // +0x21C
    u8 pad21D[3];
    u32 field224;              // +0x224
    u32 field228;              // +0x228
    u32 field22C;              // +0x22C
    u8 pad230[0x28];
    u32 field258[4];           // +0x258
    u8 pad268[0x62C];
    u32 field894[4];           // +0x894
    u32 field8A4;              // +0x8A4
};
// 0x008479D0 / 0x0068AA00 - clSkinMeshTest create helpers (repo symbol map).
void *ClSkinMeshTestCreate(void *object, void *name);
void ClSkinMeshTestCreateEx(void *object);
// Shader global touched by the MassParticle setup routines.
extern void *g_massParticle;   // 0x00EC2B60
// 0x008A9050 (repo symbol map: Shader vtable init) - thiscall shader
// initialiser; the setup routines pass the shader-set object in ECX and a
// global slice in EDX.
void *ShaderVtableInit(void *self, void *edxArg, void *a1, void *a2,
                      u32 a3, u32 a4);
// 0x005EC960 (repo symbol map: psh_vertex_stream_setup) - fills the PSH
// vertex stream for a shader-set record.
void PshVertexStreamSetup(void *shaderSet, void *arg8, void *saved30,
                          void *owner, void *saved5C, u32 one);
// 0x005EC5F0 - velocity setup (asset group; body deferred, x87 hash math).
void AssetSetupVelocityPsh(void *arg8);
// 0x005ECDA0 - velocity shader bind (asset group; body deferred).
void AssetSetupVelocityShader(void *psh, void *vsh, void *field5C, void *arg8);
// 0x005ED030 - PSH shader bind (asset group; body deferred).
void AssetPsh(void *field64, void *field16C, u32 one, void *arg8,
              void *shaderSet);
// Ranking container scanned by 0x0074C980: the end pointer sits at +0x04.
class AssetRankingNode {
public:
    u8 pad00[0x0C];
    u32 n0;                    // +0x0C
    u32 n1;                    // +0x10
    u32 n2;                    // +0x14
    u32 n3;                    // +0x18
    u32 n4;                    // +0x1C
};
class AssetRankingKey {
public:
    u32 k0;                    // +0x00
    u32 k1;                    // +0x04
    u32 k2;                    // +0x08
    u32 k3;                    // +0x0C
    u32 k4;                    // +0x10
};
class AssetRecordRanking {
public:
    AssetRankingNode **Find(const AssetRankingKey *key, AssetRankingNode **out); // 0x0074C980
    u8 pad00[4];
    AssetRankingNode *end;     // +0x04
};
// 0x0074DBF0 - clDrawKartObj member (repo symbol map): returns the first node.
void *ClDrawKartObjMember(void *self);
// Item-pro-category table filled by 0x006CB3C0 from the record opened at
// 0x009A046C.
extern u32 g_itemProCategory[];  // 0x00A8EDB8
// Record filled by 0x00433E10 (asset map lookup/open).
class ItemCategoryRecord {
public:
    u32 field00;               // +0x00
    u32 field04;               // +0x04
    u32 field08;               // +0x08
    u8 pad0C[4];
    u32 field10;               // +0x10
    u32 field14;               // +0x14
    u32 field18;               // +0x18
    u32 field1C;               // +0x1C
    u32 field20;               // +0x20
    u8 pad24[4];
    u32 field28;               // +0x28
    u32 field2C;               // +0x2C
    u32 field30;               // +0x30
    u32 field34;               // +0x34
    u32 field38;               // +0x38
    u32 field3C;               // +0x3C
    u32 field40;               // +0x40
    void *field44;             // +0x44
    u32 field48;               // +0x48
    u8 pad4C[0x14];
};
// 0x008494D0 - worker-thread teardown (also declared by shared_file_resource.h).
void WorkerThreadTeardown(void *object);
// 0x00433E10 (group resource) - looks the asset up and fills the record.
void AssetMapLookupOrOpen(void *self, ItemCategoryRecord *record); // named; body pending
void AssetPsh(void *arg8, u8 *state, void *arg10, void *arg14, u8 arg18,
              PshSetupOwner *self, u32 edxArg, u32 ecxArg);
}
