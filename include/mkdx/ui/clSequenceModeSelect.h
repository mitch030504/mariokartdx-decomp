// ---------------------------------------------------------------------------
// clSequenceModeSelect.h - mode-select sequence (group clSequenceModeSelect)
//
// clSequenceMenuNetBase subclass, RTTI vtable 0x009F5984 (base 0x009F5948,
// then 0x009F4D2C). This chunk has the deleting destructor, the destructor
// body, the +0x30 builder, a trivial slot 5 and the slot-3 update.
// ---------------------------------------------------------------------------
#pragma once

#include "clSequenceBase.h"
#include "seh_model.h"

namespace mkdx {

extern uint8_t g_ead0d0;                // 0x00EAD0D0
extern uint8_t g_eb90a8;                // 0x00EB90A8
extern void *g_eaee70;                  // 0x00EAEE70
extern void *g_ec2a34;                  // 0x00EC2A34
extern uint32_t g_eb8fdc;               // 0x00EB8FDC
extern uint32_t g_eb8f9c;               // 0x00EB8F9C
extern uint32_t g_eb8f88;               // 0x00EB8F88

// [0x00EAEE5C]: only the members this update touches.
struct ModeSelectGlobal {
    uint8_t pad00[0xA4];               // +0x0..0xA4
    uint32_t fA4;                     // +0xA4
    uint32_t fA8;                     // +0xA8
    uint8_t padAC[0x2701 - 0xAC];      // +0xAC..0x2701
    uint8_t b2701;                    // +0x2701
};
extern ModeSelectGlobal *g_eaee5c;     // 0x00EAEE5C

void *fn_007E95F0(void *block);         // 0x007E95F0
void *AllocGuestBlock(uint32_t size);  // 0x00830CA0
void FreeMemory(void *block);          // [0x00943480]
void fn_004B7D00(int arg);              // 0x004B7D00
void fn_004B7AC0(void *object, int a, int b);  // 0x004B7AC0
int32_t QueryNetworkSyncState();       // 0x0071D870
void ReleaseSceneObject(void *object, int mode);  // 0x00800B20
void *ComputeNextSelector();           // 0x007BDD30

class clSequenceModeSelect : public clSequenceMenuNetBase {
public:
    void Release(bool deleting);       // 0x00765BE0 (slot 0)
    ~clSequenceModeSelect();           // 0x00765C10
    void InitModeSelect();             // 0x00765CB0 (slot 1)
    void Slot5();                      // 0x00765D30
    void Slot3();                      // 0x00765D40 (slot 3)

    void *field30;                     // +0x30
    uint8_t b34;                       // +0x34
};

} // namespace mkdx
