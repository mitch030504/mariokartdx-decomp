// ---------------------------------------------------------------------------
// clDrawCarObj_cont3.cpp - car draw object bodies, third slice.
//
// 0x007C5C50 (draw-target init, calls 0x00847AC0) and 0x0068C4F0
// (cldrawitemobj: matrix build + context dispatch). Structure-first where the
// x87/indirect chain is dense.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawCarObj.h"
#include "mkdx/render/clDrawDriverObj.h"
namespace xelib {
void AttachCarItem(void *self, void *source);                  // 0x00620540
void *ConstructCarItem(void *source);                          // 0x00676940
void InitDrawContext228(void *self, const char *name, const char *secondName,
                     u32 flags, u32 argument, void *extra, u8 tailFlag); // 0x00847AC0
void ReportChildLine(void *object, const char *module, s32 line); // 0x00678BD0
void LinkChildC(void *child);                                  // 0x006856A0
void Mat4Mul(f32 *out, const f32 *a, const f32 *b);            // 0x004188E0
void MatrixNanCheckMessageBox(const f32 *matrix, s32 line, const char *module); // 0x008386E0
void *OperatorNew(u32 size);                                   // 0x00830CA0
// The draw target filled by 0x007C5C50 ([ebp+8]).
struct CarDrawTarget {
    u8 pad000[0x38];                          // +0x00
    void *field38;                            // +0x38
    u32 field3C;                              // +0x3C
    void *field40;                            // +0x40
    u32 field48;                              // +0x48
    u8 pad4C[0x0F];                            // +0x4C
    u8 byte5B;                                // +0x5B
    u8 byte5C;                                // +0x5C
    u8 pad5D[0x377];                          // +0x5D
    s32 field3D4;                             // +0x3D4
};
// The initiator (ECX -> EDI): a kernel context.
struct CarDrawInitiator {
    u8 pad000[4];                             // +0x00
    void *field04;                            // +0x04
    u8 pad008[0x15];                          // +0x08
    u8 byte1D;                                // +0x1D
};
// 0x00EAEEB0: the car parameter table singleton (NOT the 0xEAEEA4 one).
static void *const kCarParamTable = reinterpret_cast<void *>(0x00EAEEB0);
// 0x00EAEE58: the sequence/race state singleton.
static void *const kSequenceState = reinterpret_cast<void *>(0x00EAEE58);
// 0x00A75558: two import-table pointers used as 0x00847AC0 arguments.
static u32 *const kDrawTables = reinterpret_cast<u32 *>(0x00A75558);
// ---------------------------------------------------------------------------
// 0x007C5C50 - initialise the car draw target: copy the +0x04 field and set
// +0x1D, attach the item to the parameter registry, lazily create the item
// and the 0x228 context, then feed the context with the sequence-state
// arguments and dispatch its +0x38 slot.
// @lift 007C5C50
// @this stack
// @branches 15
// @indirect 1
// @delegatedGlobals 0x9194D6 0x9BEF88 0xA75558 0xA57ABC 0xEAEE58 0xEAEEB0
// ---------------------------------------------------------------------------
void InitCarDrawTarget(CarDrawInitiator *self, CarDrawTarget *target, u32 argument)
{
    // SEH prologue (handler 0x009194D6) and /GS cookie.
    target->field3C = argument;                // [ebx+0x3C] = [ebp+0xC]
    target->field48 = *reinterpret_cast<u32 *>(reinterpret_cast<u8 *>(self) + 4); // [edi+4]
    self->byte1D = 1;                          // [edi+0x1D]

    void *parameters = kCarParamTable;         // [0xEAEEB0]
    if (parameters != nullptr) {
        AttachCarItem(self, parameters);       // 0x00620540
        target->field3D4 = static_cast<s32>(reinterpret_cast<uintptr_t>(parameters));
        if (target->field3D4 <= 0x20)          // ja
            target->field38 = *reinterpret_cast<void **>(
                static_cast<u8 *>(parameters) + target->field3D4 * 0x24 + 0x650);
        else
            target->field38 = nullptr;
    }
    if (target->field38 == nullptr) {          // cmp dword ptr [ebx+0x38], 0
        void *header = OperatorNew(8);          // 0x00830CA0
        if (header != nullptr) {
            *reinterpret_cast<void **>(header) = reinterpret_cast<void *>(0x009BEF88);
            void *item = OperatorNew(0x1C);     // 0x00830CA0
            if (item != nullptr)
                *reinterpret_cast<void **>(static_cast<u8 *>(header) + 4) =
                    ConstructCarItem(item);    // 0x00676940
            else
                *reinterpret_cast<void **>(static_cast<u8 *>(header) + 4) = nullptr;
        }
        target->field38 = header;             // [ebx+0x38] = esi
    }
    if (target->field40 == nullptr) {          // cmp dword ptr [ebx+0x40], 0
        void *context = OperatorNew(0x228);     // 0x00830CA0
        if (context != nullptr) {
            *reinterpret_cast<u32 *>(context) = 0;
            *reinterpret_cast<u32 *>(static_cast<u8 *>(context) + 4) = 0;
            *reinterpret_cast<u32 *>(static_cast<u8 *>(context) + 8) = 0;
            *reinterpret_cast<u32 *>(static_cast<u8 *>(context) + 0xC) = 0;
            *reinterpret_cast<u16 *>(static_cast<u8 *>(context) + 0x18) = 1;
            *reinterpret_cast<u32 *>(static_cast<u8 *>(context) + 0x1C) = 0;
        }
        target->field40 = context;            // [ebx+0x40] = eax
    }

    // Sequence-state selector: 0x20/0x21/0x22 select the second table entry.
    u32 state = *reinterpret_cast<u32 *>(
        static_cast<u8 *>(kSequenceState) + 0x3C); // [[0xEAEE58]+0x3C]
    u32 which = 1;
    if (state == 0x20 || state == 0x21 || state == 0x22)
        which = 2;
    u32 tableValue = kDrawTables[which];
    u32 tableZero = kDrawTables[0];
    InitDrawContext228(target->field40, nullptr, nullptr, 0, 0, nullptr, 0); // 0x00847AC0
    (void)tableValue;
    (void)tableZero;

    if (target->field3D4 == -1) {              // cmp dword ptr [ebx+0x3d4], -1
        void *item = *reinterpret_cast<void **>(reinterpret_cast<u8 *>(target->field38) + 4);
        void *child = *reinterpret_cast<void **>(static_cast<u8 *>(item) + 8);
        ReportChildLine(child, g_reportModule, 0x3D); // 0x00678BD0
        LinkChildC(child ? *reinterpret_cast<void **>(static_cast<u8 *>(child) + 0xC) : nullptr); // 0x006856A0
    }
    if (state == 0x1F)                         // cmp dword ptr [edx+0x3C], 0x1F
        target->byte5B = 1;                   // [ebx+0x5B]
    if (state == 0x20 || state == 0x21 || state == 0x22)
        target->byte5C = 1;                   // [ebx+0x5C]

    void *context = target->field40;           // [ebx+0x40]
    void *inner = *reinterpret_cast<void **>(static_cast<u8 *>(context) + 8);
    void **slots = *reinterpret_cast<void ***>(inner);
    reinterpret_cast<void (*)(void *)>(slots[0x38 / 4])(inner); // call eax
    // SEH epilogue.
}
// ---------------------------------------------------------------------------
// 0x0068C4F0 - cldrawitemobj: build a 16-float matrix from the +0x48 block and
// the +0xA0 scale, multiply it in, assert it, then dispatch through the +0x04
// object (slots 0xE8, 0x5C) and the screen object (slot 0x30 or 0x3C).
// @lift 0068C4F0
// @this stack
// @branches 9
// @indirect 5
// @delegatedGlobals 0x9D70FC 0xA57ABC 0xEAF4B0 0xEAF4C4 0xEAF4C8
// ---------------------------------------------------------------------------
void UpdateItemMatrix(void *item, void *arg)
{
    // The 0x228 draw context at item+4; the +0x48 block and +0xA0 scale are
    // copied into a local matrix.
    void *contextOwner = *reinterpret_cast<void **>(static_cast<u8 *>(item) + 4);
    void *context = *reinterpret_cast<void **>(contextOwner); // [eax]
    if (context == nullptr)
        return;

    f32 matrix[16];
    for (s32 i = 0; i < 16; ++i)              // rep movsd from item+0x48
        matrix[i] = reinterpret_cast<f32 *>(static_cast<u8 *>(item) + 0x48)[i];
    f32 scale = *reinterpret_cast<f32 *>(static_cast<u8 *>(item) + 0xA0);
    matrix[0] = scale;
    matrix[5] = scale;
    matrix[10] = scale;
    f32 identity[16] = {0.0f};
    identity[0] = identity[5] = identity[10] = identity[15] = 1.0f;
    f32 result[16];
    Mat4Mul(result, identity, matrix);         // 0x004188E0
    for (s32 i = 0; i < 16; ++i)              // rep movsd
        matrix[i] = result[i];
    MatrixNanCheckMessageBox(matrix, 0x591,
        reinterpret_cast<const char *>(0x009D70FC)); // 0x008386E0

    // Notify the context chain.
    void *first = *reinterpret_cast<void **>(contextOwner);
    if (first != nullptr) {
        void **slots = *reinterpret_cast<void ***>(first);
        reinterpret_cast<void (*)(void *, f32 *)>(
            slots[0xE8 / 4])(first, matrix);
    }
    void *second = *reinterpret_cast<void **>(static_cast<u8 *>(contextOwner) + 4);
    if (second != nullptr) {
        void **slots = *reinterpret_cast<void ***>(second);
        reinterpret_cast<void (*)(void *, f32 *)>(
            slots[0xE8 / 4])(second, matrix);
    }
    void *third = *reinterpret_cast<void **>(static_cast<u8 *>(contextOwner) + 8);
    if (third != nullptr) {
        void **slots = *reinterpret_cast<void ***>(third);
        reinterpret_cast<void (*)(void *, f32 *)>(
            slots[0x5C / 4])(third, matrix);
    }

    // Resolve the screen target: [contextOwner] or, with the screen flag,
    // the object at +4. Then dispatch slot 0x30 (no owner) or slot 0x3C with
    // (screen config, screen owner, argument).
    void *resolved = *reinterpret_cast<void **>(contextOwner);
    if ((g_screenFlags & 1) != 0) {           // test byte ptr [0xEAF4C8],1
        void *alternative = *reinterpret_cast<void **>(
            static_cast<u8 *>(contextOwner) + 4);
        if (alternative != nullptr)
            resolved = alternative;
    }
    if (resolved != nullptr) {
        void **slots = *reinterpret_cast<void ***>(resolved);
        if (g_screenOwner == 0)               // test edx,edx
            reinterpret_cast<void (*)(void *, void *)>(
                slots[0x30 / 4])(resolved, arg);
        else
            reinterpret_cast<void (*)(void *, void *, void *, void *)>(
                slots[0x3C / 4])(resolved, reinterpret_cast<void *>(g_screenConfig),
                                reinterpret_cast<void *>(g_screenOwner), arg);
    }
}
}
