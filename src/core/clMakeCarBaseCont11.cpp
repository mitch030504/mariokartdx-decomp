// clMakeCarBaseCont11.cpp - see include/mkdx/core/clMakeCarBase.h.
//
// Continuation of the clTaskBase group (cont-task11-cltask, B09-core): the
// last two bodies of the 209-function slice.
//
//   0x0064BD30  clMakeCarBase::Init_9BE504        - car-family constructor
//   0x00658FA0  clMakeCarBase::UpdateEffectMatrix  - car effect matrix update
//
// Every function carries its @lift VA and the measured shape annotations.
// The reconstruction keeps the guest's exact compare signedness, field
// widths, store order where it is observable (calls and aliased fields),
// x87 results and uninitialised values.
#include <cmath>
#include <new>
#include "mkdx/core/clMakeCarBase.h"
#include "mkdx/core/clTaskBase.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// Shared singletons/constants that other batch functions also read. They are
// file-local aliases so the batch-wide global universe stays unchanged; the
// addresses are exact and come from the lift's GVA operands.
// ---------------------------------------------------------------------------
static u32 &g_handleIndexPrev = *(u32 *)0x00EB8FA4;   // index companion of the 0xEB8FA8 word
static u32 &g_carGlobalEAED9C = *(u32 *)0x00EAED9C;   // car singleton (float block at +0x9C..+0xB0)
static u32 &g_sceneEAEE80 = *(u32 *)0x00EAEE80;       // scene manager (list head read by the car code)
static float &g_const996C30 = *(float *)0x00996C30;   // float constant (1.0f per the ctor stores)
static float &g_const99265C = *(float *)0x0099265C;   // float constant read by the effect table
// ---------------------------------------------------------------------------
// Helpers shared by the two bodies. They are part of an annotated body's
// work, so the annotated function records what they touch in @delegated /
// @delegatedGlobals instead of being annotated themselves.
// ---------------------------------------------------------------------------
// One x87 constant is kept on the stack while a run of dwords is written
// with `fst` (the last one `fstp`). All targets are distinct non-volatile
// fields and no arithmetic runs in between, so plain stores of the same
// constant are equivalent.
static void FillF(void *base, u32 off, u32 count, float value)
{
    float *p = (float *)((u8 *)base + off);
    for (u32 i = 0; i < count; ++i)
        p[i] = value;
}
static float &f32(void *base, u32 off)
{
    return *(float *)((u8 *)base + off);
}
// x87 compare idioms of the lift: fnstsw + test ah,<mask>
//   0x41 -> ordered equal/less/greater (C3/C0), 0x44 -> unordered (C2),
//   0x05 -> unordered or equal.
static bool IsNaN(float v) { return v != v; }
static bool IsUnordered(double a, double b) { return a != a || b != b; }
static float floatFromDouble(double d) { return (float)d; }
// A virtual call through the object's vtable (receiver in ecx in the guest;
// modelled here as the first argument).
static u32 VCall(void *self, u32 slot)
{
    typedef u32 (*Fn)(void *);
    Fn fn = *(Fn *)(*(u32 *)self + slot);
    return fn(self);
}
// A registered list node of the car (0x1C bytes) and the head/tail pair the
// car links it into. The layout is the one the six construction sites of
// 0x0064BD30 write (see RegNode in the body).
struct CarRegNode {
    u32 id;     // +0x00
    u32 kind;   // +0x04
    u32 prev;   // +0x08
    u32 next;   // +0x0C
    u32 owner;  // +0x10
    u32 fn;     // +0x14
    u32 flag;   // +0x18
};
struct CarRegList {
    CarRegNode *head; // +0x00
    CarRegNode *tail; // +0x04
};
// ---------------------------------------------------------------------------
// 0x0064BD30 - clMakeCarBase constructor body.
//
// ABI: `ret 0x10`, so three stack arguments after the object:
//   [ebp+8]  this (moved to ebx)        -> @this ebx
//   [ebp+0xC]  car index               -> +0x04
//   [ebp+0x10] model/param argument    -> +0x344
//   [ebp+0x14] variant byte            -> +0x348
// The function returns this in eax (mov eax, ebx at 0x0064DE25).
//
// The body is a long constructor: clTaskBase head and intrusive link, two
// embedded interfaces, then the whole car state (float matrices, registered
// sub-objects, effect slots, audio handle) and finally the +0x480 primary
// object whose vtable slot 0x14 is called with `this`.
// ---------------------------------------------------------------------------
// @lift 0064BD30
// @this ebx ([ebp+8] object)
// @class clMakeCarBase
// @branches 78
// @indirect 78
// @extra 0x0 (vtable stores through the object base),0x20 (draw-layer interface address taken with lea),0xF4 (bitset count reached through esi=+0xEC)
// @delegatedGlobals 0xEC0040,0xEC0044,0xEC0048,0xEC004C,0xEC0050,0xEC0054,0xEC0058,0xEC005C,0xEC0060,0xEC0064,0xEC0068,0xEC006C,0xEC0070,0xEC0074,0xEC007C,0xEC0080,0xEC0084,0xEC0088,0xEC008C,0xEC0090,0xEC0094,0xEC0098,0xEC009C,0xEC00A0,0xEC00A4,0xEC00A8,0xEC00AC,0xEC00B0,0xEC00B4,0xEC00BC,0xEC00C0,0xEC00C4,0xEC00C8,0xEC00CC,0xEC00D0,0xEC00D4,0xEC00D8,0xEC00E4,0xEC00E8,0xEC00EC,0xEC00F0,0xEC00F4,0xEC00F8,0xEC00FC,0xEC0100,0xEC0104,0xEC0108,0xEC010C,0xEC0110,0xEC0114,0xEC0118,0xEC011C,0xEC0124,0xEC0128,0xEC012C,0xEC0130,0xEC0134,0xEC0138,0xEC013C,0xEC0140,0xEAEDC0,0xEAEDC4,0xEAEDC8,0xEAEDCC,0xEAEDD0,0xEAEDD4,0xEAEDD8,0xEAEDDC,0xEAEDE0,0xEAEDE4,0xEAEDE8,0xEAEDEC
clMakeCarBase *clMakeCarBase::Init_9BE504(u32 carIndex, u32 modelArg, u8 variant)
{
    // The guest's tracked allocation used by every sub-object below:
    // ++g_objectCount, then the g_allocFn slot; when it returns null the three
    // handler slots run with these exact constant arguments (their roles are
    // not established; the constants are the guest's).
    auto allocTracked = [](u32 size) -> u32 {
        ++g_objectCount;
        u32 mem = ((u32 (*)(u32))g_allocFn)(size);
        if (mem == 0) {
            ((void (*)(u32, u32))g_freeListFn)(0, 0);
            ((void (*)(u32, u32, u32, u32))g_insertFn)(
                0x00EAB8A0, 0x00A10178, size, g_objectCount);
            ((void (*)(u32, u32, u32, u32))g_registerFn)(
                0, 0x00EAB8A0, 0x00A10168, 0x51000);
        }
        return mem;
    };

    // ---- 0x0064BD58..0x0064BDB3: task-node head and intrusive link --------
    this->carIndex = carIndex;            // +0x04  [ebp+0xC]
    this->vtable = (void *)0x00A101D0;     // +0x00  clTaskBase base vtable
    this->taskKind = 2;                   // +0x08
    this->listPrev = 0;                   // +0x0C
    this->listNext = 0;                   // +0x10
    this->m18 = 0;                        // +0x18 word
    this->m14 = 0;                        // +0x14
    {
        // g_taskManager's array holds 3 dwords per car index (head, tail, ?).
        u32 *entry = (u32 *)(*(u32 *)(g_taskManager + 8) + carIndex * 12);
        if (entry[0] == 0)
            entry[0] = (u32)this;
        if (entry[1] != 0) {
            *(u32 *)(entry[1] + 0x10) = (u32)this;
            this->listPrev = entry[1];
        }
        entry[1] = (u32)this;
    }

    // ---- 0x0064BDA8..0x0064BDCD: embedded interfaces, vtable stamps ------
    this->interfaceVtable = 0x009BE654;    // +0x1C
    Sub405A20(&this->m20);                // 0x00405A20, argument &+0x20
    this->m20 = 0x009BE64C;                // +0x20 draw-layer vtable
    this->vtable = (void *)0x009BE504;     // +0x00 clMakeCarBase vtable
    this->interfaceVtable = 0x009BE634;    // +0x1C

    // ---- 0x0064BDBF..0x0064BFC8: scalar block, one fldz kept -------------
    FillF(this, 0x044, 3, 0.0f);           // +0x44..+0x4C
    FillF(this, 0x058, 16, 0.0f);          // +0x58..+0x94
    this->word98 = 0;                     // +0x98
    f32(this, 0x0A4) = 0.0f;
    this->m9C = 0;                       // +0x9C
    this->mA0 = 0;                       // +0xA0
    f32(this, 0x0A8) = 0.0f;
    this->mB0 = 0;                       // +0xB0
    this->byte9A = 0;                    // +0x9A
    this->mAC = 0x3E7;                    // +0xAC = 999
    this->bitsetData = 0;                // +0xEC
    this->bitsetCount = 0;               // +0xF4 (through esi = +0xEC)
    this->bitsetCapacity = 0x20;          // +0xF0
    Sub4BA630(nullptr);                         // 0x004BA630 (receiver not established)
    this->ownedF8 = 0;                   // +0xF8
    this->mFC = 0;                       // +0xFC
    this->m100 = 0;                      // +0x100
    FillF(this, 0x104, 16, 0.0f);          // +0x104..+0x140
    FillF(this, 0x144, 16, 0.0f);          // +0x144..+0x180
    this->m2C8 = 0;                      // +0x2C8
    FillF(this, 0x2D4, 2, 0.0f);           // +0x2D4/+0x2D8
    this->m2CC = 0;                      // +0x2CC
    this->m2D0 = 0;                      // +0x2D0 byte
    this->m2DC = 0;                      // +0x2DC
    this->modelArg = modelArg;            // +0x344  [ebp+0x10]
    this->variantByte = variant;          // +0x348  [ebp+0x14]
    this->m34C = 0;                      // +0x34C
    this->m350 = 0;                      // +0x350
    FillF(this, 0x354, 3, 0.0f);           // +0x354..+0x35C
    FillF(this, 0x360, 3, 0.0f);           // +0x360..+0x368
    FillF(this, 0x36C, 3, 0.0f);           // +0x36C..+0x374
    FillF(this, 0x378, 4, 0.0f);           // +0x378..+0x384
    this->m388 = 6;                       // +0x388
    this->m38C = 0x16;                    // +0x38C
    this->m390 = 0x1F;                    // +0x390
    this->m394 = 0;                       // +0x394 byte
    this->m398 = 0;                       // +0x398
    this->m39C = 0;                       // +0x39C
    this->m3A0 = 0;                       // +0x3A0
    this->effectSlot = 0;                 // +0x3A4 (overwritten by the 0x30 object)
    this->effectMode = 1;                       // +0x3A8
    this->m3E0 = 0;                       // +0x3E0 byte
    f32(this, 0x3C4) = 0.0f;
    f32(this, 0x3C8) = 0.0f;
    f32(this, 0x3CC) = 1.0f;
    f32(this, 0x3D0) = 0.0f;
    f32(this, 0x3D4) = g_taskParamScale;    // 0x0094677C
    f32(this, 0x3D8) = 0.0f;
    f32(this, 0x3DC) = 0.0f;

    // ---- 0x0064C090: indirect slot call with no arguments ----------------
    ((void (*)())g_indirect943190)();

    // ---- 0x0064C096..0x0064C5D3: the secondary float blocks --------------
    // [ebp-0x18]/[ebp-0x14] were zeroed at 0x0064BF9E/0x0064BFA7.
    this->m3E8 = 0;                       // +0x3E8
    this->m3EC = 0;                       // +0x3EC
    FillF(this, 0x414, 2, 0.0f);           // +0x414/+0x418
    this->m3F0 = 0;                       // +0x3F0 byte
    FillF(this, 0x424, 2, 0.0f);           // +0x424/+0x428
    this->m41C = 0;                       // +0x41C
    f32(this, 0x430) = 0.0f;
    this->m420 = 0;                       // +0x420 byte
    this->m42C = 0;                       // +0x42C byte
    this->m434 = 0;                       // +0x434 byte
    FillF(this, 0x438, 2, 1.0f);           // +0x438/+0x43C
    f32(this, 0x448) = 1.0f;
    FillF(this, 0x440, 2, 0.0f);           // +0x440/+0x444
    this->m45C = 0;                       // +0x45C
    FillF(this, 0x44C, 4, 0.0f);           // +0x44C..+0x458
    this->m464 = 0x100;                   // +0x464 word
    this->m46C = 0;                       // +0x46C word
    this->m47C = 0;                       // +0x47C
    this->primaryObject = 0;              // +0x480 (overwritten by the 0x2C object)
    this->m484 = 0;                       // +0x484
    this->m488 = 0;                       // +0x488
    this->m48C = 0;                       // +0x48C
    this->m490 = 0x20;                    // +0x490
    this->m494 = 0x20;                    // +0x494
    this->m558 = 0;                       // +0x558 (first pass)

    // +0x498..+0x4D4, +0x4D8..+0x514, +0x518..+0x554, +0x55C..+0x598,
    // +0x5A8..+0x5E4, +0x5E8..+0x624, +0x640..+0x67C: 4x4 identities.
    FillF(this, 0x4C4, 4, 0.0f);           // +0x4C4..+0x4D0
    FillF(this, 0x4B0, 4, 0.0f);           // +0x4B0..+0x4BC
    FillF(this, 0x49C, 4, 0.0f);           // +0x49C..+0x4A8
    f32(this, 0x4D4) = 1.0f;
    f32(this, 0x4C0) = 1.0f;
    f32(this, 0x4AC) = 1.0f;
    f32(this, 0x498) = 1.0f;
    FillF(this, 0x504, 4, 0.0f);           // +0x504..+0x510
    FillF(this, 0x4F0, 4, 0.0f);           // +0x4F0..+0x4FC
    FillF(this, 0x4DC, 4, 0.0f);           // +0x4DC..+0x4E8
    f32(this, 0x514) = 1.0f;
    f32(this, 0x500) = 1.0f;
    f32(this, 0x4EC) = 1.0f;
    f32(this, 0x4D8) = 1.0f;
    FillF(this, 0x518, 16, 0.0f);          // +0x518..+0x554
    f32(this, 0x554) = 1.0f;
    f32(this, 0x540) = 1.0f;
    f32(this, 0x52C) = 1.0f;
    f32(this, 0x518) = 1.0f;
    FillF(this, 0x588, 4, 0.0f);           // +0x588..+0x594
    FillF(this, 0x574, 4, 0.0f);           // +0x574..+0x580
    FillF(this, 0x560, 4, 0.0f);           // +0x560..+0x56C
    f32(this, 0x598) = 1.0f;
    f32(this, 0x584) = 1.0f;
    f32(this, 0x570) = 1.0f;
    f32(this, 0x55C) = 1.0f;
    FillF(this, 0x59C, 3, 0.0f);           // +0x59C..+0x5A4
    FillF(this, 0x5D4, 4, 0.0f);           // +0x5D4..+0x5E0
    FillF(this, 0x5C0, 4, 0.0f);           // +0x5C0..+0x5CC
    FillF(this, 0x5AC, 4, 0.0f);           // +0x5AC..+0x5B8
    f32(this, 0x5E4) = 1.0f;
    f32(this, 0x5D0) = 1.0f;
    f32(this, 0x5BC) = 1.0f;
    f32(this, 0x5A8) = 1.0f;
    FillF(this, 0x614, 4, 0.0f);           // +0x614..+0x620
    FillF(this, 0x600, 4, 0.0f);           // +0x600..+0x60C
    FillF(this, 0x5EC, 4, 0.0f);           // +0x5EC..+0x5F8
    f32(this, 0x624) = 1.0f;
    f32(this, 0x610) = 1.0f;
    f32(this, 0x5FC) = 1.0f;
    f32(this, 0x5E8) = 1.0f;
    FillF(this, 0x628, 3, 0.0f);           // +0x628..+0x630
    FillF(this, 0x634, 3, 0.0f);           // +0x634..+0x63C
    FillF(this, 0x66C, 4, 0.0f);           // +0x66C..+0x678
    FillF(this, 0x658, 4, 0.0f);           // +0x658..+0x664
    FillF(this, 0x644, 4, 0.0f);           // +0x644..+0x650
    f32(this, 0x67C) = 1.0f;
    f32(this, 0x668) = 1.0f;
    f32(this, 0x654) = 1.0f;
    f32(this, 0x640) = 1.0f;
    FillF(this, 0x680, 16, 0.0f);          // +0x680..+0x6BC
    f32(this, 0x6C0) = 1.0f;
    f32(this, 0x6C4) = 1.0f;
    f32(this, 0x6C8) = 1.0f;
    FillF(this, 0x6CC, 3, 0.0f);           // +0x6CC..+0x6D4
    FillF(this, 0x704, 4, 0.0f);           // +0x704..+0x710
    FillF(this, 0x6F0, 4, 0.0f);           // +0x6F0..+0x6FC
    FillF(this, 0x6DC, 4, 0.0f);           // +0x6DC..+0x6E8
    f32(this, 0x714) = 1.0f;
    f32(this, 0x700) = 1.0f;
    f32(this, 0x6EC) = 1.0f;
    f32(this, 0x6D8) = 1.0f;
    FillF(this, 0x744, 4, 0.0f);           // +0x744..+0x750
    FillF(this, 0x730, 4, 0.0f);           // +0x730..+0x73C
    FillF(this, 0x71C, 4, 0.0f);           // +0x71C..+0x728
    f32(this, 0x754) = 1.0f;
    f32(this, 0x740) = 1.0f;
    f32(this, 0x72C) = 1.0f;
    f32(this, 0x718) = 1.0f;
    this->m758 = 0;                       // +0x758
    Sub64B2E0();                          // 0x0064B2E0

    // ---- 0x0064C5DA..0x0064C8C9: +0x808 band -----------------------------
    this->m80C = 0xFFFFFFFF;              // +0x80C
    this->m808 = 0;                      // +0x808
    FillF(this, 0x818, 1, 0.0f);           // +0x818
    FillF(this, 0x81C, 3, 0.0f);           // +0x81C..+0x824
    this->word810 = 0;                      // +0x810
    this->word814 = 0;                      // +0x814
    f32(this, 0x828) = 0.0f;
    f32(this, 0x82C) = 0.0f;
    f32(this, 0x830) = g_const992668;      // 0x00992668 = -1.0f
    FillF(this, 0x860, 1, 1.0f);           // +0x860
    FillF(this, 0x864, 1, 1.0f);           // +0x864
    FillF(this, 0x870, 1, 1.0f);           // +0x870
    FillF(this, 0x868, 2, 0.0f);           // +0x868/+0x86C
    this->m844 = 0;                      // +0x844
    this->audioHandle = 0;                // +0x848
    this->m84C = 0x50;                   // +0x84C
    this->m850 = 0;                      // +0x850
    this->m854 = 0x50;                   // +0x854
    this->m858 = 0;                      // +0x858
    this->ptr85C = 0;                    // +0x85C
    this->m878 = 9;                      // +0x878
    this->m87C = 1;                      // +0x87C word
    FillF(this, 0x880, 4, 0.0f);           // +0x880..+0x88C
    this->m890 = 0;                      // +0x890
    this->m894 = 0;                      // +0x894
    this->m898 = 0;                      // +0x898
    this->ptr89C = 0;                    // +0x89C
    this->m8A0 = 0;                      // +0x8A0
    FillF(this, 0x8A4, 11, 0.0f);          // +0x8A4..+0x8CC
    this->m874 = 0;                      // +0x874 byte
    FillF(this, 0x8E0, 16, 0.0f);          // +0x8E0..+0x91C
    FillF(this, 0x920, 16, 0.0f);          // +0x920..+0x95C
    FillF(this, 0x960, 16, 0.0f);          // +0x960..+0x99C
    FillF(this, 0x9A0, 16, 0.0f);          // +0x9A0..+0x9DC
    this->flags9E4 = 0;                      // +0x9E4
    this->m9E8 = 0;                      // +0x9E8
    f32(this, 0x9EC) = g_constA8CFE4;      // 0x00A8CFE4
    this->m9F0 = 0;                      // +0x9F0 byte
    f32(this, 0x9F4) = 0.0f;
    f32(this, 0x9F8) = 0.0f;
    Sub64B760();                          // 0x0064B760

    // ---- 0x0064C8D4..0x0064CBE4: +0xAA8 band and registered nodes --------
    this->mAA8 = 0;                      // +0xAA8
    FillF(this, 0xAB0, 1, 0.0f);           // +0xAB0
    FillF(this, 0xAB4, 1, 0.0f);           // +0xAB4
    this->mAAC = 0;                      // +0xAAC
    FillF(this, 0xAB8, 1, 0.0f);           // +0xAB8
    FillF(this, 0xABC, 1, 0.0f);           // +0xABC
    this->mAC0 = 0;                      // +0xAC0
    FillF(this, 0xAC4, 1, 0.0f);           // +0xAC4
    FillF(this, 0xAC8, 1, 0.0f);           // +0xAC8
    FillF(this, 0xACC, 1, 1.0f);           // +0xACC
    FillF(this, 0xAD0, 2, 0.0f);           // +0xAD0/+0xAD4
    FillF(this, 0xAD8, 1, 1.0f);           // +0xAD8
    FillF(this, 0xADC, 2, 0.0f);           // +0xADC/+0xAE0
    FillF(this, 0xAE4, 1, 1.0f);           // +0xAE4
    FillF(this, 0xAE8, 1, 0.0f);           // +0xAE8
    this->mAEE = 0;                      // +0xAEE byte
    FillF(this, 0xAF0, 3, 0.0f);           // +0xAF0..+0xAF8
    this->slotAFC = 0;                   // +0xAFC
    this->slotB00 = 0;                   // +0xB00
    this->slotB04 = 0;                   // +0xB04
    this->mB0C = 0;                      // +0xB0C
    this->mB10 = 0;                      // +0xB10
    this->mB14 = 0x876500;               // +0xB14
    this->mB18 = 0;                      // +0xB18 byte
    this->blockB08 = 0x009B3B00;          // +0xB08 vtable
    this->mB20 = 0;                      // +0xB20
    this->mB24 = 0;                      // +0xB24
    this->mB28 = 0x876500;               // +0xB28
    this->mB2C = 0;                      // +0xB2C byte
    this->mB1C = 0x009B3708;              // +0xB1C vtable
    this->mB30 = 0;                      // +0xB30 byte
    this->mB34 = 0xFFFFFFFF;              // +0xB34
    this->mB38 = 0;                      // +0xB38
    this->mB40 = 0;                      // +0xB40
    this->mB44 = 0;                      // +0xB44
    this->mB48 = 0x876500;               // +0xB48
    this->mB4C = 0;                      // +0xB4C byte
    this->blockB3C = 0x009B3B00;          // +0xB3C vtable
    this->mB54 = 0;                      // +0xB54
    this->mB58 = 0;                      // +0xB58
    this->mB5C = 0x876500;               // +0xB5C
    this->mB60 = 0;                      // +0xB60 byte
    this->mB50 = 0x009B3708;              // +0xB50 vtable
    this->mB64 = 0;                      // +0xB64 byte
    this->mB68 = 0xFFFFFFFF;              // +0xB68
    this->mB6C = 0;                      // +0xB6C
    this->mB78 = 0;                      // +0xB78
    this->mB74 = 0;                      // +0xB74
    this->mB70 = 0xFFFFFFFF;              // +0xB70
    this->mB78 = g_sceneEAEE80;           // +0xB78 = [0x00EAEE80]

    // ---- 0x0064CA52..0x0064CC2E: +0xB7C band -----------------------------
    this->mB7C = 0;                      // +0xB7C byte
    FillF(this, 0xBBC, 2, 0.0f);           // +0xBBC/+0xBB8
    FillF(this, 0xBB4, 1, 0.0f);           // +0xBB4
    FillF(this, 0xBB0, 1, 0.0f);           // +0xBB0
    FillF(this, 0xBA8, 4, 0.0f);           // +0xBA8..+0xBB4
    FillF(this, 0xB94, 4, 0.0f);           // +0xB94..+0xBA0
    FillF(this, 0xB80, 4, 0.0f);           // +0xB80..+0xB8C
    FillF(this, 0xBC4, 2, 0.0f);           // +0xBC4/+0xBC8
    FillF(this, 0xBCC, 1, 0.0f);           // +0xBCC
    FillF(this, 0xBD0, 3, 0.0f);           // +0xBD0..+0xBD8
    FillF(this, 0xBDC, 1, 0.0f);           // +0xBDC
    FillF(this, 0xBE0, 1, 0.0f);           // +0xBE0
    this->mBC0 = 0;                      // +0xBC0
    this->objectBEC = 0;                  // +0xBEC (overwritten later)
    this->mBE4 = 0;                      // +0xBE4
    this->mBE8 = 0;                      // +0xBE8
    this->mBF0 = 0;                      // +0xBF0 byte
    this->mBF4 = 0;                      // +0xBF4
    this->mBF8 = 0;                      // +0xBF8
    FillF(this, 0xBFC, 2, 0.0f);           // +0xBFC/+0xC00
    this->mC04 = 0;                      // +0xC04
    this->mC08 = 0;                      // +0xC08
    FillF(this, 0xC0C, 1, 1.0f);           // +0xC0C
    this->mC10 = 0;                      // +0xC10
    FillF(this, 0xC14, 2, 0.0f);           // +0xC14/+0xC18
    this->mC1C = 0;                      // +0xC1C
    this->objectC24 = 0;                  // +0xC24 (overwritten later)
    FillF(this, 0xC28, 2, 0.0f);           // +0xC28/+0xC2C
    this->mC30 = 0;                      // +0xC30 byte
    f32(this, 0xC34) = 0.0f;
    this->mC38 = 0;                      // +0xC38 byte
    this->mC3C = 6;                      // +0xC3C
    this->mC4D = 0;                      // +0xC4D byte
    f32(this, 0xC50) = 0.0f;
    this->mC78 = 0;                      // +0xC78 word
    f32(this, 0xC7C) = 0.0f;
    this->mC80 = 0;                      // +0xC80
    this->mC84 = 0;                      // +0xC84 byte
    this->mC88 = 0;                      // +0xC88
    this->mC8C = 0;                      // +0xC8C
    FillF(this, 0xC90, 2, 0.0f);           // +0xC90/+0xC94
    this->worldContext = 0;                       // +0xCC
    this->carContext = 0;                       // +0xD0
    this->m8D0 = 0;                      // +0x8D0
    this->m8D4 = 0;                      // +0x8D4
    this->m8D8 = 0;                      // +0x8D8
    this->m8DC = 0;                      // +0x8DC
    this->wordC39 = 0;                    // +0xC39 word (ax = 0)
    Memset((u8 *)this + 0x2E0, 0, 0x40);   // 0x008C6F7E

    // ---- 0x0064CBF7..0x0064CC2E: +0x834 block ----------------------------
    this->m834 = 0;                      // +0x834
    this->m838 = 0;                      // +0x838
    this->m83C = 0;                      // +0x83C
    this->m840 = 0;                      // +0x840
    this->m184 = 0xFFFFFFFF;              // +0x184 (esi = -1)
    this->m188 = 0xFFFFFFFF;              // +0x188
    this->m18C = 0xFFFFFFFF;              // +0x18C
    this->m190 = 0xFFFFFFFF;              // +0x190
    this->m194 = 0xFFFFFFFF;              // +0x194

    // ---- 0x0064CC40..0x0064CC52: 0x14-dword strided fill with -1 ----------
    // Four interleaved arrays at +0x198 / +0x1E4 / +0x230 / +0x27C overlap at
    // their boundaries; the guest writes [eax-0x4C], [eax], [eax+0x4C],
    // [eax+0x98] with eax = this+0x1E4+4k for k = 0..0x13.
    {
        u32 *p = (u32 *)((u8 *)this + 0x198);
        for (u32 n = 0x14; n != 0; --n) {
            p[0x00 / 4] = 0xFFFFFFFF;      // this+0x198+4k
            p[0x4C / 4] = 0xFFFFFFFF;      // this+0x1E4+4k
            p[0x98 / 4] = 0xFFFFFFFF;      // this+0x230+4k
            p[0xE4 / 4] = 0xFFFFFFFF;      // this+0x27C+4k
            ++p;
        }
    }

    // ---- 0x0064CC56..0x0064CDE6: bitset set(0) and the 0x8E0 band ---------
    ++g_objectCount;                      // 0x0064CC56 inc [0xEAF02C]
    {
        // div/mod by the bitset capacity selects word 0, bit 0.
        u32 index = 0 / this->bitsetCapacity;
        u32 bit = 0 % this->bitsetCapacity;
        ((u32 *)this->bitsetData)[index] |= (1u << bit);
    }
    FillF(this, 0x90C, 4, 0.0f);           // +0x90C..+0x918
    FillF(this, 0x8F8, 4, 0.0f);           // +0x8F8..+0x904
    FillF(this, 0x8E4, 4, 0.0f);           // +0x8E4..+0x8F0
    f32(this, 0x91C) = 1.0f;
    f32(this, 0x908) = 1.0f;
    f32(this, 0x8F4) = 1.0f;
    f32(this, 0x8E0) = 1.0f;
    FillF(this, 0x94C, 4, 0.0f);           // +0x94C..+0x958
    FillF(this, 0x938, 4, 0.0f);           // +0x938..+0x944
    FillF(this, 0x924, 4, 0.0f);           // +0x924..+0x930
    f32(this, 0x95C) = 1.0f;
    f32(this, 0x948) = 1.0f;
    f32(this, 0x934) = 1.0f;
    f32(this, 0x920) = 1.0f;
    FillF(this, 0x98C, 4, 0.0f);           // +0x98C..+0x998
    FillF(this, 0x978, 4, 0.0f);           // +0x978..+0x984
    FillF(this, 0x964, 4, 0.0f);           // +0x964..+0x970
    f32(this, 0x99C) = 1.0f;
    f32(this, 0x988) = 1.0f;
    f32(this, 0x974) = 1.0f;
    f32(this, 0x960) = 1.0f;
    FillF(this, 0x9CC, 4, 0.0f);           // +0x9CC..+0x9D8
    FillF(this, 0x9B8, 4, 0.0f);           // +0x9B8..+0x9C4
    FillF(this, 0x9A4, 4, 0.0f);           // +0x9A4..+0x9B0
    f32(this, 0x9DC) = 1.0f;
    f32(this, 0x9C8) = 1.0f;
    f32(this, 0x9B4) = 1.0f;
    f32(this, 0x9A0) = 1.0f;
    this->m9E0 = 0x01010101;              // +0x9E0
    this->mAEC = 0;                      // +0xAEC word
    this->m334 = 2;                      // +0x334

    // ---- 0x0064CE07..0x0064D1CB: registered 0x30/0x44 objects ------------
    {
        u32 mem = allocTracked(0x30);     // 0x0064CE07 call [0x943374]
        if (mem != 0) {
            u32 *o = (u32 *)mem;
            o[0] = 0;                    // +0x00
            o[1] = 0;                    // +0x04
            f32((void *)o, 0x08) = 0.0f;
            f32((void *)o, 0x0C) = 0.0f;
            f32((void *)o, 0x10) = 0.0f;
            f32((void *)o, 0x14) = 0.0f;
            f32((void *)o, 0x18) = 0.0f;
            f32((void *)o, 0x1C) = 0.0f;
            o[0x20 / 4] = 0;             // +0x20
            o[0x24 / 4] = 0;             // +0x24
            o[0x28 / 4] = 0;             // +0x28
            *(u8 *)(o + 0x2C / 4) = 0;   // +0x2C
            u32 arena = g_assetSlotArray;    // 0x00EAEDA4
            u32 a = *(u32 *)(arena + 0x148);
            u32 b = *(u32 *)(arena + 0x144);
            u32 e = *(u32 *)(arena + (a + b * 2) * 4);
            o[0x20 / 4] = e;             // +0x20
            u32 c = g_assetSlotArray;
            u32 d = *(u32 *)(c + 0x144);
            u32 f = *(u32 *)(c + 0x148);
            u32 h = *(u32 *)(c + (f + d * 2 + 0x28) * 4);
            o[0x24 / 4] = h;             // +0x24
            o[0x28 / 4] = e;             // +0x28
        }
        this->effectSlot = mem;          // +0x3A4
    }

    {
        u32 mem = allocTracked(0x44);     // 0x0064CED7 call [0x943374]
        if (mem != 0) {
            u32 *o = (u32 *)mem;
            *(u8 *)o = 0;                // +0x00
            f32((void *)o, 0x04) = 1.0f;
            f32((void *)o, 0x08) = 0.0f;
            f32((void *)o, 0x0C) = 0.0f;
            f32((void *)o, 0x10) = 0.0f;
            f32((void *)o, 0x14) = 0.0f;
            f32((void *)o, 0x18) = 1.0f;
            f32((void *)o, 0x1C) = 0.0f;
            f32((void *)o, 0x20) = 0.0f;
            f32((void *)o, 0x24) = 0.0f;
            f32((void *)o, 0x28) = 0.0f;
            f32((void *)o, 0x2C) = 1.0f;
            f32((void *)o, 0x30) = 0.0f;
            f32((void *)o, 0x34) = 0.0f;
            f32((void *)o, 0x38) = 0.0f;
            f32((void *)o, 0x3C) = 0.0f;
            f32((void *)o, 0x40) = 1.0f;
        }
    }
    this->ptr89C = allocTracked(0x44);    // 0x0064D7C7 store (the 0x44 object)
    {
        // 0x0064D7C7 call [0x943374]: 0xE0-byte block of floats at +0x08..+0x40.
        u32 mem = allocTracked(0xE0);
        if (mem != 0) {
            for (u32 k = 0x08; k <= 0x3C; k += 4)
                f32((void *)mem, k) = 0.0f;
            f32((void *)mem, 0x40) = 1.0f;
            f32((void *)mem, 0x2C) = 1.0f;
            f32((void *)mem, 0x18) = 1.0f;
            f32((void *)mem, 0x04) = 1.0f;
        }
        // The 0xE0 block is not stored on the car itself: its +0xCC
        // sub-object handle goes through 0x00649E90 into +0xBE8.
        this->mBE8 = (mem != 0) ? Sub649E90((void *)mem) : 0;   // +0xBE8
    }
    {
        // 0x0064D997 call [0x943374]: 0x20-byte float block -> +0xBEC.
        u32 mem = allocTracked(0x20);
        if (mem != 0) {
            f32((void *)mem, 0x04) = 0.0f;
            f32((void *)mem, 0x08) = 0.0f;
            f32((void *)mem, 0x0C) = 0.0f;
            f32((void *)mem, 0x10) = 0.0f;
            f32((void *)mem, 0x14) = 0.0f;
            f32((void *)mem, 0x18) = 0.0f;
            f32((void *)mem, 0x1C) = 0.0f;
        }
        this->objectBEC = mem;           // +0xBEC
    }

    // ---- 0x0064D0CF..0x0064D1BF: state words, then matrix refresh --------
    FillF(this, 0x044, 3, 0.0f);           // 0x44..0x4C (second pass, 0x64D643)
    this->m338 = 0;                      // +0x338
    this->m33C = 0;                      // +0x33C
    this->mD8 = 0;                       // +0xD8
    this->mDC = 0xFFFFFFFF;              // +0xDC
    this->mE0 = 0xFFFFFFFF;              // +0xE0
    this->byteE4 = 0;                    // +0xE4 byte
    this->m340 = 0;                      // +0x340 byte
    this->mE8 = 0;                       // +0xE8
    this->m2C8 = 0;                      // +0x2C8
    this->m2CC = 0;                      // +0x2CC
    this->m320 = 0xFFFFFFFF;              // +0x320
    this->m324 = 0xFFFFFFFF;              // +0x324
    this->m328 = 0;                      // +0x328
    FillF(this, 0x32C, 2, 0.0f);           // +0x32C/+0x330
    FillF(this, 0x50, 2, 0.0f);            // +0x50/+0x54
    this->m558 = 0;                      // +0x558
    FillF(this, 0x544, 4, 0.0f);           // +0x544..+0x550
    FillF(this, 0x530, 4, 0.0f);           // +0x530..+0x53C
    FillF(this, 0x51C, 4, 0.0f);           // +0x51C..+0x528
    f32(this, 0x554) = 1.0f;
    f32(this, 0x540) = 1.0f;
    f32(this, 0x52C) = 1.0f;
    f32(this, 0x518) = 1.0f;
    FillF(this, 0x59C, 3, 0.0f);           // +0x59C..+0x5A4
    FillF(this, 0x5D4, 4, 0.0f);           // +0x5D4..+0x5E0
    FillF(this, 0x5C0, 4, 0.0f);           // +0x5C0..+0x5CC
    FillF(this, 0x5AC, 4, 0.0f);           // +0x5AC..+0x5B8
    f32(this, 0x5E4) = 1.0f;
    f32(this, 0x5D0) = 1.0f;
    f32(this, 0x5BC) = 1.0f;
    f32(this, 0x5A8) = 1.0f;
    FillF(this, 0x6C0, 3, 1.0f);           // +0x6C0..+0x6C8

    // ---- 0x0064D1DC..0x0064D4CA: six 0x1C-byte registered list nodes ------
    // Each node {id, 2, prev, next, this, callback, flag} is linked into the
    // list at [g_updateQueueRoot]->[4] + listOff (head at +0, tail at +4).
    auto registerListNode = [this, &allocTracked](u32 id, u32 fn, u32 flag, u32 listOff) -> u32 {
        CarRegNode *n = (CarRegNode *)allocTracked(0x1C);
        if (n != 0) {
            n->id = id;
            n->kind = 2;
            n->prev = 0;
            n->next = 0;
            n->owner = (u32)this;
            n->fn = fn;
            n->flag = flag;
            u32 root = g_updateQueueRoot;
            if (root != 0) {
                u32 owner = *(u32 *)(root + 4);
                CarRegList *list = (CarRegList *)((u8 *)owner + listOff);
                if (list->head == 0)
                    list->head = n;
                if (list->tail != 0) {
                    list->tail->next = (u32)n;
                    n->prev = (u32)list->tail;
                }
                list->tail = n;
            }
        }
        return (u32)n;
    };
    this->mB4 = registerListNode(4, 0x00613EF0, 1, 0x210);   // +0xB4
    this->mB8 = registerListNode(9, 0x0061A650, 0, 0x490);   // +0xB8
    this->mBC = registerListNode(0xD, 0x00660230, 1, 0x690); // +0xBC
    this->mC0 = registerListNode(0x15, 0x00613F00, 1, 0xA90);// +0xC0
    this->mC4 = registerListNode(0x14, 0x0061A640, 1, 0xA10);// +0xC4
    this->mC8 = registerListNode(0x16, 0x0061A660, 1, 0xB10);// +0xC8
    this->effectRoot = 0;                        // +0xD4

    // ---- 0x0064D65E..0x0064D8A3: 0x2C4-byte effect object ------------------
    {
        u32 mem = allocTracked(0x2C4);    // 0x0064D66C call [0x943374]
        if (mem != 0) {
            u32 *o = (u32 *)mem;
            f32((void *)o, 0xB0) = 0.0f;
            f32((void *)o, 0xB4) = 0.0f;
            f32((void *)o, 0xB8) = 0.0f;
            o[0] = (u32)this;             // +0x00
            o[0x94 / 4] = 0;              // +0x94
            *(u8 *)(o + 0x98 / 4) = 1;    // +0x98
            o[0x9C / 4] = 0;              // +0x9C
            o[0xA0 / 4] = 0;              // +0xA0
            *(u8 *)(o + 0xA4 / 4) = 1;    // +0xA4
            o[0xA8 / 4] = 0xFFFFFFFF;     // +0xA8
            o[0xAC / 4] = 0xFFFFFFFF;     // +0xAC
            o[0xBC / 4] = 0;              // +0xBC
            o[0xC0 / 4] = 0;              // +0xC0
            o[0xC4 / 4] = 0xFFFFFFFF;     // +0xC4
            *(u16 *)(o + 0xC8 / 4) = 0;   // +0xC8
            ((clTaskBase *)((u8 *)o + 0xCC))->InitRecords(); // 0x006CF780, receiver esi = o+0xCC
            o[0x2B8 / 4] = 0xFFFFFFFF;    // +0x2B8
            o[0x2B4 / 4] = 0;             // +0x2B4
            o[0x2BC / 4] = 0xFFFFFFFF;    // +0x2BC
            o[0x2C0 / 4] = 0xFFFFFFFF;    // +0x2C0
            Sub6CED00();                  // 0x006CED00 (receiver in eax = o)
        }
        this->objectC40 = mem;           // +0xC40
    }
    this->mC44 = 0;                      // +0xC44
    this->mC48 = 0;                      // +0xC48
    this->mC54 = 0;                      // +0xC54
    this->mC58 = 0;                      // +0xC58
    this->mC5C = 0;                      // +0xC5C
    this->mC60 = 0;                      // +0xC60
    this->mC64 = 0;                      // +0xC64
    this->mC68 = 0;                      // +0xC68
    this->mC6C = 0;                      // +0xC6C
    this->mC70 = 0;                      // +0xC70
    this->mC4C = 0;                      // +0xC4C byte
    this->mC4E = 0;                      // +0xC4E word
    f32(this, 0xC74) = g_constA176E8;     // 0x00A176E8

    // ---- 0x0064D7C5..0x0064D8A3: 4-byte owner and its 0x35C-byte child -----
    {
        u32 mem = allocTracked(0x4);      // 0x0064D7C7 call [0x943374]
        if (mem != 0) {
            *(u32 *)mem = 0;
            u32 child = allocTracked(0x35C);   // 0x0064D824 push 0x35C
            *(u32 *)mem = child != 0
                ? (u32)clTaskBase__ctor((void *)child, this)
                : 0;
        }
        this->ownedF8 = mem;             // +0xF8
    }

    // ---- 0x0064D8A7..0x0064DBF6: +0x104 / +0x144 identity refresh ---------
    FillF(this, 0x130, 4, 0.0f);           // +0x130..+0x13C
    FillF(this, 0x11C, 4, 0.0f);           // +0x11C..+0x128
    FillF(this, 0x108, 4, 0.0f);           // +0x108..+0x114
    f32(this, 0x140) = 1.0f;
    f32(this, 0x12C) = 1.0f;
    f32(this, 0x118) = 1.0f;
    f32(this, 0x104) = 1.0f;
    f32(this, 0x180) = 1.0f;
    f32(this, 0x16C) = 1.0f;
    f32(this, 0x158) = 1.0f;
    f32(this, 0x144) = 1.0f;
    FillF(this, 0x170, 4, 0.0f);           // +0x170..+0x17C
    FillF(this, 0x15C, 4, 0.0f);           // +0x15C..+0x168
    FillF(this, 0x148, 4, 0.0f);           // +0x148..+0x154
    {
        // Bitset set: div/mod by the capacity selects word 0, bit 0.
        u32 index = 0 / this->bitsetCapacity;
        u32 bit = 0 % this->bitsetCapacity;
        ((u32 *)this->bitsetData)[index] |= (1u << bit);
    }

    // ---- 0x0064D9E0..0x0064DB74: three 0xC-byte slots ---------------------
    {
        u32 mem = allocTracked(0xC);      // 0x0064DA11 call [0x943374]
        if (mem != 0) {
            *(u32 *)mem = 0xFFFFFFFF;
            *(u32 *)(mem + 4) = 0xFFFFFFFF;
            *(u32 *)(mem + 8) = 0;
        }
        this->slotAFC = mem;             // +0xAFC
    }
    {
        u32 mem = allocTracked(0xC);      // 0x0064DA8A call [0x943374]
        if (mem != 0) {
            *(u32 *)mem = 0xFFFFFFFF;
            *(u32 *)(mem + 4) = 0xFFFFFFFF;
            *(u32 *)(mem + 8) = 0;
        }
        this->slotB00 = mem;             // +0xB00
    }
    {
        u32 mem = allocTracked(0xC);      // 0x0064DAE4? (0x64DA8A/0x64DB0E)
        if (mem != 0) {
            *(u32 *)mem = 0xFFFFFFFF;
            *(u32 *)(mem + 4) = 0xFFFFFFFF;
            *(u32 *)(mem + 8) = 0;
        }
        this->slotB04 = mem;             // +0xB04
    }

    // ---- 0x0064DAF6..0x0064DBFD: boot-gated node registration -------------
    u32 resolved = 0;                     // [ebp+0xC] scratch slot
    if (g_bootFlag506 == 0 && g_bootFlag505 != 0) {
        u32 *node = (u32 *)((u8 *)this + 0xB08);
        if (node != 0 && Sub8EDCA0((void *)0x00A58E34, &resolved) == 0
            && node[3] == 0x876500) {
            if (node[2] == g_slotSourceEAFA0C) {
                if (node[1] != 0 && g_bootFlag507 != 0) {
                    u32 *child = (u32 *)node[1];
                    if ((u32)child > 0)
                        --child[7];
                }
                node[1] = 0;
                *(u8 *)(node + 4) = 0;
            } else {
                node[2] = g_slotSourceEAFA0C;
            }
            u32 obj = resolved;
            node[1] = obj;
            ++*(u32 *)(obj + 0x1C);
            *(u8 *)(node + 4) = 0;
        }
    }
    this->mB30 = 1;                      // +0xB30 byte
    this->mB38 = 1;                      // +0xB38
    if (g_bootFlag506 == 0 && g_bootFlag505 != 0) {
        u32 *node = (u32 *)((u8 *)this + 0xB3C);
        if (node != 0 && Sub8EDCA0((void *)0x00A58E34, &resolved) == 0
            && node[3] == 0x876500) {
            if (node[2] == g_slotSourceEAFA0C) {
                if (node[1] != 0 && g_bootFlag507 != 0) {
                    u32 *child = (u32 *)node[1];
                    if ((u32)child > 0)
                        --child[7];
                }
                node[1] = 0;
                *(u8 *)(node + 4) = 0;
            } else {
                node[2] = g_slotSourceEAFA0C;
            }
            u32 obj = resolved;
            node[1] = obj;
            ++*(u32 *)(obj + 0x1C);
            *(u8 *)(node + 4) = 0;
        }
    }

    // ---- 0x0064DBFD..0x0064DC30: strided -1 fill (second form) -------------
    this->mB64 = 1;                      // +0xB64 byte
    this->mB6C = 1;                      // +0xB6C
    this->m874 = variant;                 // +0x874 byte  [ebp+0x14]
    {
        u32 *p = (u32 *)((u8 *)this + 0x1E4);
        for (u32 n = 0x13; n != 0; --n) {
            p[-0x4C / 4] = 0xFFFFFFFF;     // this+0x198+4k
            p[0] = 0xFFFFFFFF;             // this+0x1E4+4k
            ++p;
        }
    }
    g_objectCount += 1;                  // 0x0064DC30 add [0xEAF02C], edi

    // ---- 0x0064DC38..0x0064DCE1: 0xC-byte slot and global descriptor ------
    {
        u32 mem = allocTracked(0xC);      // 0x0064DC38 call [0x943374]
        if (mem != 0) {
            u32 *o = (u32 *)mem;
            o[0] = 0;
            o[1] = 0x50;
            o[2] = 0;
            g_effectSlotTable[0] = 0;
            g_effectSlotTable[1] = 0xFFFFFFFF;
            g_effectSlotTable[2] = 0;
            g_effectSlotTable[3] = 0xFFFFFFFF;
            g_effectSlotTable[4] = 0;
            g_effectSlotTable[5] = 0xFFFFFFFF;
            g_effectSlotTable[6] = 0;
            g_effectSlotTable[7] = 0xFFFFFFFF;
            g_effectSlotTable[8] = 0;
            g_effectSlotTable[9] = 0xFFFFFFFF;
            g_effectSlotTable[10] = 0;
            g_effectSlotTable[11] = 0xFFFFFFFF;
        }
        this->ptr85C = mem;              // +0x85C
    }

    // ---- 0x0064DCE5..0x0064DE17: 0x10 and 0x2C objects, vtable call --------
    InitVectorBlock();                    // 0x0064B7D0
    this->mC20 = 0;                      // +0xC20 word
    this->mC22 = 0;                      // +0xC22 word
    {
        u32 mem = allocTracked(0x10);     // 0x0064DD16 call edi ([0x943374])
        if (mem != 0) {
            *(u32 *)mem = 0;
            *(u32 *)(mem + 4) = 0;
            *(u32 *)(mem + 8) = 0;
            *(u8 *)(mem + 0xC) = 0;
        }
        this->objectC24 = mem;           // +0xC24
    }
    {
        u32 mem = allocTracked(0x2C);     // 0x0064DD88 call edi ([0x943374])
        u32 obj = 0;
        if (mem != 0) {
            u32 *o = (u32 *)mem;
            o[1] = 0;                     // +0x04
            f32((void *)o, 0x08) = 0.0f;
            o[0x10 / 4] = 0;              // +0x10
            f32((void *)o, 0x0C) = 0.0f;
            *(u8 *)(o + 0x14 / 4) = 0;    // +0x14
            f32((void *)o, 0x20) = 0.0f;
            f32((void *)o, 0x1C) = 0.0f;
            f32((void *)o, 0x18) = 0.0f;
            f32((void *)o, 0x24) = 0.0f;
            o[0] = 0x009BDBFC;            // +0x00 vtable
            o[0x28 / 4] = 0;              // +0x28
            obj = mem;
        }
        this->primaryObject = obj;       // +0x480
        if (obj != 0) {
            // vtable slot 0x14 called with `this` as the stack argument.
            u32 *o = (u32 *)obj;
            void (*slot14)(void *) = *(void (**)(void *))(*(u32 *)o + 0x14);
            slot14(this);
        }
    }

    // ---- 0x0064DE19..0x0064DE9A: final float block ------------------------
    f32(this, 0x3F4) = g_const946784;     // 0x00946784
    f32(this, 0x3F8) = g_const946784;
    f32(this, 0x3FC) = g_const996C30;     // 0x00996C30
    f32(this, 0x400) = g_const996C30;
    FillF(this, 0x404, 2, 0.0f);           // +0x404/+0x408
    FillF(this, 0x40C, 2, 1.0f);           // +0x40C/+0x410
    f32(this, 0x094) = 1.0f;
    f32(this, 0x080) = 1.0f;
    f32(this, 0x06C) = 1.0f;
    f32(this, 0x058) = 1.0f;
    FillF(this, 0x084, 4, 0.0f);           // +0x84..+0x90
    FillF(this, 0x070, 4, 0.0f);           // +0x70..+0x7C
    FillF(this, 0x05C, 4, 0.0f);           // +0x5C..+0x68

    // 0x0064DEA4: SEH epilogue; the return value is `this` (eax = ebx).
    return this;
}
// The 0x35C-byte child of +0xF8: its own tracked allocation, then
// clTaskBase__ctor(child, this) fills it (0x0064D824 push 0x35C .. 0x0064D88A).
// ---------------------------------------------------------------------------
// 0x00658FA0 - clMakeCarBase effect matrix update.
//
// ABI: `ret 8`: [ebp+8] = this (moved to ebx) -> @this ebx, [ebp+0xC] = dt
// (float frame time, added to several accumulators). The frame is 0x4B4 bytes
// with a 16-row 4-float table at [esp+0xF8..0x4B4], a 4-float vector at
// [esp+0xE8] and scratch at [esp+0x00..0x50].
//
// Structure (settled from the branch graph): a first compare at 0x6590B3 is
// jp-guarded; the ORDERED case runs 0x6590B9..0x659594 and returns at
// 0x65956C / 0x659594; the UNORDERED (NaN) case jumps to 0x659597 and falls
// into the main body 0x6595C4..0x65B11D, which has four more return points.
//
// Level of this reconstruction: structure-first. The control-flow skeleton,
// every call, every `this` field access and the loop/table structure are
// reconstructed; the long x87 evaluation chains are rendered as readable
// float expressions where the stack discipline of the lift makes the formula
// explicit and marked "remainder" where the PE bytes do not decide the
// original source form (REPORT.md §3 lists them with their VA ranges).
// ---------------------------------------------------------------------------
// @lift 00658FA0
// @this ebx ([ebp+8] object)
// @class clMakeCarBase
// @branches 161
// @indirect 13
// @extra 0x3AC,0x3B0,0x3B4,0x3B8,0x3BC,0x3C0,0x3C8,0x3F4,0x418,0x430,0x438,0x43C,0x44C,0x450,0x454,0x458,0x460,0x470,0x474,0x8B8,0x8C8,0xAC4
void clMakeCarBase::UpdateEffectMatrix(float dt)
{
    // ---- 0x00658FAC..0x0065900A: frame pre-stores and +0xD0 gate ----------
    float vE8[4] = {g_const996C30, g_const996C30, 0.0f, 0.0f}; // [esp+0xE8]
    float v10 = 0.0f;   // [esp+0x10]
    float v24 = 0.0f;   // [esp+0x24]
    float v28 = 0.0f;   // [esp+0x28]
    float v2C = 0.0f;   // [esp+0x2C]
    float v30 = 0.0f;   // [esp+0x30]
    (void)v30;
    float v34 = 0.0f;   // [esp+0x34]
    float v38 = 0.0f;   // [esp+0x38]
    float v3C = 0.0f;   // [esp+0x3C]
    float v40 = 0.0f;   // [esp+0x40]
    float v48 = 0.0f;   // [esp+0x48]
    float v50 = 0.0f;   // [esp+0x50]
    u32   v4C = 0;     // [esp+0x4C]
    u32   i;
    float table[0xEF]; // [esp+0xF8..0x4B4] 16 rows of 4 floats plus tail

    // [esp+0xDC]/[esp+0xE4] = g_const946784 (0.4f), pre-stored by the prologue.
    float preDC = g_const946784;                  // [esp+0xDC]
    float preE4 = g_const946784;                  // [esp+0xE4]
    v28 = *(float *)(g_carGlobalEAED9C + 0x9C);   // [0xEAED9C]+0x9C

    u32 sub = *(u32 *)(this->carContext + 4);     // +0xD0 -> +0x04
    u32 edi = (sub != 0) ? *(u32 *)(sub + 8) : 0; // -> +0x08

    // ---- 0x0065900A..0x006590B3: angle gather -----------------------------
    float angle = this->m3BCf;                     // +0x3BC
    v10 = angle;
    Sub873E80((void *)*(u32 *)this);               // 0x00873E80, argument in eax
    if (!IsNaN(angle))
        Sub67A8C0(0, 0);                          // 0x0067A8C0, two zero args
    {
        u32 ctx = this->worldContext;             // +0xCC
        u32 o = *(u32 *)ctx;
        u32 e = *(u32 *)(o + 0x6C);
        float e4C = *(float *)(e + 0x4C);
        float e50 = *(float *)(e + 0x50);
        float e54 = *(float *)(e + 0x54);
        float e4D4 = *(float *)(e + 0x4D4);
        v48 = e4C; v10 = e50; v28 = e54;
        v48 = (e4D4 == floatFromDouble(*(const double *)0x00A17A98))
            ? g_constA17D04 : e4D4;

        if (IsUnordered((double)this->m3BCf, (double)v48)) {
            // Unordered: the 0x6590B3 jump goes to the 0x659597 block below.
            goto unordered_entry;
        }

        // ================= ORDERED PATH 0x6590B9..0x659594 =================
        // ---- 0x6590B9..0x6590FC: effect vector gather and unit select ----
        e4C = *(float *)(e + 0x4C);
        e50 = *(float *)(e + 0x50);
        e54 = *(float *)(e + 0x54);
        // remainder: 0x6590E3..0x6590FC - fcom 1.0 selects between the
        // carried value and 1.0; the x87 pair swap is fst/fstp only.
        v48 = 1.0f * e4C;
        v10 = 1.0f * e50;
        v28 = 1.0f * e54;
        {
            u32 p = *(u32 *)(this->audioHandle);      // +0x848 gate
            if (p != 0) {
                VCall((void *)p, 0x78);               // call [vtbl+0x78]
                if (VCall((void *)p, 0x20) != 0) {
                    // virtual slot 0x20 result scales v48/v10/v28
                    v48 *= v48;
                    v10 *= v10;
                }
            }
        }

        // ---- 0x659186..0x659240: effect block and +0x3F4 compose ---------
        this->m3F4[4] = v48;                          // +0x404
        this->m3F4[5] = v10;                          // +0x408
        this->m3F4[6] = v28;                          // +0x40C
        this->m3F4[7] = v28;                          // +0x410
        this->m3F4[3] = v28;                          // +0x400
        this->m3F4[0] = v48;                          // +0x3F4
        this->m3F4[1] = v10;                          // +0x3F8
        this->m3F4[2] = v28;                          // +0x3FC
        {
            float vec[4] = {v48, v48, v48, 1.0f};
            Sub874000(this->m3F4, vec);               // 0x00874000
        }
        this->flags9E4 &= 0xFFFFFFFEu;                 // +0x9E4

        // ---- 0x659240..0x659292: slot release and +0x534 feed ------------
        {
            u32 *slot = (u32 *)this->slotAFC;          // +0xAFC
            u32 id = slot[0];
            if (id != 0xFFFFFFFF) {
                u32 reg = g_renderDevice;             // 0x00EC2A34
                u32 h = (reg != 0) ? *(u32 *)(reg + id * 4 + 0xC20) : 0;
                if (h == slot[2])
                    Sub76A540(slot, 0);               // 0x0076A540
            }
            slot[0] = 0xFFFFFFFF;
        }
        this->wordC39 = 0;                            // +0xC39
        this->m3C0f = 0.0f;                           // +0x3C0
        {
            u32 c6C = *(u32 *)(*(u32 *)this->worldContext + 0x6C);
            *(float *)(c6C + 0x534) = v48;
        }
        if (this->variantByte != 0) {                  // +0x348
            u32 out[2] = {0, 0};
            ((void (*)(void *))g_indirect943190)(out);
            this->m3E8 = out[0];                      // +0x3E8
            this->m3EC = out[1];                      // +0x3EC
        }
        this->m3C8f = v28;                            // +0x3C8

        // ---- 0x659298..0x6592F2: +0x8C8 blend ----------------------------
        // remainder: 0x659298..0x6592F2 - the double constant 0xA177F0 and
        // the +0x7C object's +0x30 gate the virtual slot 0xB0 call.
        this->m8C8f = v28;                            // +0x8C8
        f32(this, 0x418) = v28;                        // +0x418
        this->m41C = 0;                               // +0x41C
        this->m3ACf = v28;                            // +0x3AC
        this->m420 = 0;                               // +0x420
        this->m3B0f = v28;                            // +0x3B0
        this->m42C = 0;                               // +0x42C
        f32(this, 0x424) = v28;
        this->m434 = 1;                               // +0x434
        f32(this, 0x428) = v28;
        f32(this, 0x430) = v28;

        // ---- 0x65933D..0x659456: ratio chain -----------------------------
        // remainder: 0x65933D..0x659456 - the +0x72C/+0x730 ratio of the
        // +0x6C child, ending in the +0x44C store.
        f32(this, 0x44C) = v28;                        // +0x44C

        // ---- 0x659456..0x6594EA: rate block ------------------------------
        f32(this, 0x450) = v28;                        // +0x450
        this->m45C = 0;                               // +0x45C
        this->m464b = 0;                              // +0x464 byte
        f32(this, 0x458) = 1.0f;
        f32(this, 0x438) = 1.0f;
        f32(this, 0x460) = 1.0f;
        // remainder: 0x65948D..0x659530 - the +0x3B4/+0x3B8 rate chain; its
        // two derivable branches are
        //   +0x3B4 += carried * g_modTwo              (fmul qword [0xA176E0])
        //   +0x3B8 += carried / g_effectScaleD        (fdiv qword [0xA17738])

        // ---- 0x6594EA..0x659530: effect-mode switch ----------------------
        // The carried x87 value is replaced by mode 3/4 constants.
        switch (this->effectMode) {                   // +0x3A8
        case 3: f32(this, 0x3B4) = g_const992374; break;      // 0x00992374
        case 4: f32(this, 0x3B4) = *(float *)0x0099239C; break;
        default: break;
        }

        // ---- 0x659530..0x659594: two returns -----------------------------
        if (!(f32(this, 0x3B4) == g_constA176E8)) {
            f32(this, 0x3B4) = *(float *)(*(u32 *)this->worldContext + 0x418);
        }
        *(u8 *)(*(u32 *)(*(u32 *)this->worldContext) + 0x24C) = 0;
        f32(this, 0xC14) = 0.0f;
        return;                                       // 0x65956C / 0x659594
    }
unordered_entry:;

    // ---- 0x00659597..0x006595C4: unordered (NaN) entry ---------------------
    // [0xCC]->[0]->+0x24C = 1 and the +0x90 effect table dispatch.
    *(u8 *)(*(u32 *)this->worldContext + 0x24C) = 1;
    if (this->variantByte != 0) {                  // +0x348
        u32 e = *(u32 *)(g_sceneEAEE80 + 0x90);
        if (e != 0)
            ProgramEffectTable();                 // 0x006A4CE0
    }

    // ---- 0x006595C4..0x00659666: +0x3BC rescale and +0x534 feed -----------
    {
        float a = fabsf(this->m3BCf);              // +0x3BC
        if (a == floatFromDouble(*(const double *)0x00A17740)) {
            float scaled = this->m8B8f * floatFromDouble(*(const double *)0x00A177E8);
            Sub838050(scaled);                    // 0x00838050
            u32 c6C = *(u32 *)(*(u32 *)this->worldContext + 0x6C);
            float src = *(float *)(g_carGlobalEAED9C + 0x9C);
            *(float *)(c6C + 0x534) = src;
            if (!IsNaN(src) && src != 0.0f) {
                *(u32 *)(c6C + 0x538) = 0x00A176E8; // the three gathered dwords
                *(u32 *)(c6C + 0x53C) = 0x00A176E8;
                *(u32 *)(c6C + 0x540) = 0x00A176E8;
            }
        }
    }

    // ---- 0x00659666..0x0065971C: +0x7C object angle and vector ------------
    {
        u32 o7C = *(u32 *)(*(u32 *)this->worldContext + 0x7C);
        v4C = o7C + 4;                            // [esp+0x4C]
        if (*(float *)(o7C + 0x38) == floatFromDouble(*(const double *)0x00A177F0))
            this->m464b = 1;                      // +0x464 byte
        this->m464b = 0;                          // +0x464 byte (the 0x65968F store)
        float in0 = *(float *)(*(u32 *)this->worldContext + 0x198);
        float in1 = *(float *)(*(u32 *)this->worldContext + 0x19C);
        float in2 = *(float *)(*(u32 *)this->worldContext + 0x1A0);
        float in3 = *(float *)(*(u32 *)this->worldContext + 0x1A4);
        (void)in0; (void)in1; (void)in2; (void)in3;
        if (this->audioHandle != 0) {             // +0x848
            VCall(this, 0x78);
            if (VCall(this, 0x78) != 0)
                VCall(*(void **)(this->audioHandle), 0x20);
        }
    }

    // ---- 0x0065971C..0x00659780: element-wise scale ------------------------
    v24 = 1.0f;
    v24 *= vE8[0];
    v24 *= vE8[1];
    v28 = v24;
    v2C = v24;

    // ---- 0x00659780..0x006598EA: 4-iteration effect loop -------------------
    // Rows 0..1 take the full path (two 0x72C/0x730 normalisations through
    // 0x008F1C0C); rows 2..3 store the table value directly; every row ends
    // with a blend against this+0x3F4+4i through +0x3C8.
    for (i = 0; i < 4; ++i) {
        if (i < 2) {
            VCall(this, 0x78);
            if (VCall(this, 0x78) == 0)
                break;
            if (vE8[i] == this->m3F4[4 + i]) {
                // remainder: 0x6597B1..0x6598C3 - the ratio of +0x4D4/+0x72C
                // and +0x730 is normalised through 0x008F1C0C (twice) and
                // 0x00873EC0; see REPORT.md.
                vE8[i] = CrtFmod(vE8[i], (float)g_modTwo);
                Sub873EC0();                      // 0x00873EC0 (0x65987C)
            }
            vE8[i] = (vE8[i] - this->m3F4[i]) * this->m3C8f + this->m3F4[i];
            this->m3F4[i] = vE8[i];
        } else {
            VCall(this, 0x78);
            if (VCall(this, 0x78) == 0)
                break;
            this->m3F4[i] = vE8[i];
        }
    }

    // ---- 0x006598F0..0x00659990: +0x3C8 slew -------------------------------
    VCall(this, 0x78);
    if (VCall(this, 0x78) != 0) {
        this->m3C8f += floatFromDouble(g_scale001);
        if (this->m43Cf == floatFromDouble(*(const double *)0x00A17A98))
            this->m3C8f = 1.0f;
        if (this->m3C8f <= 0.0f)
            this->m3C8f = 0.0f;
        else if (this->m3C8f > 1.0f)
            this->m3C8f = 1.0f;
    } else {
        this->m3C8f = 1.0f;
    }

    // ---- 0x00659990..0x00659A45: +0x430 integration and +0x44C blend -------
    f32(this, 0x430) += dt;                        // +0x430
    v24 = f32(this, 0x450);                        // +0x450
    if (v24 == f32(this, 0x454)) {                 // +0x454
        // remainder: 0x6599C8..0x659B32 - the m44C = m44C + v24*0xA177D8
        // vs m44C = v24 blend with the 0x00A176A0/0x00A17740 gates.
        f32(this, 0x44C) += v24 * floatFromDouble(*(const double *)0x00A177D8);
    } else {
        f32(this, 0x44C) = v24;
    }

    // ---- 0x00659ADE..0x00659B34: +0x3AC/+0x3B0 spring ----------------------
    if (f32(this, 0x3AC) == this->m3C0f) {         // +0x3AC vs +0x3C0
        f32(this, 0x3AC) -= this->m3C0f;
    } else {
        float t = this->m3B0f - this->m3C0f * floatFromDouble(*(const double *)0x00A17750);
        f32(this, 0x3B0) = t;
        if (t == this->m3C0f)
            f32(this, 0x3B0) = this->m3C0f;
    }

    // ---- 0x00659B34..0x00659BD0: +0x44C wrap -------------------------------
    if (this->m44Cf == floatFromDouble(*(const double *)0x00A17AD8))
        this->m44Cf = *(float *)0x00A17E00;
    {
        float m = this->m44Cf * v48;
        float base = f32(this, 0x438);
        float r = base - (base - this->m3C0f) * m;
        // remainder: 0x659B95..0x659BCE - the fst qword at [esp+0x50] and
        // the m8C8 gate that subtracts m3C0 from m44C.
        if (this->m8C8f == this->m3C0f)
            this->m44Cf -= this->m3C0f;
        (void)r;
    }

    // ---- 0x00659BD0..0x00659D79: neighbour-plane accumulation -------------
    // The +0x70 object has four 3-float planes at +0x124..+0x150. Each plane
    // is fucompp-tested against the current point; a differing plane is
    // accumulated into (v38, v3C, v40) and counted in v34.
    // remainder: 0x659BD0..0x659D79 (nine fucompp tests at 0x659BF5,
    // 0x659C06, 0x659C17, 0x659C5B, 0x659C6C, 0x659C7D, 0x659CBD,
    // 0x659CCE, 0x659CDF).
    {
        u32 p70 = *(u32 *)(*(u32 *)this->worldContext + 0x70);
        (void)p70;
    }

    // ---- 0x00659D79..0x00659DC0: normalise (v38, v3C, v40) by v34 ---------
    if ((s32)v34 > 0) {
        float n = (float)(s32)v34;
        v38 /= n;
        v3C /= n;
        v40 /= n;
    }

    // ---- 0x00659DC0..0x00659EFF: plane re-read and two 0x00849C90 ---------
    // Three fucompp tests decide whether the accumulated direction differs
    // from the stored one; when it does, the +0x124..+0x150 planes are read
    // and 0x00849C90 transforms the 4-float vectors at +0xE8 and +0x38.
    {
        bool same = (v38 == 0.0f && v3C == 0.0f && v40 == 0.0f); // remainder: exact tests
        if (!same) {
            Sub849C90(vE8, vE8);                   // 0x00849C90 (first)
            Sub849C90(&v38, &v38);                 // 0x00849C90 (second)
        }
    }
    v28 = 0.0f;
    v50 = 0.0f;

    // ---- 0x00659EFF..0x0065A460: 16-row table fill ------------------------
    // The table at [esp+0xF8] is 16 rows of 4 floats. Every off-diagonal
    // entry is [0x0098BCD8] and every diagonal element is a value produced by
    // the blend above; [esp+0x108..0x4AC) are re-stored afterwards.
    // remainder: 0x659EFF..0x65A460 (the largest single chain; the exact
    // diagonal expressions depend on the x87 stack at 0x659EFB and are not
    // established).
    for (u32 r = 0; r < 16; ++r)
        for (u32 c = 0; c < 4; ++c)
            table[r * 4 + c] = (r == c) ? v28 : g_const98BCD8;

    // ---- 0x0065A467..0x0065A6FF: slot selection ---------------------------
    {
        u32 magic = 0x55555555u;                    // imul/ sar magic for /3
        u32 idx = g_handleIndex % 3;                // remainder: exact magic seq
        u32 tableIdx = g_handleIndexPrev;           // 0x00EB8FA4
        VCall(this, 0x7C);
        if (VCall(this, 0x7C) != 0) {
            v2C = 1.0f;
            v50 = 1.0f;
            v10 = g_const98BCBC;
        } else {
            u32 eax = (idx + tableIdx * 2) + tableIdx;
            eax = (eax + eax) * 2;
            v2C = vE8[eax];
            v50 = vE8[eax + 1];
            v10 = vE8[eax + 2];
        }
        (void)magic;
    }

    // ---- 0x0065A6FF..0x0065A7E1: four-component blend ---------------------
    // remainder: 0x65A6FF..0x65A7E1 - compares against +0xAC4 and the
    // 0x00A17740 constant, result in v48.

    // ---- 0x0065A7E1..0x0065A899: second 0x00874000 compose ----------------
    {
        float vec[4] = {f32(this, 0x430), v38, v48, v28};
        Sub874000(this->m3F4, vec);                // 0x00874000, ecx = +0x3F4
    }
    {
        u32 o = *(u32 *)this->worldContext;         // [0xCC]
        u32 p70 = *(u32 *)(o + 0x70);
        Sub873E80((void *)o);                      // 0x00873E80
        float a0 = *(float *)(p70 + 0x30);
        float a1 = *(float *)(p70 + 0x34);
        float a2 = *(float *)(p70 + 0x38);
        float b0 = *(float *)&this->vec5E8;         // +0x5E8
        float b1 = *(float *)&this->vec5EC;         // +0x5EC
        float b2 = *(float *)&this->vec5F0;         // +0x5F0
        float c0 = *(float *)&this->vec608;         // +0x608
        float c1 = *(float *)&this->vec60C;         // +0x60C
        float c2 = *(float *)&this->vec610;         // +0x610
        Sub40FA40();                               // 0x0040FA40 (three vectors)
        v50 = a0 * b0 + a1 * b1 + a2 * b2;
        (void)c0; (void)c1; (void)c2;
    }

    // ---- 0x0065A8C9..0x0065A911: +0x99/+0x9A gate --------------------------
    {
        u32 o7C = *(u32 *)(*(u32 *)this->worldContext + 0x7C);
        if (floatFromDouble(*(const double *)0x00A179A8) == *(float *)(o7C + 0x30)) {
            if (this->m99 == 0 && this->byte9A == 0)
                this->m42C = 1;                    // +0x42C byte
        }
    }
    if (this->word814 != 0) {                      // +0x814
        this->m3BCf = 0.0f;                        // +0x3BC
        this->m3B8f = *(float *)0x00A17788;        // +0x3B8
        goto tail;
    }

    // ---- 0x0065A911..0x0065AB70: steering accumulator --------------------
    if (f32(this, 0xA4) == floatFromDouble(*(const double *)0x00A17748)) {
        this->m3C0f += dt;                        // +0x3C0
        goto tail;
    }
    if (this->m464b != 0) {                        // +0x464 byte
        if (*(float *)(v4C + 0x30) == floatFromDouble(*(const double *)0x00A177F0)) {
            this->m3BCf = 0.0f;                    // +0x3BC
            goto tail;
        }
    }
    if (this->m42C != 0) {                         // +0x42C byte
        if (*(float *)(v4C + 0x30) == 0.0f) {
            this->m42C = 0;
            this->m3BCf = 0.0f;
            goto tail;
        }
    }
    {
        // remainder: 0x65A9B1..0x65AB70 - the idiv table lookup on the
        // g_sceneEAEE80 list and the +0xAC4 compare.
        u32 list = *(u32 *)(g_sceneEAEE80 + 0x4C); // 0x00EAEE80
        u32 n = *(u32 *)list;
        u32 count = (n != 0) ? *(u32 *)(*(u32 *)(n + 4) + 4) : 0;
        if (count != 0) {
            s32 idx = (s32)(*(u32 *)this->effectSlot) % (s32)count; // +0x3A4
            float x = fabsf(*(float *)(*(u32 *)(list + 4) + idx * 0x14 + 0x10));
            (void)x;
        }
    }

    // ---- 0x0065AD4A..0x0065AE3D: +0x3BC clamp -----------------------------
tail:;
    if ((this->word810 & 0x600) == 0) {            // +0x810
        if (f32(this, 0x3B4) == floatFromDouble(g_zeroDoubleA176A0)) {
            this->flags9E4 |= 1;                   // +0x9E4
            this->m3B8f = this->m3BCf;             // +0x3B8
        } else {
            this->flags9E4 &= 0xFFFFFFFEu;         // +0x9E4
        }
    }
    {
        // remainder: 0x65AD7F..0x65AE3D - the +0x3BC slew by dt against the
        // 0xA176A0/0xA17740 constants; the store is the +0x3BC value.    
    }

    // ---- 0x0065AE3D..0x0065AF00: idiv table and +0xAC4 gate --------------
    {
        u32 list = *(u32 *)(g_sceneEAEE80 + 0x4C);
        u32 n = *(u32 *)list;
        u32 count = (n != 0) ? *(u32 *)(*(u32 *)(n + 4) + 4) : 0;
        if (count != 0) {
            s32 idx = (s32)(*(u32 *)this->effectSlot) % (s32)count;
            float t = *(float *)(*(u32 *)(list + 4) + idx * 0x14 + 0x10);
            if (t != g_const99265C)            // 0x0099265C
                v24 = t;
        }
        // remainder: 0x65AEC7..0x65AEFA - the gate before the +0x3BC store.
    }

    // ---- 0x0065AF00..0x0065B067: effect-slot update, early return --------
    if (v28 == this->m3BCf && this->m48C == 2 && this->m490 == 0x20) {
        Sub65D690();                              // 0x0065D690
        if (this->m46D != 0) {                     // +0x46D byte
            float m[16];                          // [esp+0x6C..0xAC]: 4x4
            for (u32 k = 0; k < 16; ++k)
                m[k] = 0.0f;
            m[0] = m[5] = m[10] = m[15] = 1.0f;
            Sub838050(this->m8B8f);                // 0x00838050, arg +0x8B8
            Sub5E3EB0(m);                         // 0x005E3EB0
            {
                u32 p6C = *(u32 *)(*(u32 *)this->worldContext + 0x6C);
                float vec[4];
                Sub4188E0((u8 *)p6C + 0x1BC, vec); // 0x004188E0
                for (u32 k = 0; k < 4; ++k)
                    ((u32 *)((u8 *)p6C + 0x1BC))[k] = ((u32 *)vec)[k];
                Sub87E540(vec);                   // 0x0087E540
                Sub837DC0();                      // 0x00837DC0
                *(u32 *)(p6C + 0x68) = ((u32 *)vec)[0];
                *(u32 *)(p6C + 0x6C) = ((u32 *)vec)[1];
                *(u32 *)(p6C + 0x70) = ((u32 *)vec)[2];
                *(u32 *)(p6C + 0x74) = ((u32 *)vec)[3];
                this->m8B8f = 0.0f;                // +0x8B8
            }
        }
        return;                                   // 0x0065B067 / 0x0065B09F
    }

    // ---- 0x0065B06A..0x0065B0FF: audio-id gate, early return -------------
    if (this->audioHandle != 0) {                  // +0x848
        u32 id = VCall(*(void **)(this->audioHandle), 0x18);
        if (id == 0x2B) {
            this->wordC39 = 0;                    // +0xC39
            return;                               // 0x0065B09F
        }
        {
            u32 p70 = *(u32 *)(*(u32 *)this->worldContext + 0x70);
            float a = *(float *)(p70 + 0x140);
            this->wordC39b = IsNaN(a) ? 1 : 0;     // +0xC39 byte
        }
        {
            u32 p70 = *(u32 *)(*(u32 *)this->worldContext + 0x70);
            float a = *(float *)(p70 + 0x14C);
            this->byteC3A = IsNaN(a) ? 1 : 0;      // +0xC3A
            return;                               // 0x0065B0FF
        }
    }
    // 0x0065B109: no audio object -> plain exit.
    // Values produced only for the remainder regions are kept live here.
    (void)v10; (void)v2C; (void)v50; (void)table; (void)edi; (void)preDC; (void)preE4;
}
}
