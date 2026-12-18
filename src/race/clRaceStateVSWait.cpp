// ---------------------------------------------------------------------------
// clRaceStateVSWait.cpp - race state 9 (VS wait), reconstructed from the lift.
// ---------------------------------------------------------------------------
#include "clRaceStateVSWait.h"
#include "clRaceManager.h"
namespace mkdx {
// 0x00754D40 - constructor. Original ABI: object in EAX, owner in ECX, one
// stack argument stored at +0x0C (ret 4).
// @lift 00754D40
// @this eax
// @class clRaceStateVSWait
// @branches 0
// @indirect 0
// @extra 0x10,0x28 (float stores through wrf32, not matched by the integer access regex)
clRaceStateVSWait::clRaceStateVSWait(clRaceManager *owner, int32_t param)
{
    stateId = param;                                    // +0x0C
    field_10 = 0.0f;                                    // +0x10
    timer = 0.0f;                                       // +0x28
    raceBlock = reinterpret_cast<char *>(owner) + 0x48;  // +0x08
    this->owner = owner;                                // +0x04
    flag_14 = 1;                                        // +0x14
    state = 0;                                          // +0x18
    field_20 = 0;                                       // +0x20
    field_24 = 0;                                       // +0x24
    *reinterpret_cast<uint16_t *>(&flag_2C) = 0;         // +0x2C
    *reinterpret_cast<char *>(owner + 0x99) = 1;       // owner+0x99
}
// 0x00754DB0 - Leave (vtable slot 2): release the VS object and stop its BGM.
// @lift 00754DB0
// @this none
// @branches 2
// @indirect 1
void clRaceStateVSWait::Leave()
{
    if (g_vsObject != nullptr) {                        // 0x00EBBB78
        static_cast<Releasable *>(g_vsObject)->Release(true); // vtable slot 0
        g_vsObject = nullptr;
    }
    g_vsObjectFlag = 0;                                 // 0x00EBBB7C
    if (g_soundManager != nullptr)                      // 0x00EC2A34
        PostBgmEvent(0, 0);                             // 0x004B7D00
}
// 0x00754DF0 - Update (vtable slot 3): VS wait sub-machine, state at +0x18.
// @lift 00754DF0
// @this esi   (esi = ecx at entry)
// @class clRaceStateVSWait
// @branches 19
// @indirect 0
// @extra 0x28 (float load/store through rdf32/wrf32, not matched by the integer access regex)
void clRaceStateVSWait::Update(float deltaTime)
{
    switch (state) {
    case 0:
        if (g_raceControl != nullptr && static_cast<char *>(g_raceControl)[0x3B0] != 0) {
            VSGatePrepare();                            // 0x007283E0
            ++state;
        }
        break;
    case 1:
        if (g_raceControl != nullptr &&
            *reinterpret_cast<int32_t *>(static_cast<char *>(g_raceControl) + 0x3C0) >= 0x50) {
            state = 2;
        }
        break;
    case 2:
        if (g_raceControl != nullptr && static_cast<char *>(g_raceControl)[0x3B0] != 0 &&
            flag_2C != 0) {
            InitVSWaitGate(g_racerSlot);                // 0x007164B0
            ++state;
        }
        break;
    case 3: {
        clRaceRacerView *racer = *g_racerSlot;          // 0x00EC2A40
        if (racer->gateState != 3)
            break;
        if (!(timer >= kVSGateTimerLimit)) {            // 0x00A177E0
            timer += deltaTime;
            break;
        }
        if (g_raceControl != nullptr)
            VSGateAbort();                             // 0x00727240
        g_raceControlFlag = 1;                         // 0x00EBBC45
        VSObjectRelease();                             // 0x007238D0
        ++state;
        break;
    }
    case 4:
        if (g_raceControl != nullptr && static_cast<char *>(g_raceControl)[0x3B4] != 0) {
            ReleaseVSObject();                         // 0x007238A0
            ++state;
        }
        break;
    case 5:
        flag_2D = 1;                                   // +0x2D
        state = 6;                                     // +0x18
        break;
    default:
        break;
    }
}
// 0x007164B0 - set the racer gate state from its gate byte: 3 when the byte
// is clear, 1 otherwise. Argument is the slot holding the racer pointer.
// @lift 007164B0
// @this eax   (the argument cell; eax = [eax] is the racer)
// @class clRaceRacerView
// @branches 1
// @indirect 0
void InitVSWaitGate(clRaceRacerView **racerSlot)
{
    clRaceRacerView *racer = *racerSlot;
    racer->gateState = 1;                              // +0x344
    if (racer->gateByte == 0)                           // +0x348
        racer->gateState = 3;
}
// 0x007238A0 - release the VS object (same release as Leave, without the BGM).
// @lift 007238A0
// @this none
// @branches 1
// @indirect 1
void ReleaseVSObject()
{
    if (g_vsObject != nullptr) {
        static_cast<Releasable *>(g_vsObject)->Release(true); // vtable slot 0
        g_vsObject = nullptr;
    }
    g_vsObjectFlag = 0;
}
}
