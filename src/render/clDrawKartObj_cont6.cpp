// ---------------------------------------------------------------------------
// clDrawKartObj_cont6.cpp - kart draw object bodies, sixth slice.
//
// 0x0074E380 (tree pair search, the extended variant of 0x0074DAD0) and
// 0x00847AC0 (0x228-byte draw-context initialiser, SEH).
// ---------------------------------------------------------------------------
#include "mkdx/render/clDrawKartObj.h"
namespace render {
extern s32 g_allocatedObjectCount;            // 0x00EAF02C
}
namespace xelib {
void AdjustTreeNodeLink(TreeNode **link);                     // 0x0074E660
TreeNode *TreeSearchNode(TreeNode **link, void *out);         // 0x0074E4D0
void *InitDrawContextObject(void *object);                     // 0x0085DCE0
void *CreateDrawContextEntry(void *entry);                     // 0x00855F80
void *OperatorNew(u32 size);                                   // 0x00830CA0
struct TreeNodePair {
    TreeNode *node;                           // +0x00
    u8 found;                                 // +0x04
};
// ---------------------------------------------------------------------------
// 0x0074E380 - search the tree for the node whose five-dword key at
// +0x0C..+0x1C equals the key of `keyNode`, writing the found node (and a
// found flag at +0x04) to `out`. The comparisons are dword by dword and the
// walk direction is the sign of the last non-zero difference.
// @lift 0074E380
// @this stack
// @branches 16
// @indirect 1
// @delegatedGlobals 0xEAF02C 0x943480
// ---------------------------------------------------------------------------
void FindTreeNodeEx(TreeNode **rootHolder, TreeNodePair *out, TreeNode *keyNode)
{
    TreeNode *node = static_cast<TreeNode *>(*reinterpret_cast<void **>(
        static_cast<u8 *>(*reinterpret_cast<void **>(
            reinterpret_cast<u8 *>(rootHolder) + 4)) + 4)); // [eax+4] -> [ecx+4]
    TreeNode *current = node;                 // [ebp-0xC]
    u8 less = 1;                              // [ebp-8]
    if (node->flag219 == 0) {                  // cmp byte ptr [eax+0x219],0
        do {
            current = node;                   // [ebp-0xC] = eax
            s32 diff = static_cast<s32>(keyNode->key0 - node->key0); // sub ecx,[eax+0xC]
            if (diff != 0) {
                less = diff < 0 ? 1 : 0;        // test ecx / sets cl
            } else {
                diff = static_cast<s32>(keyNode->key1 - node->key1);
                if (diff != 0) {
                    less = diff < 0 ? 1 : 0;
                } else {
                    diff = static_cast<s32>(keyNode->key2 - node->key2);
                    if (diff != 0) {
                        less = diff < 0 ? 1 : 0;
                    } else {
                        diff = static_cast<s32>(keyNode->key3 - node->key3);
                        if (diff != 0) {
                            less = diff < 0 ? 1 : 0;
                        } else {
                            diff = static_cast<s32>(keyNode->key4 - node->key4);
                            less = (diff != 0 && diff < 0) ? 1 : 0; // sets cl / xor cl,cl
                        }
                    }
                }
            }
            node = less ? node->next : node->left; // cl ? [eax] : [eax+8]
        } while (node->flag219 == 0);          // je loop
    }

    TreeNode *found = current;                // edi = [ebp-0xC]
    if (less != 0) {
        TreeNode *rootChild = static_cast<TreeNode *>(
            reinterpret_cast<void **>(rootHolder)[1]); // cmp edx,[ecx]
        if (found == rootChild) {
            TreeSearchNode(&found, out);      // 0x0074E4D0
            out->node = found;
            out->found = 1;
            return;
        }
        AdjustTreeNodeLink(&found);           // 0x0074E660
    }

    // Key comparison of the candidate against the wanted node.
    if (found->key0 == keyNode->key0 &&
        found->key1 == keyNode->key1 &&
        found->key2 == keyNode->key2 &&
        found->key3 == keyNode->key3 &&
        found->key4 == keyNode->key4) {
        out->node = found;
        out->found = 0;
        return;
    }
    if (static_cast<s32>(found->key4 - keyNode->key4) < 0) { // test edx / sets al
        TreeSearchNode(&found, out);          // 0x0074E4D0
        out->node = found;
        out->found = 1;
        return;
    }
    --render::g_allocatedObjectCount;         // dec [0xEAF02C]
    mkdx::g_free(found);                      // call [0x943480]
    out->node = found;
    out->found = 0;
}
// ---------------------------------------------------------------------------
// 0x00847AC0 - initialise the 0x228-byte draw context (ESI is the object,
// six stack arguments, ret 0x18). Copies two 0x104-byte name blocks, stores
// the +0x10/+0x14 pair, lazily creates the +0x00 object, notifies its vtable
// slots, and on a non-zero argument creates the +0x08 entry and wires the
// +0x14 flag bits. SEH is documented, not modelled.
// @lift 00847AC0
// @this esi
// @class DrawContextInit
// @branches 17
// @indirect 11
// @extra 0x0 0x20 0x124
// @delegatedGlobals 0x90C22B 0x943464 0xA57ABC
// ---------------------------------------------------------------------------
void InitDrawContext(DrawContextInit *self, const char *name, const char *secondName,
                     u32 flags, u32 argument, void *extra, u8 tailFlag)
{
    // SEH prologue (handler 0x0090C22B) and /GS cookie.
    void (*copyName)(void *, const void *, unsigned) =
        reinterpret_cast<void (*)(void *, const void *, unsigned)>(
            *reinterpret_cast<void **>(0x00943464)); // call edi / [0x943464]
    copyName(self->name20, name, 0x104);       // [esi+0x20]
    if (secondName != nullptr)                 // test eax,eax
        copyName(self->name124, secondName, 0x104); // [esi+0x124]

    self->field10 = flags;                    // [esi+0x10] = [ebp+0x10]
    self->field14 = static_cast<u8>(argument); // [esi+0x14] = [ebp+0x14]
    if (name != nullptr) {                    // test ebx,ebx
        if (self->object0 == nullptr) {        // [esi]
            void *created = OperatorNew(0x86C); // 0x00830CA0
            if (created != nullptr)
                created = InitDrawContextObject(created); // 0x0085DCE0
            self->object0 = created;          // [esi]
            if (self->field1C != nullptr) {    // [esi+0x1C]
                void **slotTable = *reinterpret_cast<void ***>(created);
                reinterpret_cast<void (*)(void *, void *)>(
                    slotTable[0x10 / 4])(created, self->field1C);
            }
        }
        if (self->object0 != nullptr) {
            void *object = self->object0;      // [esi]
            void **slotTable = *reinterpret_cast<void ***>(object);
            reinterpret_cast<void (*)(void *, s32)>(slotTable[0x130 / 4])(object, 0);
            *reinterpret_cast<u32 *>(static_cast<u8 *>(object) + 0xD0) = self->field10;
            void *inner = *reinterpret_cast<void **>(object); // [ecx]
            void **innerSlots = *reinterpret_cast<void ***>(inner);
            reinterpret_cast<void (*)(void *, u32)>(innerSlots[0xBC / 4])(inner, 0xFFFF);
            if ((self->field10 & 0x800) != 0 && self->object0 != nullptr)
                *reinterpret_cast<u32 *>(static_cast<u8 *>(self->object0) + 0xD4) = 0;
            if ((self->field10 & 0x1000) != 0 && self->object0 != nullptr)
                *reinterpret_cast<u32 *>(static_cast<u8 *>(self->object0) + 0xD8) = 0;
            if (tailFlag == 0) {               // cmp byte ptr [ebp+0x1C],0
                void *target = *reinterpret_cast<void **>(self->object0);
                void **slots = *reinterpret_cast<void ***>(target);
                reinterpret_cast<void (*)(void *, void *, void *)>(
                    slots[0x18 / 4])(target, extra, const_cast<char *>(name)); // push [ebp+0x18]; push ebx
            }
        }
    }

    if (argument != 0) {                      // cmp [ebp+0xC],0
        void *entry = OperatorNew(0x44);        // 0x00830CA0
        if (entry != nullptr)
            entry = CreateDrawContextEntry(entry); // 0x00855F80
        self->object8 = entry;                // [esi+8]
        self->field19 = 1;                    // [esi+0x19]
        void **slots = *reinterpret_cast<void ***>(entry);
        reinterpret_cast<void (*)(void *, u32)>(slots[4 / 4])(entry, argument); // call [edx+4]
        if ((self->field14 & 2) != 0) {         // test byte ptr [esi+0x14],2
            void *context = *reinterpret_cast<void **>(self->object8); // [ecx]
            void **contextSlots = *reinterpret_cast<void ***>(context);
            reinterpret_cast<void (*)(void *, f32)>(
                contextSlots[0x14 / 4])(context, 0.0f); // fldz / fstp [esp]
        }
        if ((self->field14 & 4) != 0) {         // test byte ptr [esi+0x14],4
            void *context = *reinterpret_cast<void **>(self->object8);
            void **contextSlots = *reinterpret_cast<void ***>(context);
            reinterpret_cast<void (*)(void *, s32)>(contextSlots[0x18 / 4])(context, 1);
        }
        if ((self->field14 & 8) != 0) {         // test byte ptr [esi+0x14],8
            void *context = *reinterpret_cast<void **>(self->object8);
            void **contextSlots = *reinterpret_cast<void ***>(context);
            reinterpret_cast<void (*)(void *, void *)>(
                contextSlots[0x18 / 4])(context, nullptr); // push edi (0)
        }
        if (self->object0 != nullptr) {         // cmp ecx,edi
            void *inner = *reinterpret_cast<void **>(self->object0);
            void **innerSlots = *reinterpret_cast<void ***>(inner);
            reinterpret_cast<void (*)(void *, void *)>(
                innerSlots[0x48 / 4])(inner, self->object8); // push [esi+8]
        }
    }
    self->field0C = 0;                        // [esi+0xC] = 0
    // SEH epilogue: restore fs:[0], check the cookie.
}
}
