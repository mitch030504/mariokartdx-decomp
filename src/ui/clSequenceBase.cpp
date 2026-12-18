// ---------------------------------------------------------------------------
// clSequenceBase.cpp - base selector object, the two sequence net helpers and
// the constructors of the selector classes assigned to chunk 4.
//
// Every function is annotated with the lift VA and the register that really
// holds the object (the guest uses EAX/ECX/ESI/EDI and stack arguments, not
// only MSVC thiscall).  Class names of constructors come from the final vtable
// in the body, matched against docs/plans/re/rtti-map.json; the formatted
// name literal is the class's own RTTI name.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
#include "mkdx/ui/clSequenceBoot.h"
#include <cstring>
namespace mkdx {
// A guest object with a virtual scalar-deleting destructor in slot 0.
struct ReleasableDestroy {
    virtual void destroy(int freeFlag) = 0;
};
// Minimal view of the clone-battle scene, only the fields this unit touches.
// Offsets are guest offsets; the unit never treats it as `this`.
struct CloneBattleSub {
    uint8_t pad_00[0x150];
    uint8_t field_150;                  // +0x150
    int32_t field_154;                  // +0x154
};
struct clCloneBattleScene {
    uint8_t pad_00[0xD4];
    CloneBattleSub *field_D4;           // +0xD4
    uint8_t pad_D8[0x340 - 0xD8];
    uint8_t field_340;                  // +0x340
};
// External guest bodies (not reconstructed in this unit).
void ConstructCloneBattleScene(void *scene);        // 0x007DA0A0
void ConstructCloneChallengeSub28(void *sub);       // 0x007DAD50
void ConstructCloneChallengeLoadSub28(void *sub);   // 0x007A34A0
void ConstructEndingSub28(void *sub);               // 0x007E1930
void *BuildRaceBlock(void *storage);                // 0x00749A90
void CopyQrSlot(void *pushedArg, void *esiArg);     // 0x00799550, 2nd arg in ESI
void UpdateQrScene(void *scene);                    // 0x0079A310
void AssignCloneBattleScene(void *scene);            // 0x0075F8C0
// ---------------------------------------------------------------------------
// clSequenceBase
// ---------------------------------------------------------------------------
// @lift 0075E470
// @this ecx
// @class clSequenceBase
// @branches 0
// @indirect 0
clSequenceBase::clSequenceBase()
{
    // The guest body only installs vtable 0x009F4D2C; no field is written.
}
// @lift 0075E480
// @this ecx
// @class clSequenceBase
// @branches 0
// @indirect 1
void clSequenceBase::Update()
{
    // Slot 3 trampoline: forwards to slot 4 through the vtable (+0x10).
    UpdateImpl();
}
// @lift 00766D50
// @this esi
// @class clSequenceBase
// @branches 1
// @indirect 1
void clSequenceBase::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0): the vtable store is implicit in C++.
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// ---------------------------------------------------------------------------
// Sequence network helpers
// ---------------------------------------------------------------------------
// @lift 006F7F40
// @this eax
// @class SequenceNetSlots
// @branches 2
// @indirect 0
SequenceNetSlots::SequenceNetSlots()
{
    field_00 = 0;
    field_04 = 0x4000;
    if (g_pNetwork) {
        // [[g_pNetwork]+4]+0x114 holds four pointers to 8-byte net slots; each
        // slot's first two words are cleared in place.
        uint32_t *slots = reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(*reinterpret_cast<void **>(
                static_cast<uint8_t *>(g_pNetwork) + 4)) + 0x114);
        for (int i = 0; i < 4; ++i) {
            uint32_t *slot = reinterpret_cast<uint32_t *>(slots[i]);
            slot[0] = 0;
            slot[1] = 0;
        }
    }
}
// @lift 00720610
// @this eax
// @class SequenceNetState
// @branches 1
// @indirect 0
// @delegated 0x0C 0x10 0x14 0x16 0x18 0x1C 0x20 0x24 0x28 0x2A 0x2C 0x30 0x34 0x38 0x3C 0x3E 0x40 0x44 0x48 0x4C 0x50 0x52
SequenceNetState::SequenceNetState()
{
    field_58 = 0;
    channels[3].tail = -1;   // +0x54 net-slot index (lift 0x0072061F)
    field_5C = -1;
    for (int i = 0; i < 4; ++i) {
        channels[i].field_00 = -1;
        channels[i].timeout = 0x4650;
        channels[i].field_08 = -1;
        channels[i].phase = 0;
        channels[i].state = 0;
        channels[i].field_10 = 0;
    }
    flag_04 = 0;
    active = (g_pNetwork != nullptr) ? 1 : 0;
    g_netState = this;
    if (active)
        channels[3].tail = g_netOwnSlot;  // +0x54
    // NOTE: the lift stores the four `state` bytes a second time after the
    // branch; the second store wins and is behaviourally the same as above.
}
// ---------------------------------------------------------------------------
// Selector constructors.  Each one is the inlined base initialisation
// (flag_04 = 0; sprintf_s(name, 0x20, "<class>")) plus the class's own vtable
// and field clears.
// ---------------------------------------------------------------------------
// @lift 00755DB0
// @this esi
// @class clSequenceBanapassAfterRace
// @branches 1
// @indirect 1
// @extra 0x05
clSequenceBanapassAfterRace::clSequenceBanapassAfterRace()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceBanapassAfterRace");
    // final vtable 0x009F4AA0 (RTTI clSequenceBanapassAfterRace)
    field_28 = 1;
    field_2C = nullptr;
    field_30 = nullptr;
    field_34 = 0;
    field_38 = nullptr;
    field_40 = nullptr;
    field_44 = nullptr;
    // [0xEAEE5C] is scene_selector_alt (docs/plans/re/global-tables.md #18).
    uint8_t *selectorAlt = *reinterpret_cast<uint8_t **>(0x00EAEE5C);
    field_3C = *reinterpret_cast<void **>(selectorAlt + 0x108);
    // [0xEC3738] is the bngrw card-reader request block (docs/validation/C15).
    uint8_t *cardBlock = *reinterpret_cast<uint8_t **>(0x00EC3738);
    if (*reinterpret_cast<int32_t *>(cardBlock + 0xFC) < 2)
        *reinterpret_cast<int32_t *>(cardBlock + 0xF0) = 10;
    // NOTE: clears +0x20..+0xEF (0xD0 bytes), including the fields just set.
    std::memset(reinterpret_cast<uint8_t *>(this) + 0x20, 0, 0xD0);
}
// @lift 00758940
// @this esi
// @class clSequenceBanapassBuy
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceBanapassBuy::clSequenceBanapassBuy()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceBanapassBuy");
    field_2C = nullptr;
    field_30 = 0;
    field_34 = nullptr;
    field_38 = nullptr;
    field_3C = nullptr;
    // final vtable 0x009F4AF4 (RTTI clSequenceBanapassBuy)
    field_28 = 1;
}
// @lift 0075E740
// @this esi
// @class clSequenceBlockSelect
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceBlockSelect::clSequenceBlockSelect()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceBlockSelect");
    // final vtable 0x009F4D68 (RTTI clSequenceBlockSelect)
    field_28 = 0;
}
// @lift 0075E860
// @this esi
// @class clSequenceBoot
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceBoot::clSequenceBoot()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceBoot");
    field_2C = nullptr;
    field_30 = 0;
    // final vtable 0x009F4D9C (RTTI clSequenceBoot)
    field_28 = 1;
}
// @lift 0075EBC0
// @this esi
// @class clSequenceCantBuyCard
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceCantBuyCard::clSequenceCantBuyCard()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCantBuyCard");
    // final vtable 0x009F4DD8 (RTTI clSequenceCantBuyCard)
    field_28 = 0;
}
// @lift 0075ED10
// @this esi
// @class clSequenceCCSelect
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceCCSelect::clSequenceCCSelect()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCCSelect");
    // final vtable 0x009F4E10 (RTTI clSequenceCCSelect)
    field_28 = 0;
}
// @lift 0075F200
// @this esi
// @class clSequenceCloneAvatarEntry
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceCloneAvatarEntry::clSequenceCloneAvatarEntry()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCloneAvatarEntry");
    // final vtable 0x009F4E90 (RTTI clSequenceCloneAvatarEntry)
    field_28 = 0;
}
// @lift 0075F360
// @this esi
// @class clSequenceCloneAvatarResult
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceCloneAvatarResult::clSequenceCloneAvatarResult()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCloneAvatarResult");
    // final vtable 0x009F4EE8 (RTTI clSequenceCloneAvatarResult)
    field_28 = 0;
}
// @lift 0075F560
// @this esi
// @class clSequenceCloneBattle
// @branches 3
// @indirect 1
// @extra 0x05
clSequenceCloneBattle::clSequenceCloneBattle()
{
    // The guest receives `this` in [ebp+8] (ret 4), not in ECX.
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCloneBattle");
    // final vtable 0x009F4F3C (RTTI clSequenceCloneBattle)
    if (g_cloneBattleScene == nullptr) {
        // SEH-guarded allocation: the block is freed if the constructor throws.
        void *scene = AllocGuestBlock(0x47C);
        if (scene)
            ConstructCloneBattleScene(scene);
        else
            scene = nullptr;
        AssignCloneBattleScene(scene);
    }
    clCloneBattleScene *scene = static_cast<clCloneBattleScene *>(g_cloneBattleScene);
    scene->field_340 = 0;
    if (scene->field_D4) {
        scene->field_D4->field_150 = 0;
        scene->field_D4->field_154 = 10;
    }
}
// @lift 0075F8C0
// @this esi
// @class SharedBlock
// @branches 7
// @indirect 2
void AssignCloneBattleScene(void *scene)
{
    // The new scene arrives in EAX.  A fresh {1,0} shared block is installed
    // next to it and the previous block is released.
    SharedBlock *block = nullptr;
    if (scene) {
        block = static_cast<SharedBlock *>(AllocGuestBlock(8));
        if (block) {
            block->strong = 1;
            block->weak = 0;
        } else {
            block = nullptr;
        }
    }
    ReleasableDestroy *old = static_cast<ReleasableDestroy *>(g_cloneBattleScene);
    g_cloneBattleScene = scene;
    SharedBlock *oldRef = static_cast<SharedBlock *>(g_cloneBattleSceneRef);
    g_cloneBattleSceneRef = block;
    if (!oldRef)
        return;
    if (--oldRef->strong)
        return;
    if (old)
        old->destroy(1);
    if (oldRef->strong || oldRef->weak)
        return;
    --g_crtBlockCount;
    FreeGuestBlock(oldRef);
}
// @lift 0075F940
// @this esi
// @class clSequenceCloneChallenge
// @branches 0
// @indirect 1
// @extra 0x05 0x28
clSequenceCloneChallenge::clSequenceCloneChallenge()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCloneChallenge");
    // final vtable 0x009F4F7C (RTTI clSequenceCloneChallenge)
    ConstructCloneChallengeSub28(&sub_28);
}
// @lift 0075FB10
// @this esi
// @class clSequenceCloneChallengeLoad
// @branches 0
// @indirect 1
// @extra 0x05 0x28
clSequenceCloneChallengeLoad::clSequenceCloneChallengeLoad()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCloneChallengeLoad");
    // final vtable 0x009F4FC0 (RTTI clSequenceCloneChallengeLoad)
    ConstructCloneChallengeLoadSub28(&sub_28);
    field_BC = nullptr;
    field_C0 = -1;
    field_C4 = 0;
}
// @lift 0075FDF0
// @this esi
// @class clSequenceCloneChallengeSelect
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceCloneChallengeSelect::clSequenceCloneChallengeSelect()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCloneChallengeSelect");
    // final vtable 0x009F5004 (RTTI clSequenceCloneChallengeSelect)
    field_28 = 0;
}
// @lift 0075FF70
// @this esi
// @class clSequenceCloneCourseSelect
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceCloneCourseSelect::clSequenceCloneCourseSelect()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCloneCourseSelect");
    // final vtable 0x009F5044 (RTTI clSequenceCloneCourseSelect)
    field_28 = 0;
}
// @lift 007600D0
// @this esi
// @class clSequenceCloneLoad
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceCloneLoad::clSequenceCloneLoad()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCloneLoad");
    field_28 = nullptr;
    field_2C = 0;
    field_30 = nullptr;
    // final vtable 0x009F5128 (RTTI clSequenceCloneLoad)
    field_34 = 1;
}
// @lift 00760A30
// @this esi
// @class clSequenceCloneRule
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceCloneRule::clSequenceCloneRule()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCloneRule");
    // final vtable 0x009F524C (RTTI clSequenceCloneRule)
    field_28 = 0;
}
// @lift 00760B80
// @this esi
// @class SequenceCollaboration
// @branches 0
// @indirect 1
// @extra 0x05
SequenceCollaboration::SequenceCollaboration()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "SequenceCollaboration");
    // final vtable 0x009F5288 (RTTI SequenceCollaboration)
    field_28 = 0;
}
// @lift 00761DB0
// @this esi
// @class clSequenceContinueAd
// @branches 1
// @indirect 1
// @extra 0x05
clSequenceContinueAd::clSequenceContinueAd()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceContinueAd");
    // final vtable 0x009F536C (RTTI clSequenceContinueAd)
    field_28 = nullptr;
    SequenceNetState *state =
        static_cast<SequenceNetState *>(AllocGuestBlock(0x60));
    if (state)
        new (state) SequenceNetState();
    netState_2C = state;
}
// @lift 00762200
// @this esi
// @class clSequenceCupSelect
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceCupSelect::clSequenceCupSelect()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceCupSelect");
    // final vtable 0x009F5424 (RTTI clSequenceCupSelect)
    field_28 = 0;
}
// @lift 00762350
// @this esi
// @class clSequenceDataStay
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceDataStay::clSequenceDataStay()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceDataStay");
    field_2C = nullptr;
    field_30 = nullptr;
    // final vtable 0x009F5480 (RTTI clSequenceDataStay)
    field_28 = 2;
    field_3C = 0;
    // [0xEC2A34] is a layout/settings owner (docs/plans/re/race-flow.md reads it).
    uint8_t *owner = *reinterpret_cast<uint8_t **>(0x00EC2A34);
    field_34 = *reinterpret_cast<float *>(owner + 0x10);
    field_38 = *reinterpret_cast<float *>(owner + 0x14);
}
// @lift 00762660
// @this esi
// @class clSequenceEnding
// @branches 0
// @indirect 1
// @extra 0x05 0x28
clSequenceEnding::clSequenceEnding()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceEnding");
    // final vtable 0x009F54D4 (RTTI clSequenceEnding)
    ConstructEndingSub28(&sub_28);
}
// @lift 00762900
// @this esi
// @class SequenceEventNoticeInGame
// @branches 0
// @indirect 1
// @extra 0x05
SequenceEventNoticeInGame::SequenceEventNoticeInGame()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "SequenceEventNoticeInGame");
    // final vtable 0x009F5550 (RTTI SequenceEventNoticeInGame)
    field_28 = 0;
}
// @lift 00763E80
// @this esi
// @class clSequenceKingTeresaStamp
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceKingTeresaStamp::clSequenceKingTeresaStamp()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceKingTeresaStamp");
    // final vtable 0x009F5704 (RTTI clSequenceKingTeresaStamp)
    field_28 = 0;
}
// @lift 00763FB0
// @this esi
// @class clSequenceLogo
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceLogo::clSequenceLogo()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceLogo");
    // final vtable 0x009F5748 (RTTI clSequenceLogo)
    field_28 = 0;
}
// @lift 00764190
// @this esi
// @class clSequenceMarioCoin
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceMarioCoin::clSequenceMarioCoin()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceMarioCoin");
    // final vtable 0x009F5780 (RTTI clSequenceMarioCoin)
    field_28 = 0;
    field_2C = 0;
}
// @lift 00765A20
// @this esi
// @class clSequenceMenuNetBase
// @branches 2
// @indirect 1
// @extra 0x05
clSequenceMenuNetBase::clSequenceMenuNetBase()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceMenuNetBase");
    // final vtable 0x009F5948 (RTTI clSequenceMenuNetBase)
    slots_2C = nullptr;
    SequenceNetState *state =
        static_cast<SequenceNetState *>(AllocGuestBlock(0x60));
    if (state)
        new (state) SequenceNetState();
    netState_28 = state;
    SequenceNetSlots *slots =
        static_cast<SequenceNetSlots *>(AllocGuestBlock(8));
    if (slots)
        new (slots) SequenceNetSlots();
    slots_2C = slots;
}
// @lift 007660C0
// @this esi
// @class clSequenceItemSlot
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceItemSlot::clSequenceItemSlot()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceItemSlot");
    // final vtable 0x009F59F8 (RTTI clSequenceItemSlot)
    field_28 = 0;
}
// @lift 00766E30
// @this esi
// @class clSequenceNotice
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceNotice::clSequenceNotice()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceNotice");
    // final vtable 0x009F5B44 (RTTI clSequenceNotice)
    field_28 = 0;
}
// @lift 007673F0
// @this esi
// @class clSequenceQRRead
// @branches 2
// @indirect 1
// @extra 0x05
clSequenceQRRead::clSequenceQRRead(bool createNetState)
{
    // `this` arrives in ESI, the bool in [ebp+8] (ret 4).
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceQRRead");
    field_30 = createNetState ? 1 : 0;
    // final vtable 0x009F5BB4 (RTTI clSequenceQRRead)
    field_28 = nullptr;
    netState_2C = nullptr;
    if (createNetState) {
        SequenceNetState *state =
            static_cast<SequenceNetState *>(AllocGuestBlock(0x60));
        if (state)
            new (state) SequenceNetState();
        netState_2C = state;
    }
}
// @lift 00767680
// @this edi
// @class clSequenceRace
// @branches 6
// @indirect 3
// @extra 0x05
clSequenceRace::clSequenceRace()
{
    // `this` arrives in [ebp+8] (ret 4).
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceRace");
    // final vtable 0x009F5C20 (RTTI clSequenceRace)
    raceHolder_2C = nullptr;
    uint8_t *qr = static_cast<uint8_t *>(g_qrScene);
    if (qr) {
        UpdateQrScene(qr);
        qr = static_cast<uint8_t *>(g_qrScene);
        int32_t previous = *reinterpret_cast<int32_t *>(qr + 0x304);
        int32_t next = previous + 1;
        *reinterpret_cast<int32_t *>(qr + 0x304) = next;
        if (next >= 2)
            *reinterpret_cast<int32_t *>(qr + 0x304) = 1;
        // 0x180-byte slot records after a 4-byte header; the copy helper takes
        // its second argument (the freshly selected slot) in ESI.
        CopyQrSlot(qr + previous * 0x180 + 4, qr + next * 0x180 + 4);
    }
    if (g_pRaceData) {
        static_cast<ReleasableDestroy *>(g_pRaceData)->destroy(1);
        g_pRaceData = nullptr;
    }
    if (g_pRaceManager) {
        static_cast<ReleasableDestroy *>(g_pRaceManager)->destroy(1);
        g_pRaceManager = nullptr;
    }
    uint32_t *holder = static_cast<uint32_t *>(AllocGuestBlock(4));
    if (holder) {
        *holder = 0;
        void *block = AllocGuestBlock(0x82C);
        if (block) {
            *holder = reinterpret_cast<uint32_t>(BuildRaceBlock(block));
            raceHolder_2C = holder;
        } else {
            *holder = 0;
            raceHolder_2C = holder;
        }
    } else {
        raceHolder_2C = nullptr;
    }
}
// @lift 00767BE0
// @this esi
// @class clSequenceStamp
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceStamp::clSequenceStamp(int32_t stampId)
{
    // `this` arrives in ESI, the id in [ebp+8] (ret 4).
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceStamp");
    // final vtable 0x009F5C54 (RTTI clSequenceStamp)
    field_28 = nullptr;
    stampId_2C = stampId;
}
// @lift 007695E0
// @this esi
// @class clSequenceTitleSelect
// @branches 0
// @indirect 1
// @extra 0x05
clSequenceTitleSelect::clSequenceTitleSelect()
{
    flag_04 = 0;
    sprintf_s(name, sizeof name, "clSequenceTitleSelect");
    // final vtable 0x009F5D78 (RTTI clSequenceTitleSelect)
    field_28 = 0;
}
}
