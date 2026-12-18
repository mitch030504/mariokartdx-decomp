// ---------------------------------------------------------------------------
// clDrawKiteObj_cont2.cpp - 0x0068B120, the per-frame kite draw update.
//
// Structure-first reconstruction of a 473-line FPU/indirect body. The lift's
// three sections are kept:
//   A. transform the +0x04 block by the +0x44 block and dispatch the result
//      through the +0x108 context;
//   B. choose one of the +0x124/+0x128 child ids depending on +0x12C and
//      fill the +0x154..+0x168 state;
//   C. build the world matrix from +0x34/+0x38/+0x3C and the +0x140 table
//      index, dispatch context slots, then walk two 0x178/0x17C registries.
// The x87 predicate of every "compare with +0x1C/+0x20/+0x24" block is
// INFERRED (fcompp + fnstsw + test ah,1).
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKiteObj.h"
#include "mkdx/render/clDrawKartObj.h"
#include "mkdx/render/scene_graph_lines.h"
namespace xelib {
using mkdx::g_free;
void KiteUpdate0D0(void *object);                              // 0x0068B0D0
void CarEffectMatrixBuild(f32 *out, const f32 *a, const f32 *b, f32 u, f32 v); // 0x00838240
void CarActEffectSlotStep(void *object);                       // 0x0068D510
void Mat4Mul(f32 *out, const f32 *a, const f32 *b);            // 0x004188E0
void MatrixNanCheckMessageBox(const f32 *matrix, s32 line, const char *module); // 0x008386E0
void FpuLeaf(f32 *out, const f32 *value);                      // 0x00837A60
void SingleCall00837BC0(f32 *out, const f32 *value);           // 0x00849D50
void MatrixTransformVec(f32 *out, const f32 *matrix);          // 0x00412FA0
// Local view of the kite fields this body touches.
struct KiteUpdateView {
    u8 pad000[4];                             // +0x00
    f32 block04[16];                         // +0x04 (matrix)
    u8 pad044[0x00];                         // +0x44
    f32 block44[16];                         // +0x44 (matrix)
    u8 pad084[0x40];                         // +0x84
    f32 blockC4[16];                         // +0xC4
    u8 pad104[4];                            // +0x104
    void *context108;                        // +0x108
    u8 pad10C[8];                            // +0x10C
    void *array114;                          // +0x114
    u8 pad118[0x0C];                         // +0x118
    s32 field124;                            // +0x124
    s32 field128;                            // +0x128
    s32 field12C;                            // +0x12C
    void *field138;                          // +0x138
    u32 field140;                            // +0x140
    u8 pad144[0x10];                         // +0x144
    s32 field154;                            // +0x154
    s32 field158;                            // +0x158
    s32 field15C;                            // +0x15C
    s32 field160;                            // +0x160
    s32 field164;                            // +0x164
    u8 field168;                             // +0x168
    u8 pad169[0x0F];                         // +0x169
    f32 field178;                            // +0x178
    f32 field17C;                            // +0x17C
};
// 0x00992764: a 3-float table indexed by +0x140.
static const f32 *const kKiteParameterTable = reinterpret_cast<const f32 *>(0x00992764);
static const f32 kSegmentEpsilon = *reinterpret_cast<const f32 *>(0x00A17788);
static const f32 kZeroTolerance = *reinterpret_cast<const f32 *>(0x0098BE38);
// ---------------------------------------------------------------------------
// 0x0068B120 - per-frame kite update ([ebp+8] is the delta float).
// @lift 0068B120
// @this stack
// @branches 36
// @indirect 10
// @delegatedGlobals 0x992764 0x98BE38 0xA17788 0x9B4198 0x9D37A8 0xA57ABC
// ---------------------------------------------------------------------------
void UpdateKiteDraw(clDrawKiteObj *self, f32 delta)
{
    KiteUpdateView *view = reinterpret_cast<KiteUpdateView *>(self); // ebx
    if (view->context108 == nullptr)            // cmp dword ptr [ebx+0x108],0
        return;

    // --- A. transform + dispatch -------------------------------------------
    KiteUpdate0D0(self);                       // 0x0068B0D0
    f32 matrix[16];
    CarEffectMatrixBuild(matrix, view->block04, view->block44, 1.0f, 1.0f); // 0x00838240
    for (s32 i = 0; i < 16; ++i)               // rep movsd
        view->block04[i] = matrix[i];
    for (s32 i = 0; i < 16; ++i)               // rep movsd to +0xC4
        view->blockC4[i] = view->block04[i];
    CarActEffectSlotStep(self);               // 0x0068D510

    // --- B. child-id selection ---------------------------------------------
    s32 kind = view->field12C;                 // [ebx+0x12C]
    s32 id = (kind == 1) ? view->field128 : view->field124;
    if (id == 1) {
        s32 child = (kind != 0) ? view->field128 : view->field124;
        bool matches;
        if (kind == 0) {
            render::LinePoint *point = static_cast<render::LinePoint *>(
                static_cast<void **>(view->array114)[view->field124]);
            matches = point->x == point->y;     // +0x1C vs +0x20 (INFERRED)
        } else {
            render::LinePoint *point = static_cast<render::LinePoint *>(
                static_cast<void **>(view->array114)[view->field128]);
            matches = point->x == point->y;     // +0x1C vs +0x20 (INFERRED)
        }
        (void)child;
        if (matches) {
            // Fill the state block and mark +0x168.
            view->field154 = 0;                 // [ebx+0x154]
            view->field158 = 0;                 // [ebx+0x158]
            view->field15C = 1;                 // [ebx+0x15C] (word 1)
            view->field160 = static_cast<s32>(g_kartScale); // [0x992668]
            view->field164 = static_cast<s32>(kSegmentEpsilon);
            view->field168 = 1;                 // [ebx+0x168]
        }
    } else if (id == 2) {
        s32 child = (kind == 1) ? view->field128 : view->field124;
        (void)child;
        render::LinePoint *point = static_cast<render::LinePoint *>(
            static_cast<void **>(view->array114)[child]);
        if (point->x == point->y) {              // INFERRED
            *reinterpret_cast<u8 *>(static_cast<u8 *>(view->context108) + 0x18) = 0; // [eax+0x18]
            if (view->field138 != nullptr)
                static_cast<u8 *>(view->field138)[0x18] = 0;
        }
    }

    // --- C. world matrix + registry walk -----------------------------------
    u32 tableIndex = view->field140;            // [ebx+0x140]
    f32 tableValue = kKiteParameterTable[tableIndex * 3]; // [ecx*8 + 0x992764]
    f32 matrix2[16];
    matrix2[0] = tableValue;                    // [esp+0xC]
    matrix2[4] = *reinterpret_cast<f32 *>(reinterpret_cast<u8 *>(view) + 0x34); // +0x34
    matrix2[8] = *reinterpret_cast<f32 *>(reinterpret_cast<u8 *>(view) + 0x38); // +0x38
    matrix2[12] = *reinterpret_cast<f32 *>(reinterpret_cast<u8 *>(view) + 0x3C); // +0x3C
    Mat4Mul(matrix2, matrix2, view->block04);   // 0x004188E0
    MatrixNanCheckMessageBox(matrix2, 0x193,
        reinterpret_cast<const char *>(0x009D37A8)); // 0x008386E0

    // Dispatch to the +0x108 context (slots 0xE8, 0x5C).
    void *context = view->context108;
    void *first = *reinterpret_cast<void **>(context);
    if (first != nullptr) {
        void **slots = *reinterpret_cast<void ***>(first);
        reinterpret_cast<void (*)(void *, f32 *)>(slots[0xE8 / 4])(first, matrix2);
    }
    if (*reinterpret_cast<void **>(static_cast<u8 *>(context) + 4) != nullptr) {
        void *second = *reinterpret_cast<void **>(static_cast<u8 *>(context) + 4);
        void **slots = *reinterpret_cast<void ***>(second);
        reinterpret_cast<void (*)(void *, f32 *)>(slots[0xE8 / 4])(second, matrix2);
    }
    if (*reinterpret_cast<void **>(static_cast<u8 *>(context) + 8) != nullptr) {
        void *third = *reinterpret_cast<void **>(static_cast<u8 *>(context) + 8);
        void **slots = *reinterpret_cast<void ***>(third);
        reinterpret_cast<void (*)(void *, f32 *)>(slots[0x5C / 4])(third, matrix2);
    }

    // Copy the transformed matrix into the +0x108 children, then walk the
    // two registry slots at +0x178/+0x17C (two entries).
    void *child = view->context108;
    if (*reinterpret_cast<void **>(child) != nullptr) {
        void *target = *reinterpret_cast<void **>(child);
        void **slots = *reinterpret_cast<void ***>(target);
        reinterpret_cast<void (*)(void *, f32 *)>(slots[0x10 / 4])(target, matrix2);
    }
    if (*reinterpret_cast<void **>(static_cast<u8 *>(child) + 8) != nullptr) {
        void *target = *reinterpret_cast<void **>(static_cast<u8 *>(child) + 8);
        void **slots = *reinterpret_cast<void ***>(target);
        reinterpret_cast<void (*)(void *, f32)>(slots[0x28 / 4])(target, delta);
    }
    if (*reinterpret_cast<void **>(static_cast<u8 *>(child) + 4) != nullptr) {
        void *target = *reinterpret_cast<void **>(static_cast<u8 *>(child) + 4);
        void **slots = *reinterpret_cast<void ***>(target);
        reinterpret_cast<void (*)(void *, f32)>(slots[0x28 / 4])(target, delta);
    }

    // Two FpuLeaf/SingleCall pairs feeding a vector transform.
    f32 vectorA[4] = {0.0f, kZeroTolerance, kSegmentEpsilon, 0.0f};
    FpuLeaf(vectorA, vectorA);                 // 0x00837A60
    f32 resultA[3];
    SingleCall00837BC0(resultA, vectorA);      // 0x00849D50
    FpuLeaf(vectorA, view->block04);           // 0x00837A60
    f32 resultB[3];
    SingleCall00837BC0(resultB, vectorA);      // 0x00849D50
    f32 packed[3];
    packed[0] = resultA[0] + resultB[0];
    packed[1] = resultA[1] + resultB[1];
    packed[2] = resultA[2] + resultB[2];
    MatrixTransformVec(packed, matrix2);       // 0x00412FA0

    // Registry walk: two 4-byte slots from +0x17C, each notifying the
    // +0x108 context's +0x6C slot.
    void **registrySlot = reinterpret_cast<void **>(
        reinterpret_cast<u8 *>(view) + 0x17C); // [ebx+0x17C]
    for (s32 i = 2; i != 0; --i, ++registrySlot) { // mov [esp+0xC],2 / dec
        if (*registrySlot == nullptr)            // cmp dword ptr [ecx],0
            continue;
        void *target = *reinterpret_cast<void **>(view->context108);
        void *entry = *reinterpret_cast<void **>(reinterpret_cast<u8 *>(registrySlot) + 8); // [ecx+8]
        if (target != nullptr) {
            void **slots = *reinterpret_cast<void ***>(target);
            slots[0x6C / 4] = reinterpret_cast<void *>(entry); // call edx
        }
    }
}
}
