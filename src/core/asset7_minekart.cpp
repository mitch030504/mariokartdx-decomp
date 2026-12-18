// asset7_minekart.cpp - cont-asset7 minekart model loader (see
// include/mkdx/core/asset_cont7.h).
//
// The SEH frame, the /GS cookie and the frame layout are compiler scaffolding
// and are not rebuilt; every guest branch, call target and stored field is
// kept. The x87 operations are transcribed as float values with the guest
// sequence in the comment; the vtable slots are the calls the lift dispatches.
#include <cstring>
#include "mkdx/core/asset_cont4.h"
#include "mkdx/core/asset_cont7.h"
namespace mkdx {
// 0x00738C90 - returns the table selector (0/1); called with ECX = 0 and one
// stack argument.
u32 Sub738C90(u32 second);
// 0x00806010 - opens the file named by `name` and stores the resulting string
// view in `out` (ECX = out, EDI = name). Symbol map: file_open_with_base_path.
void FilePathOpenerOpen(GuestString *out, const GuestString *name);
// ---------------------------------------------------------------------------
// 0x007383C0 - minekart model loader (symbol map asset_minekart_model_bin).
//
// Owner at [ebp+8]; +0x3A4 is a three-slot array of 0x228-byte model nodes.
// Three iterations (counter 0xA, 0x14, 0x1E) each allocate one node, pick a
// name from the two pointers at 0x009EFFA8 / 0x009EFFE0 through 0x00738C90,
// open the model and a suffix file (0x00806010), set the node up (0x00847AC0)
// and commit it through vtable slots 0x100/0x104/0x108 of the owner's +0x08
// object and 0x24/0x14 of the node's +0x08 object. The x87 values passed to
// the last two slots are the loop counter (fild) and 1.0 (fld1); the float at
// [esp+0x10] is the value slot 0x104 receives (its producer is the preceding
// slot, so it is not established statically).
// ---------------------------------------------------------------------------
// @lift 007383C0
// @this none   (owner at [ebp+8]; the node fields are reached through locals)
// @branches 16
// @indirect 14
void MinekartModelLoad(void *owner)
{
    MinekartNode **slot = (MinekartNode **)((u8 *)owner + 0x3A4);  // [esp+0x14]
    u32 counter = 0xA;                                             // [esp+0x18]
    const char *names[2] = {(const char *)0x009EFFA8,
                           (const char *)0x009EFFE0};             // [esp+0x20]/[0x24]

    do {
        // 00738430: allocate one 0x228-byte node.
        g_liveBlockCount++;                                       // 0x00EAF02C
        MinekartNode *node = (MinekartNode *)g_malloc(0x228);      // 0x00943374
        if (node != 0) {
            // 00738643: clear the leading words and set the two init fields.
            node->field00 = 0;                                    // +0x00
            node->field04 = 0;                                    // +0x04
            node->field08 = 0;                                    // +0x08
            node->field0C = 0;                                    // +0x0C
            node->field18 = 1;                                    // +0x18 (word)
            node->field1C = 0;                                    // +0x1C
        } else {
            // 0073844C: the two IAT callbacks and the diagnostic submit when
            // the allocation failed (the signatures are the IAT types).
            g_iat94365C((void *)0, (void *)0);                     // 0x0094365C
            g_iat9434CC((void *)0x00EAB8A0, (void *)0x00A10178,
                        0x228, g_liveBlockCount);                  // 0x009434CC
            g_iat943658(0, (void *)0x00EAB8A0, (void *)0x00A10168,
                        0x51000);                                 // 0x00943658
        }

        // 0073848E: publish the node in the owner array.
        *slot = node;
        if (node == 0)
            return;                                               // 007386C9 tail

        // 007384A0: selector and name for this node.
        u32 which = Sub738C90(0);                                  // 0x00738C90
        const char *name = names[which];

        // 007384AE: the model-name string [esp+0x28] (cap at [esp+0x3C]).
        GuestString modelName;
        modelName.capacity = 0xF;
        modelName.size = 0;
        modelName.data.sso[0] = 0;
        StringAssign(&modelName, name, (u32)strlen(name));          // 0x00404BA0

        // 007384DC: the suffix string [esp+0x44] from 0x009EFF7C (0x2B).
        GuestString suffix;
        suffix.capacity = 0xF;
        suffix.size = 0;
        suffix.data.sso[0] = 0;
        StringAssign(&suffix, (const char *)0x009EFF7C, 0x2B);      // 0x00404BA0

        // 007384FC: open the model file [esp+0x7C] and the texture file
        // [esp+0x60].
        GuestString modelFile;
        modelFile.capacity = 0xF;
        modelFile.size = 0;
        modelFile.data.sso[0] = 0;
        FilePathOpenerOpen(&modelFile, &modelName);                // 0x00806010

        GuestString texFile;
        texFile.capacity = 0xF;
        texFile.size = 0;
        texFile.data.sso[0] = 0;
        FilePathOpenerOpen(&texFile, &suffix);                      // 0x00806010

        // 00738552: hand the opened streams to the container setup (six stack
        // arguments; the sub-object arrives in ESI).
        Sub847AC0(node, (void *)0, 0, 0x46, 6, 1, 0);                  // 0x00847AC0

        // 00738574: release the four string frames (heap first when the
        // capacity is >= 0x10) and reset them to the empty SSO state.
        if (texFile.capacity >= 0x10) {
            g_liveBlockCount--;
            g_free(texFile.data.heap);                              // 0x00943480
        }
        texFile.capacity = 0xF;
        texFile.size = 0;
        texFile.data.sso[0] = 0;
        if (modelFile.capacity >= 0x10) {
            g_liveBlockCount--;
            g_free(modelFile.data.heap);
        }
        modelFile.capacity = 0xF;
        modelFile.size = 0;
        modelFile.data.sso[0] = 0;
        if (suffix.capacity >= 0x10) {
            g_liveBlockCount--;
            g_free(suffix.data.heap);
        }
        suffix.capacity = 0xF;
        suffix.size = 0;
        suffix.data.sso[0] = 0;
        if (modelName.capacity >= 0x10) {
            g_liveBlockCount--;
            g_free(modelName.data.heap);
        }
        modelName.capacity = 0xF;
        modelName.size = 0;
        modelName.data.sso[0] = 0;

        // 007385FD: flag the node inside the two render objects.
        if (node->field00 != 0) {
            ((u8 *)(uintptr_t)node->field00)[0x14C] = 1;            // 00738613
            if (node->field00 != 0)
                ((u8 *)(uintptr_t)node->field00)[0x366] = 1;        // 00738623
        }

        // 0073862A: commit through the owner's +0x08 render object.
        u8 *ownerInner = (u8 *)(uintptr_t)((u8 *)owner)[0x08];
        u32 last = 0;                     // the EAX carried between the slots
        if (*(u32 *)ownerInner != 0) {
            void *obj = *(void **)ownerInner;
            void (*slot100)(void *) = *(void (**)(void *))(*(u8 **)obj + 0x100);
            slot100(obj);
        }
        if (node->field00 != 0) {
            void *obj = (void *)(uintptr_t)node->field00;
            void (*slotFC)(void *, u32) = *(void (**)(void *, u32))(*(u8 **)obj + 0xFC);
            slotFC(obj, last);
        }
        if (*(u32 *)ownerInner != 0) {
            void *obj2 = *(void **)ownerInner;
            void (*slot108)(void *) = *(void (**)(void *))(*(u8 **)obj2 + 0x108);
            slot108(obj2);
        } else {
            // 00738688: fldz / fstp [esp+0x10].
            last = 0;
        }

        // 0073868A: fld [esp+0x10]; slot 0x104 receives it as a float. The
        // value is the x87 result of the slot above, not established here.
        float scale = *(float *)&last;
        if (node->field00 != 0) {
            void *obj = (void *)(uintptr_t)node->field00;
            void (*slot104)(void *, float) = *(void (**)(void *, float))(*(u8 **)obj + 0x104);
            slot104(obj, scale);
        }

        // 007386A6: fild [esp+0x18]; slot 0x24 on the node's +0x08 object.
        void *sub = (void *)(uintptr_t)node->field08;
        float asFloat = (float)(s32)counter;      // fild dword / fstp dword
        void (*slot24)(void *, float) = *(void (**)(void *, float))(*(u8 **)sub + 0x24);
        slot24(sub, asFloat);

        // 007386BA: fld1; slot 0x14 on the same object.
        float one = 1.0f;                         // fld1 / fstp dword
        void (*slot14)(void *, float) = *(void (**)(void *, float))(*(u8 **)sub + 0x14);
        slot14(sub, one);

        // 007386C9: advance the slot pointer and the counter.
        slot++;
        counter += 0xA;
    } while (counter < 0x1E);
}
}
