// ---------------------------------------------------------------------------
// clSequenceBase.h - the sequence selector hierarchy touched by chunk 4
//
// Base layout: vptr +0x00, flag byte +0x04, 0x20-byte name buffer +0x05,
// first per-type field +0x28 (0x2C-byte base prefix).  The name buffer is
// proven by the inlined base-intialisation every constructor repeats:
//   vptr = 0x009F4D2C; flag_04 = 0; sprintf_s(name, 0x20, "<ClassName>");
// The type corpus (mkdx_cl_sequence_base) records only vptr/flag/3 reserved
// bytes - it is PARTIAL and stops before the buffer; the lift wins.
// ---------------------------------------------------------------------------
#pragma once
#include "ui_common.h"
// MSVCR100 sprintf_s, imported at IAT 0x009434C4 (docs/validation/C12/imports.tsv).
extern "C" int sprintf_s(char *buffer, size_t size, const char *format, ...);
namespace mkdx {
class SequenceNetSlots;
class SequenceNetState;
class clSequenceBase;
// Embedded sub-object constructed in place at +0x28 (opaque here).  Declared
// before its first use as a by-value member; the batch header had it at the
// bottom of the file, which does not compile.
struct EmbeddedSub28 {
    uint32_t opaque;                        // +0x00
};
// The base selector object (RTTI clSequenceBase, vtable 0x009F4D2C, 8 slots).
class clSequenceBase {
public:
    clSequenceBase();                       // 0x0075E470
    virtual ~clSequenceBase();
    virtual void Slot2();
    virtual void Update();                  // slot 3: trampoline into slot 4
    virtual void Update(float dt);          // slot 3 overload recovered from clSequenceManager.cpp
    virtual void UpdateImpl();              // slot 4
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    void Release(int freeFlag);             // slot 0 (scalar deleting dtor)
    void Leave() { Slot2(); }               // slot 2 under its batch name

protected:
    void initSequenceBase(const char *className);
    // +0x00 is the implicit vtable pointer of the virtual functions above;
    // the batch header models no separate member for it.
    uint8_t flag_04;                        // +0x04
    char name[0x20];                        // +0x05
public:
    // Per-class +0x28 slot: 0x60-byte helper ptr (menu-net), selector id
    // (Boot), embedded sub-object (Clone*), 0 elsewhere.  Declared in the
    // B19-ui batch header; the derived classes below re-declare it under
    // field_28.
    void *field28;                          // +0x28
};
static_assert(sizeof(clSequenceBase) == 0x2C, "clSequenceBase is 0x2C bytes");
class clSequenceMenuNetBase : public clSequenceBase {
public:
    clSequenceMenuNetBase();
    clSequenceMenuNetBase(const char *className);  // ctor overload used by clSequencePlayDemo.cpp
    void ReleaseResources();
    void Release(int freeFlag);
    void DestroyMembers();
    SequenceNetState *netState_28;          // +0x28
    union { SequenceNetSlots *slots_2C; void *subObject2C; }; // +0x2C
};
// ---------------------------------------------------------------------------
// Helper objects owned by the sequence objects
// ---------------------------------------------------------------------------
// SequenceNetState and SequenceNetSlots are declared once, canonically, in
// ui_common.h (included above); the forward declarations at the top of this
// file are enough here.  The duplicated definitions that the assembly merge
// left in this header disagreed with the .cpp member names and with the
// 0x14-byte channel stride proven by the ctor lift 0x00720610.
// --- one type per constructor ---------------------------------------------
class clSequenceBanapassAfterRace : public clSequenceBase {
public:
    clSequenceBanapassAfterRace();
    int32_t field_28;                       // +0x28
    void *field_2C;                         // +0x2C
    void *field_30;                         // +0x30
    uint8_t field_34;                       // +0x34
    void *field_38;                         // +0x38
    void *field_3C;                         // +0x3C
    void *field_40;                         // +0x40
    void *field_44;                         // +0x44
    uint8_t block_48[0xA8];                  // +0x48 cleared with 0xD0 bytes from +0x20
};
class clSequenceBanapassBuy : public clSequenceBase {
public:
    clSequenceBanapassBuy();
    int32_t field_28;                       // +0x28
    void *field_2C;                         // +0x2C
    uint8_t field_30;                       // +0x30
    void *field_34;                         // +0x34
    void *field_38;                         // +0x38
    void *field_3C;                         // +0x3C
};
class clSequenceBlockSelect : public clSequenceBase {
public:
    clSequenceBlockSelect();
    void *field_28;                         // +0x28
    void Init(); // recovered from clSequenceBlockSelect.cpp
    mkdx::clSequenceBlockSelect* Release(bool); // recovered from clSequenceBlockSelect.cpp
    void ReleaseSubObject(); // recovered from clSequenceBlockSelect.cpp
};
// 0x00763E30 - shared menu-scene phase advance: when the scene phase at
// [0xEAEE6C]+0x10 is 6, asks 0x007BDD30 for the next selector, posts it to
// [0xEAEE58]+0x40 and advances/wraps the phase.
void AdvanceMenuScene();
class clSequenceCantBuyCard : public clSequenceBase {
public:
    clSequenceCantBuyCard();
    void *field_28;                         // +0x28
};
class clSequenceCCSelect : public clSequenceBase {
public:
    clSequenceCCSelect();
    void Release(int freeFlag);
    void Init();
    virtual void Slot2();
    void *field_28;                         // +0x28
};
class clSequenceCloneAvatarEntry : public clSequenceBase {
public:
    clSequenceCloneAvatarEntry();
    void *field_28;                         // +0x28
    void Init(); // recovered from clSequenceCloneAvatarEntry.cpp
    void PollSceneState(); // recovered from clSequenceCloneAvatarEntry.cpp
    mkdx::clSequenceCloneAvatarEntry* Release(bool); // recovered from clSequenceCloneAvatarEntry.cpp
};
class clSequenceCloneAvatarResult : public clSequenceBase {
public:
    clSequenceCloneAvatarResult();
    void Release(int freeFlag);
    void Init();
    virtual void Update();
    void *field_28;                         // +0x28
};
class clSequenceCloneBattle : public clSequenceBase {
public:
    clSequenceCloneBattle();
    virtual ~clSequenceCloneBattle();
    void ForwardToScene(); // recovered from clSequenceCloneBattle.cpp
    mkdx::clSequenceCloneBattle* Release(bool); // recovered from clSequenceCloneBattle.cpp
};
class clSequenceCloneChallenge : public clSequenceBase {
public:
    clSequenceCloneChallenge();
    EmbeddedSub28 sub_28;                   // +0x28 embedded clCloneChallengeScene
    void DrawCancelLabel(float); // recovered from clSequenceCloneChallenge.cpp
    void *field64;                          // +0x64 sub-object released by the cancel path
    void JumpToSub28(); // recovered from clSequenceCloneChallenge.cpp
    mkdx::clSequenceCloneChallenge* Release(bool); // recovered from clSequenceCloneChallenge.cpp
};
class clSequenceCloneChallengeLoad : public clSequenceBase {
public:
    clSequenceCloneChallengeLoad();
    EmbeddedSub28 sub_28;                   // +0x28 embedded clMenuAnimationBase
    union { void *field_BC; uint32_t fieldBC; };                      // +0xBC
    union { int32_t field_C0; int32_t fieldC0; }; // +0xC0
    uint8_t field_C4;                       // +0xC4
    void InitScene(); // recovered from clSequenceCloneChallengeLoad.cpp
    void Release(bool); // recovered from clSequenceCloneChallengeLoad.cpp
    void UpdateLoad(); // recovered from clSequenceCloneChallengeLoad.cpp
};
class clSequenceCloneChallengeSelect : public clSequenceBase {
public:
    clSequenceCloneChallengeSelect();
    void *field_28;                         // +0x28
    void Init(); // recovered from clSequenceCloneChallengeSelect.cpp
    mkdx::clSequenceCloneChallengeSelect* Release(bool); // recovered from clSequenceCloneChallengeSelect.cpp
};
class clSequenceCloneCourseSelect : public clSequenceBase {
public:
    clSequenceCloneCourseSelect();
    void *field_28;                         // +0x28
    void Init(); // recovered from clSequenceCloneCourseSelect.cpp
    mkdx::clSequenceCloneCourseSelect* Release(bool); // recovered from clSequenceCloneCourseSelect.cpp
};
class clSequenceCloneLoad : public clSequenceBase {
public:
    clSequenceCloneLoad();
    void Release(int freeFlag);
    void Init();
    virtual void Update();
    void *field_28;                         // +0x28
    uint16_t field_2C;                      // +0x2C
    void *field_30;                         // +0x30
    int32_t field_34;                       // +0x34
};
class clSequenceCloneRule : public clSequenceBase {
public:
    clSequenceCloneRule();
    void *field_28;                         // +0x28
    void CheckAndRequestNext(); // recovered from clSequenceCloneRule.cpp
    void Init(); // recovered from clSequenceCloneRule.cpp
    mkdx::clSequenceCloneRule* Release(bool); // recovered from clSequenceCloneRule.cpp
};
class SequenceCollaboration : public clSequenceBase {
public:
    SequenceCollaboration();
    SequenceCollaboration *Release(bool deleteThis); // 0x00760BB0 (slot 0)
    void Init();                                     // 0x00760C30 (slot 1)
    void *field_28;                         // +0x28
};
class clSequenceContinueAd : public clSequenceBase {
public:
    clSequenceContinueAd();
    void *field_28;                         // +0x28
    union { SequenceNetState *netState_2C; void *field2C; }; // +0x2C
    void InitContinueAd(); // recovered from clSequenceContinueAd.cpp
    void Release(bool); // recovered from clSequenceContinueAd.cpp
    void Slot3(); // recovered from clSequenceContinueAd.cpp
};
class clSequenceCourseSelect : public clSequenceBase {
public:
    clSequenceCourseSelect *Release(bool deleteThis); // 0x007620C0 (slot 0)
    ~clSequenceCourseSelect();         // 0x007620F0 (destructor body)
    void Init();                       // 0x00762190 (slot 1)

    void *field2C;                     // +0x2C  released with the menu-net helper (RTTI base)
    void *field30;                     // +0x30
};
class clSequenceCupSelect : public clSequenceBase {
public:
    clSequenceCupSelect();
    void *field_28;                         // +0x28
    void Init(); // recovered from clSequenceCupSelect.cpp
    mkdx::clSequenceCupSelect* Release(bool); // recovered from clSequenceCupSelect.cpp
};
class clSequenceDataStay : public clSequenceBase {
public:
    clSequenceDataStay();
    void Release(int freeFlag);
    void Init();
    virtual ~clSequenceDataStay();
    int32_t field_28;                       // +0x28 = 2
    void *field_2C;                         // +0x2C
    void *field_30;                         // +0x30
    f32 field_34;                          // +0x34
    f32 field_38;                          // +0x38
    uint8_t field_3C;                       // +0x3C
};
class clSequenceEnding : public clSequenceBase {
public:
    clSequenceEnding();
    void Release(int freeFlag);
    virtual void Update();
    EmbeddedSub28 sub_28;                   // +0x28 embedded clEndingScene
    int32_t field_100;                      // +0x100
};
class SequenceEventNoticeInGame : public clSequenceBase {
public:
    SequenceEventNoticeInGame();
    void *field_28;                         // +0x28
    void Init(); // recovered from SequenceEventNoticeInGame.cpp
    mkdx::SequenceEventNoticeInGame* Release(bool); // recovered from SequenceEventNoticeInGame.cpp
};
class clSequenceKingTeresaStamp : public clSequenceBase {
public:
    clSequenceKingTeresaStamp();
    void *field_28;                         // +0x28
    void Init(); // recovered from clSequenceKingTeresaStamp.cpp
    mkdx::clSequenceKingTeresaStamp* Release(bool); // recovered from clSequenceKingTeresaStamp.cpp
};
class clSequenceLogo : public clSequenceBase {
public:
    clSequenceLogo();
    void *field_28;                         // +0x28
    void InitLogo(); // recovered from clSequenceLogo.cpp
    void Release(bool); // recovered from clSequenceLogo.cpp
    void Slot3(); // recovered from clSequenceLogo.cpp
};
class clSequenceMarioCoin : public clSequenceBase {
public:
    clSequenceMarioCoin();
    void *field_28;                         // +0x28
    uint8_t field_2C;                       // +0x2C
};
class clSequenceItemSlot : public clSequenceBase {
public:
    clSequenceItemSlot();
    void Release(int freeFlag);
    void Init();
    virtual void Slot2();
    void *field_28;                         // +0x28
};
class clSequenceNotice : public clSequenceBase {
public:
    clSequenceNotice();
    void *field_28;                         // +0x28
    void Init(); // recovered from clSequenceNotice.cpp
    mkdx::clSequenceNotice* Release(bool); // recovered from clSequenceNotice.cpp
};
class clSequenceQRRead : public clSequenceBase {
public:
    explicit clSequenceQRRead(bool createNetState);
    void *field_28;                         // +0x28
    SequenceNetState *netState_2C;          // +0x2C
    uint8_t field_30;                       // +0x30
};
class clSequenceRace : public clSequenceBase {
public:
    clSequenceRace();
    void *raceHolder_2C;                    // +0x2C 4-byte holder wrapping a 0x82C race block
};
class clSequenceStamp : public clSequenceBase {
public:
    clSequenceStamp(int32_t stampId);
    void Release(int freeFlag);
    void Init();
    void *field_28;                         // +0x28
    int32_t stampId_2C;                     // +0x2C
};
class clSequenceSync : public clSequenceBase {
public:
    clSequenceSync *Release(bool deleteThis); // 0x00767D20 (slot 0)
    ~clSequenceSync();                 // 0x00767D50 (destructor body)
    void Init();                       // 0x00767DF0 (slot 1)

    void *field2C;                     // +0x2C  released with the menu-net helper (RTTI base)
    void *field30;                     // +0x30
};
class clSequenceTeamSelect : public clSequenceBase {
public:
    clSequenceTeamSelect *Release(bool deleteThis); // 0x00767E90 (slot 0)
    ~clSequenceTeamSelect();           // 0x00767EC0 (destructor body)
    void Init();                       // 0x00767F60 (slot 1)

    void *field2C;                     // +0x2C  released with the menu-net helper (RTTI base)
    void *field30;                     // +0x30
};
class clSequenceTitleSelect : public clSequenceBase {
public:
    clSequenceTitleSelect();
    void *field_28;                         // +0x28
    void Init(); // recovered from clSequenceTitleSelect.cpp
    mkdx::clSequenceTitleSelect* Release(bool); // recovered from clSequenceTitleSelect.cpp
};
// ---------------------------------------------------------------------------
// Helper constructors referenced by the selectors above
// ---------------------------------------------------------------------------
SequenceNetState *ConstructSequenceNetState(void *storage);   // 0x00720610
SequenceNetSlots *ConstructSequenceNetSlots(void *storage);   // 0x006F7F40
void ConstructEndingSub28(void *object);                       // 0x007E1930
void ConstructCloneChallengeSub28(void *object);               // 0x007DAD50
void ConstructCloneChallengeLoadSub28(void *object);           // 0x007A34A0
// Constructors of the objects the sequence Init methods allocate.
void *ConstructCollaborationObject(void *storage);   // 0x007DD0D0
void *ConstructTitleSelectObject(void *storage);      // 0x007F8E80
void NotifyTitleSelectOwner();                        // 0x00800D20
void *ConstructEventNoticeObject(void *storage);       // 0x007E21C0
void *ConstructStampObject(void *storage, void *stampId); // 0x007F50A0
void *ConstructCCSelectPanel(void *storage, int flag);  // 0x007E89D0
void ConstructCCSelectSubObject(void *object);          // 0x00776D80
void NotifyCCSelectOwner(int mode);                    // 0x00800E60 (mode in ECX)
void *ConstructCloneAvatarEntryObject(void *storage);  // 0x007D87C0
void *ConstructCloneLoadObject(void *storage);         // 0x00781720
void AppendScreenLabel(int x, int y, const char *text); // 0x00854E70
void *ConstructNoticeObject(void *storage);            // 0x007F1B20
void *ConstructCupSelectObject(void *storage);         // 0x007E0D80
void *ConstructCloneRuleObject(void *storage);         // 0x007DC9C0
void *ConstructCourseSelectObject(void *storage);      // 0x007DFAF0
int32_t ComputeNextSelector(void *sceneManager);      // 0x007BDD30 (scene manager in EAX)
void DestroyCloneChallengeSub28(void *object);         // 0x007DAF10
void *ConstructSyncObject(void *storage);              // 0x007F5FE0
void *ConstructTeamSelectObject(void *storage);        // 0x007F6B30
void *ConstructBlockSelectObject(void *storage);       // 0x007D5EB0
// 0x00765BA0 - releases the 8-byte helper at menu-net +0x2C.
void ReleaseSequenceNetSlots(void *slots);
// 0x0075F8C0 - shared-pointer assignment for the clCloneBattleScene singleton
// pair [0xEBC650]/[0xEBC654]; the new object arrives in EAX.
void AssignCloneBattleScene(void *object);
// Item-select sequence (vtable 0x009F59C0). The three dwords at +0x28/+0x2C/
// +0x30 are released in that order by the destructor; +0x2C goes through the
// menu-net helper, so the base is RTTI-consistent with clSequenceMenuNetBase
// (modelled flat, like clSequenceCourseSelect).
class clSequenceItemSelect : public clSequenceBase {
public:
    ~clSequenceItemSelect();           // 0x00765EC0 (destructor body)
    clSequenceItemSelect *Release(bool deleteThis); // 0x00765E90 (slot 0)
    void Init();                       // 0x00765F60 (slot 1)
    void ReleaseSubObject();           // 0x00765FD0
    void UpdatePhase();                // 0x00766060 (slot 3)

    void *field2C;                     // +0x2C
    void *field30;                     // +0x30
};
// Gate tested by clSequenceItemSelect::Update (0x00EB8F88).
extern int32_t g_itemSelectGate;        // 0x00EB8F88
// Continue sequence (credit screen). +0x30 is the continue screen object;
// +0x40 indexes the phase-handler table at 0x00A7A0E0.
class clSequenceContinue : public clSequenceBase {
public:
    clSequenceContinue *Release(bool deleteThis); // 0x00760CA0 (slot 0)
    ~clSequenceContinue();                        // 0x00760CD0 (destructor body)
    void ReleaseScreen();                         // 0x00761000
    void UpdatePhase();                           // 0x00761070 (slot 3)

    void *field2C;                                // +0x2C
    void *field30;                                // +0x30
    uint8_t pad34[0x0C];                           // +0x34
    int32_t field40;                              // +0x40
};
// The table owner [0xEAEEC4] points at an object whose dwords
// +0xCC..+0x194 (50 entries) are cleared to 6 by 0x00676710.
struct ContinueArrayOwner {
    uint8_t pad00[0xCC];                           // +0x00
    int32_t entries[50];                          // +0xCC..+0x194
};
extern void **g_continueArrayOwner;                // 0x00EAEEC4
extern void *g_continueOwner;                     // 0x00EAEEB8
extern int32_t g_continueCursor;                  // 0x00A7AF28
// Phase-handler table read as [field40*4 + 0xA7A0E0]; its true length is not
// established, the modelled bound is the largest index seen plus one.
struct ContinuePhaseTable { void *handler[16]; };
extern ContinuePhaseTable g_continuePhaseTable;   // 0x00A7A0E0
// Record read by the scene-state helpers 0x008F0970 / 0x008F0B50.
struct ContinueSceneRecord {
    uint8_t pad00[0x04];                           // +0x00
    void *field04;                                // +0x04  interface dispatched
    int32_t field08;                              // +0x08
    int32_t field0C;                              // +0x0C  compared with 0x876500
    uint8_t field10;                              // +0x10
};
int32_t ReadContinueSceneRecord(ContinueSceneRecord *record, int32_t *out); // 0x008F0970
int32_t SubmitContinueSceneRecord(ContinueSceneRecord *record);            // 0x008F0B50
extern uint8_t g_continueFlag;                     // 0x00EAF507
extern int32_t g_continueMode;                     // 0x00EAFA0C
extern int32_t g_continueState;                    // 0x00EB8F8C
// Canonical clSequenceBoot: the definition that lived in clSequenceBoot.h was
// merged here (that header includes this one, so it cannot be the other way
// round).  Members are the union of both reconstructions.
class clSequenceBoot : public clSequenceBase {
public:
    clSequenceBoot();                       // 0x0075E860 (body in clSequenceBase.cpp)
    clSequenceBoot *Release(bool deleteThis); // 0x0075E8A0 (slot 0)
    void Init();                            // 0x0075E910 (slot 1, deferred)
    void Leave();                           // 0x0075E9C0 (slot 2, deferred)
    void Update(float deltaTime);           // 0x0075EAF0 (slot 3; signature differs from clSequenceBase::Update())
    int32_t field_28;                       // +0x28 next_sequence_id
    void *field_2C;                         // +0x2C boot_object
    uint16_t field_30;                      // +0x30 flags_30
};
class clSequenceCourseMirrorSelect : public clSequenceBase {
public:
    clSequenceCourseMirrorSelect();
    void Release(int freeFlag);
    void Init();
    void ReleaseScene();
    virtual ~clSequenceCourseMirrorSelect();
    void *field_28;                         // +0x28 net state
    union { SequenceNetSlots *slots_2C; void *subObject2C; }; // +0x2C
    void *field_30;                         // +0x30 scene
};
}
