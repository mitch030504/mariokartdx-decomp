// clTaskBaseCont10.cpp - see include/mkdx/core/clTaskBaseCont10.h.
//
// Continuation of the clTaskBase group (cont-task10-cltask, B09-core): the
// last six bodies of the slice. Each function carries its @lift VA and the
// measured shape annotations; the reconstruction keeps the guest's exact
// compare signedness, field widths, x87 results and uninitialised values.
#include <new>
#include "mkdx/core/clTaskBaseCont10.h"
#include "mkdx/core/clTaskBase.h"
#include "mkdx/core/clWholeScene.h"
#include "mkdx/core/clHudManager.h"
#include "mkdx/core/MatrixStackNode.h"
#include "mkdx/core/clTaskBaseCont8.h"
#include "mkdx/core/clTaskBaseCont9.h"
namespace mkdx {
// ---------------------------------------------------------------------------
// Helpers used by the reconstructions below. They are not separately annotated
// because they are part of an annotated body's data initialisation, and the
// annotated function records what they touch in @delegated /
// @delegatedGlobals.
// ---------------------------------------------------------------------------
static u32 GuestStrLen(const char *s)
{
    u32 n = 0;
    while (s[n] != 0)
        ++n;
    return n;
}
// Zero the thirteen 4x4 float matrices of clCloneKart at +0x60..+0x3AC.
// The guest keeps st(0) = 0.0 (`fldz` at 0x007C4E82, again at 0x007C5392)
// and writes every dword with `fst`, high offset of each matrix first; a
// dword fill is exactly equivalent (no volatile access, all stores 0.0f).
static void ZeroCloneKartMatrices(clCloneKart *self)
{
    static const u16 kMatrixBase[13] = {
        0x060, 0x0B0, 0x0F0, 0x130, 0x170, 0x1B0, 0x1F0,
        0x230, 0x270, 0x2B0, 0x2F0, 0x330, 0x370,
    };
    u8 *base = (u8 *)self;
    for (u32 m = 0; m < 13; ++m)
        for (u32 i = 0; i < 0x10; ++i)
            *(float *)(base + kMatrixBase[m] + i * 4) = 0.0f;
}
// 0x00EC0040..0x00EC0140 and 0x00A9F018..0x00A9F074: anonymous engine
// constant block written by the ctor (no RTTI; the values are viewport /
// projection-style constants). Every store mirrors one guest `fst`/`mov`;
// the source constants were read from the image (0xA9EFF0..0xA9F004 =
// {-15.625f, 10.0f, 37.0f, 0.0f, 2.0f, 0.0f}; 0x992374 = 60.0f;
// 0x992668 = -1.0f; 0xA17CF8 = 0.68f; 0xA17D08 = 0.83f;
// 0xA17EE4 = 0.37f; 0xA18458 = 0.47f).
static void InitCloneKartGlobals(float c60, float cn1, float c068, float c083, float c037, float c047)
{
    float *g = (float *)0x00EC0040;
    g[0x00 / 4] = -15.625f; // 0xA9EFF0
    g[0x04 / 4] = 10.0f;    // 0xA9EFF4
    g[0x08 / 4] = 37.0f;    // 0xA9EFF8
    g[0x0C / 4] = 0.0f;     // 0xA9EFFC
    g[0x10 / 4] = 2.0f;     // 0xA9F000
    g[0x14 / 4] = 0.0f;     // 0xA9F004
    g[0x18 / 4] = c60;      // 0x992374
    g[0x1C / 4] = -15.625f; // 0xA9EFF0
    g[0x20 / 4] = 10.0f;    // 0xA9EFF4
    g[0x24 / 4] = 37.0f;    // 0xA9EFF8
    g[0x28 / 4] = 0.0f;     // 0xA9EFFC
    g[0x2C / 4] = 2.0f;     // 0xA9F000
    g[0x30 / 4] = 0.0f;     // 0xA9F004
    g[0x34 / 4] = c60;      // 0x992374
    g[0x3C / 4] = c083;     // 0xA17D08
    g[0x40 / 4] = c083;     // 0xA17D08
    g[0x44 / 4] = c083;     // 0xA17D08
    g[0x48 / 4] = 1.0f;     // fld1
    g[0x4C / 4] = 1.0f;     // fld1
    g[0x50 / 4] = 1.0f;     // fld1
    g[0x54 / 4] = 1.0f;     // fld1
    g[0x58 / 4] = 1.0f;     // fld1
    g[0x5C / 4] = 1.0f;     // fld1
    g[0x60 / 4] = 1.0f;     // fld1
    g[0x64 / 4] = 1.0f;     // fld1
    g[0x68 / 4] = 1.0f;     // fld1
    g[0x6C / 4] = 0.0f;     // fldz
    g[0x70 / 4] = cn1;      // 0x992668
    g[0x74 / 4] = cn1;      // 0x992668
    g[0x7C / 4] = c068;     // 0xA17CF8
    g[0x80 / 4] = c047;     // 0xA18458
    g[0x84 / 4] = c037;     // 0xA17EE4
    g[0x88 / 4] = 1.0f;     // fld1
    g[0x8C / 4] = 0.0f;     // fldz
    g[0x90 / 4] = 0.0f;     // fldz
    g[0x94 / 4] = 0.0f;     // fldz
    g[0x98 / 4] = 1.0f;     // fld1
    g[0xA4 / 4] = c083;     // 0xA17D08
    g[0xA8 / 4] = c083;     // 0xA17D08
    g[0xAC / 4] = c083;     // 0xA17D08
    g[0xB0 / 4] = 1.0f;     // fld1
    g[0xB4 / 4] = 1.0f;     // fld1
    g[0xB8 / 4] = 1.0f;     // fld1
    g[0xBC / 4] = 1.0f;     // fld1
    g[0xC0 / 4] = 1.0f;     // fld1
    g[0xC4 / 4] = 1.0f;     // fld1
    g[0xC8 / 4] = 1.0f;     // fld1
    g[0xCC / 4] = 1.0f;     // fld1
    g[0xD0 / 4] = 1.0f;     // fld1
    g[0xD4 / 4] = 0.0f;     // fldz
    g[0xD8 / 4] = cn1;      // 0x992668
    g[0xDC / 4] = 1.0f;     // fld1
    g[0xE4 / 4] = c068;     // 0xA17CF8
    g[0xE8 / 4] = c047;     // 0xA18458
    g[0xEC / 4] = c037;     // 0xA17EE4
    g[0xF0 / 4] = 1.0f;     // fld1
    g[0xF4 / 4] = 0.0f;     // fldz
    g[0xF8 / 4] = 0.0f;     // fldz
    g[0xFC / 4] = 0.0f;     // fldz
    g[0x100 / 4] = 0.0f;    // fldz

    // 0xA9F018..0xA9F074 = 24 zero dwords (same fldz value).
    for (u32 i = 0; i < 0x18; ++i)
        ((u32 *)0x00A9F018)[i] = 0;
}
// ---------------------------------------------------------------------------
// Helpers for 007FA2A0.
// ---------------------------------------------------------------------------
// Update-queue node registration: the guest allocates a 0x1C-byte node
// (kind at +0x00, sub-kind at +0x04, owner at +0x10, callback at +0x14),
// then links it as a doubly-linked list entry at
// [[g_updateQueueRoot]+4]+bucket (head at +0, tail at +4).
static u32 *RegisterUpdateNode(u32 *root, u32 *node, u32 kind, u32 subKind,
                               void *owner, u32 callback, u32 bucketOffset)
{
    if (node == 0)
        return 0;
    node[0] = kind;
    node[1] = subKind;
    node[2] = 0;
    node[3] = 0;
    node[4] = (u32)owner;
    node[5] = callback;
    node[6] = 0;

    u32 *ownerList = (u32 *)root[1];
    if (ownerList == 0)
        return node;
    u32 *head = (u32 *)((u8 *)ownerList + bucketOffset);
    if (*head == 0)
        *head = (u32)node;
    if (head[1] != 0) {
        *(u32 *)(head[1] + 0xC) = (u32)node;
        node[2] = head[1];
    }
    head[1] = (u32)node;
    return node;
}
// Shared-pointer release as the guest inlines it: drop the strong count;
// at zero destroy the payload through its vtable slot 0 with argument 1;
// when the block is exhausted decrement the guest object counter and hand
// the block to the registered free function.
static void ReleaseShared(u32 *payload, u32 *ref, u32 *objectCount,
                          u32 *freeFnSlot)
{
    if (ref == 0)
        return;
    --*ref;
    if (*ref != 0)
        return;
    if (payload != 0) {
        void **vt = (void **)*payload;
        ((void (*)(u32 *, u32))vt[0])(payload, 1);
    }
    if (*ref == 0 && ref[1] == 0) {
        --*objectCount;
        if (freeFnSlot != 0) // 0 when the guest releases the block another way
            ((void (*)(u32 *))(*freeFnSlot))(ref);
    }
}
// Shared-pointer assignment: take the new pair (payload, ref) with a
// strong-count increment, store it, release the old pair.
static void AssignShared(u32 *payloadSlot, u32 *refSlot, u32 payload,
                         u32 ref, u32 *objectCount, u32 *freeFnSlot)
{
    u32 *newRef = (u32 *)ref;
    if (newRef != 0)
        ++*newRef;
    u32 *oldRef = (u32 *)*refSlot;
    u32 oldPayload = *payloadSlot;
    *payloadSlot = payload;
    *refSlot = ref;
    ReleaseShared((u32 *)oldPayload, oldRef, objectCount, freeFnSlot);
}
// Scale the six matrix elements the guest touches (+0x00, +0x04, +0x08,
// +0x14, +0x1C) by one scalar; element list read from 0x00609C..0x00609F.
static void ScaleMatrixElements(float *m, float s)
{
    m[0] *= s;
    m[1] *= s;
    m[2] *= s;
    m[5] *= s;
    m[7] *= s;
}
// ---------------------------------------------------------------------------
// 007C4E00 - clCloneKart constructor (RTTI clCloneKart, vtable 0x00A03DB8,
// 9 slots, exact size 0x3D8; `ret 4` takes the allocation pointer).
//
// It runs the clTaskBase node construction and link into the task list
// ([[0x00EC3740]+8] object, head +0x00 / tail +0x04), installs the
// clCloneKart vtable, clears the name string and the thirteen 4x4 matrices,
// builds the four-entry resource array at +0x3B0, registers three 0x1C-byte
// callbacks at +0x4C/+0x50/+0x54 (ids 0x1F/0x20/0x0D), writes the global
// constant block, then loads two parameter tables: the TeamKartParam /
// CloneKartParam choice (tag "CLONE_KART_PRM") and the boot-mode indexed
// KartSizeDefine table plus the "CLONE_STR_PRM" payload copy.
//
// The symbol map has a prior "menu data TeamKartParam.bin loader" for this
// VA; the RTTI/type corpus identifies the object, and the string table read
// from the image agrees with the loader role.
// ---------------------------------------------------------------------------
// @lift 007C4E00
// @this ebx ([ebp+8] object)
// @class clCloneKart
// @branches 31
// @indirect 0
// @extra 0x0 (zero-offset vtable stores),0x3B0 (lea-only resource array address),0x3C0,0x3C4,0x3C8 (float-only stores)
// @delegatedGlobals 0xEC0040,0xEC0044,0xEC0048,0xEC004C,0xEC0050,0xEC0054,0xEC0058,0xEC005C,0xEC0060,0xEC0064,0xEC0068,0xEC006C,0xEC0070,0xEC0074,0xEC007C,0xEC0080,0xEC0084,0xEC0088,0xEC008C,0xEC0090,0xEC0094,0xEC0098,0xEC009C,0xEC00A0,0xEC00A4,0xEC00A8,0xEC00AC,0xEC00B0,0xEC00B4,0xEC00BC,0xEC00C0,0xEC00C4,0xEC00C8,0xEC00CC,0xEC00D0,0xEC00D4,0xEC00D8,0xEC00E4,0xEC00E8,0xEC00EC,0xEC00F0,0xEC00F4,0xEC00F8,0xEC00FC,0xEC0100,0xEC0104,0xEC0108,0xEC010C,0xEC0110,0xEC0114,0xEC0118,0xEC011C,0xEC0124,0xEC0128,0xEC012C,0xEC0130,0xEC0134,0xEC0138,0xEC013C,0xEC0140,0xA9F018,0xA9F01C,0xA9F020,0xA9F024,0xA9F028,0xA9F02C,0xA9F030,0xA9F034,0xA9F038,0xA9F03C,0xA9F040,0xA9F044,0xA9F048,0xA9F04C,0xA9F050,0xA9F054,0xA9F058,0xA9F05C,0xA9F060,0xA9F064,0xA9F068,0xA9F06C,0xA9F070,0xA9F074
clCloneKart *clCloneKart::Init_A03DB8(void *mem)
{
    clCloneKart *self = (clCloneKart *)mem;

    // ---- clTaskBase construction and intrusive link (007C4E17..4E67) ------
    self->vtable = (void *)0x00A101D0;
    self->kind = 0;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;
    {
        // The list owner is [[0x00EC3740] + 8]; head at +0x00, tail at +0x04.
        u32 *list = (u32 *)((u32 *)g_taskManager)[2];
        if (list[0] == 0)
            list[0] = (u32)self;
        if (list[1] != 0) {
            *(u32 *)(list[1] + 0x10) = (u32)self;
            self->field0C = list[1];
        }
        list[1] = (u32)self;
    }

    // ---- clCloneKart vtable, name string, matrices ------------------------
    self->vtable = (void *)0x00A03DB8;
    self->nameCapacity = 0x0F;
    self->nameSize = 0;
    self->nameBuffer[0] = 0;
    self->scene = 0;
    self->reserved3C = 0;
    self->kartModel = 0;
    self->callback4C = 0;
    self->callback50 = 0;
    self->callback54 = 0;
    *(u16 *)&self->syncFromObject = 0; // writes +0x58/+0x59
    *(u16 *)&self->gate5B = 0;         // writes +0x5B/+0x5C
    self->reserved5D = 0;
    self->modelHandle = -1;

    ZeroCloneKartMatrices(self);

    // ---- +0x3B0: four-entry resource array --------------------------------
    // Guest push order: 0x005E3D20, 0x005E3CF0, 4, 4, &self->+0x3B0; under the
    // declared ArrayConstruct(ptr, elemSize, count, ctor, arg) convention that
    // is ctor 0x005E3CF0 with argument 0x005E3D20 (the element dtor named by
    // the type corpus).
    ArrayConstruct(self->resourcePtrs, 4, 4, (void (*)(void *))0x005E3CF0, (void *)0x005E3D20);
    self->reserved3C0 = 0.0f;
    self->reserved3C4 = 0.0f;
    self->reserved3C8 = 0.0f;
    self->entryIndex = -1;

    // ---- +0x4C/+0x50/+0x54: three callback registrations ------------------
    // 0x00847830 takes the registration id in ecx and (owner, fn, param) on
    // the stack; the id of the first one is computed as esi + 0x20 with
    // esi = -1, i.e. 0x1F.
    {
        u32 reg = (u32)OperatorNew(0x1C);
        if (reg != 0)
            reg = MakeCallbackRegistration(0x1F, (void *)0x007C6CF0, self, 0);
        self->callback4C = reg;

        reg = (u32)OperatorNew(0x1C);
        if (reg != 0)
            reg = MakeCallbackRegistration(0x20, (void *)0x007C6D00, self, 0);
        self->callback50 = reg;

        reg = (u32)OperatorNew(0x1C);
        if (reg != 0)
            reg = MakeCallbackRegistration(0x0D, (void *)0x007C6D10, self, 1);
        self->callback54 = reg;
    }

    // ---- global constant block -------------------------------------------
    InitCloneKartGlobals(g_const992374, g_const992668, g_constA17CF8, g_constA17D08, g_constA17EE4, g_constA18458);

    // ---- first table: TeamKartParam vs CloneKartParam ---------------------
    {
        const char *paramPath;
        if (g_bootManagerC != 0 && ((u32 *)g_bootManagerC)[0x3C / 4] == 0x1B)
            paramPath = "Data/MenuParam/data/TeamKartParam.bin";  // 0x009A037C
        else
            paramPath = "Data/MenuParam/data/CloneKartParam.bin"; // 0x009A03A4

        SsoString18 tag;
        tag.capacity = 0x0F;
        tag.size = 0;
        tag.buffer[0] = 0;
        StringAssign(&tag, paramPath, GuestStrLen(paramPath));

        u32 *entry = (u32 *)Sub460400((void *)g_registryEC29D0, &tag);
        if (entry != 0) {
            char *tagText = (char *)entry[1];
            if (IsCloneKartTag(tagText)) {
                // ABI of 0x007C5920: destination object in esi
                // (0x00EBFFE8), source object in edi (the tag object).
                clTaskBase *dst = (clTaskBase *)g_cloneKartState;
                clTaskBase *src = (clTaskBase *)tagText;
                dst->CopyStateFrom(*src);
            }
        }
    }

    // ---- boot-mode switch: KartSizeDefine table --------------------------
    // Jump table at 0x007C58C4, indexed by [g_bootManagerC]+0x3C - 0x1B with
    // a `ja` bound of 7. The first six entries are the documented table; the
    // code allows indices 6/7, which read the next two dwords
    // (0x007C58DC -> 0x007C575D, 0x007C58E0 -> 0x007C5764).
    {
        const char *sizePath;
        // No null check in the guest: g_bootManagerC is dereferenced here.
        switch (((u32 *)g_bootManagerC)[0x3C / 4] - 0x1B) {
        case 0: sizePath = "Data/MenuParam/data/KartSizeDefine_Team.bin"; break;      // 0x009A0264
        case 1: sizePath = "Data/MenuParam/data/KartSizeDefine_Challenge.bin"; break; // 0x009A0320
        case 2: sizePath = "Data/MenuParam/data/KartSizeDefine_Other.bin"; break;     // 0x009A0234
        case 3: sizePath = "Data/MenuParam/data/KartSizeDefine_Avatar.bin"; break;    // 0x009A0290
        case 4: sizePath = "Data/MenuParam/data/KartSizeDefine_Result.bin"; break;    // 0x009A02C0
        case 5: sizePath = "Data/MenuParam/data/KartSizeDefine_Battle.bin"; break;    // 0x009A02F0
        case 6: sizePath = "Data/MenuParam/data/KartSizeDefine_Battle.bin"; break;    // table[6] = 0x7C575D
        case 7: sizePath = "Data/MenuParam/data/KartSizeDefine_Challenge.bin"; break; // table[7] = 0x7C5764
        default: sizePath = "Data/MenuParam/data/KartSizeDefine_Other.bin"; break;    // 0x7C5779
        }
        g_cloneStrPending = (u32)sizePath;
        Sub7CE8F0((void *)0x00EC0170);
    }

    // ---- second table: CloneKartSTR payload -------------------------------
    {
        const char *strPath = "Data/MenuParam/data/CloneKartSTR.bin"; // 0x009A0354
        SsoString18 path;
        path.capacity = 0x0F;
        path.size = 0;
        path.buffer[0] = 0;
        StringAssign(&path, strPath, GuestStrLen(strPath));

        u32 *entry = (u32 *)Sub460400((void *)g_registryEC29D0, &path);
        if (entry != 0) {
            const char *payload = (const char *)entry[1];
            static const char kTag[] = "CLONE_STR_PRM";
            u32 i = 0;
            while (i < 13 && payload[i] == kTag[i])
                ++i;
            if (i == 13) {
                // rep movsd, 0x1C dwords: 0x70 bytes to 0x00A9F008.
                for (u32 k = 0; k < 0x1C; ++k)
                    ((u32 *)g_cloneStrDest)[k] = ((const u32 *)payload)[k];
            }
        }
    }

    return self; // the guest returns ebx in eax
}
// ---------------------------------------------------------------------------
// 007FA2A0 - clWholeScene constructor (RTTI clWholeScene, vtable 0x00A09EFC,
// base xelib::clTaskBase, 0x10E0 bytes, `ret 4`).
//
// The container of the boot/credit scene: task-node link, then the embedded
// animation subobjects (0x8C-byte clMenuAnimationBase family at +0x250,
// +0x2DC, +0x368, +0x51C, +0xC08, +0xE28; the 0x90-byte belt animation at
// +0x368; the sprite parameter map at +0x3F8), the 0x1A8-byte camera block at
// +0x68, the title/status/name-entry/load animations, eight update-queue
// nodes, the draw object at +0x5C and the UI-manager shared pointers at
// +0x10AC/+0x10B4/+0x10BC.
// ---------------------------------------------------------------------------
// @lift 007FA2A0
// @this ebx ([ebp+8] object)
// @class clWholeScene
// @branches 71
// @indirect 12
// @extra 0x0 (zero-offset vtable stores),0x228,0x22C,0xEB8,0x10D0,0x10D4 (float-only stores)
clWholeScene *clWholeScene::Init_A09EFC(void *mem)
{
    clWholeScene *self = (clWholeScene *)mem;

    // ---- clTaskBase node link --------------------------------------------
    self->vtable = (void *)0x00A101D0;
    self->kind = 0;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;
    {
        u32 *list = (u32 *)((u32 *)g_taskManager)[2];
        if (list[0] == 0)
            list[0] = (u32)self;
        if (list[1] != 0) {
            *(u32 *)(list[1] + 0x10) = (u32)self;
            self->field0C = list[1];
        }
        list[1] = (u32)self;
    }

    // ---- clWholeScene header, name string, owned objects ------------------
    self->vtable = (void *)0x00A09EFC;
    self->arrayCapacity = 0x0F;
    self->arraySize = 0;
    self->flag1C = 0;
    self->drawObj = 0;
    self->sceneObj60 = 0;
    self->sceneObj64 = 0;
    Sub8314E0((u8 *)self + 0x68); // camera-parameter block, ecx = this

    // vec3 pair: the guest first fst-zeroes both, then overwrites them from
    // the three global floats, then keeps 1.0 for the two factors.
    self->vec210 = *(float *)0x00EAFED0;
    self->vec214 = *(float *)0x00EAFED4;
    self->vec218 = *(float *)0x00EAFED8;
    self->vec21C = *(float *)0x00EAFED0;
    self->vec220 = *(float *)0x00EAFED4;
    self->vec224 = *(float *)0x00EAFED8;
    self->float228 = 1.0f;
    self->float22C = 1.0f;

    // ---- embedded animation subobjects -----------------------------------
    // Each one: base vtable 0x009DAB14, +0x04 = 0.0, +0x08 = 0, parameter map
    // at +0x0C (0x00402A20), +0x84/+0x88 = 0, derived vtable, then the
    // parameter-map post-init 0x00402F90.
    {
        MenuAnimationBase *a = (MenuAnimationBase *)((u8 *)self + 0x250);
        a->vtable = 0x009DAB14;
        a->time = 0.0f;
        a->flag08 = 0;
        Sub402A20(a->params);
        *(u32 *)((u8 *)a + 0x84) = 0;
        *(u32 *)((u8 *)a + 0x88) = 0;
        a->vtable = 0x009F6420;
        UiAssetLoader((void *)0x009F6410, a->params);;
    }
    {
        MenuAnimationBase *a = (MenuAnimationBase *)((u8 *)self + 0x2DC);
        a->vtable = 0x009DAB14;
        a->time = 0.0f;
        a->flag08 = 0;
        Sub402A20(a->params);
        *(u32 *)((u8 *)a + 0x84) = 0;
        *(u32 *)((u8 *)a + 0x88) = 0;
        a->vtable = 0x009FA7DC;
        UiAssetLoader((void *)0x009FA7CC, a->params);;
    }
    {
        MenuAnimationBase *a = (MenuAnimationBase *)((u8 *)self + 0x368);
        a->vtable = 0x009DAB14;
        a->time = 0.0f;
        a->flag08 = 0;
        Sub402A20(a->params);
        *(u32 *)((u8 *)a + 0x84) = 0;
        *(u32 *)((u8 *)a + 0x88) = 0;
        a->vtable = 0x009F64AC;
        *(u16 *)((u8 *)a + 0x8C) = 0;
        UiAssetLoader((void *)0x009F649C, a->params);;
    }
    {
        MenuAnimationBase *a = (MenuAnimationBase *)((u8 *)self + 0x3F8);
        Sub402A20(a->params);
        a->time = 0.0f;
        *(u32 *)((u8 *)a + 0x84) = 0;
        *(u32 *)((u8 *)a + 0x78) = 0x0A;
        *(u32 *)((u8 *)a + 0x7C) = 0x0A;
        *(u32 *)((u8 *)a + 0x80) = 0x0A;
        *(u32 *)((u8 *)a + 0x88) = 0;
        UiAssetLoader((void *)0x009F73A0, a);;
    }
    Sub7B3970((u8 *)self + 0x484);
    {
        MenuAnimationBase *a = (MenuAnimationBase *)((u8 *)self + 0x51C);
        a->vtable = 0x009DAB14;
        a->time = 0.0f;
        a->flag08 = 0;
        Sub402A20(a->params);
        *(u32 *)((u8 *)a + 0x84) = 0;
        *(u32 *)((u8 *)a + 0x88) = 0;
        a->vtable = 0x009FB488;
        ((u8 *)a)[0x8C] = 0;
        UiAssetLoader((void *)0x009FB480, a->params);;
    }
    Sub7B1CC0((u8 *)self + 0x5AC);
    self->heapObjC04 = 0;
    {
        MenuAnimationBase *a = (MenuAnimationBase *)((u8 *)self + 0xC08);
        a->vtable = 0x009DAB14;
        a->time = 0.0f;
        a->flag08 = 0;
        Sub402A20(a->params);
        *(u32 *)((u8 *)a + 0x84) = 0;
        *(u32 *)((u8 *)a + 0x88) = 0;
        a->vtable = 0x009F6438;
        UiAssetLoader((void *)0x009F6368, a->params);;
    }
    Sub7A9BA0((u8 *)self + 0xC94);
    Sub7A34A0((u8 *)self + 0xD94);
    {
        MenuAnimationBase *a = (MenuAnimationBase *)((u8 *)self + 0xE28);
        a->vtable = 0x009DAB14;
        a->time = 0.0f;
        a->flag08 = 0;
        Sub402A20(a->params);
        *(u32 *)((u8 *)a + 0x84) = 0;
        *(u32 *)((u8 *)a + 0x88) = 0;
        a->vtable = 0x009F67B4;
        UiAssetLoader((void *)0x009F67A8, a->params);;
    }

    // ---- scalar tail of the layout ---------------------------------------
    self->floatEB8 = 0.0f;
    self->intEB4 = -1;
    self->uintEBC = 0x100;
    self->uintEC0 = 0x01010001;
    self->uint16EC4 = 0x0101;
    self->ptr1088 = 0;
    self->ptr108C = 0;
    self->ptr1090 = 0;
    self->flag1094 = 0;
    self->ptr1098 = 0;
    self->int109C = -1;
    self->int10A0 = -1;
    self->int10A4 = -1;
    self->int10A8 = -1;
    self->sp10acPtr = 0;
    self->sp10acRef = 0;
    self->sp10b4Ptr = 0;
    self->sp10b4Ref = 0;
    self->sp10bcPtr = 0;
    self->sp10bcRef = 0;
    self->float10D0 = 0.0f;
    self->float10D4 = g_const992374;
    self->uint16_10C4 = 0;
    self->ptr10C8 = 0;
    self->ptr10CC = 0;
    self->ptr10D8 = 0;

    // ---- eight update-queue nodes (buckets of [[g_updateQueueRoot]+4]) ---
    self->task38 = (u32)RegisterUpdateNode((u32 *)g_updateQueueRoot, (u32 *)OperatorNew(0x1C), 0x02, 0x00, self, 0x008002A0, 0x100);
    self->task3C = (u32)RegisterUpdateNode((u32 *)g_updateQueueRoot, (u32 *)OperatorNew(0x1C), 0x1E, 0x02, self, 0x00800370, 0xF10);
    self->task40 = (u32)RegisterUpdateNode((u32 *)g_updateQueueRoot, (u32 *)OperatorNew(0x1C), 0x22, 0x06, self, 0x008003E0, 0x1130);
    self->task4C = (u32)RegisterUpdateNode((u32 *)g_updateQueueRoot, (u32 *)OperatorNew(0x1C), 0x23, 0x06, self, 0x00800480, 0x11B0);
    self->task44 = (u32)RegisterUpdateNode((u32 *)g_updateQueueRoot, (u32 *)OperatorNew(0x1C), 0x22, 0x04, self, 0x008004E0, 0x1120);
    self->task48 = (u32)RegisterUpdateNode((u32 *)g_updateQueueRoot, (u32 *)OperatorNew(0x1C), 0x23, 0x07, self, 0x00800570, 0x11B8);
    self->task50 = (u32)RegisterUpdateNode((u32 *)g_updateQueueRoot, (u32 *)OperatorNew(0x1C), 0x04, 0x03, self, 0x008005A0, 0x218);
    self->task54 = (u32)RegisterUpdateNode((u32 *)g_updateQueueRoot, (u32 *)OperatorNew(0x1C), 0x1E, 0x01, self, 0x008006C0, 0xF08);

    // ---- five 0x40-byte buffers (memset 0x40) ----------------------------
    Memset((u8 *)self + 0xFC6, 0, 0x40);
    Memset((u8 *)self + 0x1006, 0, 0x40);
    Memset((u8 *)self + 0xF46, 0, 0x40);
    Memset((u8 *)self + 0xF86, 0, 0x40);
    Memset((u8 *)self + 0x1046, 0, 0x40);

    // ---- +0xC04: 0x64-byte heap object -----------------------------------
    self->heapObjC04 = (u32)Sub7756D0((void *)OperatorNew(0x64));

    // ---- +0x5C: 0x138-byte draw object -----------------------------------
    self->drawObj = (u32)Sub68C940((void *)OperatorNew(0x138));

    // ---- one-time singleton init (guarded by the +0x134 flag) -----------
    {
        u32 *draw = (u32 *)self->drawObj;
        if (draw[0x134 / 4] == 0) {
            u32 *p = (u32 *)OperatorNew(0x228);
            if (p != 0) {
                p[0] = 0;
                p[1] = 0;
                p[2] = 0;
                p[3] = 0;
                p[7] = 0;
                *(u16 *)((u8 *)p + 0x18) = 1;
            }
            draw[0x108 / 4] = (u32)p;
            Sub847AC0(0, 1, 0, 0x1000, 0, (void *)0x00A09DB8);
            Sub68CC30((void *)0x00A61F0C);
            draw[0x134 / 4] = 1;
        }
    }
    Sub831650((u8 *)self + 0x68);
    Sub8006F0(self);

    // ---- UI-manager shared pointers (+0x10AC/+0x10B4/+0x10BC) -------------
    {
        u32 slot[2];
        Sub797900((void *)g_uiManager, slot);
        AssignShared(&self->sp10acPtr, &self->sp10acRef, slot[0], slot[1],
                     &g_objectCount, &g_freeObjectFn);
    }
    {
        u32 slot[2];
        Sub797AE0(1, 0, 0, slot, (void *)g_uiManager);
        AssignShared(&self->sp10b4Ptr, &self->sp10b4Ref, slot[0], slot[1],
                     &g_objectCount, &g_freeObjectFn);
    }
    {
        u32 slot[2];
        Sub797C90(1, 0, 0, slot, (void *)g_uiManager);
        AssignShared(&self->sp10bcPtr, &self->sp10bcRef, slot[0], slot[1],
                     &g_objectCount, &g_freeObjectFn);
    }

    // ---- destruction of the remaining temporaries (SEH unwind states) ----
    // The +0xE28 animation's reference block at +0xE34, then the two locals
    // of the last UI lookup.
    ReleaseShared((u32 *)0, (u32 *)((u8 *)self + 0xE34),
                  &g_objectCount, &g_freeObjectFn);

    return self; // the guest returns ebx in eax
}
// ---------------------------------------------------------------------------
// 006A3640 - clHudManager constructor (RTTI clHudManager, vtable 0x009DA314,
// base xelib::clTaskBase, 0xF5C bytes, `ret 4`).
//
// Builds the HUD container: task-node link (list at [[0x00EC3740]+8], head
// +0x90 / tail +0x94), the embedded animation subobjects and effect group,
// three update-queue nodes, two sprite parameter maps, the UI-manager shared
// pointers and a set of mode-dependent owned objects. The mode gates read
// the global bytes 0x00EB8F88/0x00EB8FB0/0x00EB8FD8 and 0x00EB8FA8; their
// meanings are not established - the reconstruction keeps the exact compare
// and the exact allocation sizes.
//
// The guest also carries MSVC EH bookkeeping (the [ebp-0x3C] state word and
// the temporary shared_ptr releases on every early exit). That machinery is
// not program logic; the reconstruction keeps the success path and the
// observable releases, not the state byte dance.
// ---------------------------------------------------------------------------
// @lift 006A3640
// @this ebx ([ebp+8] object)
// @class clHudManager
// @branches 88
// @indirect 14
// @extra 0x0 (zero-offset vtable stores),0x984,0x98C,0xDC8,0xDCC,0xDD0,0xDD4,0xDD8 (float-only stores)
clHudManager *clHudManager::Init_9DA314(void *mem)
{
    clHudManager *self = (clHudManager *)mem;

    // ---- clTaskBase node link (head +0x90, tail +0x94) -------------------
    self->vtable = (void *)0x00A101D0;
    self->kind = 0x0C;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;
    {
        u32 *list = (u32 *)((u32 *)g_taskManager)[2];
        if (list[0x90 / 4] == 0)
            list[0x90 / 4] = (u32)self;
        if (list[0x94 / 4] != 0) {
            *(u32 *)(list[0x94 / 4] + 0x10) = (u32)self;
            self->field0C = list[0x94 / 4];
        }
        list[0x94 / 4] = (u32)self;
    }

    // ---- clHudManager header ---------------------------------------------
    self->vtable = (void *)0x009DA314;
    self->nameCap = 0x0F;
    self->nameLen = 0;
    self->nameBuf[0] = 0;
    self->listNode38 = 0;
    self->listNode3C = 0;
    self->listNode40 = 0;
    self->flags44 = 0x101;
    self->field48 = 0;
    self->field4C = 0;
    self->field50 = 0;
    self->field54 = 0;
    self->flag58 = 0;
    self->field5C = 0;
    self->ownedPtr64 = 0;
    self->field68 = 0;
    self->field6C = 0;
    self->field70 = 0;
    self->index74 = -1;
    self->field78 = 0;
    self->hudState = 0;
    self->field80 = 0;
    self->field88 = 0;
    self->field8C = 0;
    self->field90 = 0;
    self->field94 = 0;
    self->field98 = 0;
    self->field9C = 0;
    self->fieldA0 = 0;
    self->fieldA4 = 0;
    self->fieldA8 = 0;
    self->fieldAC = 0;
    self->fieldB0 = 0;
    self->fieldB4 = 0;
    self->fieldB8 = 0;

    // ---- embedded sprite parameter maps at +0xBC / +0x134 -----------------
    Sub402A20((u8 *)self + 0xBC);
    Sub402A20((u8 *)self + 0x134);

    // ---- +0x1AC/+0x1B0/+0x1B4: three owned objects ------------------------
    {
        u32 obj = (u32)OperatorNew(0x58);
        self->allocPtr1AC = obj ? (u32)Sub4B9C80((void *)obj) : 0;
    }
    {
        u32 obj = (u32)OperatorNew(0x58);
        self->allocPtr1B0 = obj ? (u32)Sub4B9C80((void *)obj) : 0;
    }
    {
        u32 obj = (u32)OperatorNew(0x60);
        self->allocPtr1B4 = obj ? (u32)Sub4B84E0((void *)obj) : 0;
    }
    self->ownedPtr1B8 = 0;
    self->field1BC = 0;
    self->field1C0 = 0;
    self->field1C4 = 0;
    self->flag1C8 = 0;
    self->field1CC = 0;
    Sub402A20((u8 *)self + 0x1D0);

    // ---- embedded animations --------------------------------------------
    Sub6B6F20((u8 *)self + 0x248); // clRankAnimation
    Sub6B4AA0((u8 *)self + 0x578); // clHintAnimation
    self->field630 = 0;
    self->field634 = 0;
    Sub6B58C0((u8 *)self + 0x638); // clMemorialPhotoAnimation
    Sub6BC4C0((u8 *)self + 0x884); // clReleaseAnimation (this in edi)
    self->float984 = 0.0f;
    self->float98C = 0.0f;
    self->field958 = 0;
    self->field95C = 0;
    self->field960 = 0;
    self->ownedPtr964 = 0;
    self->field968 = 0;
    self->field96C = 0;
    self->byteFlags970 = 0x01010101;
    self->byteFlags974 = 0x01010101;
    self->field978 = 0;
    self->flag97A = 0;
    self->flag988 = 0;
    self->flag990 = 0;
    new ((u8 *)self + 0x994) TaskContainerJ(); // HUD effect group, in-place ctor 0x006A2550

    self->floatDC8 = 0.0f;
    self->fieldD5C = 0;
    self->fieldD60 = 0;
    self->fieldDBC = 1;
    self->flagDBE = 0;
    self->fieldDC0 = 0;
    self->flagDC4 = 0;
    self->floatDCC = 0.0f;
    self->floatDD0 = 0.0f;
    self->floatDD4 = 0.0f;
    self->floatDD8 = 0.0f;
    self->fieldDDC = 0;
    self->fieldDE0 = 0;
    self->fieldDE4 = 0;
    self->fieldDE8 = 0;
    self->ownedPtrDEC = 0;
    self->ownedPtrDF0 = 0;
    self->fieldDF4 = 0;
    self->flagDF8 = 1;
    self->fieldDFC = 0;
    self->flagF00 = 0;
    self->ownedPtrF04 = 0;
    self->ownedPtrF08 = 0;
    self->fieldF0C = 0;
    self->ownedPtrF10 = 0;
    self->ownedPtrF14 = 0;
    self->ownedPtrF18 = 0;
    self->ownedPtrF1C = 0;
    self->ownedPtrF20 = 0;
    self->ownedPtrF24 = 0;
    self->fieldF28 = 0;
    self->byteFlagsF2C = 0x01010101;
    self->fieldF30 = 0x101;
    self->flagF32 = 1;
    self->fieldF34 = 0;
    self->fieldF38 = 0;
    self->fieldF3C = 0;
    self->flagF40 = 1;

    *(u32 *)0x00A94FD8 = 3; // global handle table word, not declared in this slice

    // ---- three update-queue nodes ----------------------------------------
    self->listNode40 = (u32)RegisterUpdateNode((u32 *)g_updateQueueRoot, (u32 *)OperatorNew(0x1C), 0x1D, 0x00, self, 0x006AA2E0, 0xE80);
    self->listNode38 = (u32)RegisterUpdateNode((u32 *)g_updateQueueRoot, (u32 *)OperatorNew(0x1C), 0x1E, 0x0A, self, 0x006A9FC0, 0xF50);
    self->listNode3C = (u32)RegisterUpdateNode((u32 *)g_updateQueueRoot, (u32 *)OperatorNew(0x1C), 0x19, 0x00, self, 0x006AA340, 0xC80);

    // ---- sprite/asset descriptors ---------------------------------------
    UiAssetLoader((void *)0x009DA1B8, (u8 *)self + 0xBC);
    UiAssetLoader((void *)0x009DA054, (u8 *)self + 0x134);

    // ---- UI-manager shared pointers (+0x8C/+0xA4/+0xAC) ------------------
    {
        u32 slot[2];
        Sub798230(slot, (void *)g_uiManager);
        AssignShared(&self->field8C, &self->field90, slot[0], slot[1],
                     &g_objectCount, &g_freeObjectFn);

        // String/locale tables handed to the 0x9DA1C0 and 0x9DA1DC objects.
        {
            u8 strLocal[0x1C];
            Sub402890(strLocal, (void *)0x009DA1C0);
            u32 *s0 = (u32 *)strLocal;
            u32 *s1 = (u32 *)*s0;
            u32 *s2 = (u32 *)*s1;
            u32 *s3 = (u32 *)*s2;
            u32 *s4 = (u32 *)*s3;
            if (s0[0x14 / 4] >= 0x10) {
                s4[0] = 0x00A1019C;
                s4[1] = 0;
                s4[2] = 0;
                s4[8] = 0x0F;
                s4[7] = 0;
                ((u8 *)s4)[3] = 0;
                ((u8 *)s4)[0xA] = 0;
                if (s4[0] != 0)
                    Sub830FD0((void *)s4[0], 0);
                s0[0xF] = 0;
                s0[0x10] = 0;
                s0[0] = 0x009B90FC;
            }
        }
        Sub886910((void *)0, (void *)0);
        if (*(u8 *)((u8 *)self + 0x0) != 0) { // dead compare kept from the lift
        }
        {
            u8 strLocal[0x1C];
            Sub402890(strLocal, (void *)0x009DA1DC);
            u32 *s0 = (u32 *)strLocal;
            u32 *s1 = (u32 *)*s0;
            u32 *s2 = (u32 *)*s1;
            u32 *s3 = (u32 *)*s2;
            u32 *s4 = (u32 *)*s3;
            if (s0[0x14 / 4] >= 0x10) {
                s4[0] = 0x00A1019C;
                s4[1] = 0;
                s4[2] = 0;
                s4[8] = 0x0F;
                s4[7] = 0;
                ((u8 *)s4)[3] = 0;
                ((u8 *)s4)[0xA] = 0;
                if (s4[0] != 0)
                    Sub830FD0((void *)s4[0], 0);
                s0[0xF] = 0;
                s0[0x10] = 0;
                s0[0] = 0x009B90FC;
            }
        }
        Sub886910((void *)0, (void *)0);

        u32 slot2[2];
        Sub798A60(slot2, (void *)g_uiManager);
        AssignShared(&self->fieldA4, &self->fieldA8, slot2[0], slot2[1],
                     &g_objectCount, &g_freeObjectFn);
        u32 slot3[2];
        Sub797810(1, self->fieldA8, 1, slot3, (void *)g_uiManager);
        AssignShared(&self->fieldAC, &self->fieldB0, slot3[0], slot3[1],
                     &g_objectCount, &g_freeObjectFn);
        u32 slot4[2];
        Sub797AE0(1, self->fieldB0, 1, slot4, (void *)g_uiManager);
    }
    Sub887110();
    Sub606C50();
    Sub4B9EB0((void *)0x009B5728, self->allocPtr1AC);
    Sub4B9EB0((void *)0x00A8F2E8, self->allocPtr1B0);
    Sub4B8AB0();

    // ---- owned object: file resource -------------------------------------
    {
        u32 obj = (u32)OperatorNew(0x0C);
        if (obj != 0)
            ((clTaskBase *)obj)->InitFileResource();
        self->ownedPtrDF0 = obj;
    }
    UiAssetLoader((void *)0x009DA1FC, (u8 *)self + 0x1D0);

    // ---- mode-dependent owned objects -----------------------------------
    if (g_gateSourceC == 0) {
        u32 obj = (u32)OperatorNew(0x04);
        if (obj != 0)
            ((clTaskBase *)obj)->CreateSubObject();
        g_gateSourceC = obj;
    }
    self->fieldF0C = 0;
    if (*(u32 *)0x00EB8F88 == 0) {
        u32 obj = (u32)OperatorNew(0x08);
        if (obj != 0) {
            *(u32 *)obj = 0;
            *(u8 *)(obj + 4) = 0;
        }
        self->ownedPtr964 = obj;
    }
    if (g_handleIndex == 0) {
        if (*(u32 *)0x00EB8FB0 == 1) {
            u32 obj = (u32)OperatorNew(0x1AC);
            self->ownedPtrF3C = obj ? (u32)Sub6C2030((void *)obj) : 0;
        }
    } else if (*(u32 *)0x00EB8FB0 == 3) {
        u32 obj = (u32)OperatorNew(0x1AC);
        self->ownedPtrF3C = obj ? (u32)Sub6C2030((void *)obj) : 0;
    }
    if (*(u32 *)0x00EB8F88 == 1) {
        u32 obj = (u32)OperatorNew(0x2D4);
        self->field95C = obj ? (u32)Sub77A830((void *)obj) : 0;
        obj = (u32)OperatorNew(0x90);
        self->field960 = obj ? (u32)Sub781630((void *)obj) : 0;
    }
    if (*(u32 *)0x00EB8FD8 == 0) {
        u32 obj = (u32)OperatorNew(0xD8);
        self->ownedPtrF10 = obj ? (u32)Sub6BD880((void *)obj) : 0;
    }
    if (*(u32 *)0x00EB8F88 == 3 || *(u32 *)0x00EB8F88 == 8) {
        u32 obj = (u32)OperatorNew(0x160);
        if (obj != 0) {
            obj = (u32)Sub6C5470((void *)obj);
            Sub6C9A10((void *)(obj + 0xC4 + 0xC4 + 0xC4 + 0xC4 + 0xC4));
        }
        self->field958 = obj;
    }
    {
        u32 obj = (u32)OperatorNew(0x20);
        if (obj != 0) {
            *(u32 *)obj = 0x009DAAC8;
            *(u32 *)(obj + 4) = (u32)self + 0xBC;
            *(u32 *)(obj + 8) = 0;
            *(u32 *)(obj + 0xC) = 0;
            *(u32 *)(obj + 0x10) = 0;
            *(u32 *)(obj + 0x14) = 0;
            *(u32 *)(obj + 0x18) = 0;
            *(u32 *)(obj + 0x1C) = 0;
        }
        self->ownedPtrF04 = obj;
    }
    {
        u32 obj = (u32)OperatorNew(0x38);
        self->ownedPtrF08 = obj ? (u32)Sub6B28F0((void *)obj) : 0;
    }
    if (((u32 *)g_configSource)[0x108 / 4] == 0xFFFFFFFF) {
        u32 obj = (u32)OperatorNew(0x78);
        if (obj != 0)
            Sub402A20((void *)obj);
    } else if (*(u32 *)0x00EB8F88 == 0 || *(u32 *)0x00EB8F88 == 0x0A) {
        // RefPairHolder at +0x1BC (receiver in edi); source value in eax.
        RefPairHolder *pair = (RefPairHolder *)((u8 *)self + 0x1BC);
        pair->AssignA(0); // source not established
        UiAssetLoader((void *)0x009DA208, (void *)self->field1BC);
        u32 obj = (u32)OperatorNew(0x62C);
        if (obj != 0)
            obj = (u32)Sub6C5C90((void *)obj);
        pair->AssignB(0); // source not established
        *(u32 *)0x00A94FD8 = 0xFFFFFFFF;
    }
    return self; // the guest returns ebx in eax
}
// ---------------------------------------------------------------------------
// 00609AB0 - task-node init plus the per-frame matrix update.
//
// Class identity is not established (vtable 0x009BAD9C on a clTaskBase node,
// kind 5). The body links the node into the task list at [[0xEC3740]+8]
// +0x3C/+0x40, zeroes a 0x140-byte work block, then loops over the four
// 0x9C-byte arena records at [0x00EAEEA4]: each record's 0xE8..0x184 block is
// copied to the stack, its +0x170 scale is clamped against the double at
// 0x00A178A8 (NaN keeps the value; otherwise 0x00A178A0 is stored and the
// arena entry is looked up), and the six scaled matrix elements of every
// reference pair are written back. A second pass scales the pairs at +0x178
// by the double at 0x00A177E0 and divides two elements by 0x00A178D0.
//
// The five pairs of the first block and the nine of the second are released
// through the shared-pointer idiom at the end of each pass.
// ---------------------------------------------------------------------------
// @lift 00609AB0
// @this ebx (the object arrives in eax from [ebp+8]; ebx takes over at 00609B50)
// @class MatrixStackNode
// @branches 58
// @indirect 56
// @extra 0x0 (zero-offset vtable stores),0x4,0x8,0xC,0x10,0x14,0x18,0x1C,0x2C,0x30 (reached through eax before ebx takes over)
MatrixStackNode *MatrixStackNode::Init_9BAD9C(void *mem)
{
    MatrixStackNode *self = (MatrixStackNode *)mem;

    // ---- clTaskBase node construction and link ---------------------------
    self->vtable = (void *)0x00A101D0;
    self->kind = 5;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field18w = 0;
    self->field14 = 0;
    {
        u32 *list = (u32 *)((u32 *)g_taskManager)[2]; // [[0xEC3740]+8]
        if (list[0x3C / 4] == 0)
            list[0x3C / 4] = (u32)self;
        if (list[0x40 / 4] != 0) {
            *(u32 *)(list[0x40 / 4] + 0x10) = (u32)self;
            self->field0C = list[0x40 / 4];
        }
        list[0x40 / 4] = (u32)self;
    }

    // ---- vtable, name string, 0x140-byte work block -----------------------
    self->vtable = (void *)0x009BAD9C;
    self->nameCap = 0x0F;
    self->nameLen = 0;
    self->nameBuf[0] = 0;
    Memset(&self->ref38, 0, 0x140);

    // ---- pass 1: four arena records --------------------------------------
    for (u32 i = 0; i < 4; ++i) {
        u8 *rec = (u8 *)(*(u32 *)g_arenaRoot + i * 0x9C);
        u8 copied[0x9C];
        for (u32 k = 0; k < 0x27; ++k) // rep movsd 0x27 dwords from +0xE8
            ((u32 *)copied)[k] = *(u32 *)(rec + 0xE8 + k * 4);

        float recordScale = *(float *)(rec + 0x170);
        if (!(recordScale != recordScale)) { // jp on fnstsw ah & 5: not NaN
            *(float *)(rec + 0x170) = *(float *)0x00A178A0;
            // 0x006749C0 - arena lookup, selector [0x00EB8FA4], index from
            // the [ebp-0xBC] local (not resolved here).
            LookupArenaEntry(0, *(u32 *)0x00EB8FA4);
        }

        // The five reference pairs of the work block are assigned from the
        // copied record slots and their matrices scaled by 1/recordScale.
        float inv = 1.0f / recordScale;
        AssignShared(&self->ref38, &self->ref3C, ((u32 *)copied)[0x00 / 4], ((u32 *)copied)[0x04 / 4], &g_objectCount, (u32 *)0);
        AssignShared(&self->ref40, &self->ref44, ((u32 *)copied)[0x08 / 4], ((u32 *)copied)[0x0C / 4], &g_objectCount, (u32 *)0);
        AssignShared(&self->ref48, &self->ref4C, ((u32 *)copied)[0x10 / 4], ((u32 *)copied)[0x14 / 4], &g_objectCount, (u32 *)0);
        AssignShared(&self->ref54, &self->ref58, ((u32 *)copied)[0x18 / 4], ((u32 *)copied)[0x1C / 4], &g_objectCount, (u32 *)0);
        ReleaseShared(0, &self->ref5C, &g_objectCount, (u32 *)0);
        if (self->ref38 != 0)
            ScaleMatrixElements((float *)self->ref38, inv);
        if (self->ref40 != 0)
            ScaleMatrixElements((float *)self->ref40, inv);
        if (self->ref48 != 0)
            ScaleMatrixElements((float *)self->ref48, inv);
        if (self->ref54 != 0)
            ScaleMatrixElements((float *)self->ref54, inv);
    }

    // ---- pass 2: the +0x178 array scaled by 0x00A177E0 --------------------
    {
        float s = (float)g_constA177E0; // fld qword; each fst rounds to float
        u32 *pairs[9] = {
            &self->field178, &self->field180, &self->field188, &self->field190,
            &self->field198, &self->field1A0, &self->field1A8, &self->field1B0,
            &self->field1B8,
        };
        u32 *refs[9] = {
            &self->field17C, &self->field184, &self->field18C, &self->field194,
            &self->field19C, &self->field1A4, &self->field1AC, &self->field1B4,
            &self->field1BC,
        };
        for (u32 k = 0; k < 9; ++k) {
            if (*pairs[k] != 0) {
                ScaleMatrixElements((float *)*pairs[k], s);
                // +0x08 of two payloads is divided by 0x00A178D0.
                if (k == 5 || k == 6)
                    ((float *)*pairs[k])[2] /= *(float *)0x00A178D0;
            }
        }
        for (u32 k = 0; k < 9; ++k) {
            if (*refs[k] != 0)
                ReleaseShared((u32 *)*pairs[k], (u32 *)refs[k], &g_objectCount, (u32 *)0);
        }
    }

    // 0x008494D0 flushes the reference slots (self in esi); the guest calls it
    // once per non-empty pair and once at the end of each pass.
    Sub8494D0(&self->ref38);
    Sub8494D0(&self->field178);

    // Mode/parameter table lookups (paths at 0x009A4CC0 / 0x009A4E9C and one
    // stack array indexed by [0x00EB8FA4]).
    asset_map_lookup_or_open((void *)0x009A4CC0);
    asset_map_lookup_or_open((void *)0x009A4E9C);
    asset_map_lookup_or_open((void *)(uintptr_t)(*(u32 *)0x00EB8FA4));

    // The allocator entry points used above dispatch through the guest
    // function table: g_allocFn (0x00943374), g_insertFn (0x009434CC),
    // g_registerFn (0x00943658) and g_freeListFn (0x0094365C).

    return self;
}
}
