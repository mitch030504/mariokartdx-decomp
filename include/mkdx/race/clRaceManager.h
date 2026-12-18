// ---------------------------------------------------------------------------
// clRaceManager.h - the ten-state race machine [0x00EAEE80]
//
// RTTI clRaceManager, vtable 0x009F420C, 7 slots, base xelib::clTaskBase.
// It owns the current race-state object (+0x38) and the embedded race block
// (+0x48, 0x50 bytes: rank object, frame gate bitmap, timers).
// See docs/plans/re/race-flow.md §1.3 and race-state.md.
// ---------------------------------------------------------------------------
#pragma once

#include "race_common.h"

namespace mkdx {

// One of the ten race states, ids 1..10 (factory 0x749870, table 0x749A68).
enum RaceStateId : int32_t {
    RaceStateInitialize = 1,
    RaceStatePreStartDemo = 2,
    RaceStateLiveWait = 3,
    RaceStateStartCount = 4,
    RaceStateRace = 5,
    RaceStateGoal = 6,
    RaceStateTimeUp = 7,
    RaceStateEnd = 8,
    RaceStateVSWait = 9,
    RaceStateTestRun = 10,
};

// clRaceManager - [0x00EAEE80], base clTaskBase, vtable 0x009F420C.
class clRaceManager : public xelib::clTaskBase {
public:
    clRaceManager();                                    // 0x00747E80 (not in batch)
    ~clRaceManager() override;                          // 0x00747F60 (slot 0 body)
    clRaceManager *Release(bool deleteThis);            // 0x00747F00 (slot 0)
    void Update(float deltaTime) override;               // 0x007491F0 (slot 2)
    const char *Name() override;                         // 0x00747DE0 (slot 6)

    void Step(float deltaTime);                         // 0x00749520
    void UpdateCameraSoundAnchor();                     // 0x00749650
    void CheckRankThreshold();                         // 0x00749730

    clRaceStateInterface *state;                        // +0x38
    int32_t requestedState;                             // +0x3C
    int32_t previousState;                              // +0x40
    int32_t fallbackState;                              // +0x44
    // clRaceBlock embedded at +0x48 (corpus mkdx_cl_race_block, 0x50 bytes);
    // members are flattened at their absolute object offsets.
    clRaceScene *raceOwner;                             // +0x48
    void *rankObject;                                   // +0x4C
    void *rankB;                                        // +0x50
    void *rankC;                                        // +0x54
    uint32_t *frameBitmap;                              // +0x58
    uint32_t frameBitmapN;                              // +0x5C
    uint32_t frameBitmapUsed;                           // +0x60
    int32_t remainingMs;                                // +0x64
    int32_t remainingMinMs;                             // +0x68
    int32_t remainingMaxMs;                             // +0x6C
    uint8_t remainingDirty;                             // +0x70
    uint8_t pad_0071[3];                                // +0x71
    int32_t elapsedMs;                                  // +0x74
    int32_t elapsedMinMs;                               // +0x78
    int32_t elapsedMaxMs;                               // +0x7C
    uint8_t elapsedDirty;                               // +0x80
    uint8_t pad_0081[3];                                // +0x81
    float blockFloat3C;                                 // +0x84
    uint8_t pad_0088[0x10];                             // +0x88
    uint8_t forceRerun;                                 // +0x98
    uint8_t pad_0099[3];                                // +0x99
    void *hudLink;                                      // +0x9C
};

// Helpers outside this group (declared here with their guest VA).
void ReleaseRaceResources(clRaceManager *manager);      // 0x00748F00
void ApplyRequestedState(clRaceManager *manager);       // 0x00749580
void UpdateRankOrder(void *rankObject, float dt);       // 0x00430460
void RaceHudUpdate(void *hudLink);                       // 0x0074C5C0
void Vec3Subtract(float *out, const float *a, const float *b); // 0x00410140
void SoundManagerPostVector(void *soundManager, const float *position,
                            void *node, void *nodeEnd, void *nodeField); // 0x004B8390

} // namespace mkdx
