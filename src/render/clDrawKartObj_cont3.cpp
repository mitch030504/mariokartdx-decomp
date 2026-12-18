// ---------------------------------------------------------------------------
// clDrawKartObj_cont3.cpp - kart draw object bodies, third slice.
//
// 0x00686BC0 (child dispatch), 0x0074DAD0 (tree key search) and 0x00680570
// (matrix update). Structure-first where the lift is FPU-heavy; every
// indirect call of the lift is kept.
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKartObj.h"
namespace xelib {
// Out-of-group helpers (see tools/externals-fragment.tsv).
void BuildRotationMatrix(f32 x, f32 y, f32 z, f32 *out);       // 0x00838130
void MatrixFromAxisAngle(f32 *axes, f32 *out);                 // 0x00838180
void Mat4Mul(f32 *out, const f32 *a, const f32 *b);            // 0x004188E0
void InitDrawContextEntry(void *context);                      // 0x00847EB0
void ReleaseDrawContextEx(void *context);                      // 0x00847D70
// Read-only constants.
static const double kAngleBias = *reinterpret_cast<const double *>(0x00A176D0);
// ---------------------------------------------------------------------------
// 0x00686BC0 - dispatch one argument to five child objects. Each child is
// reached as object -> [0] -> slotTable -> slot 0xD4 and called with the
// argument. The entry object is the kart draw object (EDI), the argument is
// on the stack.
// @lift 00686BC0
// @this edi
// @class clDrawKartObj
// @branches 12
// @indirect 5
// @extra 0x258
// ---------------------------------------------------------------------------
void DispatchChildUpdates(clDrawKartObj *self, u32 arg)
{
    // Helper shape of every block below:
    //   child = *object; if (child) { inner = *child; if (inner) slotD4(inner, arg); }
    if (self->childArray894 != nullptr) {      // +0x894
        void *child = *reinterpret_cast<void **>(self->childArray894);
        if (child != nullptr) {
            void **slotTable = *reinterpret_cast<void ***>(child);
            reinterpret_cast<void (*)(void *, u32)>(slotTable[0xD4 / 4])(child, arg);
        }
    }

    void *slot = self->childSlots258[self->childIndex8A4]; // +0x258 indexed by +0x8A4
    if (slot != nullptr) {
        void *inner = *reinterpret_cast<void **>(static_cast<u8 *>(slot) + 0x108);
        if (inner != nullptr) {
            void *target = *reinterpret_cast<void **>(inner);
            if (target != nullptr) {
                void **slotTable = *reinterpret_cast<void ***>(target);
                reinterpret_cast<void (*)(void *, u32)>(slotTable[0xD4 / 4])(target, arg);
            }
        }
        void *registry = *reinterpret_cast<void **>(static_cast<u8 *>(slot) + 0x138);
        if (registry != nullptr) {
            void *target = *reinterpret_cast<void **>(registry);
            if (target != nullptr) {
                void **slotTable = *reinterpret_cast<void ***>(target);
                reinterpret_cast<void (*)(void *, u32)>(slotTable[0xD4 / 4])(target, arg);
            }
        }
    }

    void *field26C = self->field26C;           // +0x26C
    if (field26C != nullptr) {
        void *target = *reinterpret_cast<void **>(field26C);
        if (target != nullptr) {
            void **slotTable = *reinterpret_cast<void ***>(target);
            reinterpret_cast<void (*)(void *, u32)>(slotTable[0xD4 / 4])(target, arg);
        }
    }

    void *field270 = self->field270;           // +0x270
    if (field270 != nullptr) {
        void *target = *reinterpret_cast<void **>(field270);
        if (target != nullptr) {
            void **slotTable = *reinterpret_cast<void ***>(target);
            reinterpret_cast<void (*)(void *, u32)>(slotTable[0xD4 / 4])(target, arg);
        }
    }
}
// ---------------------------------------------------------------------------
// 0x0074DAD0 - search the tree for a node whose five-dword key at
// +0x0C..+0x1C equals the five dwords at `key`, then write the matched node
// pair to *out. The walk uses the active flag at +0x219 and both link
// directions (+0x00 next, +0x08 left).
// @lift 0074DAD0
// @this eax
// @class KartTreeQuery
// @branches 24
// @indirect 0
// ---------------------------------------------------------------------------
void SearchTreePair(KartTreeQuery *query, const u32 *key, TreeNode **out)
{
    TreeNode *node = static_cast<TreeNode *>(*reinterpret_cast<void **>(
        static_cast<u8 *>(query->root) + 4));  // [[eax+4]+4]
    TreeNode *previous = nullptr;
    if (node->flag219 != 0)                    // cmp byte ptr [ecx+0x219],0
        goto descend;

    do {
        if (node->key0 != key[0] ||                  // +0x0C ([esi])
            node->key1 != key[1] ||                  // +0x10
            node->key2 != key[2] ||                  // +0x14
            node->key3 != key[3] ||                  // +0x18
            node->key4 != key[4]) {                  // +0x1C
            // The lift derives a sign from the last difference: negative
            // moves right (+0x08), otherwise stops.
            if (static_cast<s32>(node->key4 - key[4]) < 0) {
                node = static_cast<TreeNode *>(*reinterpret_cast<void **>(
                    reinterpret_cast<u8 *>(node) + 8)); // [ecx+8]
                continue;
            }
            break;
        }
        previous = node;                      // [ebp-4] = ecx
        node = static_cast<TreeNode *>(*reinterpret_cast<void **>(node)); // [ecx]
    } while (node->flag219 == 0);              // je loop

descend:
    // Second walk: pick its entry from the first walk's last node.
    TreeNode *edx = previous;                 // [ebp-4]
    TreeNode *entry;
    if (edx->flag219 != 0) {                   // cmp byte ptr [edx+0x219],0
        edx = static_cast<TreeNode *>(*reinterpret_cast<void **>(
            static_cast<u8 *>(query->root) + 4)); // eax = [eax+4]; ecx = [eax+4]
        entry = static_cast<TreeNode *>(*reinterpret_cast<void **>(
            reinterpret_cast<u8 *>(edx) + 4));
    } else {
        entry = static_cast<TreeNode *>(*reinterpret_cast<void **>(edx)); // [edx]
    }
    node = entry;
    if (node->flag219 == 0) {
        do {
            if (node->key0 != key[0] ||
                node->key1 != key[1] ||
                node->key2 != key[2] ||
                node->key3 != key[3] ||
                node->key4 != key[4])
                break;
            previous = node;                  // [ebp-4] = ecx
            node = static_cast<TreeNode *>(*reinterpret_cast<void **>(node));
        } while (node->flag219 == 0);
    }
    out[0] = previous;                        // [eax] = ebx
    out[1] = node;                            // [eax+4] = edx
}
// ---------------------------------------------------------------------------
// 0x00680570 - matrix update of the kart draw context. When the +0x578 /
// +0x57C pair is equal, a rotation matrix is built from their ratio plus a
// constant, transformed and multiplied into the +0x08 context, whose +0x148
// element receives 1-ratio before the context is re-initialised and released.
// The stack object is clDrawKartObj; the fields are beyond its current model
// and are named in the local view below.
// @lift 00680570
// @this stack
// @branches 6
// @indirect 2
// @delegatedGlobals 0xA176D0 0xA57ABC
// ---------------------------------------------------------------------------
void UpdateKartContextMatrix(clDrawKartObj *self, void *source, s32 mode)
{
    struct KartContextView {
        u8 pad000[8];                         // +0x00
        void *context;                        // +0x08
        u8 pad00C[0x56C];                      // +0x0C
        f32 field578;                         // +0x578
        f32 field57C;                         // +0x57C
    };
    KartContextView *view = reinterpret_cast<KartContextView *>(self);

    if (view->context == nullptr)             // cmp [ebx+8],0
        return;
    if (mode != 2)                            // cmp [ebp+0x10],2
        return;
    // fcompp equality of the two scale fields.
    if (!(view->field578 == view->field57C))   // test ah,0x41 / jne
        return;

    f32 ratio = view->field578 / view->field57C;      // [ebp-0x90]
    f32 scale = ratio + static_cast<f32>(kAngleBias); // [ebp-0x98]

    f32 rotation[16];                         // [ebp-0xE4]
    BuildRotationMatrix(scale, scale, scale, rotation); // 0x00838130
    f32 axes[16];                             // [ebp-0xA4]
    f32 scratch[16];                          // [ebp-0x4C]
    MatrixFromAxisAngle(axes, scratch);        // 0x00838180
    f32 result[16];                           // [ebp-0x8C]
    Mat4Mul(result, scratch, rotation);        // 0x004188E0
    for (s32 i = 0; i < 16; ++i)               // rep movsd (16 dwords)
        scratch[i] = result[i];
    Mat4Mul(result, static_cast<const f32 *>(source), scratch); // 0x004188E0
    for (s32 i = 0; i < 16; ++i)               // rep movsd (16 dwords)
        scratch[i] = result[i];

    void *first = *reinterpret_cast<void **>(view->context); // [eax]
    if (first != nullptr)
        *reinterpret_cast<f32 *>(static_cast<u8 *>(first) + 0x148) = 1.0f - ratio;

    InitDrawContextEntry(view->context);      // 0x00847EB0
    *reinterpret_cast<u8 *>(static_cast<u8 *>(view->context) + 0x18) = 1; // +0x18

    void *object = *reinterpret_cast<void **>(view->context); // [esi]
    if (object != nullptr) {
        void **slotTable = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *)>(slotTable[0x54 / 4])(object);
    }
    void *second = *reinterpret_cast<void **>(static_cast<u8 *>(view->context) + 4);
    if (second != nullptr) {
        void **slotTable = *reinterpret_cast<void ***>(second);
        reinterpret_cast<void (*)(void *)>(slotTable[0x54 / 4])(second);
    }
    ReleaseDrawContextEx(view->context);      // 0x00847D70
}
}
