// ---------------------------------------------------------------------------
// clSequenceManager.h - the front-end sequence manager [0x00EAEE58]
//
// RTTI clSequenceManager, vtable 0x009F4924, 7 slots, base xelib::clTaskBase.
// It owns the current sequence object (+0x38) and the selector machine
// (+0x3C current, +0x40 pending, +0x44 previous, +0x48 handoff, +0x4C sync
// tick, +0x50 active flag). Object size 0x54.
//
// The factory (0x00755260, 67-entry jump table at 0x00755B78) and the
// constructor/ChangeSequence live outside this batch; the class declares them
// so the reconstructed member functions keep their real signatures.
// ---------------------------------------------------------------------------
#pragma once

#include "ui_common.h"
#include "clSequenceBase.h"

namespace mkdx {

// Selector ids of the front-end state machine (jump table at 0x00755B78,
// 0..0x42). Class names are RTTI-confirmed except where noted in the pilot
// MAPPING; only the ids used by this batch's bodies are spelled out here.
enum class SequenceId : int32_t {
    Boot = 0,                    // clSequenceBoot
    DataStay = 1,                // clSequenceDataStay
    Notice = 2,                  // clSequenceNotice
    Logo = 3,                    // clSequenceLogo
    GameDemo = 4,                // clSequenceGameDemo
    Title = 5,                   // clSequenceTitle
    PlayDemo = 6,                // clSequencePlayDemo
    EventResult = 7,             // clSequenceEventResult
    EventNotice = 8,             // clSequenceEventNotice
    Matching = 9,                // clSequenceMatching (one of the network pair)
    Matching2 = 10,              // clSequenceMatching (same factory block as 9)
    QRRead2 = 17,                // clSequenceQRRead (ctor arg 1)
    QRRead3 = 18,                // clSequenceQRRead (same block as 17)
};

constexpr int32_t kNoSelector = -1;

class clSequenceManager : public xelib::clTaskBase {
public:
    clSequenceManager();                                    // 0x00754F50 (B20)
    ~clSequenceManager() override;                          // 0x00755040
    clSequenceManager *Release(bool deleteThis);            // 0x00755010
    void Update(float deltaTime) override;                   // 0x007551A0
    void ChangeSequence(SequenceId next);                   // 0x00755C90 (B20)
    void CreateSequence(SequenceId next);                   // 0x00755260 (B20)

    clSequenceBase *sequence;           // +0x38
    union {
        SequenceId selector;            // +0x3C
        int32_t sequenceId_3C;          // +0x3C  same word, name used by the minimal ui_common model
    };
    union {
        int32_t pendingSelector;        // +0x40  SequenceId or -1
        void *field40;                  // +0x40  same word, name used by the minimal ui_common model
        int32_t pending;                // +0x40  older ui_common name
    };
    int32_t previousSelector;           // +0x44  SequenceId or -1
    int32_t handoffSelector;             // +0x48
    int32_t syncTick;                   // +0x4C
    uint8_t activeFlag;                 // +0x50
    uint8_t pad51[3];                   // +0x51
};

// ---------------------------------------------------------------------------
// clSceneManager - [0x00EAEE6C] (PARTIAL: only the members this batch uses)
// ---------------------------------------------------------------------------
// clSceneManager is declared canonically in ui_common.h.

// Lifecycle helpers (defined in clSequenceManager.cpp).
void DestroySequenceResource(SequenceResource *resource);  // 0x00755CD0
void ReleaseCloneBattleScene();                            // 0x0075F860

} // namespace mkdx
