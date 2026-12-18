// clTaskBaseCont9.cpp - see include/mkdx/core/clTaskBaseCont9.h.
//
// Continuation of the clTaskBase group (cont-task9-cltask, B09-core). Each
// function carries its @lift VA and the measured shape annotations; the
// reconstruction keeps the guest's exact compare signedness, field widths and
// uninitialised values.
#include "mkdx/core/clTaskBaseCont9.h"
#include "mkdx/core/clTaskBase.h"
#include "mkdx/core/clTaskBaseCont8.h"
#include "mkdx/core/clTaskBaseCont.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// 00721A40 - clTipsAnimationTask constructor (RTTI clTipsAnimationTask,
// vtable 0x009EE9AC, 0x1C8 bytes; called by 0x00723820 after
// operator new(0x1C8)).
//
// It runs the clTaskBase construction (base vtable 0x00A101D0, kind 0x0C,
// intrusive link into [g_taskManager+8] at +0x90/+0x94), installs the
// clTipsAnimationTask vtable, clears the animation fields, builds the two
// embedded sprite-animation maps and loads three textures: the UI-manager pair
// into +0x70/+0x74 and TextureResource objects from
// common_tex/tex/tips_load.pac (+0x78) and common_tex/tex/tips_limit.pac
// (+0x80). It then reads MenuParam/data/TipsSetting.bin into a local container,
// fills the 0x1C-byte record vector at +0x188 and the 8-byte pair vector at
// +0x198, and latches the +0x54/+0x55 flags from the settings mode. Returns
// the object.
//
// The inlined std::vector::push_back bodies (aliasing check, reallocation
// through GrowVector::Grow / 0x007A27E0) are kept because their call targets
// and field writes are part of the guest behaviour.
// ---------------------------------------------------------------------------
// @lift 00721A40
// @this ebx ([ebp+8] object)
// @class clTipsAnimationTask
// @branches 54
// @indirect 6
// @extra 0x0 (zero-offset vtable stores),0x48 (float-only store),0x88,0x100 (lea-only subobject addresses)
clTipsAnimationTask *clTipsAnimationTask::Init_9EE9AC(void *mem)
{
    clTipsAnimationTask *self = (clTipsAnimationTask *)mem;

    // ---- clTaskBase construction and task-manager link --------------------
    self->vtable = (void *)0x00A101D0;
    self->kind = 0x0C;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;
    {
        TaskListSet *owner = (TaskListSet *)((u32 *)g_taskManager)[2];
        if (owner->head90 == 0)
            owner->head90 = (u32)self;
        if (owner->tail94 != 0) {
            *(u32 *)(owner->tail94 + 0x10) = (u32)self;
            self->field0C = owner->tail94;
        }
        owner->tail94 = (u32)self;
    }

    // ---- clTipsAnimationTask vtable and field clear ----------------------
    self->vtable = (void *)0x009EE9AC;
    self->nameCapacity = 0x0F;
    self->nameLength = 0;
    self->nameBuf[0] = 0;
    self->timer48 = 0.0f;
    self->p_sprite0 = 0;
    self->p_sprite1 = 0;
    self->state40 = 0;
    self->flags44 = 0;
    self->flag46 = 0;
    self->frameIndex = 0;
    self->flags54 = 0;
    self->frameCount = 0;
    self->mode5C = 2;
    self->flags60 = 0;
    self->timeLo = 0;
    self->timeHi = 0;
    self->p_tex0 = 0;
    self->p_tex0Ref = 0;
    self->p_tex1 = 0;
    self->p_tex1Ref = 0;
    self->p_tex2 = 0;
    self->p_tex2Ref = 0;
    Sub402A20(&self->anime0);
    Sub402A20(&self->anime1);
    self->field178 = 0xFFFFFFFF;
    self->field17C = 0;
    self->field180 = 0xFFFFFFFF;
    self->field184 = 0;
    self->vec0Begin = 0;
    self->vec0End = 0;
    self->vec0Cap = 0;
    self->vec1Begin = 0;
    self->vec1End = 0;
    self->vec1Cap = 0;
    self->vec2Begin = 0;
    self->vec2End = 0;
    self->vec2Cap = 0;
    self->p_buf = 0;
    self->bufCount = 0;
    self->bufCap = 0;

    // ---- +0x70/+0x74: UI-manager texture pair ----------------------------
    // [ebp-0xAC]/[ebp-0xA8] are the 8-byte out slot; the lookup fills
    // {object, control}. The reference is taken, the old pair is released
    // (object through vtable slot 0 with argument 1, control block through
    // [g_freeObjectFn] once both words are zero), then the temporary is
    // released the same way.
    {
        u32 slot[2];
        Sub798320((void *)g_uiManager, slot);
        u32 *newRef = (u32 *)slot[1];
        u32 newObj = slot[0];
        if (newRef != 0)
            ++*newRef;
        u32 *oldRef = (u32 *)self->p_tex0Ref;
        u32 oldObj = self->p_tex0;
        self->p_tex0 = newObj;
        self->p_tex0Ref = (u32)newRef;
        if (oldRef != 0) {
            if (--*oldRef == 0) {
                if (oldObj != 0) {
                    // vtable slot 0 of the object, argument 1, this in ecx.
                    void **vt = *(void ***)oldObj;
                    ((void (*)(u32, u32))vt[0])(oldObj, 1);
                }
                if (*oldRef == 0 && oldRef[1] == 0) {
                    --g_objectCount;
                    ((void (*)(u32 *))g_freeObjectFn)(oldRef);
                }
            }
        }
        if (newRef != 0) {
            if (--*newRef == 0) {
                if (newObj != 0) {
                    void **vt = *(void ***)newObj;
                    ((void (*)(u32, u32))vt[0])(newObj, 1);
                }
                if (*newRef == 0 && newRef[1] == 0) {
                    --g_objectCount;
                    ((void (*)(u32 *))g_freeObjectFn)(newRef);
                }
            }
        }
    }

    // ---- +0x78: TextureResource from common_tex/tex/tips_load.pac --------
    {
        void **target = (void **)&self->p_tex1;
        u32 nameStr[6] = {0, 0, 0, 0, 0, 0};   // [ebp-0x30] std::string
        u32 flagsA0 = 0;                       // [ebp-0xA0]
        u32 *resource = (u32 *)OperatorNew(0x44);
        void *resourceInit = 0;
        if (resource != 0) {
            Sub402890(nameStr, (const void *)0x009EE948);
            const void *name = (nameStr[5] >= 0x10) ? (const void *)nameStr[0]
                                                   : (const void *)nameStr;
            flagsA0 |= 1;
            resource[0] = 0x00A1019C;   // FileResource vtable
            resource[1] = 0;
            resource[2] = 0;
            resource[8] = 0x0F;
            resource[7] = 0;
            *((u8 *)resource + 0xC) = 0;
            *((u8 *)resource + 0x28) = 0;
            if (name != 0)
                Sub830FD0(resource, name);
            resource[0xF] = 0;
            resource[0x10] = 0;
            resource[0] = 0x009B90FC;   // TextureResource vtable
            resourceInit = resource;
        }
        Sub886910(resourceInit, target);
        if (flagsA0 & 1) {
            flagsA0 &= ~1u;
            if (nameStr[5] >= 0x10) {
                --g_objectCount;
                ((void (*)(u32))g_freeObjectFn)(nameStr[0]);
            }
        }
    }

    // ---- +0x80: TextureResource from common_tex/tex/tips_limit.pac -------
    {
        void **target = (void **)&self->p_tex2;
        u32 nameStr[6] = {0, 0, 0, 0, 0, 0};   // [ebp-0x30]
        u32 flagsA0 = 0;
        u32 *resource = (u32 *)OperatorNew(0x44);
        void *resourceInit = 0;
        if (resource != 0) {
            Sub402890(nameStr, (const void *)0x009EE968);
            const void *name = (nameStr[5] >= 0x10) ? (const void *)nameStr[0]
                                                   : (const void *)nameStr;
            flagsA0 |= 2;
            resource[0] = 0x00A1019C;
            resource[1] = 0;
            resource[2] = 0;
            resource[8] = 0x0F;
            resource[7] = 0;
            *((u8 *)resource + 0xC) = 0;
            *((u8 *)resource + 0x28) = 0;
            if (name != 0)
                Sub830FD0(resource, name);
            resource[0xF] = 0;
            resource[0x10] = 0;
            resource[0] = 0x009B90FC;
            resourceInit = resource;
        }
        Sub886910(resourceInit, target);
        if (flagsA0 & 2) {
            flagsA0 &= ~2u;
            if (nameStr[5] >= 0x10) {
                --g_objectCount;
                ((void (*)(u32))g_freeObjectFn)(nameStr[0]);
            }
        }
    }

    // ---- embedded sprite-animation maps and mode --------------------------
    UiAssetLoader(&self->anime0, (const char *)0x009EE988);   // "tips"
    UiAssetLoader(&self->anime1, (const char *)0x009EE990);   // "load"
    u32 mode = Sub722A90(self);

    // ---- TipsSetting.bin records -----------------------------------------
    // The local container at [ebp-0x9C] is zero-initialised field by field,
    // loaded by 0x433F80 (path in ecx, container in edx) and destroyed by
    // Sub8494D0 at the end.
    TipsSetting settings;
    settings.ts1C = 0;
    settings.ts20 = 0;
    settings.ts00 = 0;
    settings.ts04 = 0;
    settings.ts08 = 0;
    settings.tsFlag10 = 0;
    settings.ts14 = 0;
    settings.ts18 = 0;
    settings.ts28 = 0;
    settings.tsRecordBase = 0;
    settings.ts60 = 0;
    Memset((u8 *)&settings + 0x2C, 0, 0x30);
    Sub433F80(&settings, (const void *)0x009A4C74);
    self->field4C9 = settings.tsRecordCount;
    u8 *record = settings.tsRecordBase ? (u8 *)(settings.tsRecordBase + 0x30) : 0;
    for (u32 n = settings.tsRecordCount; n != 0; --n) {
        TipsRecord rec = {0, 0, 0, 0, 0, 0, 0, 0};
        u32 *src = (u32 *)record;
        rec.w0 = src[0];
        rec.w1 = src[1];
        rec.w2 = src[2];
        rec.w3 = src[3];
        rec.w4 = src[4];
        rec.w5 = src[5];
        rec.tail = (mode <= 0xD && record[mode + 0xA] == 0xFF) ? 1 : 0;

        // std::vector<TipsRecord>::push_back, inlined (element size 0x1C):
        // aliasing-safe when the value address lies in [begin, end), capacity
        // growth through GrowVector::Grow on &vec0Begin.
        bool aliases = (u32)&rec >= self->vec0Begin && (u32)&rec < self->vec0End;
        u32 index = aliases ? (u32)((u8 *)&rec - (u8 *)self->vec0Begin) / 0x1C : 0;
        if (self->vec0End == self->vec0Cap)
            ((GrowVector *)&self->vec0Begin)->Grow();
        {
            u32 *dst = (u32 *)self->vec0End;
            const u32 *from = aliases ? (const u32 *)(self->vec0Begin + index * 0x1C)
                                     : (const u32 *)&rec;
            if (dst != 0)
                for (int k = 0; k < 7; ++k)
                    dst[k] = from[k];
        }
        self->vec0End += 0x1C;
        record += 0x18;
    }

    // ---- 8-byte pair vector at +0x198 -------------------------------------
    // [ebp-0xA0] has walked past the record array and now points at the
    // 8-byte pairs that follow it; pairCount of them are appended with the
    // same aliasing-safe inlined push_back (growth through 0x7A27E0).
    if (settings.tsPairCount != 0) {
        u32 cursor = (u32)record;    // [ebp-0xA0]
        for (u32 i = 0; i < settings.tsPairCount; ++i, cursor += 8) {
            bool aliases = cursor >= self->vec1Begin && cursor < self->vec1End;
            u32 index = aliases ? (cursor - self->vec1Begin) / 8 : 0;
            if (self->vec1End == self->vec1Cap) {
                u32 size = (self->vec1End - self->vec1Begin) / 8;
                if (size > 0x1FFFFFFE)
                    Sub8B2BC6((void *)0x0099C72C);
                u32 capacity = (self->vec1Cap - self->vec1Begin) / 8;
                u32 needed = size + 1;
                if (needed > capacity) {
                    u32 half = capacity >> 1;
                    u32 newCapacity = (0x1FFFFFFF - half >= capacity) ? capacity + half : 0;
                    if (newCapacity < needed)
                        newCapacity = needed;
                    Sub7A27E0(&self->vec1Begin, newCapacity);
                }
            }
            {
                u32 *dst = (u32 *)self->vec1End;
                const u32 *from = (const u32 *)(aliases ? self->vec1Begin + index * 8
                                                       : cursor);
                if (dst != 0) {
                    dst[0] = from[0];
                    dst[1] = from[1];
                }
            }
            self->vec1End += 8;
        }
    }

    // ---- flag latch -------------------------------------------------------
    if (g_bootManagerC != 0 && *(u32 *)(g_bootManagerC + 0x3C) == 0x38)
        self->flag55 = 1;
    if (mode != 0xD && self->flag55 == 0)
        *(u8 *)&self->flags54 = 1;

    Sub8494D0(&settings);
    return self;
}
// ---------------------------------------------------------------------------
// 006D2B30 - clItemBase constructor (RTTI clItemBase, vtable 0x009DE6F4,
// 97 slots; `ret 0x14` = this + 4 stack arguments).
//
// Runs the clTaskBase construction (base vtable 0x00A101D0, kind 7,
// field08 2, link into [g_taskManager+8] at +0x54/+0x58), installs the
// iHasCollision subobject vtable at +0x1C and initialises the second
// subobject at +0x20, then the clItemBase vtable pair 0x009DE6F4/0x009DE87C/
// 0x009DE894, the id/param fields, the array headers at +0x108/+0x128, the
// +0x148 subobject, the floats, four update-queue nodes, and the item
// parameter pointers. Arguments: +8 object, +0xC item id, +0x10 owner,
// +0x14 and +0x18 mode bytes.
//
// The four update-node registrations share one body (kind, callback and
// queue-list offset differ), kept as a local lambda so every call target and
// global stays in this body.
// ---------------------------------------------------------------------------
// @lift 006D2B30
// @this esi ([ebp+8] object)
// @class clItemBase
// @branches 53
// @indirect 3
// @extra 0x0 (zero-offset vtable stores),0x20 (lea-only subobject),0x94,0x98,0x9C,0xA0,0xA4,0xA8,0xAC,0xB0,0xB4,0xB8,0xBC,0xC0,0xC4,0xC8,0xCC,0xD0,0xD4,0xD8,0x180,0x184,0x188,0x18C,0x190,0x194,0x198,0x19C,0x1A0,0x1A8,0x1AC,0x1B4,0x1B8 (float-only stores),0x108,0x10C,0x11C,0x120,0x128,0x12C,0x13C,0x140,0x148 (lea-only blocks)
clItemBase *clItemBase::Init_9DE6F4(void *mem, u32 itemId, u32 owner, u8 modeDD, u8 modeDE)
{
    clItemBase *self = (clItemBase *)mem;

    // ---- clTaskBase construction and task-manager link (+0x54/+0x58) ------
    self->vtable = (void *)0x00A101D0;
    self->kind = 7;
    self->field08 = 2;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;
    {
        TaskListSet *ownerList = (TaskListSet *)((u32 *)g_taskManager)[2];
        if (ownerList->head54 == 0)
            ownerList->head54 = (u32)self;
        if (ownerList->tail58 != 0) {
            *(u32 *)(ownerList->tail58 + 0x10) = (u32)self;
            self->field0C = ownerList->tail58;
        }
        ownerList->tail58 = (u32)self;
    }

    // ---- subobjects: iHasCollision gate at +0x1C, +0x20 block -------------
    self->collisionGate = 0x009BE654;         // iHasCollision vtable
    Sub405A20(&self->sub20);

    // ---- field clear -----------------------------------------------------
    self->itemId = itemId;                    // [ebp+0xC]
    self->itemIdResolved = 0xFFFFFFFF;
    self->itemState58 = 0xFFFFFFFF;
    self->itemState5C = 0xFFFFFFFF;
    self->itemState60 = 0xFFFFFFFF;
    self->vtable = (void *)0x009DE6F4;        // clItemBase
    self->collisionGate = 0x009DE87C;         // iHasCollision vtable
    *(u32 *)((u8 *)self + 0x20) = 0x009DE894;
    self->gateState = 0;
    self->activeState = 0;
    self->flags6C = 0;
    self->flags70 = 0;
    self->flags74 = 0;
    self->flags78 = 0;
    self->effectInstance = 0;
    self->resourcePtr = 0;
    self->instanceId = ++g_instanceCounter;
    self->owner68 = owner;                   // [ebp+0x10]
    self->f94 = 0.0f;
    self->f98 = 0.0f;
    self->f9C = 0.0f;
    self->fA0 = 0.0f;
    self->fA4 = 0.0f;
    self->fA8 = 0.0f;
    self->fAC = 0.0f;
    self->fB0 = 0.0f;
    self->fB4 = 0.0f;
    self->flagDD = modeDD;                   // [ebp+0x14]
    self->fB8 = 1.0f;
    self->flagDE = modeDE;                   // [ebp+0x18]
    self->fBC = 0.0f;
    self->flagDC = 0;
    self->fC0 = g_const992668;               // -1.0f
    self->flagsDF = 1;
    self->flagE3 = 0;
    self->effectHandle = 0;
    self->fC4 = 0.0f;
    self->stateE8 = 0;
    self->fC8 = 0.0f;
    self->stateEC = 0x21;
    self->paramPtr = 0;
    self->fCC = 1.0f;
    self->paramTablePtr = 0;
    self->fD0 = g_constA17780;               // 17.0f
    self->effectPtr = 0;
    self->resource100 = 0;
    self->resource104 = 0;
    self->fD4 = 1.0f;
    self->fD8 = 1.0f;

    // ---- array headers at +0x108 and +0x128 ------------------------------
    // Each is {type 0x186, data, 0, size, capacity}; capacity 0xF with the
    // SSO byte cleared, and the heap buffer's first byte cleared when the
    // capacity is at least 0x10. Reached only through lea in the guest.
    {
        u8 *array = (u8 *)self + 0x108;
        *(u32 *)(array + 0x18) = 0x0F;
        *(u32 *)(array + 0x14) = 0;
        array[4] = 0;
        *(u32 *)array = 0x186;
        *(u32 *)(array + 0x14) = 0;
        if (*(u32 *)(array + 0x18) >= 0x10)
            *(u8 *)(*(u32 *)(array + 4)) = 0;
    }
    {
        u8 *array = (u8 *)self + 0x128;
        *(u32 *)(array + 0x18) = 0x0F;
        *(u32 *)(array + 0x14) = 0;
        array[4] = 0;
        *(u32 *)array = 0x186;
        *(u32 *)(array + 0x14) = 0;
        if (*(u32 *)(array + 0x18) >= 0x10)
            *(u8 *)(*(u32 *)(array + 4)) = 0;
    }

    // ---- +0x148 subobject ------------------------------------------------
    {
        u8 *sub = (u8 *)self + 0x148;
        *(u32 *)(sub + 0x04) = 0;
        *(u32 *)(sub + 0x08) = 0;
        *(u32 *)(sub + 0x0C) = 0x00876500;
        *(u8 *)(sub + 0x10) = 0;
        *(u32 *)(sub + 0x00) = 0x009B3B00;
        *(u32 *)(sub + 0x20) = 0x00876500;
        *(u32 *)(sub + 0x18) = 0;
        *(u32 *)(sub + 0x1C) = 0;
        *(u8 *)(sub + 0x24) = 0;
        *(u32 *)(sub + 0x14) = 0x009B3708;
        *(u8 *)(sub + 0x28) = 0;
        *(u32 *)(sub + 0x2C) = 0xFFFFFFFF;
        *(u32 *)(sub + 0x30) = 0;
    }

    // ---- floats at +0x180..+0x1B8 (x87 held 1.0 then 0.0) -----------------
    self->f180 = 1.0f;
    self->f184 = 1.0f;
    self->f188 = 1.0f;
    self->field17C = 0xFFFFFFFF;
    self->field1A4 = 0;
    self->f1A8 = 0.0f;
    self->field1B0 = 0;
    self->f1AC = 0.0f;
    self->field1B2 = 0;
    self->field1BC = 0;
    self->f1B4 = 1.0f;
    self->f1B8 = 1.0f;

    // ---- four update-queue nodes -----------------------------------------
    // Node: {kind, 0, 0, 0, owner=self, callback, 1}; linked into
    // [[g_updateQueueRoot]+4] at listOffset/listOffset+4.
    auto registerUpdateNode = [&](u32 kind, u32 callback, u32 listOffset) -> u32 {
        u32 node = (u32)OperatorNew(0x1C);
        if (node == 0)
            return 0;
        *(u32 *)(node + 0x00) = kind;
        *(u32 *)(node + 0x04) = 0;
        *(u32 *)(node + 0x08) = 0;
        *(u32 *)(node + 0x0C) = 0;
        *(u32 *)(node + 0x10) = (u32)self;
        *(u32 *)(node + 0x14) = callback;
        *(u32 *)(node + 0x18) = 1;
        if (g_updateQueueRoot == 0)
            return node;
        u8 *queue = (u8 *)*(u32 *)(g_updateQueueRoot + 4);
        u32 *head = (u32 *)(queue + listOffset);
        if (*head == 0)
            *head = node;
        u32 prev = *(u32 *)(queue + listOffset + 4);
        if (prev != 0) {
            *(u32 *)(prev + 0x0C) = node;
            *(u32 *)(node + 0x08) = prev;
        }
        *(u32 *)(queue + listOffset + 4) = node;
        return node;
    };
    self->handler1 = registerUpdateNode(4, 0x0061A650, 0x200);
    self->handler2 = registerUpdateNode(9, 0x0061A640, 0x480);
    self->handler3 = registerUpdateNode(0x0D, 0x0061A650, 0x680);
    self->handler4 = registerUpdateNode(0x0A, 0x0061A660, 0x500);

    // ---- item parameter pointers -----------------------------------------
    if (owner != 0)
        self->paramTablePtr = ((*(u32 *)(owner + 0x38C) * 3) << 4) +
                              *(u32 *)(g_eventOwner + 0x138);
    if (self->flagDD != 0) {
        u32 id = Sub6CE390();
        self->itemIdResolved = id;
        self->paramPtr = id + *(u32 *)(g_eventOwner + 0x140);
        if (g_eventOwner != 0 && self->owner68 != 0 &&
            *(u8 *)(*(u32 *)(*(u32 *)self->owner68) + 0x78) != 0) {
            void **vt = *(void ***)self->owner68;
            ((void (*)(void *))vt[0x1E])((void *)self->owner68);   // thiscall: owner in ecx
            u32 index = self->itemId;
            u32 target = self->owner68;
            u32 table = *(u32 *)(g_eventOwner + 0x140);
            self->paramPtr = index * 0x58 + table;
            u32 obj = *(u32 *)(target + 0xC40);
            u32 result = Sub6CECD0((void *)obj);
            if (result > 1) {
                u32 n = index * 3;
                self->speedPtr = *(u32 *)(g_eventOwner + 0x158) + n * 4;
            }
        }
    } else if (self->flagDE != 0) {
        u32 index = self->itemId;
        if (index == 0x50)
            index = 0x6D;
        self->itemIdResolved = index;
        self->paramPtr = index * 0x58 + *(u32 *)(g_eventOwner + 0x140);
        if (g_eventOwner != 0 && self->owner68 != 0 &&
            *(u8 *)(*(u32 *)(*(u32 *)self->owner68) + 0x78) != 0) {
            void **vt = *(void ***)self->owner68;
            ((void (*)(void *))vt[0x1E])((void *)self->owner68);   // thiscall: owner in ecx
            u32 result = Sub6CECD0((void *)*(u32 *)(self->owner68 + 0xC40));
            if (result > 1) {
                u32 n = self->itemId * 3;
                self->speedPtr = *(u32 *)(g_eventOwner + 0x158) + n * 4;
            }
        }
    } else {
        u32 index = self->itemId;
        self->paramPtr = index * 0x58 + *(u32 *)(g_eventOwner + 0x140);
        if (g_eventOwner != 0 && self->owner68 != 0 &&
            *(u8 *)(*(u32 *)(*(u32 *)self->owner68) + 0x78) != 0) {
            void **vt = *(void ***)self->owner68;
            ((void (*)(void *))vt[0x1E])((void *)self->owner68);   // thiscall: owner in ecx
            u32 result = Sub6CECD0((void *)*(u32 *)(self->owner68 + 0xC40));
            if (result > 1) {
                u32 n = index * 3;
                self->speedPtr = *(u32 *)(g_eventOwner + 0x158) + n * 4;
            }
        }
    }

    // ---- parameter index from the 9-entry table at [[+0x68]+0xC40] --------
    if (self->owner68 != 0 && *(u32 *)(self->owner68 + 0xC40) != 0) {
        u32 table = *(u32 *)(self->owner68 + 0xC40);
        u32 id = self->itemIdResolved;
        if ((s32)id < 0)
            id = self->itemId;
        if (id == 0x83) {
            self->itemParamIndex = 1;
        } else {
            u32 entry = 0;
            for (u32 i = 0; i < 9; ++i) {
                if (*(u32 *)(table + 4 + i * 0x10) == id) {
                    entry = *(u32 *)(table + 4 + i * 0x10 + 8);
                    break;
                }
            }
            self->itemParamIndex = entry;
        }
    }

    // ---- per-handle float selection into +0xD0 ---------------------------
    if (self->paramPtr != 0 && self->owner68 != 0) {
        u32 obj = self->owner68;
        Sub6D5820(self);
        self->fC4 = Sub6D5820(self);     // x87 result stored to +0xC4
        self->fCC = *(float *)(obj + 0x0C);
        u32 source = self->paramPtr;
        switch (g_handleIndex) {
        case 0:
        case 3:
            self->fD0 = *(float *)source;
            break;
        case 1:
        case 4:
            self->fD0 = *(float *)(source + 0x04);
            break;
        case 2:
        case 5:
            self->fD0 = *(float *)(source + 0x08);
            break;
        default:
            self->fD0 = *(float *)source;
            break;
        }
    }
    if (self->speedPtr != 0)
        self->fD0 += *(float *)self->speedPtr;

    // ---- tail: vectors, subobject state, parameter scaling ---------------
    self->fAC = 0.0f;
    self->fB0 = 1.0f;
    self->fB4 = 0.0f;
    Sub8EF8D0();
    *(u8 *)((u8 *)self + 0x148 + 0x28) = 1;
    *(u32 *)((u8 *)self + 0x148 + 0x30) = 1;
    self->fD8 = g_animTimeBase;
    self->f18C = 0.0f;
    self->f190 = 0.0f;
    self->f194 = 0.0f;
    self->f198 = 0.0f;
    self->f19C = 0.0f;
    self->f1A0 = 0.0f;
    if (self->paramPtr != 0 && self->paramTablePtr != 0) {
        u32 index = *(u8 *)(self->paramPtr + 0x56);
        self->fB8 = *(float *)(self->paramTablePtr + index * 4 + 0x08) *
                    *(float *)(self->paramPtr + 0x10);
    }

    return self;
}
// ---------------------------------------------------------------------------
// 00770D80 - per-frame system update ([ebp+8] context object, [ebp+0xC] frame
// delta, `ret 8`). It touches many different singletons through the same
// registers (esi/edi/ebx are reloaded per block), so there is no single
// `this`: L1-L3 of the self-check cannot be attributed to one class and are
// marked manual; the branch/indirect counts are still checked.
//
// High level: flush the scale-source entries, run the device/boot state
// machines, step the task managers, update the renderer scale factors, latch
// the scene/context state bytes and finally start/stop the frame services.
// Every block keeps the exact compare signedness of the lift.
// ---------------------------------------------------------------------------
// @lift 00770D80
// @check manual
// @note no single this register: many singletons share esi/edi/ebx
// @branches 68
// @indirect 9
void Sub770D80(TaskUpdateContext *ctx, float delta)
{
    // Singletons cached by the guest prologue; kept in locals because the
    // guest keeps using the saved values after calls.
    u32 taskManager = g_taskManager;           // [ebp-0x2C]
    u32 renderState = g_renderState;            // [ebp-0x28]
    u32 bootSingleton = g_bootSingleton;       // [ebp-0x1C]
    u32 mgr2A40 = g_mgrEC2A40;                  // [ebp-0x24]
    u32 taskManagerList = g_taskManagerList;    // [ebp-0x30]
    u32 deviceTableD4 = g_deviceTableD4;        // [ebp-0x10]
    u32 mgr387C = g_mgrEC387C;                  // [ebp-0x34]
    u32 stringTable = *(u32 *)0x00AAAC3C;        // [ebp-8]
    u32 scaleSource = g_scaleSource;            // [ebp-4]
    u32 deviceContext = g_deviceContext;        // [ebp-0x18]
    u32 bootMgr3734 = g_bootMgrEC3734;          // [ebp-0x20]
    u32 mgr29EC = g_renderSingletonB;           // [ebp-0x14]

    if (g_sceneRoot != 0) {
        *(u16 *)(g_sceneRoot + 0x44A6) = 0;
        *(u8 *)(g_sceneRoot + 0x44A8) = 0;
    }
    if (g_flagEC3888 == 0 && *(u8 *)(scaleSource + 0x50) != 0)
        ((TaskListOwner *)scaleSource)->ClearEntries();
    g_flagEC3888 = *(u8 *)(scaleSource + 0x50);

    {
        u32 owner = g_queueEC29F4;
        void **vt = *(void ***)owner;
        ((void (*)(u32))vt[2])(owner);          // thiscall on the queue owner
    }

    // The frame delta is rescaled and clamped against g_constA8CFE4.
    delta = delta * (float)g_effectScaleD;
    {
        // fcom/fnstsw/parity idiom: min(delta, g_constA8CFE4); NaN keeps delta.
        float clamped = (g_constA8CFE4 < delta) ? g_constA8CFE4 : delta;
        ctx->field04 = clamped;
    }

    if (*(u8 *)(g_deviceStatus + 0x34) != 0)
        Sub771A60();
    else
        Sub7717D0();

    if (g_flagEC3880 != 0)
        ((clTaskBase *)g_flagEC3880)->StepState();

    if (g_deviceSub != 0)
        Sub4019E0();

    if (*(u8 *)(g_deviceStatus + 0x35) != 0) {
        bool ready = true;
        if (g_deviceContextAlt != 0)
            ready = *(u8 *)(*(u32 *)g_deviceContextAlt + 0xCDC) == 0;
        if (ready && g_deviceSub != 0 && g_wordEC2A10 != 0)
            ((clTaskBase *)g_wordEC2A10)->StepBootState();
    }

    AccumulateFrameTime();

    // ---- renderer scale factors ------------------------------------------
    {
        u32 dev = g_deviceContext;
        u32 inner = *(u32 *)(dev + 0x3C);
        if (*(u8 *)(inner + 0x9C8) != 0) {
            Sub84BDF0((void *)(inner + 0x9D0));
            u32 offset = Sub8F1A20();
            // one stack argument; the 0x9D8 value is in edx at the call
            ((clTaskBase *)inner)->ClampPair(*(u32 *)(inner + 0x9DC) + offset);
        }
        u32 renderer = *(u32 *)(dev + 0x3C);
        u32 divisor = *(u32 *)(renderer + 0x370);      // [ebp-0x18]
        if ((s32)divisor > 0)
            *(float *)(renderer + 0x37C) =
                (float)*(s32 *)(renderer + 0x374) / (float)divisor;
        divisor = *(u32 *)(renderer + 0x08);
        if ((s32)divisor > 0)
            *(float *)(renderer + 0x14) =
                (float)*(s32 *)(renderer + 0x0C) / (float)divisor;
    }

    Sub5F9190(delta);
    Sub608A90((void *)stringTable);
    ((clTaskBase *)bootSingleton)->StepTaskState();
    ((clTaskBase *)bootMgr3734)->DispatchPhaseHandler();
    ((clTaskBase *)mgr2A40)->UpdatePackedSlots();   // pushed value not consumed

    if (*(u32 *)(renderState + 8) != 4) {
        // ---- device went active ------------------------------------------
        u8 bl = 0;
        if (*(u8 *)(deviceContext + 0x1A1) != 0 || ctx->field09 != 0) {
            ctx->field09 = 1;
            bl = 1;
        }
        if (ctx->field0A != bl) {
            if (bl != 0) {
                u32 boot = g_bootManagerB;
                *(u8 *)0x00A5C33E = 0;
                if (boot != 0) {
                    u32 node = *(u32 *)(boot + 0x14);
                    if (*(u8 *)(node + 0xE14) != 0 && *(u8 *)(node + 0xE20) == 0) {
                        *(u32 *)(node + 0xE24) = 1;
                        u32 obj = *(u32 *)(node + 0xDF8);
                        u32 fn = *(u32 *)(obj + 0x14);
                        u32 unused = g_tableA9C6CC;   // loaded, not consumed here
                        (void)unused;
                        ((void (*)(u32, u32))fn)(node + 0xDF8, 1);   // this = &node->df8
                        *(u8 *)(node + 0xE20) = 1;
                    }
                }
            }
            ctx->field0A = bl;
        }
        if (bl != 0) {
            bool proceed = true;
            u32 node = *(u32 *)taskManagerList;
            if (node != 0) {
                u32 vt = *(u32 *)node;
                u32 fn = *(u32 *)(vt + 0x10);
                if (((u32 (*)(u32))fn)(node) != 0)
                    proceed = false;
            }
            if (proceed) {
                Sub7238A0();
                *(u16 *)0x00EBBC44 = 0;
            if (g_counterEBBC40 != 0) {
                    u32 obj = *(u32 *)g_counterEBBC40;
                    void **vt = *(void ***)obj;
                    ((void (*)(u32, u32))vt[0])(g_counterEBBC40, 1);
                    g_counterEBBC40 = 0;
                }
                if (g_bootManagerB != 0) {
                    Sub7A3590((void *)(*(u32 *)(g_bootManagerB + 0x14) + 0xD94));
                    Sub78BEC0((void *)*(u32 *)(g_bootManagerB + 0x20));
                }
                *(u32 *)(renderState + 0x0C) = 4;
                ctx->field09 = 1;
            }
        }
    } else {
        // ---- device already active: latch the state bytes ----------------
        u8 bl = 1;
        if (*(u8 *)(deviceContext + 0x1A1) == 0 || ctx->field09 == 0) {
            ctx->field09 = 0;
            bl = 0;
        }
        if (ctx->field0A != bl) {
            if (bl == 0 && g_sceneAlt != 0)
                Sub806CE0(1);
            ctx->field0A = bl;
        }
        if (bl == 0 && g_sceneAlt != 0 && *(u8 *)(g_sceneAlt + 0x210) != 0) {
            Sub806CE0(0);
            ((clTaskBase *)stringTable)->SyncRenderState();
            u32 stamp = ctx->field0C;
            u32 base = g_bootFlagEAFA00;
            *(u32 *)(renderState + 0x0C) = (stamp != base) ? 8 : 2;
            ctx->field0C = base;
            ctx->field09 = bl;
            *(u8 *)(g_sceneRoot + 0x44A5) = bl;
            *(u8 *)0x00A5C33E = bl;
        }
    }

    if (g_deviceObject != 0)
        Sub461890();
    Sub71BB70();

    // ---- one-shot dispatch on the frame services -------------------------
    bool dispatchBoot = false;
    {
        u32 sys = g_systemFlags;
        if (*(u8 *)(sys + 0x78) != 0 && *(u8 *)(*(u32 *)(sys + 0x90) + 0x38) != 0) {
            Sub4B8C30();
            if (*(u8 *)(*(u32 *)(sys + 0xA0) + 0x40) != 0 && *(u8 *)(sys + 0x74) != 0) {
                u32 word = *(u32 *)stringTable;
                if ((u8)Sub609730((void *)word) == 1)
                    dispatchBoot = true;
            }
        }
    }

    if (!dispatchBoot) {
        // ---- scale-source updates ---------------------------------------
        if (ctx->field06 != 0)
            *(float *)(scaleSource + 4) = 1.0f;
        {
            u32 source = g_scaleSource;
            Sub802650(*(float *)(source + 4));
        }
        if (ctx->field06 != 0) {
            float clamped = (g_constA8CFE4 < delta) ? g_constA8CFE4 : delta;
            *(float *)(scaleSource + 4) = clamped;
        }
        if (ctx->field05 == 0) {
            if (ctx->field06 != 0)
                *(float *)(scaleSource + 4) = 1.0f;
            ApplyGlobalScale((void *)taskManager);
            if (ctx->field06 != 0) {
                float clamped = (g_constA8CFE4 < delta) ? g_constA8CFE4 : delta;
                *(float *)(scaleSource + 4) = clamped;
            }
        }
        {
            u32 list = *(u32 *)taskManagerList;
            if (list != 0) {
                u32 vt = *(u32 *)list;
                u32 fn = *(u32 *)(vt + 0x10);
                if (((u32 (*)(u32))fn)(list) != 0 && *(u8 *)(list + 5) == 0) {
                    u32 table = *(u32 *)(g_tableA5C7B4 + *(u32 *)(list + 8) * 4);
                    u32 obj = *(u32 *)list;
                    u32 fn2 = *(u32 *)(*(u32 *)obj + 0x18);
                    ((void (*)(u32, u32, u32))fn2)(obj, table, obj);
                }
            }
        }
        EraseRefCountedNodes((void *)mgr387C);
        if (g_modeEAF4E8 == 2)
            Sub84A260((void *)*(u32 *)deviceTableD4);
        ((DeferredQueue *)*(u32 *)deviceTableD4)->Purge();
        if (g_renderAlt != 0)
            ((clTaskBase *)g_renderAlt)->StopSequence();
        if (*(u8 *)(mgr29EC + 4) != 0) {
            u32 obj = *(u32 *)mgr29EC;
            if (obj != 0)
                ((DataCopyNode *)obj)->SyncBufferCopy();
        }
    } else {
        // ---- follow-up dispatches on the boot manager --------------------
        u32 boot = g_bootManagerB;
        if (boot != 0) {
            u32 sub20 = *(u32 *)(boot + 0x20);
            u32 sub1C = *(u32 *)(boot + 0x1C);
            u32 sub14 = *(u32 *)(boot + 0x14);
            u32 source = g_scaleSource;
            float scale = source != 0 ? *(float *)(source + 4) : 1.0f;
            // fcomp/fnstsw: delta above g_constA177E0 is replaced by the
            // g_constA8CFE4 clamp, otherwise delta is kept.
            if (scale > g_constA177E0)
                scale = g_constA8CFE4;
            if (sub20 != 0)
                ((void (*)(u32, float))*(u32 *)(*(u32 *)sub20 + 8))(sub20, scale);
            if (sub1C != 0)
                ((void (*)(u32, float))*(u32 *)(*(u32 *)sub1C + 8))(sub1C, scale);
            if (sub14 != 0)
                ((void (*)(u32, float))*(u32 *)(*(u32 *)(sub14 + 0x484) + 0x0C))(sub14 + 0x484, scale);
        }
    }

    Sub4B7410();
    if (ctx->field0B != 0) {
        if (Sub608E00((void *)stringTable) == 0)
            ctx->field0B = 0;
        return;
    }
    if (Sub608E00((void *)stringTable) == 0)
        return;
    ctx->field0B = 1;
    {
        u32 device = g_renderDevice;
        for (u32 i = 0; i < 5; ++i) {
            if (device != 0) {
                Sub4B7D00(0);
                device = g_renderDevice;
            }
        }
        if (g_flagEAEE70 != 0)
            Sub800B20(0, (void *)g_flagEAEE70);
    }
}
}
