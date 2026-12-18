// ---------------------------------------------------------------------------
// boot.h - boot sequence globals and predicates (group boot of the B09-core
// partition).
//
// Method: docs/validation/decomp/2026-12-17/pilot/METHOD.md. Names follow the
// symbol map where it has one (io_ready_predicate, io_fail_predicate,
// board_task_callback) and are LIKELY role names otherwise.
// ---------------------------------------------------------------------------
#pragma once
#include "mkdx/core/Common.h"
namespace mkdx {
// IO/boot state pair tested by the two predicates (0x005F6E90/0x005F6ED0).
extern u8 g_ioFlag;                   // 0x00EC2488
extern u32 g_ioState;                 // 0x00EC2470
// Boot object and render context used by the board task callback.
extern void *g_bootObject;            // 0x00EABAA8
extern void *g_renderContext;         // 0x00EC29C4
// The sequence manager singleton ([0x00EAEE58], clSequenceManager per the
// pilot; only the address is established here).
extern void *g_sequenceManager;       // 0x00EAEE58
// Boot dispatch globals (0x008ED540 / 0x008ED5A0).
extern void *g_bootHookTable;         // 0x00EAFAD0
extern void *g_bootHook;             // 0x00EAFACC
extern u32 g_bootModuleBase;          // 0x00EABACC
extern void *g_bootContext;          // 0x00EAFA1C
extern void (*g_releaseHook)(u32, u32);   // 0x009431C0
extern void (*g_releaseHook2)(u32);       // 0x00943180
extern long long (*g_clockRead)(u32);       // 0x009433AC
extern void *g_renderOwner;           // 0x00EC2A04
extern void *g_renderClockOwner;      // 0x00EC2A00
// One node of the 0x008D5B10 bucket list: a 0x20-byte block header followed
// by the payload (the allocator returns node+0x20).
struct BootNode {
    u32 field00;                     // +0x00
    u32 field04;                     // +0x04
    u32 field08;                     // +0x08
    u32 field0C;                     // +0x0C
    u32 field10;                     // +0x10
    u32 field14;                     // +0x14  block size
    u32 field18;                     // +0x18
    u32 field1C;                     // +0x1C
};
// Owner of the bucket list: a head pointer at +0x00, 32 bucket heads at
// +0xD90, a bitmap at +0xD8C, the slot array at +0x0C and the tail node at
// +0xE00 (which overlaps bucketsD90[28], as in the lift).
struct BootListOwner {
    u32 head;                       // +0x00
    u32 field04;                    // +0x04
    u32 totalSize08;                // +0x08
    u32 slots0C[1];                  // +0x0C (indexed)
    u8 pad10[0xD7C];
    u32 bucketBitmap;                // +0xD8C
    u32 bucketsD90[32];              // +0xD90
    u32 fieldE00;                    // +0xE00 (overlaps bucketsD90[28])
};
// The 0x00A65xxx boot object touched by 0x004646C0 / 0x004684B0.
struct BootObject {
    bool CheckWindow();              // 0x00468430 (this in EAX)
    bool UpdateSequenceWindow();     // 0x004647A0 (this on the stack, ret 4)
    void UpdateStep(u8 arg1, u8 arg2);  // 0x004681D0 (this at [ebp+8], ret 0xC)

    u8 pad00[0xD94];
    u32 fieldD94;                    // +0xD94
    u32 padD98;                      // +0xD98
    u32 fieldD9C;                    // +0xD9C
    u32 fieldDA0;                    // +0xDA0
    u8 padDA4[0x0A];
    u8 fieldDAE;                     // +0xDAE
    u8 padDAF[0x01];
    u8 fieldDB0;                     // +0xDB0
    u8 fieldDB1;                     // +0xDB1
    u8 fieldDB2;                     // +0xDB2
    u8 fieldDB3;                     // +0xDB3
    u8 fieldDB4;                     // +0xDB4
    u8 fieldDB5;                     // +0xDB5
    u8 fieldDB6;                     // +0xDB6
    u8 fieldDB7;                     // +0xDB7
    u8 fieldDB8;                     // +0xDB8
    u8 padDB9[0x03];
    u32 fieldDBC;                    // +0xDBC
    u32 fieldDC0;                    // +0xDC0
    u32 fieldDC4;                    // +0xDC4
    u32 fieldDC8;                    // +0xDC8
    u32 fieldDCC;                    // +0xDCC
    u8 padDD0[0x100];
    u32 fieldED0;                    // +0xED0
    u32 fieldED4;                    // +0xED4
    u8 padED8[0x14];
    u32 fieldEEC;                    // +0xEEC
    u8 padEF0[0x0A];
    u8 fieldEFA;                     // +0xEFA
    u8 padEFB[0x45];
    u32 fieldF40;                    // +0xF40
    u32 fieldF44;                    // +0xF44
};
// 0x008ED540 - boot hook dispatcher (two stack args, cdecl).
u32 DispatchBootHook(u32 a, u32 b);
// 0x008ED5A0 - second boot hook dispatcher (one stack arg).
u32 DispatchBootHook2(u32 a);
// 0x008D59F0 - two-level bit bucket of a value (value in EAX, two out
// pointers on the stack).
u32 BitBucket(u32 value, u32 *bucketOut, u32 *indexOut);
// 0x008D5B10 - links a BootNode into the owner's bucket list.
void LinkBootNode(BootNode *node, BootListOwner *owner);
// 0x004684B0 - true when the elapsed clock delta reaches 0x1EC30 ticks.
bool CheckElapsed(BootObject *self);
// 0x004646C0 - per-frame boot state update of the 0x00A65xxx object.
void UpdateBootObject(BootObject *self);
// 0x008D5D90 - boot list helper called by both dispatchers.
u32 Sub8D5D90(u32 ctx, u32 a, u32 b);
void Sub465BC0(BootObject *self);     // 0x00465BC0
void Sub466FC0(BootObject *self);     // 0x00466FC0
void Sub4675D0(BootObject *self);     // 0x004675D0
void Sub4676E0(BootObject *self);     // 0x004676E0
void Sub467750();                    // 0x00467750
void Sub467A00(BootObject *self);     // 0x00467A00
void Sub467B30(BootObject *self);     // 0x00467B30
bool Sub802B80();                    // 0x00802B80
void Sub8885D0(u32 a, void *b, u32 c, u32 d);  // 0x008885D0
// 0x005F6E90 - true when the IO state is one of 2..4.
bool IoReadyPredicate();
// 0x005F6ED0 - false when the IO flag is clear and the state is 1..4.
bool IoFailPredicate();
// 0x00464690 - true when the sequence manager state is 4..8 or 0x39.
bool SequenceReady();
// Board task callback object (0x00604920): a per-object counter and the
// list head at +0xB84.
struct BoardTask {
    void Run();                       // 0x00604920 (this in ECX)
    u32 field70;                      // +0x70
    u8 pad74[0xB10];
    u32 fieldB84;                     // +0xB84
};
// Gate object of 0x00766F80.
struct SequenceGate {
    void Update();                    // 0x00766F80 (this in ECX)
    u32 field28;                      // +0x28
};
// Boot string/config helpers used by 0x004681D0 (outside this batch).
void StringTripleDtor(void *triple);                          // 0x00850B00
void FileSaveInit(void *object);                              // 0x008504D0
u32 StringResetSmall(void *object);                           // 0x00850650
void FileSaveFinalize(void *object);                          // 0x00850560
void StringDtor(void *string);                                // 0x00404710
void AssetBootLimitLoad(void *a, void *b, u32 stamp, u32 c, u32 d);  // 0x0071DDF0
void Sub464670(u32 a, u32 b);                                 // 0x00464670
void LogEnabled(void *category, u32 level);                   // 0x00830D10
extern void *g_sequenceState;        // 0x00EC29C8
// 0x008D5890 - split the head block of the owner's free list (out in EAX,
// size in EDX, owner/node/flag on the stack).
void SplitBootBlock(BootListOwner *owner, u32 *out, u32 size, u32 fromStart);
// 0x008D5C90 - find and take a free block (owner/start/out on the stack).
u32 FindBootBlock(BootListOwner *owner, u32 size, u32 *bucketOut);
// 0x008D57B0 - merge a node into its neighbour (ECX = node, EDX = neighbour).
void RelinkBootNode(BootNode *node, BootNode *neighbour);
// 0x008D5A60 - unlink a node from its bucket list.
void UnlinkBootNode(BootNode *node, BootListOwner *owner);
// Debug print slot used by 0x008D5D90 ("unko %p %d" at 0x009480EC).
extern int (*g_debugPrint)(const char *format, ...);  // 0x009434C8
// 0x008D5D90 - boot list helper called by both dispatchers.
u32 AllocateBootBlock(BootListOwner *owner, u32 size, u32 align);
// Stream helpers of 0x0046A2E0 (outside this batch).
void StreamIosInit(void *stream);                          // 0x0046A5D0
void StreamInsertCStr(void *stream, const char *text);     // 0x0046B0A0
void NetworkHelper(void *self, void *stream);              // 0x0046A670
void OStringStreamInit(void *stream);                      // 0x0046A4D0
u32 FormatWideMessage(void *self, u32 *text);              // 0x0046A2E0
// ---------------------------------------------------------------------------
// Boot notice gate 0x00762590: the DataStay -> Title/Notice/Logo request.
// The globals are the ones the boot-sequence notes name (clItemManager at
// [0xEAEE9C], the clTaskBase singleton at [0xEC3748], the offline mode byte
// at [0xEAD0D0]); field roles marked LIKELY.
// ---------------------------------------------------------------------------
extern void *g_itemManager;          // 0x00EAEE9C
extern void *g_taskBase;             // 0x00EC3748
extern u8 g_offlineMode;             // 0x00EAD0D0
extern void *g_renderGlobal;         // 0x00EC2A08 (also declared in CHandle.h)
struct ItemManagerMirror {
    u8 pad00[0x5C9];
    u8 downloadActive;               // +0x5C9  download/update entry active
};
struct TaskBaseMirror {
    u8 pad00[0x1C];
    u32 mode;                        // +0x1C
};
struct SequenceManagerMirror {
    u8 pad00[0x40];
    u32 pending;                     // +0x40  next sequence request
};
void BootNoticeGate();               // 0x00762590
// Notice block helpers of 0x00762590 (outside this batch).
void NoticeInit(void *out, u32 a, u32 b);                                  // 0x0075F540 (out in EDX)
void NoticeApply(void *info, u32 zero, float a, float b, float c, float d); // 0x00849910 (ECX/EDX args)
// ---------------------------------------------------------------------------
// Boot record clear 0x007B8240.
// ---------------------------------------------------------------------------
extern u32 g_logFlags;               // 0x00EC3858  bit 0 gates the log setup
extern void *g_logObject;            // 0x00EC3860
extern void *g_bootRecord;           // 0x00EC3738
extern void *g_sceneManager;         // 0x00EAEE6C  (clSceneManager per the type corpus)
// Object whose vtable is called indirectly by 0x007B8240 (vtable +0x14).
struct BootDispatchable {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void Notify(u32 a, u32 b);   // vtable +0x14
};
// Mirror of the clSceneManager global (only the fields read here).
struct SceneManagerMirror {
    u8 pad00[0x14];
    void *wholeScene;                // +0x14  clWholeScene*
};
// Mirror of the whole-scene sub-object reached from it.
struct WholeSceneMirror {
    u8 pad00[0x450];
    void *dispatcher;                // +0x450
    u16 field480;                    // +0x480
    u8 field482;                     // +0x482
};
// The 0x185-byte boot state record cleared by 0x007B8240 (this in EDI).
struct BootRecord {
    void Clear();                    // 0x007B8240

    u8 pad00[0x40];
    u32 request;                     // +0x40
    u8 pad44[0x08];
    u32 field4C;                     // +0x4C
    u8 pad50[0x09];
    u8 flag59;                       // +0x59
    u8 pad5A[0x02];
    u32 field5C;                     // +0x5C
    u8 pad60[0xD0];
    u32 field130;                    // +0x130
    u8 pad134[0x4A];
    u8 field17E;                     // +0x17E
    u8 pad17F[0x05];
    u8 field184;                     // +0x184
};
// Alias of the /GS security check 0x008C68A1 under a name the self-check can
// resolve (Common.h declares the same VA as SecurityCheckCookie).
void CookieCheck(u32 cookie);
// CRT/utility helpers of 0x007B8240 (outside this batch).
int RegisterExitHandler(void *fn);                      // 0x008C6AED (_onexit-style)
void LogEmit(void *self, u32 level, void *module, u32 line);  // 0x00868D60 (this in ESI)
// ---------------------------------------------------------------------------
// Clock validator 0x006043A0 and error queue 0x006095C0.
// ---------------------------------------------------------------------------
extern void *g_errorQueue;           // 0x00AAAC3C
extern void *g_committedScene;       // 0x00EC372C
extern void *(*g_localtime)(const void *time);  // 0x009433A0
// ---------------------------------------------------------------------------
// BootContent - the 0x1644-byte object constructed by 0x008026F0 (Pimpl
// group): a 0x60-byte head, a 12-entry table of 0x1C-byte blocks at +0x1420
// and a 0x24-byte tail. Role not established; every offset is exact.
// ---------------------------------------------------------------------------
struct BootContent {
    void Initialize();               // 0x008026F0 (this at [ebp+8], held in EDI)
    u32 field0;                  // +0x0
    u32 field4;                  // +0x4
    u32 field8;                  // +0x8
    u32 fieldC;                  // +0xC
    u32 field10;                 // +0x10
    u32 field14;                 // +0x14
    u32 field18;                 // +0x18
    u32 field1C;                 // +0x1C
    u32 field20;                 // +0x20
    u32 field24;                 // +0x24
    u32 field28;                 // +0x28
    u32 field2C;                 // +0x2C
    u32 field30;                 // +0x30
    u16 field34;                 // +0x34
    u8 pad36[0x2];
    u32 field38;                 // +0x38
    u32 field3C;                 // +0x3C
    u8 field40;                  // +0x40
    u8 pad41[0x3];
    u32 field44;                 // +0x44
    u8 pad48[0x4];
    u32 field4C;                 // +0x4C
    u32 field50;                 // +0x50
    u32 field54;                 // +0x54
    u32 field58;                 // +0x58
    u16 field5C;                 // +0x5C
    u8 field5E;                  // +0x5E
    u8 pad5F[0x1385];
    u32 field13E4;               // +0x13E4
    u8 pad13E8[0x38];
    u8 block0_00;                // +0x1420
    u8 pad1421[0xF];
    u32 block0_10;               // +0x1430
    u32 block0_14;               // +0x1434
    u8 pad1438[0x4];
    u8 block1_00;                // +0x143C
    u8 pad143D[0xF];
    u32 block1_10;               // +0x144C
    u32 block1_14;               // +0x1450
    u8 pad1454[0x4];
    u8 block2_00;                // +0x1458
    u8 pad1459[0xF];
    u32 block2_10;               // +0x1468
    u32 block2_14;               // +0x146C
    u8 pad1470[0x4];
    u8 block3_00;                // +0x1474
    u8 pad1475[0xF];
    u32 block3_10;               // +0x1484
    u32 block3_14;               // +0x1488
    u8 pad148C[0x4];
    u8 block4_00;                // +0x1490
    u8 pad1491[0xF];
    u32 block4_10;               // +0x14A0
    u32 block4_14;               // +0x14A4
    u8 pad14A8[0x4];
    u8 block5_00;                // +0x14AC
    u8 pad14AD[0xF];
    u32 block5_10;               // +0x14BC
    u32 block5_14;               // +0x14C0
    u8 pad14C4[0x4];
    u8 block6_00;                // +0x14C8
    u8 pad14C9[0xF];
    u32 block6_10;               // +0x14D8
    u32 block6_14;               // +0x14DC
    u8 pad14E0[0x4];
    u8 block7_00;                // +0x14E4
    u8 pad14E5[0xF];
    u32 block7_10;               // +0x14F4
    u32 block7_14;               // +0x14F8
    u8 pad14FC[0x4];
    u8 block8_00;                // +0x1500
    u8 pad1501[0xF];
    u32 block8_10;               // +0x1510
    u32 block8_14;               // +0x1514
    u8 pad1518[0x4];
    u8 block9_00;                // +0x151C
    u8 pad151D[0xF];
    u32 block9_10;               // +0x152C
    u32 block9_14;               // +0x1530
    u8 pad1534[0x4];
    u8 block10_00;               // +0x1538
    u8 pad1539[0xF];
    u32 block10_10;              // +0x1548
    u32 block10_14;              // +0x154C
    u8 pad1550[0x4];
    u8 block11_00;               // +0x1554
    u8 pad1555[0xF];
    u32 block11_10;              // +0x1564
    u32 block11_14;              // +0x1568
    u8 pad156C[0x4];
    u32 field1570;               // +0x1570
    u8 pad1574[0x8];
    u32 field157C;               // +0x157C
    u8 pad1580[0x2C];
    u32 field15AC;               // +0x15AC
    u8 pad15B0[0x70];
    u32 field1620;               // +0x1620
    u32 field1624;               // +0x1624
    u32 field1628;               // +0x1628
    u32 field162C;               // +0x162C
    u32 field1630;               // +0x1630
    u32 field1634;               // +0x1634
    u32 field1638;               // +0x1638
    u32 field163C;               // +0x163C
    u32 field1640;               // +0x1640
};
// Field setter used by 0x008026F0 (writes [object+4]).
void SetObjectField4(void *object, u32 value);            // 0x00738F00
// All.Net auth result mapper called by 0x008026F0.
u32 AuthResultMessageId(void *service);                   // 0x004018A0
extern void *g_amcusService;         // 0x00EC29FC
// The calendar record the validator reads (standard tm layout).
struct GuestTm {
    s32 sec;                         // +0x00
    s32 min;                         // +0x04
    s32 hour;                        // +0x08
    s32 mday;                        // +0x0C
    s32 mon;                         // +0x10
    s32 year;                        // +0x14
    s32 wday;                        // +0x18
    s32 yday;                        // +0x1C
    s32 isdst;                       // +0x20
};
// The E-code queue object (this in EDI): five-entry recent ring plus cursor.
struct ErrorQueue {
    bool Emit(u32 code);             // 0x006095C0 (this in EDI, code in EBX)

    u8 pad00[0x38];
    u32 cursor;                      // +0x38
    u32 recent[5];                   // +0x3C
};
// Minimal mirror of [0x00EC2A08] as used by the error queue.
struct RenderGlobalMirror {
    u8 pad00[0x190];
    void *owner190;                  // +0x190
    u8 pad194[0x04];
    u8 flag198;                      // +0x198
    u8 pad199[0x08];
    u8 flag1A1;                      // +0x1A1
};
// CRT-facing clock helpers (outside this batch; names from the symbol map).
void ClockRead(void *self, GuestTm *tm, u32 flags);         // 0x00854810 (this in ECX)
void ClockNormalize();                                          // 0x00854600 (stamp in EDX:EAX)
void ClockTimeArithmetic(void *out, s32 year, s32 mon, s32 day, s32 hour, s32 min);  // 0x008544C0 (out in EDI, year in EAX)
void ClockSetLocalTime(void *tm);                           // 0x00854890
bool ErrorQueueEmit(ErrorQueue *queue, u32 code);           // 0x006095C0 (this in ECX)
void TimestampRecordInsert(u32 *record, u32 slot);          // 0x006000D0
void BookkeepingSave(void *slot);                          // 0x005FD3A0
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// FileSaveSystem - the boot file-save / block-allocator object constructed by
// 0x00463E20 (this in ECX, held in ESI). Its +0xD8C/+0xD90 region is the same
// allocator view that BootListOwner mirrors from the 0x008D5xxx functions.
// Fields are exact offsets; roles are LIKELY.
// ---------------------------------------------------------------------------
struct FileSaveSystem {
    void Init();                      // 0x00463E20 (this in ECX)

    u32 field00;                      // +0x00
    u8 pad04[0xD84];
    u32 fieldD88;                     // +0xD88
    u32 fieldD8C;                     // +0xD8C
    u32 fieldD90;                     // +0xD90  heap base (malloc 0x19000)
    u32 fieldD94;                     // +0xD94
    u32 fieldD98;                     // +0xD98
    u32 fieldD9C;                     // +0xD9C
    u32 fieldDA0;                     // +0xDA0
    u32 fieldDA4;                     // +0xDA4
    u32 fieldDA8;                     // +0xDA8
    u32 fieldDAC;                     // +0xDAC
    u8 fieldDAE;                      // +0xDAE
    u8 padDAF[0x07];
    u16 fieldDB6;                     // +0xDB6
    u8 fieldDB8;                      // +0xDB8
    u8 padDB9[0x07];
    u32 fieldDC0;                     // +0xDC0
    u32 fieldDC4;                     // +0xDC4
    u8 padDC8[0x108];
    u32 fieldED0;                     // +0xED0
    u32 fieldED4;                     // +0xED4
    u8 padED8[0x08];
    u32 fieldEE0;                     // +0xEE0
    u32 fieldEE4;                     // +0xEE4
    u32 fieldEE8;                     // +0xEE8
    u8 padEEC[0x0D];
    u16 fieldEF9;                     // +0xEF9
    u8 padEFB[0x39];
    u32 fieldF34;                     // +0xF34
    u8 padF38[0x08];
    u32 fieldF40;                     // +0xF40
    u32 fieldF44;                     // +0xF44
};
// Helpers of 0x00463E20 (outside this batch).
void Sub469800(void *self, void *arg);   // 0x00469800
void Sub46B410(void *arg);               // 0x0046B410
void Sub4B6870(u32 code);                // 0x004B6870
void Sub4BB190(void *string);            // 0x004BB190
void Sub806010(void *string);            // 0x00806010
void Sub835320(void *a, void *b);        // 0x00835320
void Sub835AA0(void *a, void *b, void *c);  // 0x00835AA0
void Sub835BA0(void *a, void *b);        // 0x00835BA0
void Sub850920(void *string);           // 0x00850920
void Sub850A20(void *a, u32 b, void *c); // 0x00850A20
extern void *g_helper678;             // 0x00944678
extern void *g_helper67C;             // 0x0094467C
extern u8 g_messageBuffer[];           // 0x00EAB8A0
// Screenshot/system-config object of 0x00405740 (this on the stack, stdcall
// ret 4; held in EBX). The string at +0xC is "ScreenShot"; the 0x550/0x300 pair
// is the requested capture size (LIKELY); +4 receives the LAGUAGE_ID cell.
// ---------------------------------------------------------------------------
struct GuestString {
    char *buffer;                     // +0x00
    u8 pad04[0x0C];
    u32 size;                         // +0x10
    u32 capacity;                     // +0x14
};
// The 0x48-byte CSV storage block allocated by 0x00405740 (via operator new).
// Roles LIKELY: +0 is a loaded flag, the tail fields are string bookkeeping.
struct CsvBlock {
    u8 flag00;                        // +0x00
    u8 pad01[0x03];
    u32 field04;                      // +0x04
    u8 pad08[0x0C];
    u32 field14;                      // +0x14
    u32 field18;                      // +0x18
    u8 pad1C[0x04];
    u32 field20;                      // +0x20
    u32 field24;                      // +0x24
    u32 field28;                      // +0x28
};
// A clCSVObject temporary: vtable 0x00A10210 at +0, storage block at +4.
struct CsvObject {
    void *vtable;                     // +0x00
    CsvBlock *block;                  // +0x04
};
struct ScreenshotConfig {
    void Init();                      // 0x00405740 (this at [ebp+8], ret 4)

    u32 flags00;                      // +0x00
    u32 languageId04;                 // +0x04
    u32 field08;                      // +0x08
    u32 field28;                      // +0x28
    u32 field2C;                      // +0x2C
    u32 field30;                      // +0x30
    u32 field34;                      // +0x34
    u32 field38;                      // +0x38
};
// clCSVObject helpers called by 0x00405740 (guest ABIs are custom; the real
// argument registers are noted at each call site).
void CsvObjectLoad(CsvObject *csv, const char *path);   // 0x00833920 (path in EDX)
s32 CsvColumnIndex(CsvObject *csv, GuestString *header); // 0x008342B0 (header in ECX, csv on stack)
void CsvGetIntCell(s32 *out, s32 column);               // 0x008359A0 (key in ECX, out/column on stack)
void StringBufferRelease(CsvBlock *block);              // 0x00834E00 (block in ESI)
// ---------------------------------------------------------------------------
// Table dispatch object of 0x008EA880 (this in ECX, argument object on the
// stack, ret 4). The class is a role name: the symbol map has no class for it.
// Two internal dispatch objects are reached at +0x34 (slots 0x04/0x0C/0x18/
// 0x1C) and +0x78 (slots 0x38/0x3C); slot roles are not established.
// ---------------------------------------------------------------------------
struct TableDispatchArg {
    u32 index00;                      // +0x00
    u8 pad04[0x08];
    u32 mode0C;                       // +0x0C
    u8 pad10[0x0C];
    u32 field1C;                      // +0x1C
};
struct TableDispatch {
    u32 DispatchStep(TableDispatchArg *arg);  // 0x008EA880 (this in ECX)

    u8 pad00[0x30];
    u32 field30;                      // +0x30  table owner
    u32 field34;                      // +0x34  dispatch object A
    u8 pad38[0x06];
    u8 flag3E;                        // +0x3E  one-shot init flag
    u8 pad3F[0x01];
    u32 field40[3];                   // +0x40
    u32 field4C;                      // +0x4C
    float field50[3];                 // +0x50
    u8 pad5C[0x04];
    u32 field60;                      // +0x60
    u32 field64;                      // +0x64
    u32 field68;                      // +0x68
    u32 field6C;                      // +0x6C
    u32 field70;                      // +0x70
    u32 field74;                      // +0x74
    u32 field78;                      // +0x78  dispatch object B
};
// Guest memcpy thunk (0x008C6E50).
void MemoryCopy(void *dst, const void *src, size_t n);  // 0x008C6E50
// Float constant 1.0f read by the short-record path of 0x008EA880.
extern float g_dispatchOne;           // 0x0094679C
// The embedded online-connect request block at the head of BootObject
// (0x00..0x30), initialised by the state-2 arm of 0x00465BC0. Roles LIKELY.
struct OnlineRequest {
    u32 req00;                       // +0x00  request type (1 = connect)
    u32 req04;                       // +0x04
    u8 req08;                        // +0x08
    u8 pad09[0x01];
    u8 req0A;                        // +0x0A
    u8 pad0B[0x01];
    u32 req0C;                       // +0x0C
    u32 req10;                       // +0x10
    u32 req14;                       // +0x14
    u32 req18;                       // +0x18
    u32 req1C;                       // +0x1C
    u32 req20;                       // +0x20
    u32 req24;                       // +0x24
    u32 req28;                       // +0x28
    u32 req2C;                       // +0x2C
    u32 req30;                       // +0x30
};
void Sub835AA0(void *a, void *b, void *c, void *d);  // 0x00835AA0 (custom ABI)
// ---------------------------------------------------------------------------
// Helpers of the online/auto-control state machine 0x00465BC0. Each VA is the
// direct call target in the lift; the names are role names (the symbol map has
// none for most of them), the VA is exact.
// ---------------------------------------------------------------------------
bool Sub4015C0(void *self);          // 0x004015C0 (aligned with core/Common.h)
uint32_t Sub401660(void *object);        // 0x00401660 (aligned with core/Common.h)
u32 Sub461EE0();                      // 0x00461EE0
u32 Sub4627C0();                      // 0x004627C0
u32 Sub462830();                      // 0x00462830
u32 Sub462AF0();                      // 0x00462AF0
u32 Sub462DD0();                      // 0x00462DD0
u32 Sub4630F0(void *owner);            // 0x004630F0
u32 Sub464840(void *self);             // 0x00464840
u32 Sub469260(void *out);              // 0x00469260
u32 Sub469640(void *list);             // 0x00469640
u32 Sub469670(void *entry);            // 0x00469670
u32 Sub4697A0(void *list, void *out, void *value);  // 0x004697A0
u32 Sub46C7D0(void *share);            // 0x0046C7D0
u32 Sub46C820(void *share);            // 0x0046C820
u32 Sub46C910(void *share);            // 0x0046C910
u32 Sub480280(void *link);             // 0x00480280
void Sub4806C0();                     // 0x004806C0
u32 Sub480730(void *link);             // 0x00480730
u32 Sub480EB0(void *link);             // 0x00480EB0
u32 Sub483E50(void *object);           // 0x00483E50
u32 Sub484080(void *object);           // 0x00484080
u32 Sub5FE0E0(void *self);             // 0x005FE0E0
u32 Sub5FE120(void *self, float scale);  // 0x005FE120
u32 Sub5FE170(void *self);             // 0x005FE170
u32 Sub6FD870(void *owner, u32 kind);  // 0x006FD870
u32 Sub6FD8D0(void *owner, u32 kind);  // 0x006FD8D0
u32 Sub6FE0D0(void *owner);            // 0x006FE0D0
u32 Sub6FE120(void *owner);            // 0x006FE120
u32 Sub6FE170(void *owner);            // 0x006FE170
u32 Sub6FE4B0(void *owner, void *out, u32 one);  // 0x006FE4B0
u32 Sub71AF60(void *service);          // 0x0071AF60
u32 Sub71F4C0();                     // 0x0071F4C0
void ReleaseThreadSlot();             // 0x0046A370
void Sub468E30(void *out);            // 0x00468E30
void Sub468990(void *list);           // 0x00468990
void Sub71B050(void *owner, void *arg);  // 0x0071B050
void Sub71AFA0(void *owner, void *arg);  // 0x0071AFA0
u32 Sub71F530(void *service);          // 0x0071F530
u32 Sub71F560();                      // 0x0071F560
u32 Sub720190(void *object);          // 0x00720190
u32 Sub720310(void *owner, void *object);  // 0x00720310
u32 Sub720340(void *object);          // 0x00720340
u32 Sub830E90(const char *message, u32 level);  // 0x00830E90
}
