// ---------------------------------------------------------------------------
// render_core.cpp - small render-side helpers (group render, continuation).
// ---------------------------------------------------------------------------
#include "mkdx/render/render_core.h"
#include "mkdx/render/clTexture.h"
namespace render {
using mkdx::g_d3d10Device;
u8 g_lockInitialized;                          // 0x00A5C33F
u8 g_criticalSection[0x18];                     // 0x00EABAAC
void (*g_enterCriticalSection)(void *);         // 0x00943170
void (*g_leaveCriticalSection)(void *);         // 0x0094316C
u8 g_tableAAA538[4 * 0x18];                     // 0x00AAA538
GuestPtr g_globalLocale;                       // 0x00AAA5A0
void (*MtxLock)(void *);                      // 0x008B5C79
void (*MtxUnlock)(void *);                    // 0x008B5C89
void (*DeleteGlobalLocale)(void **);          // 0x008B3032
u32 g_nextLocaleId;                          // 0x00AAA5A8
u32 g_quadParam0;                            // 0x00A9F374
u32 g_quadParam1;                            // 0x00A9F378
u32 g_quadParam2;                            // 0x00A9F37C
u32 g_quadParam3;                            // 0x00A9F380
GuestPtr g_renderContext;                    // 0x00EAF4A8
GuestPtr g_pRenderState;                     // 0x00EAF49C
u8 g_spriteFlagByte;                         // 0x00EAF4C8
GuestPtr g_spriteContext;                    // 0x00EAF4C4
GuestPtr g_spriteState;                      // 0x00EAF4B0
GuestPtr g_registryTable[8];                 // 0x00AAA504
GuestPtr g_taskManager;                     // 0x00EAF4B4
u32 g_cachedViewport[6];                     // 0x00EC510C
GuestPtr g_global_EAEE80;                   // 0x00EAEE80
u8 g_registryRefCounts[8];                   // 0x00AAA52C
GuestPtr g_pSceneRoot;                       // 0x00EAD0B0
GuestPtr g_sceneSub_B8;                       // 0x00EAD0B8
GuestPtr g_sceneSub_BC;                       // 0x00EAD0BC
GuestPtr g_pVfxManager;                       // 0x00EAD0C0
GuestPtr g_sceneSub_C4;                       // 0x00EAD0C4
// 0x008982D0 - copy a 3-dword range descriptor.
// Original ABI: destination in EAX, source in ECX.
// @lift 008982D0
// @this none
// @branches 0
// @indirect 0
void RangeCopy(RangeDest *out, const RangeSource *src)
{
    GuestPtr last = src->last;                   // [ecx+0x0C]
    GuestPtr first = src->first;                 // [ecx]
    out->field04 = 0;                            // [eax+4]
    out->first = first;                          // [eax]
    out->last = last;                            // [eax+8]
}
// 0x008B2F71 - store the index into the record table and lock the record.
// Original ABI: `this` (the index slot) in ECX, the value on the stack.
// @lift 008B2F71
// @this none
// @branches 1
// @indirect 0
u32 *TableAAA538Set(u32 *index, u32 value)
{
    *index = value;                             // [esi]
    if (static_cast<s32>(value) < 4)
        MtxLock(&g_tableAAA538[value * 0x18]); // [0xAAA538] record
    return index;
}
// 0x008B2F99 - look the index up in the record table and unlock the record.
// Original ABI: `this` (the index slot) in ECX.
// @lift 008B2F99
// @this none
// @branches 1
// @indirect 0
void TableAAA538Lookup(u32 *index)
{
    u32 value = *index;                         // [ecx]
    if (static_cast<s32>(value) < 4)
        MtxUnlock(&g_tableAAA538[value * 0x18]); // [0xAAA538]
}
// 0x008B3053 - MSVC std::_Tidy_global (Ghidra: tidy_global).
// @lift 008B3053
// @this none
// @branches 0
// @indirect 0
void StdTidyGlobal()
{
    u32 index;                                  // [ebp-4]
    TableAAA538Set(&index, 0);                  // 0x008B2F71
    DeleteGlobalLocale(reinterpret_cast<void **>(&g_globalLocale)); // 0x008B3032
    g_globalLocale = 0;                         // [0xAAA5A0] &= 0
    TableAAA538Lookup(&index);                  // 0x008B2F99
}
// 0x00839C10 - locked store of the object field at +0x308.
// Original ABI: object and value on the stack (ret 8).
// @lift 00839C10
// @this none
// @branches 2
// @indirect 2   (critical-section enter/leave imports)
void SetObjectField308(SceneGraphObject *object, u32 value)
{
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection); // [0x00943170]
    object->field308 = value;                   // [eax+0x308]
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection); // [0x0094316C]
}
// 0x00839C50 - locked load of the object field at +0x308.
// Original ABI: object on the stack (ret 4).
// @lift 00839C50
// @this none
// @branches 2
// @indirect 2   (critical-section enter/leave imports)
u32 GetObjectField308(SceneGraphObject *object)
{
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection); // [0x00943170]
    u32 value = object->field308;                // [eax+0x308]
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection); // [0x0094316C]
    return value;
}
// 0x0040F4E0 - write the deferred flag and the alpha frame counter from the
// low byte of the argument (Ghidra: render_set_effect_flags).
// @lift 0040F4E0
// @this none
// @branches 2
// @indirect 0
void SetEffectFlags(u32 flags)
{
    Renderer *renderer =
        reinterpret_cast<Renderer *>(AsPointer(g_pSceneRoot)); // 0x00EAD0B0
    if (renderer->target4468 != nullptr)         // [eax+0x4468]
        renderer->target4468->field111FC = flags & 0xFF; // [ecx+0x111FC]
    if (renderer->alphaTarget447C != nullptr)    // [eax+0x447C]
        renderer->alphaTarget447C->field10814 = flags & 0xFF; // [eax+0x10814]
}
// 0x00429BC0 - MSVC std::locale destructor body (Ghidra: FUN_00429bc0,
// symbol map: std_locale_dtor). Takes the locale lock, bumps the facet table
// reference when it is not -1, releases the lock.
// Original ABI: `this` in ECX, moved to ESI.
// @lift 00429BC0
// @this esi
// @class Locale
// @branches 1
// @indirect 0
void LocaleDtor(Locale *locale)
{
    u32 index;                                  // [ebp-4]
    TableAAA538Set(&index, 0);                  // 0x008B2F71 (_Lockit)
    if (locale->facetTable != 0xFFFFFFFF)        // [esi+4]
        ++locale->facetTable;
    TableAAA538Lookup(&index);                  // 0x008B2F99
}
// 0x0083B4D0 - locked read of the singleton byte at +0x160.
// @lift 0083B4D0
// @this esi
// @class SceneGraphObject
// @branches 2
// @indirect 2   (critical-section enter/leave imports)
u8 GetSingletonByte160()
{
    D3D10ResourceLoaderB();                    // 0x0083ECF0
    SceneGraphObject *object = reinterpret_cast<SceneGraphObject *>(
        GetProcessSingleton());                // 0x0083AFA0
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection);
    u8 value = object->field160;                // [esi+0x160]
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection);
    return value;
}
// 0x00404F80 - initialise each render sub-system whose root pointer is set;
// always succeeds.
// @lift 00404F80
// @this none
// @branches 5
// @indirect 0
bool InitRenderSubsystem()
{
    if (g_pSceneRoot)                          // 0x00EAD0B0
        clEffectPostEffect__create();           // 0x00406D30
    if (g_sceneSub_B8)                         // 0x00EAD0B8
        d3d10_resource_effect_registry_00412690(); // 0x00412690
    if (g_sceneSub_BC)                         // 0x00EAD0BC
        d3d10_resource_effect_registry_004107E0(); // 0x004107E0
    if (g_pVfxManager)                         // 0x00EAD0C0
        clVfxManager__init_tasks();            // 0x005E5270
    if (g_sceneSub_C4)                         // 0x00EAD0C4
        clTextureBoard__create();              // 0x0042C2E0
    return true;
}
// 0x00839D90 - locked load of the object byte at +0x30E.
// Original ABI: object on the stack (ret 4).
// @lift 00839D90
// @this none
// @branches 2
// @indirect 2   (critical-section enter/leave imports)
u8 GetObjectByte30E(SceneGraphObject *object)
{
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection); // [0x00943170]
    u8 value = object->field30E;                 // [eax+0x30E]
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection); // [0x0094316C]
    return value;
}
// 0x00428D70 - copy the locale facet reference and bump the table refcount
// under the locale lock; returns the out slot.
// Original ABI: `this` in EAX, out slot in EDI.
// @lift 00428D70
// @this eax
// @class LocaleFacetHolder
// @branches 1
// @indirect 0
FacetTable **CopyLocaleFacet(LocaleFacetHolder *self, FacetTable **out)
{
    FacetTable *facet = *self->table38;         // [eax+0x38] -> [ecx]
    *out = facet;                              // [edi] = esi
    u32 index;                                  // [ebp-4]
    TableAAA538Set(&index, 0);                  // 0x008B2F71
    if (facet->refCount != 0xFFFFFFFF)           // [esi+4]
        ++facet->refCount;
    TableAAA538Lookup(&index);                  // 0x008B2F99
    return out;
}
// 0x00429740 - MSVC std::locale::id::operator unsigned int.
// Original ABI: `this` (the id slot) in ECX.
// @lift 00429740
// @this none
// @branches 2
// @indirect 0
u32 GetLocaleFacetId(u32 *idSlot)
{
    if (*idSlot == 0) {
        u32 index;                              // [ebp-4]
        TableAAA538Set(&index, 0);              // 0x008B2F71
        if (*idSlot == 0) {
            u32 id = ++g_nextLocaleId;          // 0x00AAA5A8
            *idSlot = id;
        }
        TableAAA538Lookup(&index);              // 0x008B2F99
    }
    return *idSlot;
}
// 0x00847EB0 - release the three interface objects of a sprite batch; the
// first two through vtable +0xE8, the third through +0x5C.
// Original ABI: batch in ESI, one argument in EDI.
// @lift 00847EB0
// @this esi
// @class SpriteBatch
// @branches 3
// @indirect 3
// @extra 0x00   (offset-zero members are not seen by the checker)
void ReleaseSpriteBatch(SpriteBatch *batch, u32 arg)
{
    if (batch->object0 != nullptr) {
        void *object = batch->object0;
        void **vtable = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, u32)>(vtable[0xE8 / 4])(object, arg);
    }
    if (batch->object4 != nullptr) {
        void *object = batch->object4;
        void **vtable = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, u32)>(vtable[0xE8 / 4])(object, arg);
    }
    if (batch->object8 != nullptr) {
        void *object = batch->object8;
        void **vtable = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, u32)>(vtable[0x5C / 4])(object, arg);
    }
}
// 0x008476C0 - snapshot four globals into a 16-byte local and submit a quad
// through draw_quad_4v. The context pointer is the callee's register argument
// and the three stack arguments follow it.
// @lift 008476C0
// @this none
// @branches 0
// @indirect 0
void DrawQuadCached(u32 arg8, u32 argC, u32 arg10)
{
    u32 cached[4];
    cached[0] = g_quadParam0;                    // 0x00A9F374
    cached[1] = g_quadParam1;                    // 0x00A9F378
    cached[2] = g_quadParam2;                    // 0x00A9F37C
    cached[3] = g_quadParam3;                    // 0x00A9F380
    draw_quad_4v(AsPointer(g_renderContext),    // 0x00EAF4A8 -> EAX=arg8
                 arg8, 0, 0, argC, arg10, 1);    // 0x00836510
    (void)cached;                               // the snapshot is not read back
}
// 0x008987F0 - initialise a facet id slot: when the id pointer is null take
// the locale lock around the assignment, else copy the id. The fourth stack
// argument is stored at +0x08 either way.
// Original ABI: out in ESI, id pointer in EAX, three stack arguments (ret 0xC).
// @lift 008987F0
// @this esi
// @class LocaleFacetId
// @branches 1
// @indirect 0
// @extra 0x00   (offset-zero members are not seen by the checker)
LocaleFacetId *InitLocaleFacetId(LocaleFacetId *out, u32 *id, u32 arg8,
                                 u32 argC, u32 arg10)
{
    (void)arg8;
    (void)argC;
    out->field0 = 0;                            // [esi]
    out->field4 = 0;                            // [esi+4]
    if (id == nullptr) {
        u32 index;                              // [ebp-4]
        TableAAA538Set(&index, 3);              // 0x008B2F71
        TableAAA538Lookup(&index);              // 0x008B2F99
        out->field8 = arg10;                    // [esi+8]
        return out;
    }
    out->field0 = *id;                          // [eax]
    out->field8 = arg10;                        // [esi+8]
    return out;
}
// 0x0040F380 - bind one render target (slot 0 = rtv, slots 1..7 null) and the
// depth view, then flag the render state.
// @lift 0040F380
// @this none
// @branches 0
// @indirect 1   (device vtable +0x60 OMSetRenderTargets)
void BindSingleRenderTarget(GuestPtr rtv, GuestPtr dsv)
{
    void *device = AsPointer(g_d3d10Device);     // 0x00EABAA8
    void **vtable = *reinterpret_cast<void ***>(device);
    GuestPtr views[8] = {rtv, 0, 0, 0, 0, 0, 0, 0};
    reinterpret_cast<void (*)(void *, u32, GuestPtr *, GuestPtr)>(
        vtable[0x60 / 4])(device, 8, views, dsv);
    reinterpret_cast<RenderBinding *>(AsPointer(g_pRenderState))->fieldB4 = 1; // 0x00EAF49C+0xB4
}
// 0x00889CB0 - bind one scene plane and clear the +0x19C handle.
// Original ABI: the scene object is the only stack argument (ret 4).
// @lift 00889CB0
// @this esi
// @class SceneRenderTarget
// @branches 0
// @indirect 1   (device vtable +0x60 OMSetRenderTargets)
void BindSceneRenderTarget1(SceneRenderTarget *target)
{
    void *device = AsPointer(g_d3d10Device);     // 0x00EABAA8
    void **vtable = *reinterpret_cast<void ***>(device);
    GuestPtr views[8] = {target->field15C, 0, 0, 0, 0, 0, 0, 0}; // +0x15C
    reinterpret_cast<void (*)(void *, u32, GuestPtr *, GuestPtr)>(
        vtable[0x60 / 4])(device, 8, views, 0);
    reinterpret_cast<RenderBinding *>(AsPointer(g_pRenderState))->fieldB4 = 1; // 0x00EAF49C+0xB4
    target->field19C = 0;                       // +0x19C
}
// 0x008B2D86 - MSVC std::_Addstd (Ghidra: _Addstd): take the table lock at
// index 2, find the first free (or own) slot starting at 1, publish the node
// there and bump the per-slot byte. The original can index the 8-slot table
// with 8; that out-of-range store is preserved.
// @lift 008B2D86
// @this eax
// @class RegistryNode
// @branches 3
// @indirect 0
void AddStd(RegistryNode *node)
{
    u32 lockIndex;                              // [ebp-4]
    TableAAA538Set(&lockIndex, 2);              // 0x008B2F71
    node->slotIndex = 1;                        // +0x08
    for (;;) {
        GuestPtr entry = g_registryTable[node->slotIndex]; // 0x00AAA504
        if (entry == 0 || entry == reinterpret_cast<GuestPtr>(node))
            break;
        ++node->slotIndex;
        if (node->slotIndex >= 8)
            break;
    }
    g_registryTable[node->slotIndex] = reinterpret_cast<GuestPtr>(node);
    ++g_registryRefCounts[node->slotIndex];      // 0x00AAA52C
    TableAAA538Lookup(&lockIndex);              // 0x008B2F99
}
// 0x00429780 - MSVC std::locale::_Getfacet: facet at an index from the
// locale's table, falling back to the global locale when the table has no
// entry and the +0x14 flag allows it.
// Original ABI: `this` in ECX, index on the stack (ret 4).
// @lift 00429780
// @this ecx
// @class Locale
// @branches 4
// @indirect 0
// @delegated 0x08,0x0C,0x14   (fields of the _Locimp the register is repurposed to)
// @extra 0x00   (offset-zero member is not seen by the checker)
void *GetLocaleFacet(Locale *locale, u32 index)
{
    LocaleImp *imp = reinterpret_cast<LocaleImp *>(AsPointer(locale->imp)); // [ecx]
    void *facet = nullptr;
    if (index < imp->count_C)
        facet = reinterpret_cast<void **>(AsPointer(imp->facets_8))[index];
    if (facet == nullptr) {
        if (imp->flag_14 == 0)
            return nullptr;
        imp = reinterpret_cast<LocaleImp *>(AsPointer(global_get_AAA5A0())); // 0x008B307F
        if (index >= imp->count_C)
            return nullptr;
        facet = reinterpret_cast<void **>(AsPointer(imp->facets_8))[index];
    }
    return facet;
}
// 0x00847DC0 - sprite player batch draw, mode 1. Original ABI: object in EAX.
// @lift 00847DC0
// @this eax
// @class SpriteObject
// @branches 5
// @indirect 2   (player vtable +0x30 / +0x3C)
// @delegated 0x30,0x3C   (vtable slots of the object the register points at)
// @extra 0x00   (offset-zero member is not seen by the checker)
void SpriteDrawBatchMode1(SpriteObject *object)
{
    if (object->byte18 == 0)                     // +0x18
        return;
    bool flag = (g_spriteFlagByte & 1) != 0;     // 0x00EAF4C8
    GuestPtr context = g_spriteContext;         // 0x00EAF4C4
    GuestPtr current = reinterpret_cast<GuestPtr>(object->field0); // [eax]
    GuestPtr state = g_spriteState;             // 0x00EAF4B0
    if (flag) {
        GuestPtr alt = reinterpret_cast<GuestPtr>(object->field4); // +0x04
        if (alt != 0)
            current = alt;
    }
    if (current == 0)
        return;
    void *player = AsPointer(current);
    void **vtable = *reinterpret_cast<void ***>(player);
    if (context == 0) {
        reinterpret_cast<void (*)(void *, u32)>(vtable[0x30 / 4])(player, 1);
    } else {
        reinterpret_cast<void (*)(void *, GuestPtr, GuestPtr)>(
            vtable[0x3C / 4])(player, state, context);
    }
}
// 0x00847E10 - sprite player batch draw, mode 2 (same shape with mode 2).
// Original ABI: object in EAX.
// @lift 00847E10
// @this eax
// @class SpriteObject
// @branches 5
// @indirect 2   (player vtable +0x30 / +0x3C)
// @delegated 0x30,0x3C   (vtable slots of the object the register points at)
// @extra 0x00   (offset-zero member is not seen by the checker)
void SpriteDrawBatchMode2(SpriteObject *object)
{
    if (object->byte18 == 0)                     // +0x18
        return;
    bool flag = (g_spriteFlagByte & 1) != 0;     // 0x00EAF4C8
    GuestPtr context = g_spriteContext;         // 0x00EAF4C4
    GuestPtr current = reinterpret_cast<GuestPtr>(object->field0); // [eax]
    GuestPtr state = g_spriteState;             // 0x00EAF4B0
    if (flag) {
        GuestPtr alt = reinterpret_cast<GuestPtr>(object->field4); // +0x04
        if (alt != 0)
            current = alt;
    }
    if (current == 0)
        return;
    void *player = AsPointer(current);
    void **vtable = *reinterpret_cast<void ***>(player);
    if (context == 0) {
        reinterpret_cast<void (*)(void *, u32)>(vtable[0x30 / 4])(player, 2);
    } else {
        reinterpret_cast<void (*)(void *, GuestPtr, GuestPtr)>(
            vtable[0x3C / 4])(player, state, context);
    }
}
// 0x00889D40 - clear the scene render target to (0,0,0,0) and notify the
// masked-set helper. Original ABI: the scene object is the only stack
// argument (ret 4).
// @lift 00889D40
// @this esi
// @class SceneRenderTarget
// @branches 0
// @indirect 1   (device vtable +0x8C ClearRenderTargetView)
// @delegatedGlobals 0xA57ABC
void ClearSceneTarget(SceneRenderTarget *target)
{
    network__member_00887F40();                 // 0x00887F40
    void *device = AsPointer(g_d3d10Device);     // 0x00EABAA8
    void **vtable = *reinterpret_cast<void ***>(device);
    f32 color[4] = {0.0f, 0.0f, 0.0f, 0.0f};     // [ebp-0x14..-8]
    reinterpret_cast<void (*)(void *, GuestPtr, f32 *)>(
        vtable[0x8C / 4])(device, target->field15C, color); // +0x15C
    MaskedSetDrawer__helper_00887DE0(target);    // 0x00887DE0 (this EAX)
}
// 0x00404FD0 - shut the render sub-systems down in creation order; always
// succeeds.
// @lift 00404FD0
// @this none
// @branches 5
// @indirect 0
bool ShutdownRenderSubsystem()
{
    if (g_sceneSub_C4)                         // 0x00EAD0C4
        clTextureBoard__release();              // 0x0042C4B0
    if (g_pVfxManager)                         // 0x00EAD0C0
        clVfxManager__destroy(g_pVfxManager);   // 0x005E5620
    if (g_sceneSub_B8)                         // 0x00EAD0B8
        clEventGrd__helper_00412DB0();          // 0x00412DB0
    if (g_sceneSub_BC)                         // 0x00EAD0BC
        render_subsystem_deinit_00410950(g_sceneSub_BC); // 0x00410950
    if (g_pSceneRoot)                          // 0x00EAD0B0
        clRenderManager__dtor(g_pSceneRoot);    // 0x00407FF0
    return true;
}
// 0x00847830 - insert a draw-batch node into the per-type list at
// [0xEAF4B4]+4+type*0x80 and link it with the list tail.
// Original ABI: node in EAX, type in ECX, three stack arguments (ret 0xC).
// @lift 00847830
// @this eax
// @class DrawBatchNode
// @branches 3
// @indirect 0
// @extra 0x00   (offset-zero member is not seen by the checker)
void RegisterDrawBatch(DrawBatchNode *node, u32 type, u32 owner, u32 a, u32 b)
{
    node->field10 = owner;                      // +0x10
    node->field14 = a;                          // +0x14
    node->field18 = b;                          // +0x18
    node->type = type;                          // [eax]
    node->field4 = 0;                           // +0x04
    node->prev8 = nullptr;                      // +0x08
    node->nextC = nullptr;                      // +0x0C

    if (g_taskManager == 0)                     // 0x00EAF4B4
        return;
    TaskManager *manager =
        reinterpret_cast<TaskManager *>(AsPointer(g_taskManager));
    DrawBatchList *list = reinterpret_cast<DrawBatchList *>(
        manager->lists + type * 0x80);           // shl ecx,7; add [edx+4]
    if (list->head == nullptr)
        list->head = node;                      // [ecx]
    if (list->tail != nullptr) {
        list->tail->nextC = node;                // [edx+0xC]
        node->prev8 = list->tail;                // [eax+8]
    }
    list->tail = node;                          // [ecx+4]
}
// 0x0088A3C0 - render helper: when the timing value is non-negative, offset
// the caller's value by it, push the result through vtable +0x14 and store the
// float returned by vtable +0x04 at +0x3C.
// Original ABI: state object in ESI, one float stack argument (ret 4).
// @lift 0088A3C0
// @this esi
// @class SceneEffectState
// @branches 1
// @indirect 2   (object vtable +0x14 / +0x04)
void Helper0088A3C0(SceneEffectState *state, f32 value)
{
    f32 result = 0.0f;                          // [ebp-4]
    EffectTiming *timing = state->timing18;      // +0x18
    s32 timingValue = timing->value14;           // [eax+0x14]
    s32 local8 = timingValue;                    // [ebp-8]
    if (timingValue >= 0) {
        result = value - static_cast<f32>(timing->valueC); // fisub [eax+0xC]
        result = result + static_cast<f32>(local8);         // fiadd [ebp-8]
    }

    void *object = state->object30;              // +0x30
    void **vtable = *reinterpret_cast<void ***>(object);
    reinterpret_cast<void (*)(void *, f32)>(vtable[0x14 / 4])(object, result);
    f32 returned = reinterpret_cast<f32 (*)(void *)>(vtable[0x04 / 4])(object);
    state->result3C = returned;                  // +0x3C
}
// 0x0040F2A0 - bind a two-view render-target set (+0x4E8, [root+0x4468]
// +0x10B00) with the depth view at +0x8B8 and flag the state with 2.
// Original ABI: the root object is in EAX.
// @lift 0040F2A0
// @this eax
// @class Renderer
// @branches 0
// @indirect 1   (device vtable +0x60 OMSetRenderTargets)
void BindTargetSet4E8(Renderer *renderer)
{
    GuestPtr view0 = renderer->field4E8;         // +0x4E8
    RenderTarget *target = reinterpret_cast<RenderTarget *>(
        AsPointer(reinterpret_cast<GuestPtr>(renderer->target4468))); // +0x4468
    GuestPtr depth = renderer->field8B8;        // +0x8B8
    GuestPtr view1 = target->field10B00;         // +0x10B00
    void *device = AsPointer(g_d3d10Device);     // 0x00EABAA8
    void **vtable = *reinterpret_cast<void ***>(device);
    GuestPtr views[8] = {view0, view1, 0, 0, 0, 0, 0, 0};
    reinterpret_cast<void (*)(void *, u32, GuestPtr *, GuestPtr)>(
        vtable[0x60 / 4])(device, 8, views, depth);
    reinterpret_cast<RenderBinding *>(AsPointer(g_pRenderState))->fieldB4 = 2; // 0x00EAF49C+0xB4
}
// 0x0040F310 - same bind with the first view at +0x449C.
// Original ABI: the root object is in EAX.
// @lift 0040F310
// @this eax
// @class Renderer
// @branches 0
// @indirect 1   (device vtable +0x60 OMSetRenderTargets)
void BindGBufferMRT(Renderer *renderer)
{
    GuestPtr view0 = renderer->field449C;        // +0x449C
    RenderTarget *target = reinterpret_cast<RenderTarget *>(
        AsPointer(reinterpret_cast<GuestPtr>(renderer->target4468))); // +0x4468
    GuestPtr depth = renderer->field8B8;        // +0x8B8
    GuestPtr view1 = target->field10B00;         // +0x10B00
    void *device = AsPointer(g_d3d10Device);     // 0x00EABAA8
    void **vtable = *reinterpret_cast<void ***>(device);
    GuestPtr views[8] = {view0, view1, 0, 0, 0, 0, 0, 0};
    reinterpret_cast<void (*)(void *, u32, GuestPtr *, GuestPtr)>(
        vtable[0x60 / 4])(device, 8, views, depth);
    reinterpret_cast<RenderBinding *>(AsPointer(g_pRenderState))->fieldB4 = 2; // 0x00EAF49C+0xB4
}
// 0x0088A370 - store helper: push the argument through vtable +0x2C, read the
// float back from vtable +0x04, cache it at +0x3C and clamp it against the int
// at [obj+0x1C].
// Original ABI: state object in ESI, one float stack argument (ret 4).
// @lift 0088A370
// @this esi
// @class SceneEffectState
// @branches 1
// @indirect 2   (object vtable +0x2C / +0x04)
void Helper0088A370(SceneEffectState *state, f32 value)
{
    void *object = state->object30;              // +0x30
    void **vtable = *reinterpret_cast<void ***>(object);
    reinterpret_cast<void (*)(void *, f32)>(vtable[0x2C / 4])(object, value);
    f32 returned = reinterpret_cast<f32 (*)(void *)>(vtable[0x04 / 4])(object);
    f32 stored = returned;
    void **clampObject = *reinterpret_cast<void ***>(state->object1C); // +0x1C
    s32 limit = static_cast<s32>(reinterpret_cast<uintptr_t>(clampObject[0]));
    state->result3C = stored;                    // +0x3C
    // fcompp + fnstsw/test ah,0x41/jp: the body runs when the int is <= the
    // stored float (unordered skips).
    if (static_cast<f32>(limit) <= stored) {
        --limit;
        state->result3C = static_cast<f32>(limit); // +0x3C
    }
}
// 0x004062D0 - push four floats into the four sub-object interfaces at
// +0xAC..+0xB8 through vtable slot +0x64.
// Original ABI: this in EAX, four float stack arguments (ret 0x10).
// @lift 004062D0
// @this esi   (this arrives in EAX and is moved to ESI)
// @class FloatSetters
// @branches 0
// @indirect 4   (four vtable +0x64 calls)
void SetSubobjectFloats(FloatSetters *setters, f32 v0, f32 v1, f32 v2, f32 v3)
{
    f32 values[4] = {v0, v1, v2, v3};
    GuestPtr interfaces[4] = {setters->interfaceAC, setters->interfaceB0,
                              setters->interfaceB4, setters->interfaceB8};
    for (int i = 0; i < 4; ++i) {
        void *iface = AsPointer(interfaces[i]);
        void **vtable = *reinterpret_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *, f32)>(vtable[0x64 / 4])(
            iface, values[i]);
    }
}
// 0x008475A0 - snapshot the six viewport fields, write the new rectangle and
// submit it through RSSetViewports. Returns the snapshot base 0xEC510C.
// Original ABI: this in ECX, four stack arguments (ret 0x10).
// @lift 008475A0
// @this ecx
// @class ViewportState
// @branches 0
// @indirect 1   (device vtable +0x78 RSSetViewports)
// @delegated 0x78   (device vtable slot read, the register is repurposed)
u32 *SetViewport(ViewportState *state, u32 x, u32 y, u32 w, u32 h)
{
    g_cachedViewport[0] = state->field128;       // 0x00EC510C
    g_cachedViewport[1] = state->field12C;       // 0x00EC5110
    g_cachedViewport[2] = state->field130;       // 0x00EC5114
    g_cachedViewport[3] = state->field134;       // 0x00EC5118
    g_cachedViewport[4] = state->field138;       // 0x00EC511C
    g_cachedViewport[5] = state->field13C;       // 0x00EC5120

    state->field138 = 0.0f;                      // +0x138
    state->field130 = w;                        // +0x130
    state->field13C = 1.0f;                      // +0x13C
    state->field134 = h;                        // +0x134
    state->field128 = x;                        // +0x128
    state->field12C = y;                        // +0x12C

    void *device = AsPointer(g_d3d10Device);     // 0x00EABAA8
    void **vtable = *reinterpret_cast<void ***>(device);
    reinterpret_cast<void (*)(void *, u32, void *)>(
        vtable[0x78 / 4])(device, 1, &state->field128);
    return g_cachedViewport;
}
// 0x00405B40 - line-geometry subsystem helper: read the line manager's
// +0x5C object and, when it is enabled and has a handle, fetch or release the
// indexed resource and store the resulting flag.
// Original ABI: state object in ESI, one stack argument (ret 4).
// @lift 00405B40
// @this esi
// @class LineGeometryState
// @branches 6
// @indirect 0
void LineGeometrySubsystem(LineGeometryState *state, u32 arg)
{
    state->flag18 = 0;                          // +0x18
    void *owner = AsPointer(g_global_EAEE80);    // 0x00EAEE80
    if (owner == nullptr)
        return;
    u32 *manager = *reinterpret_cast<u32 **>(
        static_cast<u8 *>(owner) + 0x4C);        // [owner+0x4C]
    if (manager == nullptr)
        return;
    u8 *record = reinterpret_cast<u8 *>(manager[0x5C / 4]); // [manager+0x5C]
    if (record[0x10] == 0)                       // byte [record+0x10]
        return;
    if (*reinterpret_cast<u32 *>(record + 4) == 0) // [record+4]
        return;

    u32 handle = manager[0];                    // [manager]
    u32 previous = state->handle14;              // +0x14
    if (handle != 0) {
        // this is zeroed in ECX at the call site; the five stack arguments
        // are (handle, arg, previous, -0xA, 0xA).
        handle = clmakelinemanager__00431990(handle, arg, previous,
                                             0xFFFFFFF6, 0xA); // 0x00431990
    }
    state->handle14 = handle;                   // +0x14
    if (handle == 0xFFFFFFFF)
        return;
    u8 result = scene_graph__helper_00431560(AsPointer(handle), record); // 0x00431560
    state->flag18 = result;                      // +0x18
}
// 0x0041F130 - bind the resource through vtable +0x64 when one is given,
// re-apply the fixed 0x1E0 technique pass, then release the indexed target
// through vtable +0x10 and +0x1C.
// Original ABI: state object in ESI, index and resource on the stack (ret 4).
// @lift 0041F130
// @this esi
// @class MathHelperState
// @branches 1
// @indirect 3   (resource vtable +0x64, target vtable +0x10 / +0x1C)
// @extra 0x10658   (indexed array is reached through scaled addressing)
void MathHelper0041F130(MathHelperState *state, u32 index, void *resource)
{
    void *root = AsPointer(g_pSceneRoot);        // 0x00EAD0B0
    if (resource != nullptr) {
        void *iface = AsPointer(state->field10628); // +0x10628
        GuestPtr bound = *reinterpret_cast<GuestPtr *>(
            static_cast<u8 *>(resource) + 0x10C);   // [resource+0x10C]
        void **vtable = *reinterpret_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *, GuestPtr)>(
            vtable[0x64 / 4])(iface, bound);
    }

    render_apply_technique_pass(root, 0x1E0, 0, 0, 0xFFFFFFFF); // 0x0040F3E0

    void *target = AsPointer(state->targets_10658[index]); // +0x10658
    void **vtable = *reinterpret_cast<void ***>(target);
    reinterpret_cast<void (*)(void *, u32)>(vtable[0x10 / 4])(target, 0);
    vtable = *reinterpret_cast<void ***>(target);
    reinterpret_cast<void (*)(void *, u32)>(vtable[0x1C / 4])(target, 0);
}
}
namespace xelib {
using namespace render;
// 0x00836F20 - LIKELY: volume-texture test. Fails on an invalid hresult, on
// hresult 1, on a null texture; refreshes the descriptor when +0x11C is zero
// and then reports whether +0x11C equals 9.
// Original ABI: `this` in ESI.
// @lift 00836F20
// @this esi
// @class clTexture
// @branches 4
// @indirect 1   (texture vtable +0x20 GetDesc)
// @extra 0x118   (descriptor address only reached through lea)
bool clTexture::IsVolumeTexture()
{
    if (hresult < 0)                           // +0x130
        return false;
    if (hresult == 1)                          // +0x130
        return false;
    if (texture == 0)                          // +0x10C
        return false;
    if (desc1 == 0) {                          // +0x11C
        void *tex = AsPointer(texture);
        void **vtable = *reinterpret_cast<void ***>(tex);
        reinterpret_cast<void (*)(void *, u32 *, void *)>(vtable[0x20 / 4])(
            tex, &desc0, tex);                 // [esi+0x118]
    }
    return desc1 == 9;                         // +0x11C
}
// 0x00836F70 - LIKELY: cube-texture test, same shape with +0x11C == 8.
// Original ABI: `this` in ESI.
// @lift 00836F70
// @this esi
// @class clTexture
// @branches 4
// @indirect 1   (texture vtable +0x20 GetDesc)
// @extra 0x118   (descriptor address only reached through lea)
bool clTexture::IsCubeTexture()
{
    if (hresult < 0)                           // +0x130
        return false;
    if (hresult == 1)                          // +0x130
        return false;
    if (texture == 0)                          // +0x10C
        return false;
    if (desc1 == 0) {                          // +0x11C
        void *tex = AsPointer(texture);
        void **vtable = *reinterpret_cast<void ***>(tex);
        reinterpret_cast<void (*)(void *, u32 *, void *)>(vtable[0x20 / 4])(
            tex, &desc0, tex);                 // [esi+0x118]
    }
    return desc1 == 8;                         // +0x11C
}
}
