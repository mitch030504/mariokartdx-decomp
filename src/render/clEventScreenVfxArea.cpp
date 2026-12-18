// ---------------------------------------------------------------------------
// clEventScreenVfxArea.cpp - ctor, init, deleting dtor and execute.
// ---------------------------------------------------------------------------
#include "mkdx/render/clEventScreenVfxArea.h"
namespace xelib {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
void *g_raceScratch;                          // 0x00EAEE68
void *g_managerEAEE80;                        // 0x00EAEE80
// Imports / helpers used by the four bodies.
void (*g_import9434C4)(void *, u32, void *);   // 0x009434C4 (COM-like init)
void clEventBaseCtor(void *object);            // 0x0069A940 (base ctor)
void clEventBaseDtor(void *object);            // 0x0069ACD0 (base dtor)
void ScreenEffectAdd(void *effect, u32 handle); // 0x00691160
int QueryState749280();                       // 0x00749280
void ScreenEffectRemove(void *element);        // 0x00690B40
extern const f32 kConstantA17770;             // 0x00A17770
extern const f32 kConstant992304;             // 0x00992304
// 0x00696570 - constructor: initialises the +0x28 subobject, three floats and
// the mask bitset (bits for indices 0,1,2,6,3,...).
// @lift 00696570
// @this esi   (esi = ecx at entry)
// @class clEventScreenVfxArea
// @branches 0
// @indirect 1   (import through [0x9434C4])
// @delegated 0x480,0x484 (mask bitset words and divisor)
// @extra 0x28 (subobject addressed through lea) and 0x4A0 (handle block addressed through lea)
clEventScreenVfxArea::clEventScreenVfxArea()
{
    g_import9434C4(&subobject28, 8, reinterpret_cast<void *>(0x009D8FC0)); // [0x9434C4]
    field48 = kConstantA17770;               // +0x48
    field50 = kConstantA17770;               // +0x50
    field4C = kConstant992304;               // +0x4C
    field54 = &handle4A0;                    // +0x54 = this + 0x4A0
    field58 = 0x10;                          // +0x58
    field3CC = 1;                            // +0x3CC
    // Enable the mask bits the area needs (indices read from the lift).
    SetMaskBit(0);
    SetMaskBit(1);
    SetMaskBit(2);
    SetMaskBit(6);
    SetMaskBit(3);
    SetMaskBit(0xB);
    SetMaskBit(0xC);
}
// Inlined in 0x00696570 and 0x00696710: set one bit of the mask.
void clEventScreenVfxArea::SetMaskBit(u32 index)
{
    u32 word = index / maskBitsPerWord;      // +0x484
    u32 bit = index % maskBitsPerWord;
    maskWords[word] |= 1u << bit;            // +0x480
}
// 0x006966A0 - second-stage initialiser: base ctor, own vtable, clear the
// +0x4A0..+0x4AC handles and the +0x4B0 flag.
// @lift 006966A0
// @this esi
// @class clEventScreenVfxArea
// @branches 0
// @indirect 0
clEventScreenVfxArea *clEventScreenVfxArea::Init()
{
    clEventBaseCtor(this);                  // 0x0069A940
    handle4A0 = 0;                          // +0x4A0
    field4A4 = 0;                          // +0x4A4
    field4A8 = 0;                          // +0x4A8
    field4AC = 0;                          // +0x4AC
    flag4B0 = 0;                           // +0x4B0
    return this;
}
// 0x006966D0 - MSVC scalar deleting destructor (slot 0).
// @lift 006966D0
// @this esi   (esi = ecx at entry)
// @class clEventScreenVfxArea
// @branches 1
// @indirect 1
void *clEventScreenVfxArea::Release(bool deleteThis)
{
    clEventBaseDtor(this);                 // 0x0069ACD0
    if (deleteThis & 1) {
        g_liveBlockCount -= 1;
        g_free(this);                      // [0x00943480]
    }
    return this;
}
// 0x00696710 - per-frame execute: when a screen effect is registered, hook
// the area handle into it, optionally push an element into the effect, then
// clear mask bit 0xC. Original ABI: one stack argument (`ret 4`).
// @lift 00696710
// @this esi   (esi = ecx at entry)
// @class clEventScreenVfxArea
// @branches 8
// @indirect 0
// @delegated 0x480,0x484 (mask bitset)
// @delegatedGlobals 0xEAEE68,0xEAEE80
void clEventScreenVfxArea::Execute(s32 arg)
{
    void *scratch = g_raceScratch;          // 0x00EAEE68
    if (scratch == nullptr)
        return;
    void *app = *reinterpret_cast<void **>(scratch);
    u32 handle = handle4A0;                 // +0x4A0
    void *effect = *reinterpret_cast<void **>(
        static_cast<u8 *>(app) + 0xC28);    // screen effect
    if (flag4B0 == 0) {                     // +0x4B0
        ScreenEffectAdd(effect, handle);    // 0x00691160
        flag4B0 = 1;
    }
    void *manager = g_managerEAEE80;        // 0x00EAEE80
    if (manager != nullptr && field4A8 != 0) { // +0x4A8
        void *owner = *reinterpret_cast<void **>(
            static_cast<u8 *>(manager) + 0x38);
        int state;
        if (owner == nullptr) {
            state = -1;
        } else {
            state = *reinterpret_cast<int *>(static_cast<u8 *>(owner) + 0xC);
        }
        bool useElement = true;
        if (state != 6) {
            int queried = QueryState749280(); // 0x00749280
            useElement = (queried == 0xA);
        }
        if (useElement) {
            void *element = *reinterpret_cast<void **>(
                static_cast<u8 *>(effect) + 0x7C);
            ScreenEffectRemove(static_cast<u8 *>(element) + handle * 4); // 0x00690B40
            field4A8 = 0;
        }
    }
    // Clear mask bit 0xC.
    u32 word = 0xC / maskBitsPerWord;
    u32 bit = 0xC % maskBitsPerWord;
    maskWords[word] &= ~(1u << bit);
    (void)arg;                             // argument not read by the lift
}
}
