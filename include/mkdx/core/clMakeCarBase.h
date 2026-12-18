// ---------------------------------------------------------------------------
// clMakeCarBase.h - the car-base class of the B09-core partition.
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// clMakeCarBase is the per-car task object built by 0x0064BD30. It derives
// from clTaskBase (vtable 0x00A101D0 installed first, then replaced by its own
// vtable 0x009BE504), embeds a clDrawLayerInterface at +0x20 (vtable
// 0x009BE64C) and a secondary interface vtable at +0x1C (0x009BE634, first
// 0x009BE654), and owns the car state: a huge float block, registered
// sub-objects, the effect/task slots and the audio handle.
//
// RTTI: the vtable at 0x009BE504 belongs to clMakeCarBase (COL at 0x009BE500;
// symbol map `clMakeCarBase__dtor_009BE504`). The symbol map attributes
// 0x0064BD30 to clTaskBase because the body first installs the clTaskBase
// base vtable 0x00A101D0; the final vtable is clMakeCarBase's, so the body is
// filed under clMakeCarBase here (see REPORT.md).
//
// Every member carries its guest byte offset as `// +0xNN`; the self-check
// resolves member names through those comments.
// ---------------------------------------------------------------------------
#pragma once

#include "mkdx/core/Common.h"
#include "mkdx/core/clTaskBase.h"

namespace mkdx {

// ---------------------------------------------------------------------------
// Globals referenced by this file (addresses from the declarations below).
// ---------------------------------------------------------------------------
extern u8 g_bootFlag505;         // 0x00EAF505  boot-mode byte gate
extern u8 g_bootFlag506;         // 0x00EAF506  boot-mode byte gate
extern u8 g_bootFlag507;         // 0x00EAF507  boot-mode byte gate
extern u32 g_slotSourceEAFA0C;   // 0x00EAFA0C  slot source compared at +8 of a registered node
extern u32 g_indirect943190;     // 0x00943190  function-pointer slot called with no arguments
extern float g_constA176E8;      // 0x00A176E8  float constant
extern u32 g_effectSlotTable[12]; // 0x00EAEDC0  12-dword descriptor table written by the ctor

// ---------------------------------------------------------------------------
// Guest entry points called by this file. Names marked `Sub<VA>` are
// provisional aliases (MAPPING.tsv); the ABI notes come from the call sites.
// ---------------------------------------------------------------------------
void Sub405A20(void *self);        // 0x00405A20  draw-layer interface init (this = ebx+0x20)
void Sub4BA630(void *self);        // 0x004BA630  draw-layer teardown (this not settled)
u32 Sub649E90(void *self);         // 0x00649E90  returns a handle in eax (arg in eax)
void Sub64B2E0();                 // 0x0064B2E0
void Sub64B760();                 // 0x0064B760  task-base array ctor
void InitVectorBlock();           // 0x0064B7D0  clTaskBase::InitVectorBlock
u32 clTaskBase__ctor(void *self, void *owner);  // 0x00668DF0 (returns the child in eax)
void Sub6CED00();                 // 0x006CED00
u32 Sub8EDCA0(void *table, void *out);// 0x008EDCA0  named-bus resolve (table 0xA58E34), 0 on success

void Sub40FA40();                 // 0x0040FA40
void Sub4188E0(void *dst, void *src); // 0x004188E0 (ecx = dst, eax = src)
void Sub5E3EB0(void *v);          // 0x005E3EB0
void Sub65D690();                 // 0x0065D690
void Sub67A8C0(u32 a, u32 b);      // 0x0067A8C0 stdcall, two stack args
void ProgramEffectTable();        // 0x006A4CE0  clTaskBase::ProgramEffectTable
void Sub76A540(u32 arg);          // 0x0076A540
void Sub837DC0();                 // 0x00837DC0
void Sub838050(float x);          // 0x00838050 (this in ecx, float on the stack)
void Sub849C90(void *dst, const void *src); // 0x00849C90 (ecx = dst, eax = src)
void Sub873E80(void *arg);        // 0x00873E80 (argument in eax)
void Sub873EC0();                 // 0x00873EC0
void Sub874000(void *dst, const float *vec); // 0x00874000 (ecx = dst, 4 floats on the stack)
void Sub87E540(void *p);          // 0x0087E540
float CrtFmod(float a, float b);   // 0x008F1C0C

// ---------------------------------------------------------------------------
// clMakeCarBase - RTTI vtable 0x009BE504, RTTI COL at 0x009BE500.
//
// The object is at least 0xC98 bytes (last field written by 0x0064BD30 is the
// word at +0xC94). The members below are every offset that 0x0064BD30 /
// 0x00658FA0 reach through the `this` register (ebx), with the same widths
// the guest uses. Overlapping offsets (the +0x1C interface vtable and the
// +0xC39 word/byte pair) are unions.
// ---------------------------------------------------------------------------
struct clMakeCarBase : clTaskBase {
    u32 carIndex;         // +0x4
    u32 taskKind;         // +0x8
    u32 listPrev;         // +0xC
    u32 listNext;         // +0x10
    u32 m14;              // +0x14
    u16 m18;              // +0x18
    u32 interfaceVtable;  // +0x1C  secondary interface vtable (0x009BE654 -> 0x009BE634)
    u32 m20;              // +0x20  embedded draw-layer interface (vtable 0x009BE64C)
    u16 word98;           // +0x98
    u8 m99;               // +0x99
    u8 byte9A;            // +0x9A
    u32 m9C;              // +0x9C
    u32 mA0;              // +0xA0
    u32 mAC;              // +0xAC
    u32 mB0;              // +0xB0
    u32 mB4;              // +0xB4  registered 0x1C-byte object
    u32 mB8;              // +0xB8  registered 0x1C-byte object
    u32 mBC;              // +0xBC  registered 0x1C-byte object
    u32 mC0;              // +0xC0  registered 0x1C-byte object
    u32 mC4;              // +0xC4  registered 0x1C-byte object
    u32 mC8;              // +0xC8  registered 0x1C-byte object
    u32 worldContext;     // +0xCC  world/effect context (->[0]->+0x6C)
    u32 carContext;       // +0xD0  car context (->+4->+8)
    u32 effectRoot;       // +0xD4  0x2C4-byte effect object
    u32 mD8;              // +0xD8
    u32 mDC;              // +0xDC
    u32 mE0;              // +0xE0
    u8 byteE4;            // +0xE4
    u32 mE8;              // +0xE8
    u32 bitsetData;       // +0xEC  bitset storage
    u32 bitsetCapacity;   // +0xF0  bitset capacity
    u32 bitsetCount;      // +0xF4  bitset element count
    u32 ownedF8;          // +0xF8  owned 0x4-byte object
    u32 mFC;              // +0xFC
    u32 m100;             // +0x100
    u32 m184;             // +0x184
    u32 m188;             // +0x188
    u32 m18C;             // +0x18C
    u32 m190;             // +0x190
    u32 m194;             // +0x194
    u32 m2C8;             // +0x2C8
    u32 m2CC;             // +0x2CC
    u8 m2D0;              // +0x2D0
    u32 m2DC;             // +0x2DC
    u32 m320;             // +0x320
    u32 m324;             // +0x324
    u32 m328;             // +0x328
    u32 m334;             // +0x334
    u32 m338;             // +0x338
    u32 m33C;             // +0x33C
    u8 m340;              // +0x340
    u32 modelArg;         // +0x344  ctor argument 2
    u8 variantByte;       // +0x348  ctor argument 3 (byte)
    u32 m34C;             // +0x34C
    u32 m350;             // +0x350
    u32 m388;             // +0x388  = 6
    u32 m38C;             // +0x38C  = 0x16
    u32 m390;             // +0x390  = 0x1F
    u8 m394;              // +0x394
    u32 m398;             // +0x398
    u32 m39C;             // +0x39C
    u32 m3A0;             // +0x3A0
    u32 effectSlot;       // +0x3A4  effect-slot object (idiv divisor source)
    u32 effectMode;       // +0x3A8  effect mode selector
    u8 m3E0;              // +0x3E0
    u32 m3E8;             // +0x3E8
    u32 m3EC;             // +0x3EC
    u8 m3F0;              // +0x3F0
    u32 m41C;             // +0x41C
    u8 m420;              // +0x420
    u8 m42C;              // +0x42C
    u8 m434;              // +0x434
    u32 m45C;             // +0x45C
    union {
        u16 m464;         // +0x464
        u8 m464b;         // +0x464
    };
    u16 m46C;             // +0x46C
    u8 m46D;              // +0x46D
    u32 m47C;             // +0x47C
    u32 primaryObject;    // +0x480  0x2C-byte object (vtable 0x009BDBFC), also at +0xC24
    u32 m484;             // +0x484
    u32 m488;             // +0x488
    u32 m48C;             // +0x48C
    u32 m490;             // +0x490
    u32 m494;             // +0x494
    u32 m558;             // +0x558
    u32 vec5E8;           // +0x5E8
    u32 vec5EC;           // +0x5EC
    u32 vec5F0;           // +0x5F0
    u32 vec608;           // +0x608
    u32 vec60C;           // +0x60C
    u32 vec610;           // +0x610
    u32 m758;             // +0x758
    u32 m808;             // +0x808
    u32 m80C;             // +0x80C
    u32 word810;          // +0x810
    u32 word814;          // +0x814
    u32 m834;             // +0x834
    u32 m838;             // +0x838
    u32 m83C;             // +0x83C
    u32 m840;             // +0x840
    u32 m844;             // +0x844
    u32 audioHandle;      // +0x848  audio object (clAbnml family)
    u32 m84C;             // +0x84C
    u32 m850;             // +0x850
    u32 m854;             // +0x854
    u32 m858;             // +0x858
    u32 ptr85C;           // +0x85C  0xC-byte object
    u8 m874;              // +0x874
    u32 m878;             // +0x878
    u16 m87C;             // +0x87C
    u32 m890;             // +0x890
    u32 m894;             // +0x894
    u32 m898;             // +0x898
    u32 ptr89C;           // +0x89C  0x44-byte object
    u32 m8A0;             // +0x8A0
    u32 m8D0;             // +0x8D0
    u32 m8D4;             // +0x8D4
    u32 m8D8;             // +0x8D8
    u32 m8DC;             // +0x8DC
    u32 m9E0;             // +0x9E0
    u32 flags9E4;         // +0x9E4
    u32 m9E8;             // +0x9E8
    u8 m9F0;              // +0x9F0
    u32 mAA8;             // +0xAA8
    u32 mAAC;             // +0xAAC
    u32 mAC0;             // +0xAC0
    u16 mAEC;             // +0xAEC
    u8 mAEE;              // +0xAEE
    u32 slotAFC;          // +0xAFC  0xC-byte object
    u32 slotB00;          // +0xB00  0xC-byte object
    u32 slotB04;          // +0xB04  0xC-byte object
    u32 blockB08;         // +0xB08  registered node (vtable 0x009B3B00)
    u32 mB0C;             // +0xB0C
    u32 mB10;             // +0xB10
    u32 mB14;             // +0xB14  = 0x876500
    u8 mB18;              // +0xB18
    u32 mB1C;             // +0xB1C  = 0x009B3708
    u32 mB20;             // +0xB20
    u32 mB24;             // +0xB24
    u32 mB28;             // +0xB28
    u8 mB2C;              // +0xB2C
    u8 mB30;              // +0xB30
    u32 mB34;             // +0xB34
    u32 mB38;             // +0xB38
    u32 blockB3C;         // +0xB3C  registered node (vtable 0x009B3B00)
    u32 mB40;             // +0xB40
    u32 mB44;             // +0xB44
    u32 mB48;             // +0xB48
    u8 mB4C;              // +0xB4C
    u32 mB50;             // +0xB50
    u32 mB54;             // +0xB54
    u32 mB58;             // +0xB58
    u32 mB5C;             // +0xB5C
    u8 mB60;              // +0xB60
    u8 mB64;              // +0xB64
    u32 mB68;             // +0xB68
    u32 mB6C;             // +0xB6C
    u32 mB70;             // +0xB70
    u32 mB74;             // +0xB74
    u32 mB78;             // +0xB78
    u8 mB7C;              // +0xB7C
    u32 mBC0;             // +0xBC0
    u32 mBE4;             // +0xBE4
    u32 mBE8;             // +0xBE8
    u32 objectBEC;        // +0xBEC  0x20-byte float object
    u8 mBF0;              // +0xBF0
    u32 mBF4;             // +0xBF4
    u32 mBF8;             // +0xBF8
    u32 mC04;             // +0xC04
    u32 mC08;             // +0xC08
    u32 mC10;             // +0xC10
    u32 mC1C;             // +0xC1C
    u16 mC20;             // +0xC20
    u16 mC22;             // +0xC22
    u32 objectC24;        // +0xC24  0x10-byte object
    u8 mC30;              // +0xC30
    u8 mC38;              // +0xC38
    union {
        u16 wordC39;      // +0xC39
        u8 wordC39b;      // +0xC39
    };
    u8 byteC3A;           // +0xC3A
    u32 mC3C;             // +0xC3C
    u32 objectC40;        // +0xC40  0x2C4-byte effect object
    u32 mC44;             // +0xC44
    u32 mC48;             // +0xC48
    u8 mC4C;              // +0xC4C
    u8 mC4D;              // +0xC4D
    u16 mC4E;             // +0xC4E
    u32 mC54;             // +0xC54
    u32 mC58;             // +0xC58
    u32 mC5C;             // +0xC5C
    u32 mC60;             // +0xC60
    u32 mC64;             // +0xC64
    u32 mC68;             // +0xC68
    u32 mC6C;             // +0xC6C
    u32 mC70;             // +0xC70
    u16 mC78;             // +0xC78
    u32 mC80;             // +0xC80
    u8 mC84;              // +0xC84
    u32 mC88;             // +0xC88
    u32 mC8C;             // +0xC8C

    // ---- float scalars / small vectors used by name in the car update ----
    float m3ACf;          // +0x3AC
    float m3B0f;          // +0x3B0
    float m3B4f;          // +0x3B4
    float m3B8f;          // +0x3B8
    float m3BCf;          // +0x3BC  steering angle accumulator
    float m3C0f;          // +0x3C0  yaw accumulator
    float m3C8f;          // +0x3C8
    float m3F4[16];       // +0x3F4  effect 4x4 matrix (+0x3F4..+0x430)
    float m418f;          // +0x418
    float m430f;          // +0x430
    float m438f;          // +0x438
    float m43Cf;          // +0x43C
    float m44Cf;          // +0x44C
    float m450f;          // +0x450
    float m454f;          // +0x454
    float m458f;          // +0x458
    float m460f;          // +0x460
    float m470f;          // +0x470
    float m474f;          // +0x474
    float m8B8f;          // +0x8B8
    float m8C8f;          // +0x8C8
    float mAC4f;          // +0xAC4

    // 0x0064BD30 - constructor body (this in ebx = [ebp+8], stdcall ret 0x10).
    clMakeCarBase *Init_9BE504(u32 carIndex, u32 modelArg, u8 variant);
    // 0x00658FA0 - per-frame effect matrix update (this in ebx = [ebp+8], ret 8).
    void UpdateEffectMatrix(float dt);
};

} // namespace mkdx
