#pragma once
// chunk4c_network - shared declarations for the third continuation of
// B17-net chunk 4 (cont-network4-d3). Field comments carry the guest offset
// (`// +0xNN` or `// ebp-0xNN`) because the self-check links names to offsets
// through them.
#include <stdint.h>
#include <wchar.h>
namespace mkdx {
    namespace net {
// --- import pointers (IAT slots) ------------------------------------------
// Names come from docs/validation/C12/imports.tsv; the slot address is the
// guest global that the lift reads.
extern uint32_t (*g_waitForSingleObject)(void *handle, uint32_t ms); // 0x009431C0 KERNEL32!WaitForSingleObject
extern uint32_t (*g_releaseMutex)(void *mutex);                 // 0x00943180 KERNEL32!ReleaseMutex
extern uint32_t (*g_setEvent)(void *event);                     // 0x00943140 KERNEL32!SetEvent
extern void (*g_free)(void *p);                                 // 0x00943480 MSVCR100!free
// --- guest data ------------------------------------------------------------
extern int32_t g_liveBlockCount;        // 0x00EAF02C live guest block counter
extern uint32_t g_syncObject;           // 0x00EC3750 network sync object
extern uint32_t g_netObject;            // 0x00EC373C network object
extern uint32_t g_slotOwnerIndex;       // 0x00A7AF18 slot index owned by the current lock
extern uint32_t g_entryLimit;          // 0x00948664 cap for NetworkBuildRecord::entryCount_69
extern uint32_t g_tableLimit;          // 0x00948674 cap for NetworkBuildRecord::tableCount_72
extern uint32_t g_wordLimit;           // 0x00948678 cap for NetworkBuildRecord::wordCount_73
extern uint32_t g_recordTableA;        // 0x00EC28A8 per-record table, stride 8
extern uint32_t g_wordTableB;          // 0x00EC28B0 word table
extern uint16_t g_destinationWords[];  // 0x00EC699A words copied out by 0x008ABF40
extern int32_t g_recordCount;          // 0x00EC248C record counter bound of 0x008ABF40
extern uint32_t g_eventHandle;         // 0x00EC2494 event set at the end of 0x008ABF40
extern uint32_t g_mutexHandle;         // 0x00EC249C mutex released at the end of 0x008ABF40
// --- call targets outside this slice ---------------------------------------
extern void net_frame_size_check(uint32_t net, uint32_t index, uint32_t *out); // 0x006F8210
extern void network__member_008ABA00(); // 0x008ABA00 shared-frame continuation
extern void __writefsdword(uint32_t offset, uint32_t value); // fs:[offset] write
// ===========================================================================
// 00715B64 - continuation (shared tail) of clNBGPSyncFlags::vtable_init
// ===========================================================================
// Object updated by 0x00715B64 (EDI). Only the offsets that the lift
// measures directly are listed.
struct clNBGPSyncFlags {
    uint8_t pad_00[0x33E];   // +0x00
    uint8_t enabled_33E;    // +0x33E cached "ready" byte written back by the tail
    uint16_t pad_33F;       // +0x33F
    uint32_t flags_340;     // +0x340 bit 0 = "lock taken"; cleared on entry
    uint8_t pad_344[0x10];   // +0x344
    uint8_t slots_354[4];   // +0x354 per-slot presence bytes (indexed only)
};
// Context passed in ECX: [ECX+4] points at an object whose +0x10 is a mutex.
struct SyncContext {
    int32_t field_00;     // +0x00
    int32_t field_04;     // +0x04 owner object
};
// Caller frame consumed by the shared tail. The struct starts at EBP-0x20 so
// every member has a positive offset; the comment keeps the EBP-relative
// address used by the lift.
struct SyncTailFrame {
    uint32_t result_00;    // +0x00 ebp-0x20 scratch passed to 0x6F8210
    uint32_t tableArg_04;  // +0x04 ebp-0x1C
    uint32_t checkArg_08;  // +0x08 ebp-0x18
    uint32_t slotValue_0C; // +0x0C ebp-0x14
    uint16_t pad_10;       // +0x10 ebp-0x10
    uint8_t waitFlag_12;   // +0x12 ebp-0x0E set to 1 on entry
    uint8_t sendFlag_13;   // +0x13 ebp-0x0D cleared when a slot is busy
    uint32_t sehLink_14;   // +0x14 ebp-0x0C saved SEH chain
    uint32_t pad_18;       // +0x18 ebp-0x08
    uint32_t savedEax_1C;  // +0x1C ebp-0x04
};
// ===========================================================================
// 008ABF40 - continuation (loop body) of the network slot-table builder
// ===========================================================================
// One 0x638-byte network record walked by EDI in 0x008ABF40.
struct NetworkBuildRecord {
    uint8_t pad_00[0x69];    // +0x00
    uint8_t entryCount_69; // +0x69 number of 16-byte entries at the table
    uint8_t pad_6A[8];      // +0x6A
    uint8_t tableCount_72; // +0x72 first word table length
    uint8_t wordCount_73;  // +0x73 second word table length
    uint8_t pad_74[0x1FC];   // +0x74
    int32_t field_270;    // +0x270 bit mask words built from tableCount_72
    int32_t field_274;    // +0x274
    int32_t field_278;    // +0x278
    int32_t field_27C;    // +0x27C
    int32_t field_280;    // +0x280
    int32_t field_284;    // +0x284
    int32_t field_288;    // +0x288
    uint16_t field_28C;    // +0x28C
    int32_t field_28E;    // +0x28E second mask block
    int32_t field_292;    // +0x292
    int32_t field_296;    // +0x296
    int32_t field_29A;    // +0x29A
};
// Caller frame of the shared loop. The struct starts at EBP-0x24.
struct BuildLoopFrame {
    uint32_t scratch_00;    // +0x00 ebp-0x24 temporary count
    uint32_t recordIndex_04; // +0x04 ebp-0x20 record counter, compared with 0xEC248C
    uint8_t pad_08[4];      // +0x08 ebp-0x1C
    uint32_t base_0C;       // +0x0C ebp-0x18 table base accumulator
    uint32_t delta_10;      // +0x10 ebp-0x14 accumulator += 0x176 per record
    uint32_t delta2_14;     // +0x14 ebp-0x10 accumulator += 0xC7 per record
    uint32_t pad_18;       // +0x18 ebp-0x0C
    uint32_t base3_1C;      // +0x1C ebp-0x08 third table base accumulator
    uint32_t base2_20;      // +0x20 ebp-0x04 second table base accumulator
};
// ===========================================================================
// 00862270 - recursive node evaluator (x87 arithmetic)
// ===========================================================================
// Container node walked by 0x00862270 (EBX).
struct NetNodeList {
    uint8_t pad_00[0x4C]; // +0x00
    int32_t field_4C;   // +0x4C descriptor pointer
    uint8_t pad_50[8];   // +0x50
    int32_t count_58;   // +0x58 number of 0x2F0-byte children
    uint32_t array_5C;  // +0x5C child array
    int32_t field_60;  // +0x60 non-zero gate
    uint8_t pad_64[0x118]; // +0x64
    uint8_t flag_17C;   // +0x17C non-zero gate
    uint8_t flag_17D;   // +0x17D sticky result flag
};
struct NetNodeDesc {
    uint8_t pad_00[0x34]; // +0x00
    float limit_34;     // +0x34 compared with 0
};
// Owner passed as [ebp+8]; ECX is reloaded from it before +0xEE8 is read.
struct NetEvalOwner {
    uint8_t pad_00[0xEE8]; // +0x00
    uint32_t eval_EE8;  // +0xEE8 descriptor pointer
};
// Descriptor reached through +0xEE8.
struct NetEvalDesc {
    uint32_t field_00; // +0x00
    uint32_t field_04; // +0x04
    uint32_t field_08; // +0x08
    uint8_t pad_0C[0xA8]; // +0x0C
    float scale_B4;     // +0xB4
    uint8_t pad_B8[0xDC]; // +0xB8
    uint8_t flag_194;   // +0x194
};
// `this` of 0x00862270 (ECX); only +0xD0 is read on it.
struct NetworkJudge {
    uint8_t pad_00[0xD0]; // +0x00
    int32_t field_D0;  // +0xD0 bit 0x400 short-circuits
};
// Global object reached at 0x00EC29C0 (its +8 is an integer count).
struct NetEvalGlobal {
    uint32_t pad_00[2]; // +0x00
    int32_t field_08;   // +0x08
};
extern NetEvalGlobal *g_evalGlobal;    // 0x00EC29C0
extern float g_evalThreshold;          // 0x0098BE38
extern uint32_t math_subsystem_0040FA00(uint32_t *out); // 0x0040FA00
extern void sub_3_component_vector_subtract_00410140(
    uint32_t *a, uint32_t *b, uint32_t c); // 0x00410140
extern uint32_t fpu_leaf_008323A0(uint32_t desc, uint8_t *out, float value); // 0x008323A0
extern uint32_t alias_of_vec3_transform_perspective_0085DC10(
    uint32_t obj, uint32_t list);      // 0x0085DC10
extern float clSkinMeshTest__update_cached_length_0085DC60(uint32_t obj); // 0x0085DC60
extern bool network__member_00862270(NetworkJudge *self, NetEvalOwner *owner,
                                     NetNodeList *list, int mode); // 0x00862270
// ===========================================================================
// 008B0AD0 - device query filling a card word table
// ===========================================================================
// Input descriptor read at +0x0E/+0x0F/+0x10 by 0x008B0AD0.
struct CardQueryFlags {
    uint8_t pad_00[0x0E];  // +0x00
    uint8_t flag_0E;      // +0x0E selects the query into out+0x28 when set
    uint8_t flag_0F;      // +0x0F selects the query into out+0x228 when set
    uint8_t flag_10;      // +0x10 selects the query into out+0x428 when set
};
// Output record written by 0x008B0AD0 through the EAX argument.
struct CardQueryOut {
    uint8_t pad_00[0x24];  // +0x00
    uint16_t count_24;    // +0x24 number of word entries
    uint16_t key_26;      // +0x26 word at the selected index
    uint8_t data_28[0x200]; // +0x28 first payload
    uint8_t data_228[0x200]; // +0x228 second payload
    uint8_t data_428[0x200]; // +0x428 third payload
};
// Opaque device owner passed in ECX to 0x008B0AD0 (field layout outside this
// slice; only the address is used).
struct NetCardDevice {
    uint8_t pad_00[0x04];  // +0x00
};
extern uint32_t network__member_008B0870(NetCardDevice *self, uint32_t device); // 0x008B0870
extern bool network__member_008B0990(uint32_t device, ...); // 0x008B0990 variadic push ABI
// ===========================================================================
// 008938B0 - net::playdata_json_build (SEH; stdcall, 2 arguments)
// ===========================================================================
// Associative container at [ebp+8]. +0x00 is the root/head, +0x04 is read once
// on the container and once on the root node (same offset, two objects), +0x08
// is a byte flag that selects the "already has nodes" path.
struct JsonObject {
    uint32_t root_00;     // +0x00 tree head/root
    int32_t field_04;    // +0x04 count on the container, link on the root node
    uint8_t nonEmpty_08;  // +0x08 non-zero when the tree already has a node
};
// One tree node; only the header words the lift touches are named.
struct JsonNode {
    int32_t field_00;    // +0x00
    int32_t field_04;    // +0x04 end-of-tree link compared at 0x89396A
    uint8_t pad_08[0x10];  // +0x08
    uint32_t value_18;    // +0x18 value slot returned to the caller
};
// Stack temporaries of 008938B0 (offsets are ebp-relative in the comments).
struct JsonPair {        // ebp-0x38
    uint32_t first_00;   // ebp-0x38
    uint32_t second_04;  // ebp-0x34
};
struct JsonSeed {        // ebp-0x30
    uint32_t masked_00;  // ebp-0x30 read before written in the original
    uint32_t zero_04;    // ebp-0x2C
};
struct JsonHint {        // ebp-0x28
    uint32_t node_00;    // ebp-0x28
    int32_t field_04;   // ebp-0x24
    uint32_t extra_08;   // ebp-0x20
};
extern uint32_t g_jsonAllocator;   // 0x00EC2460 allocator/owner passed to 0x00893120
extern uint32_t g_securityCookie;  // 0x00A57ABC /GS cookie (elided)
// Helpers of the container path (all call roles LIKELY, see SELFCHECK).
extern uint32_t operator_new(uint32_t size);              // 0x00830CA0
extern uint32_t tree_node_construct_00893FD0(uint32_t node); // 0x00893FD0
extern uint32_t tree_insert_first_00893320(uint32_t *slot, uint32_t owner); // 0x00893320
extern uint32_t tree_temp_destroy_00893280(uint32_t *slot); // 0x00893280
extern uint32_t tree_helper_00894650(uint32_t node);      // 0x00894650
extern uint32_t tree_helper_00892F00(uint32_t key, uint32_t iter); // 0x00892F00
extern uint32_t tree_helper_00892EB0(uint32_t iter);      // 0x00892EB0
extern uint32_t tree_helper_00892E40(uint32_t pair, uint32_t hint); // 0x00892E40
extern uint32_t tree_helper_00893120(uint32_t iter, uint32_t allocator); // 0x00893120
extern uint32_t tree_helper_008949F0(uint32_t root, uint32_t out); // 0x008949F0
extern uint32_t tree_helper_00894B20(uint32_t node, uint32_t hint, uint32_t iter,
                                     uint32_t out);          // 0x00894B20
extern uint32_t tree_helper_00893A30(uint32_t iter);      // 0x00893A30
// ===========================================================================
// 008C9E60 - network record constructor/initialiser (this in ECX/ESI)
// ===========================================================================
// The record is a large struct of embedded vectors (each a capacity word at
// +N followed by a buffer pointer at +N+4). Only offsets the lift touches are
// listed; the SSE float fields are named too and are declared "indirect-only"
// in the self-check because the checker does not match movss.
struct NetworkRecord {
    uint8_t pad_0[0x4]; // +0x0
    float field_04; // +0x4
    float field_08; // +0x8
    float field_0C; // +0xC
    uint8_t pad_10[0x8]; // +0x10
    float field_18; // +0x18
    float field_1C; // +0x1C
    float field_20; // +0x20
    uint16_t field_24; // +0x24
    uint8_t pad_26[0x2]; // +0x26
    uint8_t field_28[0x10]; // +0x28
    int32_t field_38; // +0x38
    int32_t field_3C; // +0x3C
    uint8_t pad_40[0x14]; // +0x40
    int32_t field_54; // +0x54
    int32_t field_58; // +0x58
    uint8_t pad_5C[0x14]; // +0x5C
    int32_t field_70; // +0x70
    int32_t field_74; // +0x74
    uint8_t pad_78[0x14]; // +0x78
    int32_t field_8C; // +0x8C
    int32_t field_90; // +0x90
    uint8_t pad_94[0x14]; // +0x94
    int32_t field_A8; // +0xA8
    int32_t field_AC; // +0xAC
    uint8_t pad_B0[0x14]; // +0xB0
    int32_t field_C4; // +0xC4
    int32_t field_C8; // +0xC8
    uint8_t pad_CC[0x14]; // +0xCC
    int32_t field_E0; // +0xE0
    int32_t field_E4; // +0xE4
    uint8_t pad_E8[0x14]; // +0xE8
    int32_t field_FC; // +0xFC
    int32_t field_100; // +0x100
    uint8_t pad_104[0x4]; // +0x104
    uint8_t field_108[0x10]; // +0x108
    int32_t field_118; // +0x118
    int32_t field_11C; // +0x11C
    uint8_t pad_120[0x14]; // +0x120
    int32_t field_134; // +0x134
    int32_t field_138; // +0x138
    uint8_t pad_13C[0x14]; // +0x13C
    int32_t field_150; // +0x150
    int32_t field_154; // +0x154
    uint8_t pad_158[0x14]; // +0x158
    int32_t field_16C; // +0x16C
    int32_t field_170; // +0x170
    uint8_t pad_174[0x14]; // +0x174
    int32_t field_188; // +0x188
    int32_t field_18C; // +0x18C
    uint8_t pad_190[0x14]; // +0x190
    int32_t field_1A4; // +0x1A4
    int32_t field_1A8; // +0x1A8
    uint8_t pad_1AC[0x14]; // +0x1AC
    int32_t field_1C0; // +0x1C0
    int32_t field_1C4; // +0x1C4
    uint8_t pad_1C8[0x14]; // +0x1C8
    int32_t field_1DC; // +0x1DC
    int32_t field_1E0; // +0x1E0
    uint8_t pad_1E4[0x4]; // +0x1E4
    float field_1E8; // +0x1E8
    int32_t field_1EC; // +0x1EC
    int32_t field_1F0; // +0x1F0
    int32_t field_1F4; // +0x1F4
    float field_1F8; // +0x1F8
    int32_t field_1FC; // +0x1FC
    int32_t field_200; // +0x200
    int32_t field_204; // +0x204
    float field_208; // +0x208
    int32_t field_20C; // +0x20C
    int32_t field_210; // +0x210
    int32_t field_214; // +0x214
    float field_218; // +0x218
    int32_t field_21C; // +0x21C
    int32_t field_220; // +0x220
    int32_t field_224; // +0x224
    float field_228; // +0x228
    int32_t field_22C; // +0x22C
    int32_t field_230; // +0x230
    int32_t field_234; // +0x234
    float field_238; // +0x238
    int32_t field_23C; // +0x23C
    int32_t field_240; // +0x240
    int32_t field_244; // +0x244
    float field_248; // +0x248
    int32_t field_24C; // +0x24C
    int32_t field_250; // +0x250
    int32_t field_254; // +0x254
    float field_258; // +0x258
    int32_t field_25C; // +0x25C
    int32_t field_260; // +0x260
    int32_t field_264; // +0x264
    int32_t field_268; // +0x268
    int32_t field_26C; // +0x26C
    int32_t field_270; // +0x270
    int32_t field_274; // +0x274
    float field_278; // +0x278
    float field_27C; // +0x27C
    float field_280; // +0x280
    float field_284; // +0x284
    int32_t field_288; // +0x288
    uint8_t pad_28C[0x18E20]; // +0x28C
    int32_t field_190AC[0x2580]; // +0x190AC
};
extern uint8_t g_recordInitTemplate[]; // 0x008B27A0 8-byte element template
extern float g_floatConst_98BCBC;      // 0x0098BCBC stored in the eight float slots
extern float g_floatConst_A9F830;      // 0x00A9F830 scaled into field_0C
extern float g_floatConst_94677C;      // 0x0094677C scale of field_0C
extern float g_floatConst_A17AA8;      // 0x00A17AA8 field_04
extern float g_floatConst_99318C;      // 0x0099318C field_08
extern float g_floatConst_94679C;      // 0x0094679C field_1C
extern void call_range_stride_00401C40(uint32_t stride, uint32_t count,
                                       void *source, uint32_t dest); // 0x00401C40
extern void network__member_008C9D10(NetworkRecord *record); // 0x008C9D10
extern void *memset(void *dst, int value, uint32_t size);      // 0x008C6F7E
// ===========================================================================
// 0089AD90 - pointer fixup over one relocated record
// ===========================================================================
// Record walked by 0x0089AD90 (EBX). Every field holding -1 is reset to 0,
// otherwise a base delta is added. The deltas: EAX (register) for the fields
// marked delta1, [ebp+0xC] for the rest.
struct NetRelocObject {
    uint8_t pad_0[0x4]; // +0x0
    int32_t field_4; // +0x4
    uint8_t pad_8[0xC]; // +0x8
    int32_t field_14; // +0x14
    int32_t field_18; // +0x18
    uint8_t pad_1C[0x38]; // +0x1C
    int32_t field_54; // +0x54
    uint8_t pad_58[0x10]; // +0x58
    int32_t field_68; // +0x68
    uint8_t pad_6C[0x3C]; // +0x6C
    int32_t field_A8; // +0xA8
    uint8_t pad_AC[0x24]; // +0xAC
    int32_t field_D0; // +0xD0
    uint8_t pad_D4[0x48]; // +0xD4
    int32_t field_11C; // +0x11C
    uint8_t pad_120[0x24]; // +0x120
    int32_t field_144; // +0x144
    uint8_t pad_148[0x4C]; // +0x148
    int32_t field_194; // +0x194
    uint8_t pad_198[0x24]; // +0x198
    int32_t field_1BC; // +0x1BC
    uint8_t pad_1C0[0x4C]; // +0x1C0
    int32_t field_20C; // +0x20C
    uint8_t pad_210[0x14]; // +0x210
    int32_t field_224; // +0x224
    uint8_t pad_228[0x1C]; // +0x228
    int32_t field_244; // +0x244
    int32_t field_248; // +0x248
    uint8_t pad_24C[0x14]; // +0x24C
    int32_t field_260; // +0x260
    int32_t field_264; // +0x264
    uint8_t pad_268[0x4]; // +0x268
    int32_t field_26C; // +0x26C
    int32_t field_270; // +0x270
    uint8_t pad_274[0x10]; // +0x274
    int32_t field_284; // +0x284
    int32_t field_288; // +0x288
};
extern void helper_clSkinMeshTest_0089A690(int32_t *field); // 0x0089A690
extern uint32_t clSkinMeshTest__task_schedule(uint32_t a, int32_t delta1,
                                        int32_t delta2); // 0x0089C2C0
// ===========================================================================
// 008B17B0 - SetupAPI device interface enumeration
// ===========================================================================
struct GUID {
    uint32_t data1_00;   // +0x00
    uint16_t data2_04;   // +0x04
    uint16_t data3_06;   // +0x06
    uint8_t data4_08[8];  // +0x08
};
struct SpDeviceInterfaceData { // SP_DEVICE_INTERFACE_DATA, 0x1C bytes
    uint32_t size_00;    // +0x00 cbSize
    GUID classGuid_04;   // +0x04
    uint32_t flags_14;   // +0x14
    uint8_t rest_18[4];  // +0x18
};
struct DeviceEnumOutput {
    uint8_t bytes_00[0x628]; // +0x00
};
extern void (*g_iidFromString)(const wchar_t *s, GUID *guid); // 0x00943878 ole32!IIDFromString
extern void *(*g_setupDiGetClassDevs)(const GUID *guid, const wchar_t *enumerator, void *parent, uint32_t flags); // 0x0094356C SETUPAPI!SetupDiGetClassDevsW
extern int (*g_setupDiEnumDeviceInterfaces)(void *set, void *devInfo, const GUID *guid, uint32_t index, SpDeviceInterfaceData *data); // 0x0094355C SETUPAPI!SetupDiEnumDeviceInterfaces
extern int (*g_setupDiGetDeviceInterfaceDetail)(void *set, SpDeviceInterfaceData *data, void *detail, uint32_t detailSize, uint32_t *required, void *devInfo); // 0x00943554 SETUPAPI!SetupDiGetDeviceInterfaceDetailW
extern int (*g_setupDiDestroyDeviceInfoList)(void *set); // 0x00943564 SETUPAPI!SetupDiDestroyDeviceInfoList
extern void *(*g_createFile)(const wchar_t *name, uint32_t access, uint32_t share, void *sa, uint32_t creation, uint32_t flags, void *templateFile); // 0x00943084 KERNEL32!CreateFileW
extern int (*g_closeHandle)(void *handle);      // 0x009431A4 KERNEL32!CloseHandle
extern void *(*g_malloc)(uint32_t size);        // 0x00943374 MSVCR100!malloc
extern int (*g_sprintf)(char *buf, const char *format, ...); // 0x009434CC MSVCR100!sprintf
extern int32_t (*g_changeDisplaySettings)(void *mode, uint32_t flags); // 0x0094365C USER32!ChangeDisplaySettingsW
extern int (*g_messageBox)(void *hwnd, const char *text, const char *caption, uint32_t type); // 0x00943658 USER32!MessageBoxA
extern const wchar_t g_deviceClassGuidString[]; // 0x00A17268 interface class GUID text
extern const uint8_t g_errorBuffer[];           // 0x00EAB8A0 sprintf buffer of the error box
extern const uint8_t g_errorFormat[];           // 0x00A10178 error format string
extern const uint8_t g_errorCaption[];          // 0x00A10168 error box caption
extern uint32_t uses_crt_008B16B0(uint32_t device, uint32_t *record); // 0x008B16B0
extern uint32_t uses_crt_008B15C0(uint32_t device, uint32_t *record); // 0x008B15C0
extern uint32_t uses_cabinet_008B1400(uint32_t *a, uint32_t *b); // 0x008B1400
extern void d3d10_resource__helper_008B12A0(
    uint32_t *result, uint32_t z1, uint32_t z2, uint32_t b9a, uint32_t c10,
    DeviceEnumOutput *out, uint32_t *p670, uint32_t *p62C,
    uint32_t *record); // 0x008B12A0
// ===========================================================================
// 00882C20 - curve sampler (x87)
// ===========================================================================
struct NetCurveSampler {
    uint8_t pad_00[0x24]; // +0x00
    float field_24;     // +0x24 default scale
    float field_28;     // +0x28 scale for the high-index branch
};
struct NetSampleEntry {
    float pad_00;       // +0x00
    float lo_04;        // +0x04
    float pad_08;       // +0x08
    float hi_0C;        // +0x0C
};
extern float g_curveConstant_993134;  // 0x00993134
extern int32_t __ftol2(float value);  // 0x008F1A20 x87 truncation helper
    }
}
