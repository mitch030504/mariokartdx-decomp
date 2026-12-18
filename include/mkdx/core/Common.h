// ---------------------------------------------------------------------------
// Common.h - shared guest vocabulary for the clTaskBase slice (B09-core).
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Guest scalar vocabulary and the small set of guest globals / runtime helpers
// this slice's reconstructed bodies reference. Every global carries its VA so
// the self-check can resolve it (L3).
// ---------------------------------------------------------------------------
#pragma once
#include <cstddef>
#include <cstdint>
#include <new>
namespace mkdx {
// ---------------------------------------------------------------------------
// xelib::clTaskBase - common prefix of every manager / task node.
// RTTI xelib::clTaskBase, vtable 0x00A101D0, 7 slots.
// Defined in clTaskBase.h; forward declared here because nearly every group
// derives from it.
// ---------------------------------------------------------------------------
struct clTaskBase;
// xelib::clTaskManager singleton ([0x00EC3740]), intrusive per-type lists.
struct clTaskManager;
struct OnceQuery;
// Guest scalar vocabulary (x86-32, little endian).
typedef uint8_t u8;
typedef int8_t s8;
typedef uint16_t u16;
typedef int16_t s16;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint32_t GuestPtr;   // a guest VA
typedef uint64_t u64;
typedef int64_t s64;
// ---------------------------------------------------------------------------
// Guest globals touched by this family. Addresses are guest VAs; the same
// names are used in every group so a global has exactly one spelling.
// ---------------------------------------------------------------------------
// The process-wide allocator counter: every guest heap block is counted here
// (incremented on allocation, decremented before the block is freed).
extern int32_t g_liveBlockCount;              // 0x00EAF02C
// CRT import slots (function pointers, not code).
extern void *(*g_malloc)(size_t size);        // 0x00943374 MSVCR100.dll!malloc
extern void (*g_free)(void *p);               // 0x00943480 MSVCR100.dll!free
// ---------------------------------------------------------------------------
// Guest runtime helpers called directly (resolved by the self-check through
// MAPPING.tsv / tools/externals.tsv).
// ---------------------------------------------------------------------------
void *OperatorNew(size_t size);                 // 0x00830CA0 throwing new wrapper
void Memset(void *dst, int value, size_t n);     // 0x008C6F7E CRT memset
void SecurityCheckCookie(uintptr_t cookie);   // 0x008C68A1 (compiler /GS check)
// SEH-wrapped reverse array destructor: (ptr, elemSize, count, elementDtor).
void ArrayUnwind(void *ptr, u32 elemSize, u32 count, void (*dtor)(void *)); // 0x008C69E3
// SEH-wrapped forward array constructor: (ptr, elemSize, count, ctor, arg).
void ArrayConstruct(void *ptr, u32 elemSize, u32 count, void (*ctor)(void *), void *arg); // 0x008C6920
// Lock helpers (critical-section wrappers) - 0x0084BCC0 init, 0x00853550 destroy.
void LockInit(void *lock);
void DestroyLock();
// FileResource base-class vtable init / destructor - 0x00830F00.
void FileResourceInit();
// std::string::assign(const char*, size_t) - 0x00404BA0 (the lift always
// pushes both the text and the length; the symbol map lists one arg).
void StringAssign(void *dst, const char *text, size_t length);
// STL string runtime helper - 0x0040FFC0 (also takes a length on the stack).
void StringAssignEx(void *dst, const char *text, u32 length);
// Texture child object init - 0x00836AD0 (this in ECX).
void Sub836AD0(void *object);
// IAT function-pointer slot used by the thread/system code - 0x00943190.
extern void *g_iat943190;
// ---------------------------------------------------------------------------
// Minimal polymorphic view of any guest object released through vtable slot 0
// (MSVC scalar deleting destructor).
// ---------------------------------------------------------------------------
#include "mkdx/Releasable.h" // canonical Releasable (union of the family views)
// ---------------------------------------------------------------------------
// Guest globals (data, not vtable constants).
// ---------------------------------------------------------------------------
// The task-manager singleton. 0x00EC3740 holds a pointer to the manager; the
// manager's +0x08 is the task-list root used by the node constructor 0x5E5080
// (list head at +0xA8, tail at +0xAC).
#ifndef MKDX_G_TASKMANAGER_DECLARED
#define MKDX_G_TASKMANAGER_DECLARED
extern u32 g_taskManager;          // 0x00EC3740
#endif
float SqrtF(float value);                   // 0x008F1A20 (CRT sqrt thunk)
float SqrtThunk1C06(float value);            // 0x008F1C06 (CRT sqrt-family thunk)
// 0x00A178F8 - double-precision scale applied to a pool record's +0x1C value
// by the slot binders. Its producer and exact meaning are not established.
extern double g_bindScale;                   // 0x00A178F8
// One 0x60-byte ring slot. Reached through LEA from the pool base, so it is
// not the checker's `this`; the offsets are documented for reading.
// Defined once per TU: the same 0x60-byte slot appears in two Common.h
// headers that a TU can include together.
#ifndef MKDX_POOL_SLOT_DEFINED
#define MKDX_POOL_SLOT_DEFINED
struct PoolSlot {
    union { u32 e00; float e00f; };
#endif   // +0x00
    u32 e04;                             // +0x04
    u32 e08;                             // +0x08
    u32 e0C;                             // +0x0C
    u32 e10;                             // +0x10
    u32 e14;                             // +0x14
    union { u32 e18; float e18f; };   // +0x18
    u32 e1C;                             // +0x1C
    u32 e20;                             // +0x20
    union { u32 e24; float e24f; };   // +0x24
    union { u32 e28; float e28f; };   // +0x28
    union { u16 e2Cw; struct { u8 e2Clo, e2D; }; }; // +0x2C
    u8 e2E;                              // +0x2E
    u8 pad2F;                                // +0x2F
    u32 e30;                             // +0x30
    u32 e34;                             // +0x34
    u32 e38;                             // +0x38
    u32 e3C;                             // +0x3C
    u32 e40;                             // +0x40
    u32 e44;                             // +0x44
    u32 e48;                             // +0x48
    u32 e4C;                             // +0x4C
    u32 e50;                             // +0x50
    u32 e54;                             // +0x54
    u32 e58;                             // +0x58
    u16 e5Cw;                            // +0x5C
    u8 e5E;                              // +0x5E
};
// Two dispatch slots (IAT-style function pointers) used by the clTaskBase
// state machine (0x6019A0 / 0x601A00 call them with 5 resp. 8 arguments).
extern u32 g_taskDispatchA;        // 0x00943740
extern u32 g_taskDispatchB;        // 0x00943748
// Lobby/registry globals touched by 0x605140.
extern u8 g_lobbyFlag;             // 0x00EC5C00
extern u8 g_lobbyIndex;            // 0x00EC6261
extern u32 g_lobbyTable;           // 0x00EC6A70  base of 0x638-byte entries
// Task parameter scale read by the TaskParams constructor (0x747E10).
extern float g_taskParamScale;     // 0x0094677C
// Float constants read by the 0x832470 node constructor.
extern float g_constA176EC;        // 0x00A176EC
extern float g_const992374;        // 0x00992374
// Lobby entry classification table (0x8AF050): 0x638-byte entries, a state
// byte at +0 and a stage byte at +1.
extern u8 g_lobbyState;            // 0x00EC670C
extern u8 g_lobbyStage;            // 0x00EC670D
// Render/device globals used by 0x00608DA0.
extern u32 g_renderDevice;         // 0x00EC2A34
extern u32 g_systemFlags;          // 0x00EAEEC0
// Default float stored into the 0x9D8940 node's +0x58 (0x6900E0).
extern float g_taskDefaultScale;   // 0x00A177C8
// Cross-group callees, kept under their provisional Sub<VA> alias.
void *Sub5E44D0(void *mem);                      // 0x005E44D0 sub-object ctor
bool Sub71CB20();                               // 0x0071CB20 platform check
void *Sub675A60(void *mem);                      // 0x00675A60 object init
void *Sub6AC450(void *mem);                      // 0x006AC450 FileResource vtable init
void Sub6CF7D0(void *self);                      // 0x006CF7D0
void Sub6CFE60(void *self);                      // 0x006CFE60
void Sub746B00(void *self);                      // 0x00746B00
void Sub84C2F0(void *sub);                       // 0x0084C2F0
void Sub8B0450(void *dst, u32 count, void *src); // 0x008B0450
void Sub4BA630(void *self);                      // 0x004BA630
void *Sub8E49D0(void *self);                      // 0x008E49D0
void Sub66E6E0(void *self);                      // 0x0066E6E0
void *Sub690430(void *arg, void *self);          // 0x00690430
void Sub4018A0(void *self);                      // 0x004018A0
void Sub64B7D0(void *self);                      // 0x0064B7D0
bool Sub4B7D70(void *handle);                    // 0x004B7D70
void Sub76A540(void *handle, u32 arg);           // 0x0076A540
void Sub885CC0(void *sub);                      // 0x00885CC0
// The event-manager object read by 0x0069DB20 (event_list owner; its +0x28 is
// the element count and +0x2C the element-pointer array).
extern u32 g_eventManager;         // 0x00EAEE94
// The scene/render manager root (no RTTI) used by the render subsystem.
#ifndef MKDX_G_SCENEROOT_DECLARED
#define MKDX_G_SCENEROOT_DECLARED
extern u32 g_sceneRoot;            // 0x00EAD0B0
#endif
// Effect-state owner programmed by 0x0076B640, the id->byte table it reads
// and the handler table it dispatches through (roles inferred from that
// function's stores; no RTTI).
extern u32 g_effectState;          // 0x00EAEEA8
extern u32 g_effectTable;          // 0x00EAEF50
extern u32 g_effectHandlers;       // 0x00A79B28
// The display/device context used by 0x0078BCB0 (fields +0x04, +0x198 ...).
extern u32 g_deviceContext;        // 0x00EC2A08
// Function-pointer slots guarding the +0x04 sub-object of 0x00872050's node.
// LIKELY enter/leave of a lock: called around the buffer copy, in that order.
extern u32 g_enterLock;            // 0x00943170
extern u32 g_leaveLock;            // 0x0094316C
// Device-poll words of 0x0071B230 (roles inferred from its uses: a cached id
// compared with -1, a status object whose +3 byte gates the poll, two flags
// and a pending pointer).
extern u32 g_deviceCache;          // 0x00A7AF18
extern u32 g_deviceStatus;         // 0x00EC29C8
extern u8 g_deviceFlagA;           // 0x00EAEED4
extern u8 g_deviceFlagB;           // 0x00EAEED5
extern u32 g_devicePending;        // 0x00EC2A0C
// Object notified (byte +5) at the end of 0x00727240 and the flag it clears.
extern u32 g_taskManagerList;      // 0x00EC374C
extern u8 g_flagA5C7CF;            // 0x00A5C7CF
// The 0x2C-byte singleton lazily created by 0x00605670 next to the task
// manager singleton (0x00EC3740).
extern u32 g_taskManagerObj;       // 0x00EC3748
// Task-manager list bookkeeping touched by 0x00833740: the global object
// counter and the object-free function pointer.
extern u32 g_objectCount;         // 0x00EAF02C
extern u32 g_freeObjectFn;        // 0x00943480
// Selector -> value table indexed at +0x128 by 0x007283E0.
extern u32 g_selectorTable;       // 0x00A9BD14
// Release-function pair called by 0x006FD6F0 and 0x00804200: the first with
// (object, -1), the second with the object alone (LIKELY release/delete).
extern u32 g_releaseTwo;          // 0x009431C0
extern u32 g_releaseOne;          // 0x00943180
// Boot/reset globals: a scale source object (float at +4) read by 0x00854B90,
// the 0xEC3738 singleton reset by 0x006020E0, a float constant it copies and
// the companion singleton 0x00EAEE6C.
extern u32 g_scaleSource;         // 0x00EC29BC
extern u32 g_bootSingleton;       // 0x00EC3738
extern u32 g_floatConst99A714;    // 0x0099A714
extern u32 g_bootManagerB;        // 0x00EAEE6C
extern u32 g_costumeIndex;        // 0x00EB8FE0
// Frame-time accumulator state of 0x00832E20: a counter clamped to 8, the
// accumulated float, the per-frame delta and the result float.
extern u32 g_frameCounter;        // 0x00A5C810
extern float g_frameAccum;        // 0x00EAF470
extern float g_frameDelta;        // 0x00EAF474
extern float g_frameResult;       // 0x00EAF478
// Function-pointer slots used by the pool initialiser 0x00690430.
extern u32 g_allocFn;             // 0x00943374
extern u32 g_freeListFn;          // 0x0094365C
extern u32 g_insertFn;            // 0x009434CC
extern u32 g_registerFn;          // 0x00943658
void *Memcpy(void *dst, const void *src, size_t n); // 0x008C6E50 CRT memcpy
void Sub855B90(u32 *iterator);                  // 0x00855B90 list iterator advance
void EnsureDeviceObject();                        // 0x0071DF20 lazy device object
void *Sub60AF90(void *mem);                     // 0x0060AF90 singleton ctor (mem pushed)
void Sub723190(void *self);                      // 0x00723190
void Sub723600(void *self);                      // 0x00723600
void Sub723490(void *self);                      // 0x00723490
bool Sub7235C0(void *self);                      // 0x007235C0
void Sub885AD0(void *self);                      // 0x00885AD0
bool Sub672750();                               // 0x00672750
bool Sub6CF1B0(void *self);                      // 0x006CF1B0 (result in al)
void Sub729740(void *a, void *b);                // 0x00729740
void Sub854BE0(float value);                    // 0x00854BE0
void Sub854CE0(float value);                    // 0x00854CE0
void Sub854DC0(void *self, float value);        // 0x00854DC0
void Sub5E5CB0(void *self);                     // 0x005E5CB0
void Sub7A3590(void *self);                     // 0x007A3590
void *Sub7A34A0(void *mem);                     // 0x007A34A0
void *Sub690D30(void *mem);                     // 0x00690D30
void Sub8207D0();                              // 0x008207D0
void Sub8216D0(void *self);                     // 0x008216D0
void Sub8AB880();                              // 0x008AB880
void Sub8B2BC6(void *message);                  // 0x008B2BC6 length-error throw
void Sub723F70(u32 count);                      // 0x00723F70 vector allocate
void Sub79A890(void *a, void *b);                // 0x0079A890
void Sub85A970(void *node, void *header);        // 0x0085A970
void Sub484AB0(void *arg);                      // 0x00484AB0
void Sub755260(u32 arg);                        // 0x00755260
void Sub870E60();                              // 0x00870E60
void Sub6A2060(void *self);                     // 0x006A2060
void Sub6A18C0(void *self);                     // 0x006A18C0
void Sub6A2280(void *self);                     // 0x006A2280
void Sub6A1310(void *self);                     // 0x006A1310
void Sub6A1ED0(void *self);                     // 0x006A1ED0
void Sub6A23A0(void *self);                     // 0x006A23A0
void *Sub463AC0(void *mem);                     // 0x00463AC0
void Sub463E20(void *self);                     // 0x00463E20 device flush (thiscall)
u32 Sub6006D0(void *self);                       // 0x006006D0 device query (argument in eax)
void Sub68ED40(void *src, void *dst);             // 0x0068ED40 memberwise copy (ecx = src, eax = dst)
// Double multiplier applied to the value returned by 0x0076AA20 (0x0076B6A0).
extern double g_effectScaleD;      // 0x00A17738
// Byte gate of the level selector 0x006CF590.
extern u8 g_effectEnabled;         // 0x00EB90A8
extern u32 g_releaseTwoB;         // 0x009431C4 second word of the 0x9431C0 pair, called with 0 by 0x008571A0
// Singleton whose +0x04 object owns the +0xF00/+0xF04 callback list appended
// by 0x008207D0 (role LIKELY: an update-queue root).
extern u32 g_updateQueueRoot;      // 0x00EAF4B4
// Byte read by 0x007D9DE0 and passed to the string lookup 0x00433CE0
// (role not established; a table index).
extern u8 g_labelIndex;            // 0x009487E7
// Boot-state flag pair programmed by 0x007B8360: a bitfield word (bit 0 is
// the "initialised" bit) and a node pointer cleared on first use.
extern u32 g_bootFlag;             // 0x00EC3858
extern u32 g_bootNode;             // 0x00EC3860
// Event-bit owners cleared by 0x00749430: a 2x4 pointer table at
// [0x00EAEE90], a pending flag at 0x00EAEE84 and the event manager.
extern u32 g_eventBitsRoot;        // 0x00EAEE90
extern u32 g_pendingEventFlag;     // 0x00EAEE84
// Two-entry argument table read by 0x006FC100 when it builds its buffer nodes.
extern u32 g_bufferInitArgs;       // 0x009ED7CC
// Float-bit constant stored into +0x138 by 0x00724380.
extern u32 g_constA185B0;          // 0x00A185B0
// Arena/record root indexed by 0x006749C0: its +0x2CC word is the record base.
extern u32 g_arenaRoot;            // 0x00EAEEA4
void Sub6AA430(void *temp, void *source);         // 0x006AA430 pair copy (ecx = temp, eax = source)
void Sub6AA4C0(void *temp, void *source);         // 0x006AA4C0 pair copy (ecx = temp, eax = source)
bool Sub67B590(void *self, void *out);            // 0x0067B590 (arg on the stack, bool result)
void Sub857170(void *self);                       // 0x00857170 sequence stop helper
bool Sub76E680(void *self);                       // 0x0076E680 (bool result in al)
void Sub76E610();                                // 0x0076E610
void Sub60FB90(void *self);                       // 0x0060FB90
void BuildStringSlots(void *self, void *source); // 0x0076E4D0
void Sub781B60(void *sub);                        // 0x00781B60
void Sub690B20(void *list);                       // 0x00690B20 (argument in esi)
void Sub433CE0(void *out, u32 value);             // 0x00433CE0 (out buffer in eax)
u32 Sub888720(void *mem, u32 hidden);             // 0x00888720 (second argument in edi)
u32 Sub690940(u32 id, void *arg, u32 zero);       // 0x00690940 (id arrives in eax)
void Sub8C6AED(void *arg);                        // 0x008C6AED
void Sub868D60(u32 a, void *b, u32 c);            // 0x00868D60
void Sub6F7100(void *self);                       // 0x006F7100 (argument in edi)
void Sub402A20(void *mem);                        // 0x00402A20 object init
void UiAssetLoader(void *self, void *arg);        // 0x00402F90 (self in ecx)
bool Sub620940(void *self, u32 arg, u32 neg);     // 0x00620940 (self in ecx, arg on stack, -1 in eax)
u32 Sub620540(void *request, u32 arg);            // 0x00620540 (request in ecx)
u32 Sub8A8E50(u32 end, u32 saved);                // 0x008A8E50
void Sub746EA0(u32 end, u32 saved, u32 result);   // 0x00746EA0
void Sub746BE0(u32 growBy);                       // 0x00746BE0 (this in ecx)
void Sub746D80(u32 end, u32 count, u32 saved);    // 0x00746D80 (this in ecx)
void Sub7410A0(u32 one);                          // 0x007410A0
u32 Sub6C01A0(void *mem);                         // 0x006C01A0 object init, returns the object pointer
u32 Sub6BF620(void *mem);                         // 0x006BF620 object init, returns the object pointer
s32 Sub722EB0(void *self);                        // 0x00722EB0
s32 Sub7230E0();                                 // 0x007230E0
s32 Sub722BB0(void *self);                        // 0x00722BB0
void Sub847E10(void *object);                     // 0x00847E10
void Sub847DC0(void *object);                     // 0x00847DC0
u32 LookupArenaEntry(u32 index, u32 selector);    // 0x006749C0 (index in eax, selector in edx)
void PackBitfieldRecord(u8 *out, const u32 *src); // 0x008B0130 (out at [ebp+8], src in edx)
u32 Sub76DFC0();                                 // 0x0076DFC0
void Sub847AC0(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f); // 0x00847AC0
u32 Sub4188E0(u32 self, void *out, void *arg);    // 0x004188E0 (self in ecx, out in eax)
u32 Sub837340(void *dst, void *src, void *tail);  // 0x00837340 (dst in eax/edi, src in esi)
void Sub5E3D40(void *self, u32 first, void *second, u32 third); // 0x005E3D40 (self in ecx)
double Sub76AA20(u32 arg);                        // 0x0076AA20 (table in ecx, second byte in al; result on the x87 stack)
u32 Sub8F1A20(double value);                       // 0x008F1A20 (argument on the x87 stack)
s32 ValidateRecord(const u32 *src, u32 unused1, u32 unused2, u32 *out); // 0x008D4720
void Sub7250D0(void *sub);                        // 0x007250D0
void Sub724270(void *sub);                        // 0x00724270
void Sub7288C0(void *sub);                        // 0x007288C0
void Sub728300(void *sub);                        // 0x00728300
void Sub7254B0(void *sub);                        // 0x007254B0
// Companion singleton passed to 0x006CAF80 in edi by 0x007B7850 (role LIKELY:
// the boot manager's first object; the second one is declared below).
extern u32 g_bootManagerA;        // 0x00EAEE60// Costume/outfit index, cleared after the ready-node sync (0x0060B590).
// Debug-log gate/writer (symbol map: log_enabled); called as (message, level).
void LogEnabled(const void *message, u32 level);  // 0x00830D10
// Continuation (cont-task5) callees, kept under their provisional Sub<VA>
// alias until their own reconstruction lands.
void Sub604DD0(void *self);                       // 0x00604DD0
void Sub604E20(void *self);                       // 0x00604E20
void Sub604E80(void *self);                       // 0x00604E80
void Sub604ED0(void *self);                       // 0x00604ED0
void Sub604F30(void *self);                       // 0x00604F30
void Sub604F80(void *self);                       // 0x00604F80
void Sub605010(void *self);                       // 0x00605010
void Sub605070(void *self);                       // 0x00605070
void Sub6050F0(void *self);                       // 0x006050F0
void *Sub6C2030(void *mem);                       // 0x006C2030 object init, returns the object
s32 Sub6A32B0(void *self);                        // 0x006A32B0
void Sub724FF0(u32 a, u32 b, u32 c);              // 0x00724FF0 (third argument in esi)
void Sub6BCA30(void *self);                       // 0x006BCA30
void Sub60DA30(void *self);                       // 0x0060DA30 (argument in edx)
u8 Sub6CAF80(void *owner);                        // 0x006CAF80 (owner in edi)
u8 Sub7FB820(void *node);                         // 0x007FB820 (node in esi)
void Sub7B8240(void *self);                       // 0x007B8240
void Sub773940(void *self, u32 arg);              // 0x00773940 (arg in ecx)
void Sub84AC30(void *iterator);                   // 0x0084AC30 map-iterator increment
void Sub84A760(void *container, void *out, void *node); // 0x0084A760 map erase
void Sub744DE0(void *self);                       // 0x00744DE0
void Sub76B9A0(void *self);                       // 0x0076B9A0
void Sub68DD50(void *self);                       // 0x0068DD50
void Sub46ED10(void *self);                       // 0x0046ED10 (argument in eax)
void Sub6A0480(void *self);                       // 0x006A0480
void Sub6A0540(void *self);                       // 0x006A0540
void Sub69EB90(void *self);                       // 0x0069EB90
u32 TextureChildInit(void *self);                 // 0x00836AD0 texture child object init
// Task-entry table pointer indexed by 0x00671C30 (entries 0x58 bytes apart,
// byte +0x231 armed) and the event owner whose vtable slot 0x30 it queries.
extern u32 g_raceEntryTable;      // 0x00EC2A3C
extern u32 g_eventOwner;          // 0x00EAEE9C
void Sub668D00(void *self, u32 arg);              // 0x00668D00 (self in ecx)
void *Sub672730(void *self);                      // 0x00672730 (argument in eax, result in eax)
void Sub7734E0(void *self);                       // 0x007734E0
void Sub76A1C0(u32 a, u32 b, void *c);            // 0x0076A1C0
void Sub7B6A10(void *self);                       // 0x007B6A10
void Sub40F9C0(void *self, void *out, void *arg);   // 0x0040F9C0 (self in ecx, out in eax)
void Sub837A60(u32 self, void *out);               // 0x00837A60 (self in ecx, out in eax)
void Sub8379F0(u32 self, void *arg);               // 0x008379F0 (self in ecx)
void *Sub837BC0(u32 self, void *out, float value); // 0x00837BC0 (self in ecx, out in eax, float on the x87 stack)
void *Sub849D80(void *out, float ratio, void *arg); // 0x00849D80 (out in ecx)
void Sub697780(void *self);                       // 0x00697780
void *Sub4B84E0(void *mem);                       // 0x004B84E0 object init, returns the object
void *Sub4B9C80(void *mem);                       // 0x004B9C80 object init, returns the object
void Sub4B8AB0(u32 self, u32 arg);                // 0x004B8AB0 (self in ecx, arg in edx)
void Sub4B9EB0(u32 first, u32 second, u32 thisArg); // 0x004B9EB0 (thisArg in ecx)
void Sub4B8DE0(void *self, u32 bytes);            // 0x004B8DE0 (self in esi, size on the stack)
void Sub7461C0(void *self);                       // 0x007461C0
void Sub745FA0(void *self, float value);          // 0x00745FA0
void Sub746700(void *self, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g); // 0x00746700
void Sub60F570(void *self, u32 index);            // 0x0060F570 (self in ecx, index in edx)
void Sub60F870(void *self, u32 index);            // 0x0060F870 (self in ecx)
void *Sub6BF1E0(void *mem);                       // 0x006BF1E0 object init, returns the object
bool Sub676340(u32 self, u32 *outA, u32 *outB);   // 0x00676340
void Sub604470(void *self, u32 a, u32 b, u32 c, u32 d); // 0x00604470 (self in eax)
u8 Sub601450(u32 boot, u32 flag);                 // 0x00601450
void Sub6095C0(u32 code);                         // 0x006095C0
void Sub602190(void *self, u32 arg);              // 0x00602190 (self in ecx, arg in edx)
// ---------------------------------------------------------------------------
// cont-task6-cltask additions.
// ---------------------------------------------------------------------------
// Step threshold of the scale-list distributor 0x00854BE0 (0.5f in the image;
// its role is inferred from the loop that consumes 1.0 while above it).
extern float g_scaleStepThreshold;  // 0x0098BCBC
// Double 0.0 added by 0x00877340 (normalises -0.0; kept for exactness).
extern double g_zeroDoubleA176A0;   // 0x00A176A0
// Scale constants of 0x00721300: 120.0 (hue sector) and 255.0 (byte range).
extern double g_angleScale120;     // 0x00A17840
extern double g_byteScale255;      // 0x00A176C8
// Running counter updated by 0x008EE890 through the stream handle's vtable.
extern u32 g_streamStat;            // 0x00EAFA80
// Owners read by 0x0060AF90. Only the field roles shown in that function are
// established; the names stay neutral.
extern u32 g_ownerEC3834;           // 0x00EC3834
extern u32 g_argA9C6D0;             // 0x00A9C6D0
extern u32 g_flagEAEE70;            // 0x00EAEE70
extern u32 g_bootManagerC;          // 0x00EAEE58  boot block companion of the EAEE60/EAEE6C singletons
extern u32 g_updateOwnerEAF4BC;     // 0x00EAF4BC
extern u32 g_registryEC29D0;        // 0x00EC29D0
extern u32 g_deviceObject;          // 0x00EC2A00
extern u32 g_deviceSub;             // 0x00EC29FC
extern u8 g_deviceFlagC;            // 0x00EAEECF
// Callees of the cont-task6 pass (out of batch, provisional aliases).
u32 GlobalHookDispatch(u32 id);      // 0x008ED5A0 optional hook through [0xEAFACC]
void Sub8ED470(void *object);       // 0x008ED470
void AudioRegistryInsert(u32 index); // 0x008ECD90 audio registry list insert
void *Sub8F18E0();                  // 0x008F18E0 handle object constructor
u32 Sub8F1890(void *out, void *desc, void *handle); // 0x008F1890 open wrapper
u32 Sub8F1930(void *out, void *desc, void *handle); // 0x008F1930 open wrapper
void *CreateObjectA14EF8();         // 0x008F1980 handle object constructor
void Sub421770(void *out, u32 zero); // 0x00421770 (out in eax, zero in ecx)
void Sub60AF30(void *self, float value); // 0x0060AF30 (self in ecx)
void Sub71C130();                  // 0x0071C130
void Sub71BAB0();                  // 0x0071BAB0
uint32_t Sub401660(void *object);      // 0x00401660
void Sub6C1540();                  // 0x006C1540
void Sub7B5AA0(void *a, void *b, u32 c); // 0x007B5AA0 (a in ecx, b in edx)
void Sub7B5BD0(u32 arg);            // 0x007B5BD0
void Sub7B5F40();                  // 0x007B5F40
u32 Sub460400(void *registry, void *name); // 0x00460400 (registry in ecx, name on the stack)
void StringAssign(void *self, const char *text, u32 length); // 0x00404BA0
bool IsGpRewardsTag(const char *tag); // 0x006C1940 (tag in eax)
// ---------------------------------------------------------------------------
// cont-task7-cltask additions.
// ---------------------------------------------------------------------------
// Pointer to the 40-dword asset-slot array (with a parallel dword count array
// at +0xA0 and a done byte at +0x140) filled by 0x00625AB0.
extern u32 g_assetSlotArray;        // 0x00EAEDA4
// 600.0f in the image: upper limit compared with clTaskBase::+0x984.
extern float g_effectGateLimit;     // 0x00A17D18
// Index into the 12-entry handle table of 0x006A6880 (zero-initialised).
extern u32 g_handleIndex;           // 0x00EB8FA8
// Companion device word at 0x00EC2A04 (read by 0x006027D0).
extern u32 g_deviceContextAlt;     // 0x00EC2A04
// Configuration source and target of the state sync 0x006F53A0, the object
// whose dword array the gate bytes are compared against, and the 10-entry
// table of index lists (each list is -1-terminated).
extern u32 g_configSource;         // 0x00EAEE5C
extern u32 g_configTarget;         // 0x00EAEEB8
extern u32 g_gateSourceC;          // 0x00EAEEC4
extern u32 g_gateIndexTable;       // 0x00A918EC
// Constants of the effect-parameter adjuster 0x00652D63 (values read from the
// image): the 0.8/1.2 clamp pair, 2.0 (modulus), 0.01 (scale) and 5.0 (limit).
extern double g_clampLow08;        // 0x00A17A50
extern double g_clampHigh12;       // 0x00A18230
extern double g_modTwo;            // 0x00A176E0
extern double g_scale001;          // 0x00A17CD8
extern float g_limitFive;          // 0x0098BE38
// Float constants of the menu-binding updater 0x006CF1B0 (values from the image).
extern float g_const9916A8;        // 0x009916A8  12.0f
extern float g_const98CF10;        // 0x0098CF10  30.0f
// Callees of the cont-task7 pass.
void asset_map_lookup_or_open(void *path);          // 0x00433E10 (symbol-map name)
void ArrayUnwind(void *ptr, u32 size, u32 count, void (*dtor)(void *)); // 0x008C69E3
bool Sub725450(void *self);                        // 0x00725450
void CHandleInit76A3F0(u32 value, u32 zero);        // 0x0076A3F0 (flags in ecx)
bool Sub8F0B00();                                  // 0x008F0B00
void Sub8F0E60(u32 arg);                            // 0x008F0E60
void ForwardToSub4B75D0(void *self, u32 id, u32 ecxArg, u32 edxArg); // 0x004B75D0
u32 Sub608640();                                   // 0x00608640 (argument in eax)
u32 ConvertDigitRun(u16 *text, s32 count);           // 0x006022D0
u32 Sub608740(u32 arg);                             // 0x00608740
u32 Sub6087C0(void *self);                          // 0x006087C0
void thread_wait_and_release_006085D0(u32 arg);    // 0x006085D0
void Sub40F960(void *out, void *source, float value); // 0x0040F960 (out in eax, source in ecx)
void Sub652F6A();                                  // 0x00652F6A (tail target of 0x00652D63)
double CrtFmod(double value, double divisor);       // 0x008F1C0C x87 CRT helper
void Sub6727E0(void *self);                         // 0x006727E0
bool Sub671F10(void *self);                        // 0x00671F10
void Sub6CF730(void *self, u32 arg, u32 zero);      // 0x006CF730
s32 Sub6CECD0(void *self);                          // 0x006CECD0 (this in ecx)
void Sub4645B0(void *self);                         // 0x004645B0
void ReleaseOwnerArrays(void *self);                // 0x006FD6F0
void Sub464670(void *arg);                          // 0x00464670
void Sub71D340(u32 arg);                            // 0x0071D340 (argument in ecx)
void Sub71D560();                                   // 0x0071D560
void Sub799550(void *a, void *b);                    // 0x00799550
void Sub79A310(void *self);                         // 0x0079A310
void Sub806760(void *self);                         // 0x00806760
void Sub868940(void *a, void *b, void *c, void *d, void *e); // 0x00868940
void Sub7722D0(void *self);                         // 0x007722D0
void Sub772A50(void *self);                         // 0x00772A50
void Sub867BE0(void *self, void *key, void *out24, void *out20); // 0x00867BE0
void Sub867E90(void *self, void *key);              // 0x00867E90
s32 Sub8AFBF0();                                   // 0x008AFBF0
void Sub798410(u32 self, void *out);                // 0x00798410
void *Sub73AEF0(void *mem);                         // 0x0073AEF0
void Sub64B550(void *buffer);                       // 0x0064B550
void Sub882AF0(void *self);                         // 0x00882AF0
void Sub89A690(u32 self);                           // 0x0089A690 (self in ecx)
u32 Sub89C2C0(void *self, u32 a, u32 b);            // 0x0089C2C0
u32 Sub4D4400(void *entry, u32 zero, void *out);    // 0x004D4400
float Sub4BEF00(float a, float b, float c, float d, float e); // 0x004BEF00
float Sub4BEF70(float a, float b, float c, float d, float e); // 0x004BEF70
u32 Sub6EB810(void *self, void *arg);               // 0x006EB810
void Sub76A420(u32 a, u32 b);                       // 0x0076A420 (self in ecx)
void Sub61EE60(void *out, void *self);              // 0x0061EE60
void Sub658EB0(void *self);                         // 0x00658EB0
u32 Sub837CA0(void *out, void *in, void *arg);      // 0x00837CA0
void Sub40FA40(void *self);                         // 0x0040FA40
void Sub410140(void *out, void *in, void *arg);     // 0x00410140
void Sub433D40(void *out, u32 self);                // 0x00433D40
void Sub847D10(u32 argA, u32 self, float value);    // 0x00847D10
void Sub41D9C0();                                  // 0x0041D9C0
void Sub796BE0(u32 self, void *out);                // 0x00796BE0
void Sub60D960();                                  // 0x0060D960
void Sub60D900(void *temp);                        // 0x0060D900
u32 *Sub797540(u32 self, void *temp);               // 0x00797540
u32 *Sub797630(u32 self, void *temp);               // 0x00797630
void *Sub805790(void *mem);                        // 0x00805790
void Sub8058F0(void *self);                        // 0x008058F0
u32 Sub7C6DF0(void *self);                          // 0x007C6DF0
void Sub405EF0(void *self);                         // 0x00405EF0 (self in ecx)
void Sub402DE0(void *self);                         // 0x00402DE0
void Sub884F90(u32 self, float value);              // 0x00884F90
void Sub803CE0();                                  // 0x00803CE0
bool Sub803D70(void *self);                        // 0x00803D70 (self in esi)
bool Sub4015C0(void *self);                        // 0x004015C0
bool Sub802B80();                                  // 0x00802B80
void Sub71DAA0(u32 one);                            // 0x0071DAA0 (argument in ecx)
void Sub802D50();                                  // 0x00802D50
void Sub4011B0(void *self);                        // 0x004011B0
void Sub401270(void *self);                        // 0x00401270
void Sub401BA0(void *self);                        // 0x00401BA0 (self in ecx)
void Sub4012F0(void *self);                        // 0x004012F0
void Sub401360(void *self);                        // 0x00401360
bool EnableOnceAndQuery(OnceQuery *object);         // 0x00401840
// The 0x406C-byte singleton lazily created by 0x007734E0.
extern u32 g_slotManager;                          // 0x00EC3754
void Sub8F1C06();                                  // 0x008F1C06 x87 CRT helper
float SqrtF(float x);                              // 0x008F1C06 x87 square-root helper
// Constants of 0x005E9BB0 (values from the image).
extern double g_constA18020;       // 0x00A18020  0.00390625 (1/256)
extern double g_constA176D0;       // 0x00A176D0  1.0
void Sub887110();                                  // 0x00887110
void Sub606C50(void *self);                         // 0x00606C50 (argument in ecx)
void Sub7460B0(u32 self, u32 one);                  // 0x007460B0
u32 *Sub797900(u32 self, void *out);               // 0x00797900
s32 ClassifyLobbyEntry(u8 index);                   // 0x008AF050
void *Sub42A3E0(void *mem);                        // 0x0042A3E0
void Sub42A4F0(u32 a, u32 b, u32 c, u32 d);        // 0x0042A4F0 (self in eax)
void Sub42A5E0(u32 self, float a, float b, float c, float d); // 0x0042A5E0 (self in esi)
void Sub42AA40(u32 one);                            // 0x0042AA40 (argument in eax)
void Sub871E60(void *self);                         // 0x00871E60
// x87 conversion constants of 0x008216D0 (values from the image).
extern float g_constA17688;        // 0x00A17688  4294967296.0f (2^32)
extern double g_constA180B0;       // 0x00A180B0  0.85
extern float g_const946774;        // 0x00946774  0.0f
extern double g_constA17730;       // 0x00A17730  pi
// Render/device singletons read by 0x008216D0 (roles not established).
extern u32 g_renderSingletonA;     // 0x00EC29C0
extern u32 g_renderSingletonB;     // 0x00EC29EC
extern u32 g_renderSingletonC;     // 0x00EC29F0
// UI manager singleton read by 0x00781720 and 0x00806260.
extern u32 g_uiManager;           // 0x00EC3758
// Bookkeeping globals of the render-dispatch loop 0x00680F70.
extern u32 g_extraDispatch;         // 0x00EAF4C4
extern u32 g_extraOwner;            // 0x00EAF4B0
extern u8 g_extraGate;              // 0x00EAF4C8
// ---------------------------------------------------------------------------
// cont-task8-cltask additions.
// ---------------------------------------------------------------------------
// Float constants of the vector-block initialiser 0x0064B7D0 (values read
// from the image).
extern float g_const946780;        // 0x00946780  2.0f
extern float g_const948D5C;        // 0x00948D5C  1.5f
extern float g_const98BCD8;        // 0x0098BCD8  0.3f
extern float g_const98BCBC;        // 0x0098BCBC  0.5f
extern float g_const992688;        // 0x00992688  1.2f
extern float g_const99318C;        // 0x0099318C  0.2f
extern float g_constA177CC;        // 0x00A177CC  0.75f
extern float g_constA17AA0;        // 0x00A17AA0  0.72f
extern float g_constA17BA4;        // 0x00A17BA4  1.4f
extern float g_constA17CF0;        // 0x00A17CF0  0.76f
extern float g_constA17CF4;        // 0x00A17CF4  0.44f
extern float g_constA17CFC;        // 0x00A17CFC  0.38f
extern float g_constA17D00;        // 0x00A17D00  0.24f
extern float g_constA17D04;        // 0x00A17D04  1.1f
// Float constants of the clTaskBase constructor 0x007E61B0 (values read from
// the image).
extern float g_constA17EF0;        // 0x00A17EF0  0.16f
extern float g_constA17EEC;        // 0x00A17EEC  -0.82f
extern float g_constA178B0;        // 0x00A178B0  -0.6f
extern float g_constA17EE8;        // 0x00A17EE8  0.41f
extern float g_constA17EE4;        // 0x00A17EE4  0.37f
extern float g_constA17EE0;        // 0x00A17EE0  0.29f
extern float g_constA17790;        // 0x00A17790  0.6f
extern float g_const946784;        // 0x00946784  0.4f
extern float g_constA17EDC;        // 0x00A17EDC  0.82f
extern float g_constA17ED8;        // 0x00A17ED8  1.14f
extern float g_constA17ED4;        // 0x00A17ED4  0.64f
extern float g_constA17ED0;        // 0x00A17ED0  -0.64f
extern float g_constA17ECC;        // 0x00A17ECC  0.13f
extern float g_constA17EC8;        // 0x00A17EC8  0.51f
extern float g_constA17B94;        // 0x00A17B94  -0.9f
extern float g_const992668;        // 0x00992668  -1.0f
extern double g_constA18740;      // 0x00A18740  0.66
// Double threshold 7200.0 shared by the two comparisons of 0x007155E0.
extern double g_constA17E90;       // 0x00A17E90  7200.0
// Constants and callees of 0x007D0380.
extern u32 g_entryTable0;         // 0x00A9F0DC
extern u32 g_entryTable1;         // 0x00A9F0E0
extern u32 g_entryTable2;         // 0x00A9F0E4
extern u32 g_entryTable3;         // 0x00A9F0E8
extern u32 g_entryTable4;         // 0x00A9F0EC
extern u32 g_entryTable5;         // 0x00A9F0F0
extern u32 g_slotOwner;           // 0x00EAEEB0
extern u32 g_nameTable;           // 0x00A75388 base of the per-slot name pointers
extern u32 g_formatSlot;          // 0x009434C4 formatter slot
extern float g_constA17D08;       // 0x00A17D08  0.83f
extern float g_constA17CF8;       // 0x00A17CF8  0.68f
extern float g_constA18458;       // 0x00A18458  0.47f
extern float g_constA17AAC;       // 0x00A17AAC
extern float g_constA18454;       // 0x00A18454
void Sub7D02C0(void *self);                        // 0x007D02C0 (self in esi)
bool Sub7D0330(void *self);                        // 0x007D0330 (self in eax, result in al)
void Sub7D0C10(void *self, void *arg);             // 0x007D0C10 (self in esi, arg in edi)
void Sub7D0CA0(void *self);                        // 0x007D0CA0 (argument in eax)
bool Sub7D0250(void *self);                        // 0x007D0250 (self in eax, result in al)
void Sub620770(u32 arg);                           // 0x00620770 (arg on the stack)
bool Sub4601E0(u32 key, void *registry, void *name, u32 *out); // 0x004601E0 (key in ecx, registry in edx, name and out on the stack)
// Slot tables and helper text of 0x007CECD0.
extern u32 g_slotTableA;          // 0x00EAFDD0
extern u32 g_slotTableB;          // 0x00EAFDD4
extern u32 g_slotTableC;          // 0x00EAFDD8
extern u32 g_entryTableA0;        // 0x00A9F0B8
extern u32 g_entryTableA1;        // 0x00A9F0BC
extern u32 g_entryTableA2;        // 0x00A9F0C0
extern u32 g_entryTableA3;        // 0x00A9F0C4
extern u32 g_entryTableA4;        // 0x00A9F0C8
extern u32 g_entryTableA5;        // 0x00A9F0CC
extern u32 g_entryTableA6;        // 0x00A9F0D0
extern u32 g_entryTableA7;        // 0x00A9F0D4
extern u32 g_entryTableA8;        // 0x00A9F0D8
extern u32 g_nameTableB;          // 0x00A753E0 base of the per-slot name pointers
// Callees of 0x007CECD0.
void Sub7CE9B0(void *self);                        // 0x007CE9B0 (self in esi)
bool Sub7CEA30(void *self);                        // 0x007CEA30 (self in eax, result in al)
void Sub7CF5C0(void *self, void *arg);             // 0x007CF5C0 (self in esi, arg in edi)
bool Sub7CEAE0(void *self);                        // 0x007CEAE0 (self in eax, result in al)
void Sub7CF660(void *self, void *arg);             // 0x007CF660 (self in eax, arg in ecx)
u32 Sub7BC940(void *mem, void *a, void *b, u32 c); // 0x007BC940
// Callees of 0x007F41B0.
void Sub7F3F30(void *self);                        // 0x007F3F30 (self in esi)
bool Sub7F4120(void *self);                        // 0x007F4120 (self in eax)
void Sub7F4C20(void *self, void *arg);              // 0x007F4C20 (self in esi, arg in edi)
u32 Sub849420(void *key, void *out);                // 0x00849420 (key in eax, out in esi)
// Callees of 0x007155E0.
s32 Sub71D760();                                   // 0x0071D760
u32 Sub749280(void *owner);                         // 0x00749280 (owner in ecx)
u32 Sub721470(void *out, const void *src);          // 0x00721470 (out in eax, src in ecx)
u32 Sub717B40(u32 index);                           // 0x00717B40 (index in ecx)
u8 Sub71D700();                                    // 0x0071D700 (result in al)
void Sub715280(void *record, void *cursor);         // 0x00715280 (record on the stack, cursor in edx)
void Sub715E00(void *self);                         // 0x00715E00
void Sub715E90(void *self, void *sub);              // 0x00715E90 (self in eax/edi, sub pushed)
void Sub716010(void *self);                         // 0x00716010
void Sub715B10(void *self);                         // 0x00715B10 (self in edi)
void Sub721250(void *slot);                         // 0x00721250 (slot in edx)
// Dispatch slots of the task state machine 0x00601550: two query functions
// called with 0 then 1 and compared with 1, and two request functions called
// with (state, handle, callback, out) whose result is compared with 1.
extern u32 g_queryFnA;             // 0x00943728
extern u32 g_queryFnB;             // 0x00943744
extern u32 g_requestFnA;           // 0x0094374C
extern u32 g_requestFnB;           // 0x00943750
// --- cont-task9 additions ---------------------------------------------------
extern u32 g_instanceCounter;    // 0x00A8CFE0  monotonically incremented per item
extern float g_constA17780;      // 0x00A17780  17.0f
extern float g_animTimeBase;     // 0x00EAFF04  zero in the image, set at runtime
// --- cont-task9 additions (00770D80 system update) --------------------------
extern u32 g_renderState;        // 0x00EC372C
extern u32 g_deviceTableD4;      // 0x00EC29D4
extern u32 g_mgrEC2A40;          // 0x00EC2A40
extern u32 g_mgrEC387C;          // 0x00EC387C
extern u32 g_bootMgrEC3734;      // 0x00EC3734
extern u8 g_flagEC3888;          // 0x00EC3888
extern u32 g_queueEC29F4;        // 0x00EC29F4
extern u32 g_wordEC2A10;         // 0x00EC2A10
extern u32 g_flagEC3880;         // 0x00EC3880
extern u32 g_sceneAlt;           // 0x00EAD0C8
extern u32 g_tableA5C7B4;        // 0x00A5C7B4
extern u32 g_counterEBBC40;      // 0x00EBBC40
extern float g_constA8CFE4;      // 0x00A8CFE4
extern double g_constA177E0;     // 0x00A177E0
extern u32 g_modeEAF4E8;         // 0x00EAF4E8
extern u32 g_bootFlagEAFA00;     // 0x00EAFA00
extern u32 g_renderAlt;          // 0x00EC375C
extern u32 g_tableA9C6CC;        // 0x00A9C6CC
}
