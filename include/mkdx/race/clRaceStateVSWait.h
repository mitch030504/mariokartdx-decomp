// ---------------------------------------------------------------------------
// clRaceStateVSWait.h - race state 9 (VS wait), vtable 0x009F43D0
//
// RTTI clRaceStateVSWait, base clRaceStateInterface, 5 slots. The Update is a
// six-state sub-machine at +0x18 (jump table 0x00754EFC) that waits for the
// VS scene, the racer gate and a short timer; it ends with +0x18 = 6 and
// +0x2D = 1 (race-state.md "Behaviour map").
// ---------------------------------------------------------------------------
#pragma once

#include "race_common.h"

namespace mkdx {

class clRaceStateVSWait : public mkdx::clRaceStateInterface {
public:
    clRaceStateVSWait(clRaceManager *owner, int32_t param); // 0x00754D40 (this in EAX, owner in ECX)
    ~clRaceStateVSWait() override;                          // slot 0 (not in this group)
    void Init() override;                                  // slot 1 (not in this group)
    void Leave() override;                                 // 0x00754DB0 (slot 2)
    void Update(float deltaTime) override;                  // 0x00754DF0 (slot 3)

    float field_10;                     // +0x10
    uint8_t flag_14;                    // +0x14
    uint8_t pad_0015[3];                 // +0x15
    int32_t state;                      // +0x18  sub-machine state 0..6
    uint8_t pad_001C[4];                 // +0x1C
    int32_t field_20;                    // +0x20
    int32_t field_24;                    // +0x24
    float timer;                        // +0x28
    uint8_t flag_2C;                    // +0x2C
    uint8_t flag_2D;                    // +0x2D
};

// Racer view used by the VS gate helper: the object at [0x00EC2A40] points at
// a racer whose gate state is +0x344 and gate byte +0x348.
class clRaceRacerView {
public:
    uint8_t pad_0000[0x344];             // +0x0000
    int32_t gateState;                  // +0x0344
    uint8_t gateByte;                   // +0x0348
};

void InitVSWaitGate(clRaceRacerView **racerSlot);  // 0x007164B0
void ReleaseVSObject();                            // 0x007238A0

extern void *g_raceControl;             // 0x00EBBC40  race scene object (+0x3B0/+0x3B4/+0x3C0)
extern uint8_t g_raceControlFlag;       // 0x00EBBC45
extern void *g_vsObject;                // 0x00EBBB78  released by Leave
extern uint16_t g_vsObjectFlag;         // 0x00EBBB7C
extern clRaceRacerView **g_racerSlot;    // 0x00EC2A40

// Helpers outside this group.
void VSGatePrepare();                  // 0x007283E0
void VSGateAbort();                    // 0x00727240
void VSObjectRelease();                // 0x007238D0
void PostBgmEvent(int32_t a, int32_t b); // 0x004B7D00

extern const double kVSGateTimerLimit;  // 0x00A177E0

} // namespace mkdx
