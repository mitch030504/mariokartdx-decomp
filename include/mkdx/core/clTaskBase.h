// ---------------------------------------------------------------------------
// clTaskBase.h - the clTaskBase slice of the B09-core partition.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// clTaskBase is the task/manager node at the centre of the subsystem: a
// vtable at +0x00, a task kind at +0x04, intrusive-list links at +0x0C/+0x10,
// state words in the 0xF0-0x108 band and a name buffer from +0x10C. The
// symbol map files every function below under "clTaskBase"; where the lift
// clearly builds a different object shape (a mip table, a named block, a big
// buffer, task parameters) the struct is separate and named after that role.
// Class identities beyond xelib::clTaskBase are not established by the
// evidence; vtable constants are written verbatim where they appear.
//
// Every member carries its guest byte offset as `// +0xNN`; the self-check
// resolves member names through those comments.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// clTaskBase - xelib::clTaskBase (RTTI, vtable 0x00A101D0, 7 slots).
// One layout mirror for the task-node family; overlapping offsets are unions
// because different phases reuse the same bytes with different types.
// ---------------------------------------------------------------------------
struct clTaskBase {
    union {
        u32 field00;      // +0x00
        void *vtable;     // +0x00
        u8 field00b;      // +0x00
    };
    union {
        u32 kind;         // +0x04  task kind (0x0E in the node ctor)
        u32 field04;      // +0x04
        void *sub04;      // +0x04  sub-object owned by the node
        float field04f;   // +0x04
        u8 field04b;      // +0x04
    };
    union {
        u32 field08;      // +0x08
        u8 field08b;      // +0x08
    };
    union {
        u32 field0C;      // +0x0C
        void *listPrev;   // +0x0C  intrusive-list previous link
    };
    union {
        u32 field10;      // +0x10
        void *listNext;   // +0x10  intrusive-list next link
    };
    u32 field14;          // +0x14
    union {
        u32 field18;      // +0x18
        u16 field18w;     // +0x18
    };
    union {
        u32 field1C;      // +0x1C
        u8 field1Cb;      // +0x1C
    };
    u32 field20;          // +0x20
    u32 field24;          // +0x24
    union {
        u32 field28;      // +0x28
        u16 field28w;     // +0x28
    };
    u8 field29b;          // +0x29
    union {
        u32 field2C;      // +0x2C
        u8 field2Cb;      // +0x2C
        struct {
            u8 pad2D;     // +0x2C
            u8 field2Db;  // +0x2D
        };
    };
    u32 field30;          // +0x30
    union {
        u32 field34;      // +0x34
        float field34f;   // +0x34
        u8 field34b;      // +0x34
    };
    union {
        u32 field38;      // +0x38
        u16 field38w;     // +0x38
        u8 field38b;      // +0x38
        void *sub38;      // +0x38
        float field38f;   // +0x38
    };
    u8 field39b;          // +0x39
    union {
        u32 field3C;      // +0x3C
        u8 field3Cb;      // +0x3C
        float field3Cf;   // +0x3C
    };
    union {
        u32 field40;      // +0x40
        float field40f;   // +0x40
    };
    union {
        u32 field44;      // +0x44
        u16 field44w;     // +0x44
        u8 field44b;      // +0x44
    };
    union {
        u32 field48;      // +0x48
        u8 params48[0x50]; // +0x48  embedded TaskParams block
    };
    u32 field4C;          // +0x4C
    union {
        u32 field50;      // +0x50
        u8 field50b;      // +0x50
    };
    u32 field54;          // +0x54
    union {
        u32 field58;      // +0x58
        u8 field58b;      // +0x58
    };
    u8 field59b;          // +0x59
    u32 field5C;          // +0x5C
    u32 field60;          // +0x60
    union {
        u32 field64;      // +0x64
        u8 field64b;      // +0x64
    };
    u8 field75b;          // +0x75
    u32 field68;           // +0x68  std::string-like { ptr, cap, size }
    u32 field6C;           // +0x6C
    u32 field70;           // +0x70
    u32 field74;          // +0x74
    u32 field78;          // +0x78
    u32 field7C;          // +0x7C
    u32 field80;          // +0x80
    u32 field84;          // +0x84
    u32 field88;          // +0x88
    u32 field90;          // +0x90
    u32 fieldA8;          // +0xA8
    u32 fieldAC;          // +0xAC
    u32 fieldA80;         // +0xA80
    u32 fieldA7C;         // +0xA7C
    u32 fieldB0;          // +0xB0
    union {
        u32 field94;      // +0x94
        u16 field94w;     // +0x94
    };
    union {
        u32 field8C;      // +0x8C
        u8 field8Cb;      // +0x8C
    };
    union {
        u32 field98;      // +0x98
        u16 field98w;     // +0x98
    };
    u32 field9C;          // +0x9C
    u32 fieldA0;          // +0xA0
    union {
        u32 fieldA4;      // +0xA4
        u8 fieldA4b;      // +0xA4
    };
    u32 fieldB4;          // +0xB4
    u32 fieldB8;          // +0xB8
    u32 fieldBC;          // +0xBC
    u32 fieldC0;          // +0xC0
    u32 fieldC40;         // +0xC40
    u32 fieldC4;          // +0xC4
    u32 fieldC8;          // +0xC8
    u32 fieldD8;          // +0xD8
    u32 fieldE8;          // +0xE8
    u32 fieldEC;          // +0xEC
    u32 fieldF0;          // +0xF0
    u32 fieldF4;          // +0xF4
    u32 fieldF8;          // +0xF8
    u32 fieldFC;          // +0xFC
    u32 field100;         // +0x100
    u32 field104;         // +0x104
    u32 field108;         // +0x108
    u32 field120;         // +0x120
    u32 field130;         // +0x130
    u32 field15C;         // +0x15C
    u32 field160;         // +0x160
    u32 field1A0;         // +0x1A0
    u32 field728;         // +0x728
    u32 field72C;         // +0x72C
    u32 field95C;         // +0x95C
    u8 field977b;         // +0x977
    u32 fieldF18;         // +0xF18
    u32 fieldF1C;         // +0xF1C
    u16 fieldF2Ew;        // +0xF2E
    u8 fieldF2Fb;         // +0xF2F
    union {
        u32 field124;     // +0x124
        u16 field124w;    // +0x124
    };
    u32 field128;         // +0x128
    u32 field10C;         // +0x10C  start of the name buffer
    union {
        u32 field114;     // +0x114
        u8 field114b;     // +0x114
    };
    u8 field11Bb;         // +0x11B
    u8 field11Cb;         // +0x11C
    u8 field244b;         // +0x244
    u32 field32C;         // +0x32C
    u32 field330;         // +0x330
    u32 field334;         // +0x334
    u32 field338;         // +0x338
    u32 field33C;         // +0x33C
    u32 field344;         // +0x344
    u32 field348;         // +0x348
    u32 field34C;         // +0x34C
    u32 field350;         // +0x350
    u32 field354;         // +0x354
    u32 field178;         // +0x178
    u8 field184b;         // +0x184
    u32 field184;         // +0x184
    u32 field188;         // +0x188
    u32 field198;         // +0x198
    u32 field19C;         // +0x19C
    u32 field370;         // +0x370
    u32 field420;         // +0x420
    u32 field3B4;         // +0x3B4
    u32 field3B8;         // +0x3B8
    u16 field3BCw;        // +0x3BC
    u32 fieldD0;          // +0xD0
    union {
        u32 fieldD4;      // +0xD4
        u8 fieldD4b;      // +0xD4
    };
    u32 fieldDF4;         // +0xDF4
    u8 fieldDF8b;         // +0xDF8
    u32 fieldDFC;         // +0xDFC
    u32 field738;         // +0x738
    u32 fieldC28;         // +0xC28
    u32 fieldC2C;         // +0xC2C
    u8 fieldC30b;         // +0xC30
    u32 fieldC34;         // +0xC34
    u32 fieldC38;         // +0xC38
    u32 field2558;        // +0x2558
    u32 field255C;        // +0x255C
    u32 field2564;        // +0x2564
    u32 field2568;        // +0x2568
    u32 field256C;        // +0x256C
    u32 fieldC44;         // +0xC44
    u32 fieldC7880;       // +0xC7880
    u32 fieldC7884;       // +0xC7884
    u8 fieldC78ECb;       // +0xC78EC
    u32 fieldEE8;         // +0xEE8
    u32 fieldEEC;         // +0xEEC
    u32 fieldEF8;         // +0xEF8
    u32 fieldEFC;         // +0xEFC
    union {
        u32 fieldF00;     // +0xF00
        u16 fieldF00w;    // +0xF00
    };
    u8 fieldF18b;         // +0xF18

    void InitTaskNode();                 // 0x005E5080
    void BumpWorkCounter();              // 0x005FDFE0
    void ResetState(u32 value);          // 0x00601A50
    bool TryStartStageA(u32 arg);        // 0x006019A0
    s32 TryStartStageB();                // 0x00601A00
    bool StartPlatformTask();            // 0x006034A0
    void InitRecords();                  // 0x006CF780
    void CreateSubObject();              // 0x00676670
    void InitFileResource();             // 0x006AC7B0
    bool CheckLobbyState();              // 0x00605140
    void Init_9BAD28();                  // 0x006093D0
    void Init_9BB4E4();                  // 0x006119D0
    void Init_9BC4F4();                  // 0x0061BA50
    void Init_9F420C();                  // 0x00747E80
    void Init_9FA4FC();                  // 0x00795090
    void Init_9F5F94();                  // 0x0076DBA0
    void Init_9F6024();                  // 0x0076E310
    void Init_9F60A0();                  // 0x0076E9C0
    void Init_A04AC4(u32 arg);           // 0x007CEB50
    void Init_9D8940();                  // 0x006900E0
    void Init_9DA024();                  // 0x006A0E60
    void FlushActiveSub();              // 0x00401190
    s32 QuerySlot();                    // 0x00672700
    bool IsPlayDemoTag(const char *tag);// 0x0061B0A0
    void ClampPair(u32 value);          // 0x005FFB90
    void Init_832470();                 // 0x00832470
    void InitTaskObject(void *arg);      // 0x00668DF0
    void SyncRenderState();             // 0x00608DA0
    void StartIfReady(void *request);   // 0x00725070
    void InitStateBand();              // 0x00601360
    bool SyncSubState();               // 0x006725E0
    void ResetBootState();             // 0x006020E0
    void InitTaskPools();              // 0x00690430
    void EnsureSubObject();            // 0x0079A520
    void Init_A0F7D0();                // 0x00820670
    void Init_A0F824();                // 0x00821570
    void Init_9BAE60();                // 0x0060B590
    bool AppendEntry();               // 0x00602310
    void DestroyTaskNode();           // 0x00795600
    void Init_9F4924();               // 0x00754F50
    void Init_A112F0();               // 0x0084C9C0
    void StepState();                 // 0x00804200
    void Init_9BC730();               // 0x00620320
    bool StopSequence();              // 0x008571A0
    bool PollStateGate();             // 0x00672520
    void Init_9F5F28();               // 0x0076D3B0
    void CreateCallbackNode();        // 0x008207D0
    bool StepModeState(u32 arg);      // 0x00610590
    void UpdateBootState();           // 0x007B8360
    void Init_A09F28();               // 0x008007C0
    void Init_9ECD84();               // 0x006F6EF0
    void Init_9EE904();               // 0x00721550
    void FillFreeSlot();              // 0x007CFFB0
    void Init_9ED7D8();               // 0x006FC100
    void AddBaseToPointers(u32 base); // 0x00870E60
    void EnsureSubNodes();            // 0x006A6FF0
    void BuildSlotTable();            // 0x00723600
    void Init_A0DEC4();               // 0x008014D0
    void UpdateSlotOwners(u8 flag);   // 0x0060F450
    void Init_9F988C();               // 0x0078C6C0
    void Init_9D89B0();               // 0x00690D30
    void ProgramEffectTable();        // 0x006A4CE0
    void BuildEntryRecord(void *source); // 0x00635D10
    void UpdateEffectState(u32 index, float value); // 0x0076B6A0
    void SelectLevel(u32 id);         // 0x006CF590
    void Init_9EEED0();               // 0x00724380
    void Init_9EF0C8();               // 0x00725570
    void DispatchPhaseHandler();      // 0x00604CF0
    void CopyStateFrom(const clTaskBase &src); // 0x007C5920
    void EnsureEffectObjects();       // 0x006A6B10
    void RegisterUpdateRecords();     // 0x00611BA0
    void UpdateBootFlags();           // 0x007B7850
    void Init_9F9814();               // 0x0078BA10
    void Init_9BAFEC();               // 0x0060DB60
    void TryStartSelectedLevel(u32 id); // 0x00671C30
    float GetScaledComponent(u32 index); // 0x00882080
    bool CheckStartCondition();      // 0x00672280
    void Init_9FC60C();              // 0x007B6660
    void Init_A04C34(u8 flags);      // 0x007D1490
    void RelocatePointers(u32 delta, u32 tag); // 0x0085AB10
    void UpdateEffectMotion(float delta); // 0x006ED960
    void Init_9D9E68();              // 0x0069D6B0
    void Init_9FAE64();              // 0x007AD940
    void Init_9B5AA4();              // 0x00601AF0
    bool StepStateMachine(float value); // 0x00610710
    void Init_A04938();             // 0x007CE220
    bool CheckReadyState();         // 0x00603320
    void EnsureSubObjects();        // 0x006A6E40

    // Named byte/word/continuation views reached by the later constructors.
    // The offsets are the guest's; this mirror is never laid out in memory.
    u8 field40b;          // +0x40
    u8 field98b;          // +0x98
    u32 field98C;         // +0x98C
    u32 field110;         // +0x110
    u32 field134;         // +0x134
    u32 field138;         // +0x138
    u32 field13C;         // +0x13C
    u32 field140;         // +0x140
    u32 field144;         // +0x144
    u16 field23Cw;        // +0x23C
    u8 field23Eb;         // +0x23E
    u32 field3B0;         // +0x3B0
    u8 field3B4b;         // +0x3B4
    u32 field3C0;         // +0x3C0
    u8 field3C4b;         // +0x3C4
    u32 field3C8;         // +0x3C8
    u32 field3CC;         // +0x3CC
    u32 field3D0;         // +0x3D0
    u32 field3D4;         // +0x3D4
    u32 field3D8;         // +0x3D8
    u32 field3DC;         // +0x3DC
    u16 fieldD3Cw;        // +0xD3C
    u8 fieldD3Eb;         // +0xD3E
    u32 fieldD40;         // +0xD40
    u32 fieldD48;         // +0xD48
    u32 fieldD4C;         // +0xD4C

    // Continuation views (cont-task5): the remaining clTaskBase-family bodies.
    u32 field164;         // +0x164
    u32 field168;         // +0x168
    u32 field16C;         // +0x16C
    u32 field170;         // +0x170
    u32 field174;         // +0x174
    u32 field17C;         // +0x17C
    u32 field180;         // +0x180
    u8 field17Db;         // +0x17D
    u8 field17Eb;         // +0x17E
    u8 fieldF40b;         // +0xF40
    u32 fieldF3C;         // +0xF3C
    u32 field97C;         // +0x97C
    u32 field964;         // +0x964
    u8 field988b;         // +0x988
    u8 field975b;         // +0x975
    u8 fieldF2Eb;         // +0xF2E
    u32 fieldCC;          // +0xCC
    u32 fieldE0;          // +0xE0
    u32 fieldE4;          // +0xE4
    u32 fieldF0C;         // +0xF0C
    u32 fieldF14;         // +0xF14
    u8 fieldF2Db;         // +0xF2D
    u32 field42C;      // +0x42C
    u32 field430;      // +0x430
    u32 fieldB6;      // +0xB6
    u32 fieldA84;      // +0xA84
    u32 fieldA88;      // +0xA88
    u32 fieldAD4;      // +0xAD4
    u32 fieldAD8;      // +0xAD8
    u32 fieldADC;      // +0xADC
    u32 fieldAE0;      // +0xAE0
    u32 fieldAE4;      // +0xAE4
    u32 fieldAE8;      // +0xAE8
    u32 fieldB8C;      // +0xB8C
    u32 fieldB90;      // +0xB90
    u32 fieldB94;      // +0xB94
    u32 fieldB98;      // +0xB98
    u32 fieldB9C;      // +0xB9C
    u32 fieldBA0;      // +0xBA0
    u32 fieldBA4;      // +0xBA4
    u32 fieldBA8;      // +0xBA8
    u32 fieldBAC;      // +0xBAC
    u32 fieldBB0;      // +0xBB0
    u32 fieldBB4;      // +0xBB4
    u32 fieldBB8;      // +0xBB8
    u32 fieldBBC;      // +0xBBC
    u32 fieldBC0;      // +0xBC0
    u32 fieldBC4;      // +0xBC4
    u32 fieldBC8;      // +0xBC8
    u32 fieldBCC;      // +0xBCC
    u32 fieldBD0;      // +0xBD0
    u32 fieldBD4;      // +0xBD4
    u32 fieldBD8;      // +0xBD8
    u32 field1F8;         // +0x1F8
    u32 field1FC;         // +0x1FC
    u32 field200;         // +0x200
    u16 fieldD9w;         // +0xD9
    u32 fieldDC;          // +0xDC
    u32 field38C;         // +0x38C
    u8 field12Cb;         // +0x12C
    u32 field320;         // +0x320
    u32 field2554;      // +0x2554
    u32 field2560;      // +0x2560
    u32 field2570;      // +0x2570
    u32 field2574;      // +0x2574
    u32 field2578;      // +0x2578
    u32 field257C;      // +0x257C
    u32 field2580;      // +0x2580
    u32 field2584;      // +0x2584
    u32 field2588;      // +0x2588
    u32 field258C;      // +0x258C
    u32 field2590;      // +0x2590
    u32 field2594;      // +0x2594
    u32 field2598;      // +0x2598
    u32 field259C;      // +0x259C
    u32 field25A0;      // +0x25A0
    u32 field25A4;      // +0x25A4
    u32 fieldC7844;      // +0xC7844
    u32 fieldC7848;      // +0xC7848
    u32 fieldC784C;      // +0xC784C
    u32 fieldC7850;      // +0xC7850
    u32 fieldC7854;      // +0xC7854
    u32 fieldC7858;      // +0xC7858
    u32 fieldC785C;      // +0xC785C
    u32 fieldC7860;      // +0xC7860
    u32 fieldC7864;      // +0xC7864
    u32 fieldC7868;      // +0xC7868
    u32 fieldC78EC;      // +0xC78EC
    u32 fieldC78EE;      // +0xC78EE

    // cont-task6-cltask views.
    float field578f;     // +0x578
    float field57Cf;     // +0x57C
    float field580f;     // +0x580
    float field584f;     // +0x584

    // cont-task7-cltask views.
    u8 field97Ab;         // +0x97A  effect-gate latch set by 0x006A6880
    float field984f;      // +0x984  effect timer compared with 120.0 and 600.0
    u8 fieldF00b;         // +0xF00  byte view of the +0xF00 union
    u32 field2B4;         // +0x2B4
    u8 field54b;          // +0x54
    u8 field204b;         // +0x204
    u32 field208;         // +0x208
    u32 field20C;         // +0x20C
    u8 field210b;         // +0x210
    u32 field52C;         // +0x52C
    u32 field304;         // +0x304
    u8 field35b;          // +0x35
    u8 field5Eb;          // +0x5E
    u8 field1408b;        // +0x1408
    u8 field163Fb;        // +0x163F
    u32 field1640;        // +0x1640
    u8 fieldF2b;          // +0xF2
    u8 fieldF3b;          // +0xF3
    u8 field105b;         // +0x105
    u16 field104w;        // +0x104
    u16 fieldF0w;         // +0xF0
    float field4ECf;      // +0x4EC
    u32 field154;         // +0x154
    u32 field158;         // +0x158
    u32 field4E0;         // +0x4E0
    u32 field560;         // +0x560
    u32 field118;         // +0x118
    u32 field11C;         // +0x11C
    u16 field04w;         // +0x04
    u8 field0Cb;          // +0x0C
    u16 field20w;         // +0x20

    // cont-task6-cltask methods.
    bool ProcessModeState();     // 0x006034D0
    bool TestGateWeights();      // 0x00877340
    clTaskBase *Init_9BB5CC();   // 0x006136B0
    void *Init_9DB7AC(void *mem); // 0x006C19A0
    void *Init_9FB540(void *mem); // 0x007B5720

    // cont-task7-cltask methods.
    void UpdateEffectGate();     // 0x006A6880
    bool AppendMenuEntries();    // 0x006027D0
    bool UpdateMenuBinding(void *arg); // 0x006CF1B0
    clTaskBase *Init_A0E12C();   // 0x00806260
    void AttachRenderObject();   // 0x008216D0
    clTaskBase *Init_9F709C(void *mem); // 0x00781720
    void UpdateEffectRate();     // 0x00878FB0
    void BuildCurveTable(u32 dest); // 0x005E9BB0
    void FillSlotRecords(u32 nodeArg, float value); // 0x00635E60
    void ReleaseSlotRecords(float value, u32 argC, u32 arg10, u32 arg14); // 0x00733CF0
    clTaskBase *InitSlotObject(void *mem); // 0x007734E0
    clTaskBase *Init_A048D0(void *mem); // 0x007CDBC0
    clTaskBase *Init_9DB578(void *mem); // 0x006BFA10
    void ReleaseChildObjects();  // 0x00796380
    void StepBootState();        // 0x00802EC0
    void FlushTaskNodes();       // 0x0060EF90
    clTaskBase *Init_9F08BC(void *mem); // 0x00740AA0
    void ChannelDispatch(u32 channel); // 0x00680F70

    // cont-task8-cltask views (offsets reached by 0x007155E0 through its
    // [ebp+8] object; names stay neutral).
    u32 field2A0;         // +0x2A0
    u32 field314;         // +0x314
    u32 field318;         // +0x318
    u32 field324;         // +0x324
    u32 field328;         // +0x328
    u8 field332b;         // +0x332
    u8 field333b;         // +0x333
    u8 field335b;         // +0x335
    u8 field337b;         // +0x337
    u8 field339b;         // +0x339
    u8 field33Bb;         // +0x33B
    u8 field349b;         // +0x349
    u8 field34Ab;         // +0x34A
    u32 field368;         // +0x368
    u8 field36Cb;         // +0x36C
    u8 field36Db;         // +0x36D
    u32 field374;         // +0x374
    u8 field37Cb;         // +0x37C
    u32 field384;         // +0x384
    union {
        u32 field388;     // +0x388
        float field388f;  // +0x388
    };
    union {
        u32 field390;     // +0x390
        float field390f;  // +0x390
    };
    u8 field394b;         // +0x394
    u8 field395b;         // +0x395
    u8 field396b;         // +0x396
    u8 field397b;         // +0x397
    u8 field398b;         // +0x398
    u8 field399b;         // +0x399
    u8 field39Ab;         // +0x39A
    u8 field39Bb;         // +0x39B
    u8 field39Cb;         // +0x39C
    union {
        u32 field3A0;     // +0x3A0
        float field3A0f;  // +0x3A0
    };

    // cont-task8-cltask views (offsets reached by 0x007F41B0).
    u32 field1C4;     // +0x1C4
    u32 field1D8;     // +0x1D8
    u32 field1F4;     // +0x1F4
    u32 field4DC;     // +0x4DC
    u32 field4E4;     // +0x4E4
    u32 field4E8;     // +0x4E8
    u32 field4EC;     // +0x4EC
    u32 field4F0;     // +0x4F0
    u32 field4F4;     // +0x4F4
    u32 field4F8;     // +0x4F8
    u32 field4FC;     // +0x4FC
    u32 field500;     // +0x500
    u32 field504;     // +0x504
    u32 field508;     // +0x508
    u32 field50C;     // +0x50C
    u32 field510;     // +0x510
    u32 field514;     // +0x514
    u32 field518;     // +0x518
    u32 field51C;     // +0x51C
    u32 field524;     // +0x524
    u32 field528;     // +0x528
    u32 field530;     // +0x530
    union {
        u32 field534;     // +0x534
        float field534f;   // +0x534
    };
    union {
        u32 field538;     // +0x538
        float field538f;   // +0x538
    };
    union {
        u32 field53C;     // +0x53C
        float field53Cf;   // +0x53C
    };
    union {
        u32 field540;     // +0x540
        float field540f;   // +0x540
    };
    u32 field544;     // +0x544
    u32 field548;     // +0x548
    u32 field54C;     // +0x54C
    u32 field550;     // +0x550
    u32 field554;     // +0x554
    u32 field558;     // +0x558
    u32 field55C;     // +0x55C
    u32 field564;     // +0x564
    u32 field568;     // +0x568
    u32 field56C;     // +0x56C
    u32 field570;     // +0x570
    u32 field574;     // +0x574
    u32 field578;     // +0x578
    u32 field57C;     // +0x57C
    u32 field580;     // +0x580
    u32 field584;     // +0x584
    u32 field58C;     // +0x58C
    u32 field590;     // +0x590
    u32 field594;     // +0x594
    u32 field598;     // +0x598
    union {
        u32 field59C;     // +0x59C
        float field59Cf;   // +0x59C
    };
    union {
        u32 field5A0;     // +0x5A0
        float field5A0f;   // +0x5A0
    };
    union {
        u32 field5A4;     // +0x5A4
        float field5A4f;   // +0x5A4
    };
    union {
        u32 field5A8;     // +0x5A8
        float field5A8f;   // +0x5A8
    };
    u32 field5AC;     // +0x5AC
    u32 field5B0;     // +0x5B0
    u32 field5B4;     // +0x5B4
    u32 field5B8;     // +0x5B8
    u32 field5BC;     // +0x5BC

    // cont-task8-cltask views (offsets reached by 0x007D0380).
    u32 field1BC;     // +0x1BC
    u32 field1C0;     // +0x1C0
    u32 field1C8;     // +0x1C8
    u32 field214;     // +0x214
    u32 field218;     // +0x218
    u32 field21C;     // +0x21C
    u32 field220;     // +0x220
    u32 field224;     // +0x224
    u32 field228;     // +0x228
    u32 field22C;     // +0x22C
    u32 field230;     // +0x230
    u32 field234;     // +0x234
    u32 field238;     // +0x238
    u32 field240;     // +0x240
    u32 field248;     // +0x248
    u32 field24C;     // +0x24C
    u32 field254;     // +0x254
    u32 field258;     // +0x258
    u32 field25C;     // +0x25C
    u32 field260;     // +0x260
    u32 field27C;     // +0x27C
    u32 field280;     // +0x280
    u32 field284;     // +0x284
    u32 field288;     // +0x288
    u32 field28C;     // +0x28C
    u32 field290;     // +0x290
    u32 field294;     // +0x294
    u32 field298;     // +0x298
    u32 field29C;     // +0x29C
    u32 field2A4;     // +0x2A4
    u32 field2A8;     // +0x2A8
    u32 field2AC;     // +0x2AC
    u32 field2B0;     // +0x2B0
    u32 field2BC;     // +0x2BC
    u32 field2C0;     // +0x2C0
    u32 field2C4;     // +0x2C4
    u32 field2C8;     // +0x2C8
    u32 field650;     // +0x650
    u32 field654;     // +0x654
    u32 field658;     // +0x658
    u32 field65C;     // +0x65C
    u32 field660;     // +0x660
    u32 field668;     // +0x668

    union {
        u32 field264;     // +0x264
        float field264f;   // +0x264
    };
    union {
        u32 field268;     // +0x268
        float field268f;   // +0x268
    };
    union {
        u32 field26C;     // +0x26C
        float field26Cf;   // +0x26C
    };
    union {
        u32 field270;     // +0x270
        float field270f;   // +0x270
    };
    union {
        u32 field2CC;     // +0x2CC
        float field2CCf;   // +0x2CC
    };
    union {
        u32 field2D0;     // +0x2D0
        float field2D0f;   // +0x2D0
    };
    union {
        u32 field2D4;     // +0x2D4
        float field2D4f;   // +0x2D4
    };
    union {
        u32 field2D8;     // +0x2D8
        float field2D8f;   // +0x2D8
    };

    u32 field1CC;     // +0x1CC
    u32 field204;     // +0x204
    u32 field23C;     // +0x23C
    u32 field244;     // +0x244

    // cont-task8-cltask views (offsets reached by 0x007CECD0).
    u32 field190;     // +0x190
    u32 field194;     // +0x194
    u32 field1B4;     // +0x1B4
    u32 field1B8;     // +0x1B8
    u32 field1D4;     // +0x1D4
    u32 field1DC;     // +0x1DC
    u32 field1E0;     // +0x1E0
    u32 field1E4;     // +0x1E4
    u32 field1E8;     // +0x1E8
    u32 field274;     // +0x274
    u32 field278;     // +0x278
    u32 field720;     // +0x720
    u32 field724;     // +0x724
    u32 field730;     // +0x730

    u32 field1A4;     // +0x1A4
    u32 field1D0;     // +0x1D0
    u32 field1EC;     // +0x1EC
    u32 field210;     // +0x210
    union {
        u32 field250;     // +0x250
        float field250f;   // +0x250
    };
    union {
        u32 field2B8;     // +0x2B8
        float field2B8f;   // +0x2B8
    };

    // cont-task8-cltask methods.
    void InitVectorBlock();      // 0x0064B7D0
    bool StepTaskState();        // 0x00601550
    void UpdatePackedSlots();    // 0x007155E0
    clTaskBase *Init_A084BC(void *mem); // 0x007E61B0
    clTaskBase *Init_A0971C(void *mem, u32 argC, u32 arg10, u32 arg14,
                            u32 arg18, u32 arg1C, u32 arg20, u32 arg24); // 0x007F41B0
    clTaskBase *Init_A04BC4(void *mem); // 0x007D0380
    clTaskBase *Init_A04AA4(void *mem); // 0x007CECD0
};

// 0x0060AF90 - constructor of the clTaskBase-derived node with vtable 0x9BADE4.
void *Init_9BADE4(void *mem);
// 0x006C1F60 - copies the node state of src into dst.
clTaskBase *CopyNodeState(clTaskBase *dst, const clTaskBase *src);

struct PointerGraph;
// 0x0085A970 - relocates a pointer graph by delta (owner receives the callbacks).
void RelocatePointerGraph(PointerGraph *self, void *owner, u32 delta);

// ---------------------------------------------------------------------------
// EventSlotSet - the event-list owner reached through [0x00EAEE94]: a count at
// +0x28, a pointer array at +0x2C and a busy flag at +0x430. Each registered
// element carries its own vtable, a bitmap pointer at +0x480 and a bit count at
// +0x484; the four dispatchers below call one vtable slot each.
// ---------------------------------------------------------------------------
struct EventSlotEntry {
    void *vtable;         // +0x00
    u32 *bitmap;          // +0x480
    u32 bitCount;         // +0x484
};

struct EventSlotSet {
    u32 count28;          // +0x28  number of registered elements
    u32 entries2C;        // +0x2C  base of the element-pointer array
    u8 busy430;           // +0x430 non-zero stops dispatch

    void DispatchSlot18();  // 0x0069DB20 (object read from [0x00EAEE94])
    void DispatchSlot1C();  // 0x0069DB90
    void DispatchSlot20();  // 0x0069DC00
    void DispatchSlot24();  // 0x0069DC70
};

// ---------------------------------------------------------------------------
// EffectState - the object at [0x00EAEEA8] programmed by 0x0076B640: an id at
// +0x04, two table-derived bytes at +0x08/+0x09, a float at +0xA0 and a
// timeout word at +0xA8.
// ---------------------------------------------------------------------------
struct EffectState {
    u32 field00;          // +0x00
    u32 field04;          // +0x04
    u8 field08;           // +0x08
    u8 field09;           // +0x09
    u8 pad0A[0xA0 - 0x0A];
    float fieldA0;        // +0xA0
    u32 fieldA8;          // +0xA8
};

// ---------------------------------------------------------------------------
// ReadyNode - the task node updated by 0x0078BCB0: a ready word at +0xB8 and
// a ready byte at +0xE8.
// ---------------------------------------------------------------------------
struct ReadyNode {
    u8 pad0[0xB8];
    u32 fieldB8;          // +0xB8
    u8 padBC[0xE8 - 0xBC];
    u8 fieldE8b;          // +0xE8

    void SetReadyFlags();   // 0x0078BCB0
};

// ---------------------------------------------------------------------------
// TaskListOwner - object with a circular list head at +0x1C; elements link
// through their first dword and carry the cleared block +0xB0..+0xCC.
// ---------------------------------------------------------------------------
struct TaskListEntry {
    u32 field00;          // +0x00  next link
    u8 pad04[0xB0 - 0x04];
    u32 fieldB0;          // +0xB0
    u32 fieldB4;          // +0xB4
    u32 fieldB8;          // +0xB8
    u32 fieldBC;          // +0xBC
    u32 fieldC0;          // +0xC0
    u32 fieldC4;          // +0xC4
    u8 fieldC8b;          // +0xC8
    u8 padC9[3];
    u32 fieldCC;          // +0xCC
};

struct TaskListOwner {
    u8 pad0[0x1C];
    u32 field1C;          // +0x1C  list head (sentinel)

    void ClearEntries();  // 0x008556F0
};

// ---------------------------------------------------------------------------
// DataCopyNode - object synced by 0x00872050: lock flag at +0x2C/+0x2D, a
// source object at +0x180, its data at +0x18C and a dim pair +0x3C/+0x40.
// ---------------------------------------------------------------------------
struct DataCopyNode {
    u8 pad0[0x2C];
    u8 field2Cb;          // +0x2C
    u8 field2Db;          // +0x2D
    u8 pad2E[0x3C - 0x2E];
    u32 field3C;          // +0x3C
    u32 field40;          // +0x40
    u8 pad44[0x180 - 0x44];
    u32 field180;         // +0x180
    u32 field18C;         // +0x18C

    void SyncBufferCopy();  // 0x00872050
};

// ---------------------------------------------------------------------------
// StateNodeC - object ticked by 0x007DA000: a state sub-object at +0x3C and a
// state-machine object at +0x42C queried through its vtable slot 8.
// ---------------------------------------------------------------------------
struct StateSubC {
    u8 pad0[0x10];
    u32 field10;          // +0x10
};

struct StateNodeC {
    u8 pad0[0x3C];
    u32 field3C;          // +0x3C
    u8 pad40[0x42C - 0x40];
    u32 field42C;         // +0x42C

    void TickState();     // 0x007DA000
};

// ---------------------------------------------------------------------------
// TaskStateNode - object updated by 0x00722A20: a gate pair at +0xFC/+0x174,
// three vtable-held sub-objects at +0x70/+0x78/+0x80, a state word at +0x178
// and a done byte at +0x44.
// ---------------------------------------------------------------------------
struct TaskStateNode {
    u8 pad0[0x44];
    u8 field44b;      // +0x44
    u8 pad45[0x70 - 0x45];
    u32 field70;      // +0x70
    u32 field78;      // +0x78
    u32 field80;      // +0x80
    u8 pad84[0xFC - 0x84];
    u8 fieldFCb;      // +0xFC
    u8 padFD[0x174 - 0xFD];
    u8 field174b;     // +0x174
    u8 pad175[0x178 - 0x175];
    u32 field178;     // +0x178

    void UpdateState();   // 0x00722A20
};

// ---------------------------------------------------------------------------
// RenderNodeD - object updated by 0x007821F0: gate byte at +0xB0, owner at
// +0xB4, two vtable-held sub-objects at +0xC0/+0xC8, a flag byte at +0x105
// and a tail object at +0x44.
// ---------------------------------------------------------------------------
struct RenderNodeD {
    u8 pad0[0x44];
    u32 field44;      // +0x44
    u8 pad48[0xB0 - 0x48];
    u8 fieldB0b;      // +0xB0
    u32 fieldB4;      // +0xB4
    u8 padB8[0xC0 - 0xB8];
    u32 fieldC0;      // +0xC0
    u32 fieldC8;      // +0xC8
    u8 padCC[0x105 - 0xCC];
    u8 field105b;     // +0x105

    void UpdateRender();  // 0x007821F0
};

// ---------------------------------------------------------------------------
// TaskNodeE - object initialised by 0x007283E0: state bytes at +0x3C0/+0x3C4,
// a selector at +0x128, a vtable sub-object at +0x100, a float/byte pair at
// +0xA0/+0xA4, a u16 at +0x1FD and six slot pointers from +0x378.
// ---------------------------------------------------------------------------
struct TaskNodeE {
    u8 pad0[0xA0];
    float fieldA0f;       // +0xA0
    u8 fieldA4b;          // +0xA4
    u8 padA5[0x100 - 0xA5];
    u32 field100;         // +0x100
    u8 pad104[0x128 - 0x104];
    u32 field128;         // +0x128
    u8 pad12C[0x1FD - 0x12C];
    u16 field1FDw;        // +0x1FD
    u8 pad1FF[0x3B0 - 0x1FF];
    u8 field3B0b;         // +0x3B0
    u16 field3B1w;        // +0x3B1
    u8 pad3B3[0x3C0 - 0x3B3];
    u32 field3C0;         // +0x3C0
    u8 field3C4b;         // +0x3C4

    void InitAssetState();  // 0x007283E0
    void ResetAssetState(); // 0x00727240
};

// ---------------------------------------------------------------------------
// UiNodeH - object updated by 0x0078C910: a gate byte at +0xB4, a mode byte
// at +0x39, an unused dword at +0x48, a vtable sub-object at +0x98 and the
// result pair +0x38/+0x3C.
// ---------------------------------------------------------------------------
struct UiNodeH {
    u8 pad0[0x38];
    u8 field38b;          // +0x38
    u8 field39b;          // +0x39
    u8 pad3A[0x3C - 0x3A];
    u32 field3C;          // +0x3C
    u8 pad40[0x48 - 0x40];
    u32 field48;          // +0x48
    u8 pad4C[0x98 - 0x4C];
    u32 field98;          // +0x98
    u8 pad9C[0xB4 - 0x9C];
    u8 fieldB4b;          // +0xB4
    u8 padB5[0xBC - 0xB5];
    u8 fieldBCb;          // +0xBC

    void Update();        // 0x0078C910
    void UpdateWithValue(u32 value);  // 0x0078C9A0
};

// ---------------------------------------------------------------------------
// ListNodeI - intrusive list node unlinked by 0x00833740: vtable at +0x00,
// the list index at +0x04, previous/next at +0x0C/+0x10.
// ---------------------------------------------------------------------------
struct ListNodeI {
    void *vtable;         // +0x00
    u32 field04;          // +0x04  list index
    u32 field0C;          // +0x0C  previous
    u32 field10;          // +0x10  next

    void Unlink(u32 flags);  // 0x00833740
};

// One (head, tail) pair of the manager's per-type list array; the array
// stride is 12 bytes (index * 3 dwords).
struct TaskListPair {
    u32 head00;           // +0x00
    u32 tail04;           // +0x04
    u32 pad08;            // +0x08
};

// ---------------------------------------------------------------------------
// ScaleList - the list walked by 0x00854DC0: element count at +0x04 and the
// 0xC-byte element array at +0x08. Each element starts with a node pointer and
// has a skip byte at +8; each node has a vtable, a gate byte at +0x19 and a
// next link at +0x10.
// ---------------------------------------------------------------------------
struct ScaleList {
    u32 field04;          // +0x04  element count
    u32 field08;          // +0x08  element array
    u32 field0C;          // +0x0C  current step index
    float field10f;       // +0x10  fractional step accumulator (x87 only)
    u32 field1C;          // +0x1C  visited-node counter

    void Apply(float scale);  // 0x00854DC0
    void Distribute(float delta); // 0x00854BE0
    void ApplyStep(float delta); // 0x00854CE0
};

// ---------------------------------------------------------------------------
// GrowVector - the 0x1C-byte-element vector grown by 0x00723D60: begin at
// +0x00, end at +0x04, capacity end at +0x08.
// ---------------------------------------------------------------------------
struct GrowVector {
    u32 field00;          // +0x00  begin
    u32 field04;          // +0x04  end
    u32 field08;          // +0x08  capacity end

    void Grow();          // 0x00723D60
    void GrowElements();  // 0x00746B00
};

// ---------------------------------------------------------------------------
// SlotOwner - the fixed 10-slot pointer array at +0x00 released by 0x006AD360.
// ---------------------------------------------------------------------------
struct SlotOwner {
    u32 field00;          // +0x00  array base (10 slots)

    void ReleaseAll();    // 0x006AD360
};

// ---------------------------------------------------------------------------
// BikNode - the BIK header consumer 0x0085A8E0: data pointer at +0x30, a word
// at +0x34 and a flag byte at +0x36.
// ---------------------------------------------------------------------------
struct BikNode {
    u8 pad0[0x30];
    u32 field30;          // +0x30
    u16 field34w;         // +0x34
    u8 field36b;          // +0x36

    bool ParseHeader(const u8 *header);  // 0x0085A8E0
};

// ---------------------------------------------------------------------------
// BikOwner - object attached to a BIK header by 0x00870F30: header pointer at
// +0x00, derived data pointer at +0x04.
// ---------------------------------------------------------------------------
struct BikOwner {
    u32 header00;         // +0x00
    u32 data04;           // +0x04

    bool Attach();        // 0x00870F30
};

// ---------------------------------------------------------------------------
// TaskContainerJ - the object constructed by 0x006A2550: front words at
// +0x00..+0x14, six sub-objects from +0x18, and a limit word at +0x3C4.
// ---------------------------------------------------------------------------
struct TaskContainerJ {
    u32 field04;          // +0x04
    u8 field08b;          // +0x08
    u32 field0C;          // +0x0C
    u32 field10;          // +0x10
    u32 field14;          // +0x14
    u32 field3C4;         // +0x3C4

    TaskContainerJ();     // 0x006A2550
};

// Copy helpers that move a 16-byte prefix plus the trailing scalar fields
// between two objects of an unknown class (arguments arrive in registers).
void CopyPrefix34(void *dst, void *src);   // 0x007CF660
void CopyPrefix48(void *dst, void *src);   // 0x007CF5C0
void CopyPrefix40(void *dst, void *src);   // 0x007D0C10
void CopyPrefix28(void *dst, void *src);   // 0x007D0CA0

// ---------------------------------------------------------------------------
// TaskFloatBlock - the float view of the task node at +0x24..+0x60. The x87
// stores are not part of the integer field facts, so they get their own typed
// home instead of polluting the clTaskBase layout.
// ---------------------------------------------------------------------------
struct TaskFloatBlock {
    float f24;            // +0x24
    float f28;            // +0x28
    float f2C;            // +0x2C
    float f30;            // +0x30
    float f34;            // +0x34
    float f38;            // +0x38
    float f3C;            // +0x3C
    float f40;            // +0x40
    float f44;            // +0x44
    float f48;            // +0x48
    float f4C;            // +0x4C
    float f50;            // +0x50
    float f54;            // +0x54
    float f58;            // +0x58
    float f5C;            // +0x5C
    float f60;            // +0x60
};

// ---------------------------------------------------------------------------
// TaskListSet - the per-type intrusive lists owned by the task manager root
// ([[0x00EC3740]] + 8). Every pair is (head, tail); a node links in with its
// previous at +0x0C and next at +0x10, so the lists share one node layout.
// The offsets are the ones the node constructors of this group append to.
// ---------------------------------------------------------------------------
struct TaskListSet {
    u32 head00;           // +0x00
    u32 tail04;           // +0x04
    u8 pad08[0x10];
    u32 head18;           // +0x18
    u32 tail1C;           // +0x1C
    u32 head24;           // +0x24
    u32 tail28;           // +0x28
    u8 pad2C[0x1C];
    u32 head48;           // +0x48
    u32 tail4C;           // +0x4C
    u32 head54;           // +0x54  (cont-task9)
    u32 tail58;           // +0x58  (cont-task9)
    u8 pad50[0x8];
    u32 head60;           // +0x60
    u32 tail64;           // +0x64
    u8 pad68[0x34];
    u32 head9C;           // +0x9C
    u32 tailA0;           // +0xA0
    u32 head84;           // +0x84
    u32 tail88;           // +0x88
    u32 head90;           // +0x90
    u32 tail94;           // +0x94
    u32 headA8;           // +0xA8
    u32 tailAC;           // +0xAC
};

// ---------------------------------------------------------------------------
// Small helper layouts reconstructed in the same slice.
// ---------------------------------------------------------------------------

// 0x00803640: a 10-slot queue; the first non-zero slot is moved to +0x04 and
// cleared, its index returned (10 when the queue is empty).
struct CompactQueue {
    u32 field04;          // +0x04
    u32 slots[10];        // +0x08
    u32 TakeFirst();      // 0x00803640
};

// The float tail of the 0x832470 node constructor.
struct NodeTail {
    float fEF0;           // +0xEF0
    float fEF4;           // +0xEF4
    float fF04;           // +0xF04
    float fF08;           // +0xF08
    float fF0C;           // +0xF0C
    float fF10;           // +0xF10
    float fF14;           // +0xF14
    float fF1C;           // +0xF1C
};

// 0x0064B760: object with a 7-entry array of 0x10-byte elements followed by
// a float block at +0x7C.
struct Sub64B760 {
    u32 field00;          // +0x00
    Sub64B760();          // 0x0064B760
};

struct FloatView64B760 {
    float f7C;            // +0x7C
    float f80;            // +0x80
    float f84;            // +0x84
    float f88;            // +0x88
    float f8C;            // +0x8C
    float f90;            // +0x90
    float f94;            // +0x94
    float f98;            // +0x98
    float f9C;            // +0x9C
    float fA0;            // +0xA0
    float fA4;            // +0xA4
    float fA8;            // +0xA8
};

struct ObjectA14EF8;

// The view object reached through clTaskBase::+0x00 in 0x00608DA0.
struct RenderView {
    u8 pad0[0x38];
    u32 slot38;           // +0x38
    u32 slot3C;           // +0x3C
    u32 slot40;           // +0x40
    u32 slot44;           // +0x44
    u32 slot48;           // +0x48
    u32 slot4C;           // +0x4C
};

// The start request consumed by 0x00725070: a target pointer and a flag byte.
struct StartRequest {
    void *target;         // +0x00
    u8 flag04;            // +0x04
};

// Free functions of the group whose object arrives in a register other than
// the C++ this (custom guest ABIs).
void InitSlotRecords(void *object);              // 0x0069F9E0
void **CreateTaskObject(void *arg, void **out);   // 0x00690910
ObjectA14EF8 *CreateObjectA14EF8(void *owner);    // 0x008F1980

// ---------------------------------------------------------------------------
// MipTable - the size table built by 0x84C3E0: a chain of mip dimensions,
// each level four times the previous one (0x04 is the base, 1).
// ---------------------------------------------------------------------------
struct MipTable {
    u32 field00;          // +0x00
    u32 field04;          // +0x04  base dimension (1)
    u32 field08;          // +0x08
    u32 field0C;          // +0x0C
    u32 field10;          // +0x10
    u32 field14;          // +0x14
    u32 field18;          // +0x18
    u32 field1C;          // +0x1C
    u32 field20;          // +0x20
    u32 field24;          // +0x24
    u32 field28;          // +0x28
    float field2Cf;       // +0x2C
    float field30f;       // +0x30
    float field34f;       // +0x34
    float field38f;       // +0x38
    float field3Cf;       // +0x3C
    float field40f;       // +0x40
    union {
        u32 field44;      // +0x44
        u16 field44w;     // +0x44
        u8 field44b;      // +0x44
    };
    union {
        u32 field48;      // +0x48
        u8 params48[0x50]; // +0x48  embedded TaskParams block
    };
    u32 field4C;          // +0x4C  sub-object initialised by 0x84C2F0
    u32 field58;          // +0x58

    void Init();                        // 0x0084C3E0
};

// ---------------------------------------------------------------------------
// NamedBlock - the 0x78-byte block built by 0x72D9E0: five zeroed dwords, a
// std::string-like name at +0x68 and a 0x44-byte region at +0x10.
// ---------------------------------------------------------------------------
struct NamedBlock {
    u32 field00;          // +0x00
    u32 field04;          // +0x04
    u32 field08;          // +0x08
    u32 field0C;          // +0x0C
    u32 field10;          // +0x10  start of the 0x44-byte cleared region
    u32 field54;          // +0x54
    u32 field58;          // +0x58
    u32 field5C;          // +0x5C
    u32 field60;          // +0x60
    union {
        u32 field64;      // +0x64
        u8 field64b;      // +0x64
    };
    u8 field75b;          // +0x75
    u32 field68;           // +0x68  std::string-like { ptr, cap, size }
    u32 field6C;           // +0x6C
    u32 field70;           // +0x70
    u32 field74;          // +0x74

    NamedBlock();
};

// ---------------------------------------------------------------------------
// BigBuffer - the 0x10425-byte owner built by 0x744CA0: bookkeeping at the
// front, a 0x10000-byte data area at +0x424 and a flag at the end.
// ---------------------------------------------------------------------------
struct BigBuffer {
    u32 field00;          // +0x00
    u32 field04;          // +0x04
    u8 field08b;          // +0x08
    u32 field0C;          // +0x0C
    u32 field410;         // +0x410
    u32 field414;         // +0x414
    u32 field418;         // +0x418
    u32 field41C;         // +0x41C
    u32 data424;          // +0x424  first dword of the 0x10000-byte area
    u8 field10424b;       // +0x10424

    BigBuffer();
};

// ---------------------------------------------------------------------------
// TaskParams - the 0x50-byte parameter block built by 0x747E10.
// ---------------------------------------------------------------------------
struct TaskParams {
    u32 field00;          // +0x00
    u32 field04;          // +0x04
    u32 field08;          // +0x08
    u32 field0C;          // +0x0C
    u32 field10;            // +0x10  std::string-like { ptr, cap, size }
    u32 field14;            // +0x14
    u32 field18;            // +0x18
    u32 field1C;          // +0x1C
    u32 field20;          // +0x20
    u32 field24;          // +0x24
    union {
        u32 field28;      // +0x28
        u16 field28w;     // +0x28
    };
    u8 field29b;          // +0x29
    union {
        u32 field2C;      // +0x2C
        u8 field2Cb;      // +0x2C
        struct {
            u8 pad2D;     // +0x2C
            u8 field2Db;  // +0x2D
        };
    };
    u32 field30;          // +0x30
    union {
        u32 field34;      // +0x34
        float field34f;   // +0x34
        u8 field34b;      // +0x34
    };
    union {
        u32 field38;      // +0x38
        u16 field38w;     // +0x38
    };
    float field3Cf;       // +0x3C
    u32 field40;          // +0x40
    union {
        u32 field44;      // +0x44
        u16 field44w;     // +0x44
        u8 field44b;      // +0x44
    };
    union {
        u32 field48;      // +0x48
        u8 params48[0x50]; // +0x48  embedded TaskParams block
    };
    u32 field4C;          // +0x4C

    TaskParams();
};

// ---------------------------------------------------------------------------
// ObjectA14EF8 - the object built by 0x8F1980: a primary vtable at +0x00, a
// secondary vtable at +0x68 and a zeroed 0x60-byte tail.
// ---------------------------------------------------------------------------
struct ObjectA14EF8 {
    void *vtable;         // +0x00
    void *vtable2;        // +0x68  secondary vtable (0x00A15C54)
    u32 field6C;          // +0x6C
    u32 field70;          // +0x70
    u32 field74;          // +0x74
    u32 field78;          // +0x78
    u32 field7C;          // +0x7C
    u32 field80;          // +0x80
    u32 field84;          // +0x84
    u32 field88;          // +0x88
    u32 field8C;          // +0x8C
    u32 field90;          // +0x90
    u32 field94;          // +0x94
    u32 field98;          // +0x98
    u32 field9C;          // +0x9C
    u32 fieldA0;          // +0xA0
    union {
        u32 fieldA4;      // +0xA4
        u8 fieldA4b;      // +0xA4
    };
    u32 fieldA8;          // +0xA8
    u32 fieldAC;          // +0xAC
    u32 fieldA80;         // +0xA80
    u32 fieldA7C;         // +0xA7C
    u32 fieldB0;          // +0xB0
    u32 fieldB4;          // +0xB4
    u32 fieldB8;          // +0xB8
    u32 fieldBC;          // +0xBC
    union {
        u32 fieldC0;      // +0xC0
        u16 fieldC0w;     // +0xC0
    };
    u32 fieldC4;          // +0xC4
    u32 fieldC8;          // +0xC8
};

// ---------------------------------------------------------------------------
// OnceQuery - the object handled by 0x00401840: a once byte at +0x00 and a
// sub-object at +0x04 whose vtable slot 0x24 is queried into a stack buffer.
// ---------------------------------------------------------------------------
struct OnceQuery {
    u8 field00b;          // +0x00
    u8 pad01[3];
    u32 field04;          // +0x04
};

// ---------------------------------------------------------------------------
// RefPairHolder - the two-word refcounted pair assigned by 0x006AA360 /
// 0x006AA3D0. +0x00 is copied verbatim; +0x04 points at an object with two
// atomic counters (+0x04, +0x08) and a two-slot vtable: slot 0 runs when the
// first counter reaches zero, slot 1 when the second does.
// ---------------------------------------------------------------------------
struct RefPairHolder {
    u32 field00;          // +0x00
    u32 field04;          // +0x04

    void AssignA(u32 source);  // 0x006AA360
    void AssignB(u32 source);  // 0x006AA3D0
};

// ---------------------------------------------------------------------------
// TaskBufferNode - the 0x8A0-byte object built by 0x006FB8E0: a small header
// (+0x00..+0x0F), a 0x7F0-byte zeroed buffer at +0x10, four 0x14-byte records
// at +0x800, a second 0x50-byte zeroed block, a 12-dword zero array at +0x854,
// a cached device id at +0x850 and tail words +0x884..+0x89C.
// ---------------------------------------------------------------------------
struct TaskBufferNode {
    u32 field00;          // +0x00
    u32 field04;          // +0x04
    u32 field08;          // +0x08
    u8 field0Cb;          // +0x0C
    u16 field0Dw;         // +0x0D
    u8 field0Fb;          // +0x0F
    u32 field850;         // +0x850
    u32 field854;         // +0x854
    u32 field858;         // +0x858
    u32 field85C;         // +0x85C
    u32 field860;         // +0x860
    u32 field864;         // +0x864
    u32 field868;         // +0x868
    u32 field86C;         // +0x86C
    u32 field870;         // +0x870
    u32 field874;         // +0x874
    u32 field878;         // +0x878
    u32 field87C;         // +0x87C
    u32 field880;         // +0x880
    u32 field884;         // +0x884
    u32 field888;         // +0x888
    u32 field88C;         // +0x88C
    u32 field890;         // +0x890
    u32 field894;         // +0x894
    u16 field898w;        // +0x898
    u32 field89C;         // +0x89C
};

void *InitTaskBufferNode(TaskBufferNode *node, u32 arg);  // 0x006FB8E0

// ---------------------------------------------------------------------------
// SequenceNodeD - the object updated by 0x007D9DE0: a vtable-bearing
// sub-object pointer at +0x00, a node pointer at +0x38, a state word at
// +0x42C (an embedded polymorphic object), +0x534 and +0x14C flags and a
// +0x398 sub-object handed to 0x00781B60.
// ---------------------------------------------------------------------------
struct SequenceNodeD {
    u32 field00;          // +0x00
    u8 pad04[0x38 - 0x04];
    u32 field38;          // +0x38
    u8 pad3C[0x14C - 0x3C];
    u32 field14C;         // +0x14C
    u8 pad150[0x398 - 0x150];
    u32 field398;         // +0x398
    u8 pad39C[0x42C - 0x39C];
    u32 field42C;         // +0x42C
    u8 pad430[0x534 - 0x430];
    u32 field534;         // +0x534

    void Update();        // 0x007D9DE0
};

} // namespace mkdx
