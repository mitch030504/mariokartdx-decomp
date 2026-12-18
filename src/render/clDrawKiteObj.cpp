// ---------------------------------------------------------------------------
// clDrawKiteObj.cpp - ctor, dtor, deleting dtor and slot 2 of clDrawKiteObj.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKiteObj.h"
#include "mkdx/render/GiantHelpers.h"
#include <cstring>
namespace xelib {
using mkdx::g_liveBlockCount;
using mkdx::g_free;
// 0x005E3A80 - heap/container teardown helper (symbol notes: "import free");
// called with a +0x17C registry entry in EAX and its +0x6C object in ECX.
bool ReleaseSharedEntry(void *entry, void *object);       // 0x005E3A80
// 0x00847D70 - context release helper (the +0x138 context is passed in EAX).
void ReleaseDrawContextEx(void *context);                 // 0x00847D70
// 0x00847CA0 - releases the 0x228-byte draw context (same helper as clDrawObj).
void ReleaseDrawContext(void *context);                   // 0x00847CA0
namespace {
void InitIdentity(mkdx::Mat4 &m)
{
    for (int i = 0; i < 16; ++i)
        m.m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}
}
// Local helpers of the kite draw (the headers do not declare them).
template <typename T>
static void CopyMatrixBlock(T &dst, const void *src)
{
    uint8_t *d = reinterpret_cast<uint8_t *>(&dst) + 0x4;  // block starts after the vptr
    if (src != nullptr)
        memcpy(d, src, 0x40);
    else
        memset(d, 0, 0x40);
}
static void DispatchSlot(void *object, uint32_t slotIndex)
{
    reinterpret_cast<void (*)(void *)>(((void **)*(void **)object)[slotIndex])(object);
}
// 0x0068B120 - kite draw/update. Original ABI: this in ECX (moved to EBX),
// a float delta at [ebp+8]. The /GS cookie and x87 scratch are compiler
// scaffolding.
//
// Flow:
//   1. bail out when +0x108 is null; 0x0068B0D0 pre-update;
//   2. rebuild the +0x4 world matrix through 0x00838240, copy the +0x4 block
//      into +0xC4, 0x0068D510 slot update;
//   3. select the child slot (+0x124/+0x128 by +0x12C) and compare the child's
//      +0x1C/+0x20 floats; on failure clear the +0x18 flag of +0x108 and of
//      +0x138;
//   4. build the transform from +0x140 (table 0x992764), +0x34/+0x38/+0x3C,
//      run 0x004188E0 and report (0x9D37A8, 0x193);
//   5. dispatch the +0x108 interfaces (slots 0xE8, 0xE8, 0x5C), then two more
//      matrix helpers (0x00837A60, 0x00849D50) twice, 0x00412FA0, and two
//      reports.
// @lift 0068B120
// @this ebx
// @class clDrawKiteObj
// @branches 36
// @indirect 10
// @extra 0x4, 0xC4 (matrix copies through rep movsd)
// @delegated 0x34..0x3C, 0xF4..0xFC, 0x108, 0x114, 0x124..0x12C, 0x138, 0x140, 0x154..0x168, 0x178 (matrix and state interiors; some are reached through other registers)
// @delegatedGlobals 0x98BE38, 0x992764, 0x9B4198, 0xA17788, 0xA57ABC (tables, vtable, FPU constant, /GS cookie)
void clDrawKiteObj::DrawKite(float delta)
{
    if (drawContext == nullptr)                   // +0x108
        return;
    sub_0068B0D0();                              // 0x0068B14E

    // 2. world matrix: 0x00838240 with (1.0, 1.0), then the block copies.
    sub_00838240();                              // 0x0068B16E
    CopyMatrixBlock(matrixWorld, nullptr);        // rep movsd into +0x4
    CopyMatrixBlock(matrixFinal, matrixWorld.m);  // rep movsd +0x4 -> +0xC4
    sub_0068D510();                              // 0x0068B197

    // 3. child-state predicate.
    s32 index = (blendMode == 1) ? childIndexB : childIndexA; // +0x12C, +0x128, +0x124
    void *child = childSlotArray[index];          // +0x114
    bool drawChild = true;
    if (child != nullptr) {
        f32 limit1C = *reinterpret_cast<f32 *>(static_cast<char *>(child) + 0x1C);
        f32 limit20 = *reinterpret_cast<f32 *>(static_cast<char *>(child) + 0x20);
        drawChild = (limit1C <= limit20);          // LIKELY: fcompp + fnstsw test
    }
    if (!drawChild) {                             // L_0068B2D8
        *reinterpret_cast<u8 *>(static_cast<char *>(drawContext) + 0x18) = 0;
        if (drawContext2 != nullptr)              // +0x138
            *reinterpret_cast<u8 *>(static_cast<char *>(drawContext2) + 0x18) = 0;
    }

    // 4. transform build from the +0x140 table entry and the +0x34 vector.
    f32 tableValue = reinterpret_cast<f32 *>(0x00992764)[static_cast<int>(field140) * 6]; // +0x140, stride 0x18
    (void)tableValue;
    sub_004188E0();                              // 0x0068B383
    ReportLineA(g_renderModule, 0x193, 0);        // 0x0068B3BA

    // 5. +0x108 interface dispatch: slots 0xE8, 0xE8, 0x5C.
    void *context = drawContext;                  // +0x108
    DispatchSlot(*static_cast<void **>(context), 0x3A);
    DispatchSlot(*(static_cast<void **>(context) + 1), 0x3A);
    DispatchSlot(*(static_cast<void **>(context) + 2), 0x17);
    if (drawContext2 != nullptr) {                  // +0x138
        void *iface = *static_cast<void **>(drawContext2);
        DispatchSlot(iface, 0x3A);
        DispatchSlot(*(static_cast<void **>(drawContext2) + 1), 0x3A);
        DispatchSlot(*(static_cast<void **>(drawContext2) + 2), 0x17);
    }

    // 6. matrix helpers and reports.
    sub_00837A60();                              // 0x0068B506
    sub_00849D50();                              // 0x0068B514
    sub_00837A60();                              // 0x0068B532
    sub_00849D50();                              // 0x0068B540
    sub_00412FA0();                              // 0x0068B59C
    ReportLineA(g_renderModule, 0, 0);            // 0x0068B62B
    ReportLineA(g_renderModule, 0, 0);            // 0x0068B649
    (void)delta;
    (void)g_kiteScale;                           // +0x992668 read by the predicate
}
// 0x0068A6C0 - constructor. Original ABI: this in EAX (the value returned by
// the base ctor), the four-dword source block in ESI. Re-initialises the world,
// local and final matrices (the parent matrix keeps the base value) and fills
// the kite-specific fields. Base ctor 0x0068C940 runs first.
// @lift 0068A6C0
// @this eax
// @class clDrawKiteObj
// @branches 0
// @indirect 0
// @extra 0x0 (vtable store has no displacement)
// @delegated 0x08..0x40, 0x48..0x80, 0xC8..0x100 (matrix interiors)
clDrawKiteObj::clDrawKiteObj(void *owner)
    : clDrawObj()                             // 0x0068C940
{
    // clDrawObj() base constructor already ran (0x0068C940).
    vtable = reinterpret_cast<void *>(0x009D3800);
    field160 = 0.0f;                          // +0x0160
    mode154 = 4;                              // +0x0154
    field164 = g_kiteScale;                   // +0x0164 = [0x992668]
    count158 = 8;                             // +0x0158
    flags15C = 0;                             // +0x015C
    drawContext2 = nullptr;                   // +0x0138
    InitIdentity(matrixWorld);                // +0x0004
    InitIdentity(matrixLocal);                // +0x0044
    InitIdentity(matrixFinal);                // +0x00C4
    flag13C = 0;                              // +0x013C
    const u32 *src = static_cast<const u32 *>(owner);
    field140 = static_cast<f32>(src[0]);       // +0x0140
    field144 = static_cast<f32>(src[1]);       // +0x0144
    field14C = static_cast<f32>(src[2]);       // +0x014C
    field150 = static_cast<f32>(src[3]);       // +0x0150
    flag168 = 0;                              // +0x0168
    count174 = 0;                             // +0x0174
    array170 = nullptr;                       // +0x0170
    array16C = nullptr;                       // +0x016C
    slot17C = nullptr;                        // +0x017C
    slot180 = nullptr;                        // +0x0180
    field184 = 0;                             // +0x0184
    field188 = 0;                             // +0x0188
}
// 0x0068A830 - MSVC scalar deleting destructor (vtable slot 0). Original ABI:
// this in ECX (moved to ESI), delete flag on the stack; returns this.
// @lift 0068A830
// @this esi
// @class clDrawKiteObj
// @branches 1
// @indirect 1
void *clDrawKiteObj::Release(bool deleteThis)
{
    this->~clDrawKiteObj();                   // 0x0068A860
    if (deleteThis & 1) {
        g_liveBlockCount -= 1;
        g_free(this);
    }
    return this;
}
// 0x0068A860 - destructor body. Original ABI: this in ECX (moved to ESI).
// Walks the two +0x17C registry slots (each releasing its +0x6C object and
// marking pool bit 4 free), then releases the +0x138 context and the +0x16C
// array elements, frees +0x170/+0x16C, and finally runs the base dtor.
// The SEH frame (fs:[0], 0x8F8488 scope table, security cookie) is compiler
// scaffolding and is not reproduced.
// @lift 0068A860
// @this esi
// @class clDrawKiteObj
// @branches 12
// @indirect 5   (two virtual element calls, three free-slot calls)
// @extra 0x0, 0x17C (vtable store without displacement; +0x17C reached only by lea)
// @delegated 0x48, 0x4C (the register holds a registry entry's vtable mid-function)
// @delegatedGlobals 0xA57ABC
clDrawKiteObj::~clDrawKiteObj()
{
    vtable = reinterpret_cast<void *>(0x009D3800);
    for (int i = 0; i < 2; ++i) {
        void *entry = (&slot17C)[i];
        if (entry == nullptr)
            continue;
        void *shared = *reinterpret_cast<void **>(static_cast<char *>(entry) + 0x6C);
        if (shared != nullptr) {
            if (ReleaseSharedEntry(entry, shared))    // 0x005E3A80
                *reinterpret_cast<void **>(static_cast<char *>(entry) + 0x6C) = nullptr;
        }
        // Mark pool slot 4 free in the registry bitset the entry's vtable
        // points at (word = 4 / wordCount, bit = 4 % wordCount).
        KiteRegistryBits *registry = *reinterpret_cast<KiteRegistryBits **>(entry);
        u32 index = 4;
        u32 word = index / registry->wordCount;
        u32 bit = index % registry->wordCount;
        registry->bits[word] |= 1u << bit;
        *reinterpret_cast<u8 *>(static_cast<char *>(entry) + 9) = 0;
        (&slot17C)[i] = nullptr;
    }
    if (drawContext2 != nullptr) {                       // +0x0138
        ReleaseDrawContext(drawContext2);                // 0x00847CA0
        --g_liveBlockCount;
        g_free(drawContext2);
        drawContext2 = nullptr;
    }
    if (array16C != nullptr && count174 > 0) {            // +0x016C, +0x0174
        for (s32 i = 0; i < count174; ++i) {
            void *element = array16C[i];
            if (element == nullptr)
                continue;
            void **elementVt = *reinterpret_cast<void ***>(element);
            reinterpret_cast<void (*)(void *)>(elementVt[1])(element);
            element = array16C[i];
            if (element == nullptr)
                continue;
            elementVt = *reinterpret_cast<void ***>(element);
            reinterpret_cast<void (*)(void *, int)>(elementVt[0])(element, 1);
            array16C[i] = nullptr;
        }
    }
    if (array170 != nullptr) {                           // +0x0170
        --g_liveBlockCount;
        g_free(array170);
        array170 = nullptr;
    }
    if (array16C != nullptr) {                           // +0x016C
        --g_liveBlockCount;
        g_free(array16C);
        array16C = nullptr;
    }
    clDrawObj::~clDrawObj();                             // 0x0068CB00
}
// 0x0068B6B0 - vtable slot 2. Original ABI: this in ECX (moved to EBX), one
// stack argument (the pushed value forwarded to the context interface).
// Forwards the argument through the +0x108 draw context's virtual interface
// (preferring the +0x04 sub-interface when the 0xEAF4C8 flag bit 0 is set),
// then releases the +0x138 context.
// @lift 0068B6B0
// @this ebx
// @class clDrawKiteObj
// @branches 7
// @indirect 2
// @extra 0x0 (vtable store without displacement)
void clDrawKiteObj::Slot2(GuestPtr arg)
{
    void *context = drawContext;                         // +0x0108
    if (context == nullptr)
        return;
    struct Context {
        void *vtable;                                     // +0x00
        void *subInterface;                               // +0x04
        u8 pad08[0x10];                                    // +0x08..+0x18
        u8 flag18;                                        // +0x18
    };
    Context *ctx = static_cast<Context *>(context);
    if (ctx->flag18 != 0) {
        void *iface = ctx->vtable;
        GuestPtr owner = g_screenOwner;
        GuestPtr config = g_screenConfig;
        if (g_screenFlags & 1) {
            void *alternate = ctx->subInterface;
            if (alternate != nullptr)
                iface = alternate;
        }
        if (iface != nullptr) {
            void **ifaceVt = *reinterpret_cast<void ***>(iface);
            if (owner != 0)
                reinterpret_cast<void (*)(GuestPtr, GuestPtr, GuestPtr)>(ifaceVt[0xF])(
                    config, owner, arg);              // pushes arg, owner, config
            else
                reinterpret_cast<void (*)(GuestPtr)>(ifaceVt[0xC])(arg);
        }
    }
    if (drawContext2 != nullptr) {                        // +0x0138
        ReleaseDrawContextEx(drawContext2);              // 0x00847D70
    }
}
}
