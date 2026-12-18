// ---------------------------------------------------------------------------
// clDrawKartObj_cont7.cpp - kart draw object bodies, seventh slice.
//
// 0x006893F0 (child update) and 0x00689020 (render-state update). Both take
// the kart draw object in ECX and are reconstructed structure-first: the
// vtable dispatch chain and the matrix calls are kept in order.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKartObj.h"
namespace xelib {
void ReleaseDrawContextEx(void *context);                      // 0x00847D70
void UpdateRegistryEntry(clDrawKartObj *self, void *arg);      // 0x00689650
void MatrixIdentity(f32 *matrix);                              // 0x00410180
void MatrixSetPosition(f32 *matrix);                           // 0x0041D9C0
void *FloatToAngleTable(f32 value);                            // 0x00837FE0
void MatrixVectorTransform(f32 *out, const f32 *matrix);       // 0x005E3EB0 (this in ECX)
void Mat4Mul(f32 *out, const f32 *a, const f32 *b);            // 0x004188E0
void InitDrawContextEntry(void *context);                      // 0x00847EB0
// Screen globals (declared with these types in clDrawDriverObj.h/clDrawKiteObj.h).
extern u8 g_screenFlags;                      // 0x00EAF4C8
extern GuestPtr g_screenOwner;                // 0x00EAF4C4
extern GuestPtr g_screenConfig;               // 0x00EAF4B0
// The kart object view of these two bodies (fields beyond the current class
// model, all LIKELY).
struct KartUpdateView {
    u8 pad000[0x215];                          // +0x00
    u8 byte215[1];                            // +0x215 indexed by the child index
    u8 byte219;                               // +0x219
    u8 byte21A;                               // +0x21A
    u8 byte21B;                               // +0x21B
    u8 pad21C[0x50];                           // +0x21C
    void *field26C;                           // +0x26C
    void *field270;                           // +0x270
    u8 pad274[0x10];                           // +0x274
    u8 byte284;                               // +0x284
    u8 pad285[3];                             // +0x285
    u8 entries288[6 * 0x15];                   // +0x288 indexed by i*0x15
    u8 pad30A[0x4E0 - 0x30A];                  // +0x30A
    void *entries4E0[6];                      // +0x4E0
    u8 pad4F8[0x310];                          // +0x4F8
    u32 field808;                             // +0x808
    void *field810;                           // +0x810
    void *field814;                           // +0x814
    u8 pad818[0x10];                           // +0x818
    u32 field828;                             // +0x828
    u32 field82C;                             // +0x82C
    void *childSlots894[1];                   // +0x894
    u32 childIndex8A4;                        // +0x8A4
};
// ---------------------------------------------------------------------------
// 0x006893F0 - per-child update. The first block walks the six +0x4E0 child
// entries and releases those whose +0x288 slot and +0x808 mask bit are set,
// then marks +0x215[childIndex]. The second block walks eight 0x40-byte
// records at +0x8B0 and notifies their target objects. Finally the registry
// entry is updated through 0x00689650.
// @lift 006893F0
// @this stack
// @branches 37
// @indirect 10
// @delegatedGlobals 0xA176A0 0xEAF4C8 0xEAF4C4 0xEAF4B0
// ---------------------------------------------------------------------------
void UpdateKartChildren(clDrawKartObj *self, void *arg)
{
    KartUpdateView *view = reinterpret_cast<KartUpdateView *>(self); // edi = ecx
    if (view->byte219 == 0) {                  // cmp byte ptr [edi+0x219],0
        if (view->byte21B == 0) {              // cmp byte ptr [edi+0x21b],0
            void *child = view->childSlots894[view->childIndex8A4]; // [edi+eax*4+0x894]
            void **slotTable = *reinterpret_cast<void ***>(child);
            reinterpret_cast<void (*)(void *, void *)>(
                slotTable[8 / 4])(child, arg); // call edx (slot at [edx+8])

            u32 mask = 1;                     // ebx
            for (s32 i = 0; i < 6; ++i, mask <<= 1) { // rol ebx,1 after each
                void *entry = view->entries4E0[i]; // [ebp-4] walks +0x4E0
                if (entry == nullptr)
                    continue;
                void *slot = *reinterpret_cast<void **>(
                    &view->entries288[i * 0x15]); // [edi + eax*4 + 0x288]
                if (slot == nullptr)
                    continue;
                if ((view->field808 & mask) == 0) // test [edi+0x808], ebx
                    continue;
                ReleaseDrawContextEx(arg);    // 0x00847D70
            }
            view->byte215[view->childIndex8A4] = 1; // [edi+ecx+0x215]
        }

        // Second block: eight records of 0x40 bytes at +0x8B0.
        u8 *record = reinterpret_cast<u8 *>(self) + 0x8B1; // esi
        for (s32 i = 8; i != 0; --i, record += 0x40) {       // ebx counts down
            if (record[-1] == 0 || record[0] == 0)
                continue;
            f32 value = *reinterpret_cast<f32 *>(record + 0xB);
            if (!(value == g_flameThreshold))  // fcomp qword [0xA176A0]
                continue;
            void *object = *reinterpret_cast<void **>(record - 9); // [esi-9]
            if (*reinterpret_cast<u8 *>(static_cast<u8 *>(object) + 0x18) == 0)
                continue;
            void *target;
            if ((g_screenFlags & 1) != 0) {   // test byte [0xEAF4C8],1
                target = *reinterpret_cast<void **>(static_cast<u8 *>(object) + 4);
                if (target == nullptr)
                    continue;
            } else {
                target = *reinterpret_cast<void **>(object);
            }
            if (target == nullptr)
                continue;
            void **slots = *reinterpret_cast<void ***>(target);
            if (g_screenOwner == 0) {           // cmp [0xEAF4C4],0
                reinterpret_cast<void (*)(void *)>(slots[0x30 / 4])(target); // arg pushed
            } else {
                reinterpret_cast<void (*)(void *, void *)>(
                    slots[0x3C / 4])(reinterpret_cast<void *>(g_screenConfig), arg);
            }
        }
    }

    // Tail: only when the byte for the current child is set.
    if (view->byte215[view->childIndex8A4] == 0) // cmp byte ptr [eax+edi+0x215],0
        return;
    if (view->byte21A == 0) {                  // cmp byte ptr [edi+0x21a],0
        void *child = view->childSlots894[view->childIndex8A4];
        if (child != nullptr) {
            void **slotTable = *reinterpret_cast<void ***>(child);
            reinterpret_cast<void (*)(void *, void *)>(
                slotTable[8 / 4])(child, arg);
        }
        if (view->field26C != nullptr &&
            *reinterpret_cast<u8 *>(static_cast<u8 *>(view->field26C) + 0x18) != 0) {
            void *target = *reinterpret_cast<void **>(view->field26C);
            if (target != nullptr) {
                void **slotTable = *reinterpret_cast<void ***>(target);
                if (g_screenOwner == 0)
                    reinterpret_cast<void (*)(void *, void *)>(
                        slotTable[0x30 / 4])(target, arg);
                else
                    reinterpret_cast<void (*)(void *, void *)>(
                        slotTable[0x3C / 4])(reinterpret_cast<void *>(g_screenConfig), arg);
            }
        }
        if (view->field270 != nullptr &&
            *reinterpret_cast<u8 *>(static_cast<u8 *>(view->field270) + 0x18) != 0) {
            void *target = *reinterpret_cast<void **>(view->field270);
            if (target != nullptr) {
                void **slotTable = *reinterpret_cast<void ***>(target);
                if (g_screenOwner == 0)
                    reinterpret_cast<void (*)(void *, void *)>(
                        slotTable[0x30 / 4])(target, arg);
                else
                    reinterpret_cast<void (*)(void *, void *)>(
                        slotTable[0x3C / 4])(reinterpret_cast<void *>(g_screenConfig), arg);
            }
        }
    }
    UpdateRegistryEntry(self, arg);           // 0x00689650
}
// ---------------------------------------------------------------------------
// 0x00689020 - render-state update. With +0x284/+0x810/+0x814 live it fetches
// the child context, initialises six matrix blocks (0x00410180 identity,
// 0x0041D9C0 position), builds four matrices (0x00837FE0 + 0x005E3EB0 +
// 0x004188E0), and feeds two context objects through 0x00847EB0/0x00847D70.
// The matrix element indices are documented from the lift's stack offsets.
// @lift 00689020
// @this stack
// @branches 12
// @indirect 3
// @delegatedGlobals 0x98C634 0x946780 0xA17B40 0xA17B7C 0xA18158 0xA181E8 0xA181EC 0xA181F0 0xA181F4 0xA181F8 0xA8CFE4 0x9926E4 0xA57ABC
// ---------------------------------------------------------------------------
void UpdateKartRenderState(clDrawKartObj *self, void *arg)
{
    KartUpdateView *view = reinterpret_cast<KartUpdateView *>(self); // ebx = ecx
    (void)arg;
    if (view->byte284 == 0)                    // cmp byte ptr [ebx+0x284],0
        return;
    if (view->field810 == nullptr)             // [ebx+0x810]
        return;
    if (view->field814 == nullptr)             // [ebx+0x814]
        return;

    void *child = view->childSlots894[view->childIndex8A4];
    void *context = *reinterpret_cast<void **>(static_cast<u8 *>(child) + 0x108);
    if (context == nullptr)
        return;
    void *inner = *reinterpret_cast<void **>(context);
    if (inner == nullptr)
        return;
    void *argument = *reinterpret_cast<void **>(static_cast<u8 *>(child) + 0x3B4);
    void **slots = *reinterpret_cast<void ***>(inner);
    void *result = reinterpret_cast<void *(*)(void *)>(slots[0x6C / 4])(argument);
    if (result == nullptr)
        return;

    // Matrix scratch: three 16-float blocks at [esp+0x10], [esp+0x50],
    // [esp+0xD0], then a fourth at [esp+0x110].
    f32 blockA[16];
    f32 blockB[16];
    f32 blockC[16];
    f32 blockD[16];
    MatrixIdentity(blockA);                   // 0x00410180
    MatrixIdentity(blockC);                   // 0x00410180
    MatrixIdentity(blockB);                   // 0x00410180
    MatrixSetPosition(blockA);                // 0x0041D9C0
    MatrixSetPosition(blockC);                // 0x0041D9C0
    MatrixSetPosition(blockB);                // 0x0041D9C0

    f32 table = *reinterpret_cast<f32 *>(
        reinterpret_cast<u8 *>(FloatToAngleTable(1.0f))); // 0x00837FE0 (returns a float table)
    (void)table;
    MatrixVectorTransform(blockC, blockC);    // 0x005E3EB0 (this in ECX)
    blockB[0] = 0.0f;                         // [esp+0x80]
    blockB[1] = 0.0f;                         // [esp+0x84]
    Mat4Mul(blockD, blockB, blockC);           // 0x004188E0
    Mat4Mul(blockB, reinterpret_cast<const f32 *>(0x00A8CFE4), blockD); // 0x004188E0
    Mat4Mul(blockD, blockB, blockC);           // 0x004188E0
    InitDrawContextEntry(view->field810);      // 0x00847EB0
    Mat4Mul(blockB, blockD, blockA);           // 0x004188E0
    InitDrawContextEntry(view->field810);      // 0x00847EB0
    ReleaseDrawContextEx(view->field810);      // 0x00847D70

    // Second context object (field814): same block shape with its own
    // constants.
    blockA[0x10 / 4] = *reinterpret_cast<f32 *>(0x009926E4);
    blockB[0x28 / 4] = *reinterpret_cast<f32 *>(0x00946780);
    blockA[0x3C / 4] = 1.0f;
    Mat4Mul(blockD, blockA, blockB);           // 0x004188E0
    Mat4Mul(blockB, blockD, blockC);           // 0x004188E0
    Mat4Mul(blockD, blockB, blockA);           // 0x004188E0
    Mat4Mul(blockC, blockD, blockA);           // 0x004188E0
    InitDrawContextEntry(view->field814);      // 0x00847EB0
    ReleaseDrawContextEx(view->field814);      // 0x00847D70

    // Third and fourth blocks reuse the same scratch with different
    // constants (0xA17B7C/0xA181F0, 0xA181EC/0x98C634, 0xA17B40/0xA181E8).
    blockA[0x10 / 4] = *reinterpret_cast<f32 *>(0x00A17B7C);
    blockB[0x28 / 4] = *reinterpret_cast<f32 *>(0x00A181F0);
    blockA[0x3C / 4] = 1.0f;
    Mat4Mul(blockD, blockA, blockB);           // 0x004188E0
    Mat4Mul(blockB, blockD, blockC);           // 0x004188E0
    Mat4Mul(blockD, blockB, blockA);           // 0x004188E0
    Mat4Mul(blockC, blockD, blockA);           // 0x004188E0
    InitDrawContextEntry(view->field814);      // 0x00847EB0
    ReleaseDrawContextEx(view->field814);      // 0x00847D70

    blockA[0x10 / 4] = *reinterpret_cast<f32 *>(0x00A181EC);
    blockB[0x28 / 4] = *reinterpret_cast<f32 *>(0x0098C634);
    blockA[0x3C / 4] = 1.0f;
    Mat4Mul(blockD, blockA, blockB);           // 0x004188E0
    Mat4Mul(blockB, blockD, blockC);           // 0x004188E0
    Mat4Mul(blockD, blockB, blockA);           // 0x004188E0
    Mat4Mul(blockC, blockD, blockA);           // 0x004188E0
    InitDrawContextEntry(view->field814);      // 0x00847EB0
    ReleaseDrawContextEx(view->field814);      // 0x00847D70

    blockA[0x10 / 4] = *reinterpret_cast<f32 *>(0x00A17B40);
    blockB[0x28 / 4] = *reinterpret_cast<f32 *>(0x00A181E8);
    blockA[0x3C / 4] = 1.0f;
    Mat4Mul(blockD, blockA, blockB);           // 0x004188E0
    Mat4Mul(blockB, blockD, blockC);           // 0x004188E0
    Mat4Mul(blockD, blockB, blockA);           // 0x004188E0
    Mat4Mul(blockA, blockD, blockA);           // 0x004188E0 ([esp+0xD0] target)
    InitDrawContextEntry(view->field814);      // 0x00847EB0
    ReleaseDrawContextEx(view->field814);      // 0x00847D70
}
}
