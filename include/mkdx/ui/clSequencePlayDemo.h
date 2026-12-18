// ---------------------------------------------------------------------------
// clSequencePlayDemo.h - play-demo sequence (group clSequencePlayDemo)
//
// clSequenceMenuNetBase subclass, RTTI vtable 0x009F5B7C. This chunk has the
// constructor, the deleting destructor and destructor body, two vtable slots,
// the global-table setup and the attract-mode helper at 0x007496E0.
// ---------------------------------------------------------------------------
#pragma once

#include "clSequenceBase.h"
#include "seh_model.h"

namespace mkdx {

extern void *g_eaee68;                 // 0x00EAEE68
extern void *g_ec374c;                // 0x00EC374C
extern void *g_ec3748;                // 0x00EC3748
extern void *g_ead0ac;                // 0x00EAD0AC
extern void *g_eaf4bc;                // 0x00EAF4BC
extern void *g_ec2a34;                // 0x00EC2A34
extern uint32_t g_a9f294;              // 0x00A9F294
extern uint32_t g_a9f298;              // 0x00A9F298
extern uint32_t g_a9f29c;              // 0x00A9F29C
extern uint32_t g_a9f2a0;              // 0x00A9F2A0
extern uint32_t g_eaf480;              // 0x00EAF480

// [0x00EAEE80]: attract-mode manager. Only the members the lifts touch.
struct ManagerEAEE80 {
    uint8_t pad00[0x44];               // +0x0..0x44
    int32_t f44;                     // +0x44
    uint8_t pad48[0x10];               // +0x48..0x58
    uint32_t *bits58;                // +0x58
    int32_t count5C;                 // +0x5C
};
extern ManagerEAEE80 *g_eaee80;        // 0x00EAEE80

void *AllocGuestBlock(uint32_t size);  // 0x00830CA0
void FreeMemory(void *block);          // [0x00943480]
void fn_00690830(void *object);        // 0x00690830
void *BuildRaceBlock(void *block);     // 0x00749A90
void fn_0071D340(int arg);             // 0x0071D340
void fn_007673A0();                   // 0x007673A0
void fn_0060B390(void *object);       // 0x0060B390
void fn_004B7DD0(void *object, float value);  // 0x004B7DD0
void fn_004B8000(void *object, float value);  // 0x004B8000
void fn_0071C130();                   // 0x0071C130
void fn_00769740(void *object, int arg);  // 0x00769740
void fn_005F96E0(void *object);        // 0x005F96E0
void fn_006085D0(void *object);        // 0x006085D0
void fn_00749430();                   // 0x00749430
void fn_0078BD10();                   // 0x0078BD10
void fn_00464670(void *arg);           // 0x00464670
int fn_0076A380();                    // 0x0076A380
void fn_004B7D00(int arg);             // 0x004B7D00
void fn_00768AC0();                   // 0x00768AC0
void fn_00749D20(void *object);        // 0x00749D20
int fn_00749600();                    // 0x00749600
void fn_00765B50();                   // 0x00765B50 (menu-net phase advance)

class clSequencePlayDemo : public clSequenceMenuNetBase {
public:
    clSequencePlayDemo();              // 0x00766FB0 (this on the stack)
    void Release(bool deleting);       // 0x007670D0 (slot 0)
    ~clSequencePlayDemo();             // 0x00767100
    void Teardown();                   // 0x00767200
    void InitGlobals();                // 0x00767290
    void Slot3();                      // 0x00767320

    void *p30;                         // +0x30
    void *p34;                         // +0x34
    uint32_t hash38;                   // +0x38
    uint8_t b3C;                       // +0x3C
    int32_t i40;                       // +0x40
    float f44;                         // +0x44
    float f48;                         // +0x48
    uint8_t b4C;                       // +0x4C
};

// 0x007496E0 - attract-mode helper shared with clAttractPlayDemoLoader.
void AttractPlayDemoTick();           // 0x007496E0

} // namespace mkdx
