// ---------------------------------------------------------------------------
// clDrawDriverObj.h - driver draw object (group clDrawDriverObj).
//
// RTTI  : no corpus entry. The object starts with the clDrawObj prefix
//         (+0x0000..+0x0137: drawContext +0x108, child slots +0x114, blend
//         mode +0x12C, ...) and stores vtable 0x009BF2F4 over it, so it is
//         modelled as deriving from clDrawObj.
// Layout: from the lifts of this group (ctor 0x00677960, dtor 0x00677DD0,
//         deleting dtor 0x00677DA0, slot 2 0x0067A7D0, update 0x0067A340,
//         transform update 0x0067B020). No type-corpus entry: every member
//         below +0x138 is named from its use and marked LIKELY.
// Notes : the ctor receives `this` on the stack ([ebp+8]) and the owner at
//         [ebp+0xC] - not the MSVC thiscall default; the lift is the evidence.
// ---------------------------------------------------------------------------
#pragma once
#include "clDrawObj.h"
namespace xelib {
// Owner block read by the ctor: +0x20 goes to clDrawDriverObj+0x160,
// +0x28 to clDrawDriverObj+0x138.
struct DriverOwner {
    s32 field00;                              // +0x00
    s32 field04;                              // +0x04
    u8 pad08[0xC];                            // +0x08..+0x14
    s32 field14;                              // +0x14
    u8 pad18;                                 // +0x18
    u8 field19;                               // +0x19
    u8 pad1A[0x6];                            // +0x1A..+0x20
    s32 field20;                              // +0x20
    s32 field24;                              // +0x24
    s32 field28;                              // +0x28
};
class clDrawDriverObj : public clDrawObj {
public:
    clDrawDriverObj(DriverOwner *owner);      // 0x00677960 (this on the stack, owner at [ebp+0xC])
    ~clDrawDriverObj();                       // 0x00677DD0
    void *Release(bool deleteThis);           // 0x00677DA0 (slot 0)
    void Slot2(GuestPtr arg);                 // 0x0067A7D0 (slot 2)
    void Update(f32 delta);                   // 0x0067A340 (symbol map calls it dtor_delete; the body is an update)
    void UpdateTransform(f32 value, GuestPtr regEdx = 0); // 0x0067B020 (incoming EDX pushed to a context slot)
    void SelectStateChild();                  // 0x006780C0 (batch lists it under clDrawCarObj)

    void *field138;                           // +0x0138  from owner+0x28
    f32 field13C;                             // +0x013C
    f32 field140;                             // +0x0140
    f32 field144;                             // +0x0144
    u8 flag148;                               // +0x0148  gates 0x00679700
    u8 flag149;                               // +0x0149  gates 0x00679910
    u8 field14A;                              // +0x014A
    u8 pad14B;                                // +0x014B
    s32 field14C;                             // +0x014C
    s32 state150;                             // +0x0150  selector: 2, 8, 0xA, 0xD
    s32 field154;                             // +0x0154
    u8 flag158;                               // +0x0158
    u8 pad159[0x3];                            // +0x0159
    s32 field15C;                             // +0x015C
    s32 field160;                             // +0x0160  from owner+0x20
    f32 field164;                             // +0x0164
    f32 field168;                             // +0x0168
    f32 field16C;                             // +0x016C
    s32 field170;                             // +0x0170  ctor writes 2
    f32 field174;                             // +0x0174  value produced by Update's FPU paths
    s32 field178;                             // +0x0178  ctor writes 2
    s32 field17C;                             // +0x017C  ctor writes 2
    f32 field180;                             // +0x0180  accumulated value
    f32 field184;                             // +0x0184  ctor writes 1.0
    s32 field188;                             // +0x0188  clamped by Update
    s32 field18C;                             // +0x018C  lower clamp
    s32 field190;                             // +0x0190  upper clamp (ctor 0x5B8D7F)
    u8 flag194;                               // +0x0194
    u8 pad195[0x3];                            // +0x0195
    s32 field198;                             // +0x0198
    s32 field19C;                             // +0x019C
    s32 field1A0;                             // +0x01A0
    u8 flag1A4;                               // +0x01A4
    u8 pad1A5[0x3];                            // +0x01A5
    s32 field1A8;                             // +0x01A8  ctor writes 0x3E
    s32 field1AC;                             // +0x01AC  ctor writes 8
    u16 field1B0;                             // +0x01B0
    u8 pad1B2[0x2];                            // +0x01B2
    f32 field1B4;                             // +0x01B4
    f32 field1B8;                             // +0x01B8  ctor reads [0x992668]
    u8 field1BC;                              // +0x01BC
    u8 pad1BD[0x3];                            // +0x01BD
    s32 field1C0;                             // +0x01C0  index into array1C4 (ctor 0xE)
    void *array1C4[15];                       // +0x01C4  interface pointers built from the 0x9967A4 factory table (dtor releases the first 13)
    void *field1F8;                           // +0x01F8  overlapping view: ctor writes -1, UpdateTransform tests it
    u8 pad1FC[0x1C];                           // +0x01FC..+0x218
    s32 field218;                             // +0x0218
    s32 field21C;                             // +0x021C
    s32 field220;                             // +0x0220
    u8 pad224[0xC];                            // +0x0224..+0x230
    void *vtable230;                          // +0x0230  nested object vtable (0x9BF338)
    void *field234;                           // +0x0234
    void *field238;                           // +0x0238  tracked array block
    void *field23C;                           // +0x023C
    u8 pad240[0x30];                           // +0x0240..+0x270
    void *field270;                           // +0x0270
    u8 block274[0x8];                          // +0x0274  2-element 0x44 array (ctor 0x67C4A0)
    void *field27C;                           // +0x027C  tracked array block
    u8 pad280[0x34];                           // +0x0280..+0x2B4
    void *field2B4;                           // +0x02B4  tracked array block
    u8 pad2B8[0x8];                            // +0x02B8..+0x2C0
    void *field2C0;                           // +0x02C0  tracked array block
    u8 pad2C4[0x34];                           // +0x02C4..+0x2F8
    void *field2F8;                           // +0x02F8  tracked array block
    void *field2FC;                           // +0x02FC  ctor writes 0
    void *slot300;                            // +0x0300  first of two 0x40-byte entries
    u8 pad304[0x4];                            // +0x0304
    u8 flag308;                               // +0x0308
    u8 flag309;                               // +0x0309
    u8 pad30A[0xA];                            // +0x030A
    f32 field314;                             // +0x0314
    u8 pad318[0x68];                           // +0x0318..+0x380
    void *array380[32];                       // +0x0380  released by the dtor
    u8 records400[32 * 0x28];                  // +0x0400  32 records of 10 dwords
    void *field900;                           // +0x0900  owned block with two sub-pointers
};
// The bitset header of a registry entry (dtor: word = index / +0x4C, bit =
// index % +0x4C, set in the word array at +0x48).
struct DriverRegistryBits {
    void *vtable;                             // +0x00
    u8 pad04[0x44];                           // +0x04..+0x48
    u32 *bits;                                // +0x48
    u32 wordCount;                            // +0x4C
};
// The draw context at clDrawDriverObj+0x108 (same shape as clDrawObj's).
struct DriverDrawContext {
    void *object0;                            // +0x00
    void *object4;                            // +0x04
    void *object8;                            // +0x08
    u8 pad0C[0xC];                             // +0x0C..+0x18
    u8 flag18;                                // +0x18
    u8 flag19;                                // +0x19
    u8 pad1A[0x2];                            // +0x1A
    s32 field1C;                              // +0x1C
};
// 0x40-byte entry of the +0x300 array (entry fields reached through a moved
// pointer in 0x0067A7D0: +0x00 pointer, +0x08/+0x09 bytes, +0x14 float).
struct DriverEntry40 {
    void *object0;                            // +0x00
    u8 pad04[0x4];                            // +0x04
    u8 flag08;                                // +0x08
    u8 flag09;                                // +0x09
    u8 pad0A[0xA];                            // +0x0A
    f32 field14;                              // +0x14
    u8 pad18[0x28];                           // +0x18..+0x40
};
extern f32 g_driverScale;                     // 0x00992668
extern u8 g_screenFlags;                      // 0x00EAF4C8
extern GuestPtr g_screenOwner;                // 0x00EAF4C4
extern GuestPtr g_screenConfig;               // 0x00EAF4B0
extern const char *g_driverModule;            // 0x009BF2BC
extern s32 (*g_tickSource)();                // 0x009434D0  value is divided by 0x78; role not established
extern const u32 g_driverFactoryTable[];      // 0x009967A4  13 entries of 8 bytes {create, data}
extern const u32 g_driverFactoryTableEnd;     // 0x0099680C  end sentinel address
extern const u32 g_driverStateTableA[];       // 0x00996650
extern const u32 g_driverStateTableB[];       // 0x009966A4
extern const u32 g_driverStateTableC[];       // 0x009966F8
extern const u32 g_driverStateTableD[];       // 0x0099674C
extern const u32 g_driverStateTable[];        // 0x00995FC0
extern const f32 g_stateFloatTable[];         // 0x00A91870  indexed by state150
extern const f32 g_fallbackValue;             // 0x00A8CFE4
extern const f32 g_defaultValue;              // 0x00991618
extern const double g_timeBias;                  // 0x00A17840
extern const double g_recordThreshold;           // 0x00A176A0
extern const double g_stepScale;                 // 0x00A176D8
extern const double g_stepClamp;                 // 0x00A17888
extern const double g_matrixScale;               // 0x00A17908
extern const double g_deltaDivisor;              // 0x00A17738
extern const double g_deltaScale;                // 0x00A179B0
extern const double g_finishThreshold;           // 0x00A182D8
extern const double g_startThreshold;            // 0x00A182E0
// A 0x44-byte element of the +0x274 array (destroyed by 0x0067C530).
struct DriverElement44 {
    u8 pad00[0x8];                            // +0x00..+0x08
    void *object08;                           // +0x08  (at +0x27C of the owner)
    u8 pad0C[0x38];                           // +0x0C..+0x44
    void *object44;                           // +0x44  (at +0x2B4 of the owner)
};
// A 0x40-byte element of the +0x300 array (destroyed by 0x006772D0).
struct DriverElement40 {
    u8 pad00[0x40];                           // +0x00..+0x40
};
// Out-of-group helpers used by the driver draw object.
void ReleaseDrawContext(void *context);      // 0x00847CA0 (declared in clDrawKartObj.h when both are included)
void ReportLineA(const char *module, int line, u32 value); // 0x008386E0
extern void *g_driverInterfaceVtable;        // 0x009BF2F4 (first vtable of the object)
extern void *g_driverSecondaryVtable;        // 0x009BF338
extern s32 (*g_timeFunction)();              // 0x009434D0 (CRT time slot)
extern double g_timePhaseBase;                  // 0x00A17840 (FPU constant added to the time phase)
extern f32 g_kartScale;                     // 0x00992668 (shared with clDrawKartObj.h)
extern double g_blendSpeed;                 // 0x00A176D8
extern double g_stepUp;                     // 0x00A17888
extern double g_angleScale;                 // 0x00A17908
}
