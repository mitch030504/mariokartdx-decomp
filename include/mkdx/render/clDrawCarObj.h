// ---------------------------------------------------------------------------
// clDrawCarObj.h - car draw object and its 0x1C-byte item (group clDrawCarObj).
//
// RTTI  : no corpus entry for this class. Vtable 0x009BF2F4 / 0x009BEF88 appear
//         in this group's lifts; 0x009BEF88 is the vtable stored by both the
//         ctor (0x00676C50) and the releasing dtor (0x00676CC0), so the outer
//         object is modelled here with that vtable and a single +0x04 member.
// Layout: from the lifts of the group (outer: ctor/dtor/forwarders; inner:
//         0x1C bytes allocated by the ctor and destroyed by 0x00677250).
// ---------------------------------------------------------------------------
#pragma once

#include "clDrawObj.h"

namespace xelib {

// The 0x1C-byte item owned at clDrawCarObj+0x04. Its ctor is 0x00676940,
// its destroying dtor 0x00677250. Fields beyond +0x08 are named from use.
class clDrawCarItem {
public:
    ~clDrawCarItem();                         // 0x00677250 (frees the item too)

    void *vtable;                             // +0x00
    u32 field04;                              // +0x04
    void *drawA;                              // +0x08  object with vtable slot 1/2/3
    void *drawB;                              // +0x0C  object with vtable slot 1/2/3
    u8 flags10;                               // +0x10  bit 0 selects drawB, bits 1-2 drawA
    u8 pad11[0x3];                             // +0x11
    u8 flag14;                                // +0x14
    u8 pad15[0x3];                             // +0x15
    u8 flags18;                               // +0x18  bit 1 gates both
    u8 pad19[0x3];                             // +0x19
};

class clDrawCarObj {
public:
    clDrawCarObj();                           // 0x00676C50
    void *Release(bool deleteThis);           // 0x00676CC0
    bool IsDrawable();                        // 0x00676D10
    void Report();                            // 0x00676D40
    void SetWeight(f32 weight);                // 0x00676F70
    void SetBlend(f32 blend);                  // 0x00676F90
    void Execute(GuestPtr arg);               // 0x00676FE0
    void *GetDrawObject();                    // 0x00677020 (tail-dispatches slot 3)

    void *vtable;                             // +0x00
    clDrawCarItem *item;                      // +0x04
    void ConstructGiant(); // recovered from clDrawCarObj.cpp
};

// The 8-byte owner allocated by 0x0064E540 (vtable 0x9BEF88 + item).
struct CarOwner8 {
    void *vtable;                             // +0x00
    clDrawCarItem *item;                      // +0x04
};

// The object advanced by 0x0064E950 and initialised by 0x0064E540.
struct CarDrawContext {
    CarDrawContext(void *source);             // 0x0064E540 (this on the stack, source in ECX)
    void Step();                              // 0x0064E950
    u8 pad00[0xD0];                           // +0x0000..+0xD0
    CarOwner8 *ownerD0;                       // +0x00D0
    u8 padD4[0x2B8];                          // +0x00D4..+0x38C
    s32 field38C;                             // +0x038C
    s32 field390;                             // +0x0390
    u8 flag394;                               // +0x0394
    u8 pad395[0x3];                           // +0x0395
    s32 field398;                             // +0x0398
    u8 pad39C[0xC];                           // +0x039C..+0x3A8
    s32 field3A8;                             // +0x03A8
    u8 pad3AC[0x890];                         // +0x03AC..+0xC3C
    s32 stateC3C;                             // +0x0C3C  state machine selector (0..4)
};

// The source object read by 0x0064E540 / 0x00620540 (same prefix as the
// driver owner: +0x00, +0x04, +0x14, +0x19, +0x20, +0x28).
struct CarDrawSource {
    s32 field00;                              // +0x00
    s32 field04;                              // +0x04
    u8 pad08[0x4];                            // +0x08
    s32 field0C;                              // +0x0C
    u8 pad10[0x4];                            // +0x10
    s32 field14;                              // +0x14
    u8 pad18;                                 // +0x18
    u8 field19;                               // +0x19
    u8 pad1A[0x6];                            // +0x1A..+0x20
    s32 field20;                              // +0x20
    s32 field24;                              // +0x24
    s32 field28;                              // +0x28
};

// The 0x21-entry item registry written by 0x00620540.
struct CarItemRegistry {
    u8 pad00[0x650];                          // +0x00..+0x650
    void *slots650[0x21];                     // +0x0650  stride 0x24, see below
    u8 pad734[0x4];                           // +0x0734
};


// The source object of the item builder (incoming EDI of 0x00676940).
struct CarItemSource {
    void *field00;                            // +0x00
    u32 field04;                              // +0x04
    u8 pad08[0x10];                           // +0x08..+0x18
    u8 flag18;                                // +0x18
};

// The owner object read by 0x00727100 at [ebp+8].
struct CarParamOwner {
    u8 pad00[0x98];                           // +0x00..+0x98
    u8 flag98;                                // +0x98
};

// The parameter block filled by 0x00727100.
struct CarParamBlock {
    u32 header[8];                            // +0x00..+0x1C copied from a table
    u8 pad20[0x20];                            // +0x20..+0x40
    s32 field40;                              // +0x40
    u8 pad44[0x4];                             // +0x44
    s32 field48;                              // +0x48
    u8 pad4C[0x4];                             // +0x4C
    s32 field50;                              // +0x50
    s32 field54;                              // +0x54
    u8 pad58[0x8];                             // +0x58
    s32 field60;                              // +0x60
    u8 pad64[0x4];                             // +0x64
    s32 field68;                              // +0x68
    u8 pad6C[0x4];                             // +0x6C
    s32 field70;                              // +0x70
    s32 field74;                              // +0x74
    s32 field78;                              // +0x78
};

// 0x00676940 builds the 0x1C-byte item: source arrives in EDI.
clDrawCarItem *ConstructCarItem(clDrawCarItem *item, void *source = nullptr);
// 0x00620540: attaches one item to the registry (source in ECX).
s32 AttachCarItem(CarDrawSource *source, void *registry);
// 0x00727100: selector table setup on a CarParamBlock.
void CarParamInit(CarParamBlock *self, s32 selector, void *owner, const u32 *regEsi = nullptr);

extern const u32 g_carParamTable0[];          // 0x009EF054
extern const u32 g_carParamTable1[];          // 0x009EF060
extern const u32 g_carParamTable2[];          // 0x009EF06C
extern const u32 g_carParamTable[];           // 0x00995FC0
extern const u32 g_carParamSource;            // 0x00EAEEA4 (singleton pointer)
extern const double g_paramThreshold;            // 0x00A178A8
extern const f32 g_paramDefault;              // 0x00A178A0

extern const char *g_reportModule;           // 0x00995C70

} // namespace xelib
