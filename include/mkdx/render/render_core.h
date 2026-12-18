// ---------------------------------------------------------------------------
// render_core.h - shared render-side helpers (group render, continuation).
//
// Small leaf bodies lifted from the render band: STL range descriptors, the
// 0xAAA538 0x18-byte record table, the global-locale tidy helper and the
// lock-guarded +0x308 accessors.
// ---------------------------------------------------------------------------
#pragma once

#include "Common.h"

namespace render {

// Critical-section state (also used by the D3D10 group).
extern u8 g_lockInitialized;                  // 0x00A5C33F
extern u8 g_criticalSection[0x18];             // 0x00EABAAC
extern void (*g_enterCriticalSection)(void *); // 0x00943170 (import slot)
extern void (*g_leaveCriticalSection)(void *); // 0x0094316C (import slot)

// The 0x18-byte record table guarded by one mutex per record (008B2F71/99).
extern u8 g_tableAAA538[4 * 0x18];            // 0x00AAA538

// Global locale pointer tidied by 0x008B3053.
extern GuestPtr g_globalLocale;              // 0x00AAA5A0

// Render/sub-system roots around 0x00EAD0B0 (rtti-inventory.md and
// classes-managers.md name the first and the fourth).
extern GuestPtr g_pSceneRoot;                // 0x00EAD0B0 scene/demo root
extern GuestPtr g_sceneSub_B8;               // 0x00EAD0B8 role not established
extern GuestPtr g_sceneSub_BC;               // 0x00EAD0BC role not established
extern GuestPtr g_pVfxManager;               // 0x00EAD0C0 clVfxManager
extern GuestPtr g_sceneSub_C4;               // 0x00EAD0C4 role not established

// Deferred-flag target reached through the renderer (+0x4468).
struct RenderTarget {
    u8 pad000[0x10B00];                       // +0x000..+0x10B00
    GuestPtr field10B00;                     // +0x10B00 bound view
    u8 pad10B04[0xAF8];                       // +0x10B04..+0x111FC
    u32 field111FC;                           // +0x111FC
};
// Alpha frame counter target reached through the renderer (+0x447C).
struct AlphaTarget {
    u8 pad000[0x1061C];                       // +0x000..+0x1061C
    u32 field1061C;                           // +0x1061C state compared with 2
    u8 pad10620[0x1F4];                        // +0x10620..+0x10814
    u32 field10814;                           // +0x10814
};
struct Renderer {
    u8 pad000[0x4468];                        // +0x000..+0x4468
    RenderTarget *target4468;                 // +0x4468
    u8 pad446C[0x10];                          // +0x446C..+0x447C
    AlphaTarget *alphaTarget447C;             // +0x447C
    u8 pad4480[0x1C];                          // +0x4480..+0x449C
    GuestPtr field449C;                      // +0x449C
    GuestPtr field44A0;                      // +0x44A0 registry object
    u8 pad44A4[0x44];                          // +0x44A4..+0x4E8
    GuestPtr field4E8;                       // +0x4E8
    u8 pad4EC[0x3CC];                          // +0x4EC..+0x8B8
    GuestPtr field8B8;                       // +0x8B8
};

// MSVC std::locale: the facet table reference lives at +0x04.
struct Locale {
    u32 imp;                                  // +0x00 _Locimp pointer
    u32 facetTable;                           // +0x04
};

// Facet table header: the shared reference count sits at +0x04.
struct FacetTable {
    u8 pad000[4];                             // +0x000
    u32 refCount;                             // +0x04
};
// Holder whose +0x38 points at a facet-table reference.
struct LocaleFacetHolder {
    u8 pad000[0x38];                          // +0x000..+0x38
    FacetTable **table38;                     // +0x38 pointer to the facet pointer
};

// Next facet id handed out by std::locale::id::operator unsigned int.
extern u32 g_nextLocaleId;                    // 0x00AAA5A8

// Sprite batch released by 0x00847EB0: three interface objects with vtables.
struct SpriteBatch {
    void *object0;                            // +0x00
    void *object4;                            // +0x04
    void *object8;                            // +0x08
};

// Cached quad state copied into the draw call (0x008476C0).
extern u32 g_quadParam0;                      // 0x00A9F374
extern u32 g_quadParam1;                      // 0x00A9F378
extern u32 g_quadParam2;                      // 0x00A9F37C
extern u32 g_quadParam3;                      // 0x00A9F380
extern GuestPtr g_renderContext;              // 0x00EAF4A8

// Render-state object at 0x00EAF49C: the +0xB4 flag is set after a bind.
extern GuestPtr g_pRenderState;              // 0x00EAF49C
struct RenderBinding {
    u8 pad000[0xB4];                          // +0x000..+0xB4
    u32 fieldB4;                              // +0xB4
};

// Sprite player state (0x00847DC0 / 0x00847E10).
extern u8 g_spriteFlagByte;                   // 0x00EAF4C8 low bit selects the path
extern GuestPtr g_spriteContext;              // 0x00EAF4C4
extern GuestPtr g_spriteState;                // 0x00EAF4B0
struct SpriteObject {
    void *field0;                             // +0x00
    void *field4;                             // +0x04 used when the flag byte is set
    u8 pad008[0x10];                          // +0x08..+0x18
    u8 byte18;                                // +0x18 mode byte
};

// The 8-slot registry and its per-slot reference bytes (std::_Addstd).
extern GuestPtr g_registryTable[8];           // 0x00AAA504
extern u8 g_registryRefCounts[8];            // 0x00AAA52C
struct RegistryNode {
    u8 pad000[8];                             // +0x000
    u32 slotIndex;                            // +0x08
};

// Scene render-target object bound by 0x00889CB0.
struct SceneRenderTarget {
    u8 pad000[0x15C];                         // +0x000..+0x15C
    GuestPtr field15C;                       // +0x15C render-target view
    u8 pad160[0x3C];                          // +0x160..+0x19C
    u32 field19C;                            // +0x19C cleared after the bind
};

// Facet table reached through a locale: array at +0x08, count +0x0C, flag
// byte +0x14.
struct LocaleImp {
    u8 pad000[8];                             // +0x000
    GuestPtr facets_8;                       // +0x08 facet array
    u32 count_C;                             // +0x0C
    u8 pad010[4];                             // +0x010
    u8 flag_14;                              // +0x14
};

// Draw-batch node linked into the per-type lists at [0xEAF4B4]+4 (0x00847830).
extern GuestPtr g_taskManager;               // 0x00EAF4B4
struct DrawBatchNode {
    u32 type;                                 // +0x00
    u32 field4;                               // +0x04
    DrawBatchNode *prev8;                     // +0x08
    DrawBatchNode *nextC;                     // +0x0C
    u32 field10;                              // +0x10
    u32 field14;                              // +0x14
    u32 field18;                              // +0x18
};
struct DrawBatchList {
    DrawBatchNode *head;                      // +0x00
    DrawBatchNode *tail;                      // +0x04
};
struct TaskManager {
    u8 pad000[4];                             // +0x000
    u8 lists[1];                              // +0x004 per-type lists, stride 0x80
};

// Scene-effect state used by 0x0088A3C0.
struct EffectTiming {
    u8 pad000[0xC];                           // +0x000
    s32 valueC;                               // +0x0C
    s32 value14;                              // +0x14
};
struct SceneEffectState {
    u8 pad000[0x18];                          // +0x000..+0x18
    EffectTiming *timing18;                   // +0x18
    void *object1C;                           // +0x1C
    u8 pad20[0x10];                           // +0x20..+0x30
    void *object30;                           // +0x30
    u8 pad34[8];                              // +0x34..+0x3C
    f32 result3C;                             // +0x3C
};

// Four sub-object interfaces set by 0x004062D0.
struct FloatSetters {
    u8 pad000[0xAC];                          // +0x000..+0xAC
    GuestPtr interfaceAC;                    // +0xAC
    GuestPtr interfaceB0;                    // +0xB0
    GuestPtr interfaceB4;                    // +0xB4
    GuestPtr interfaceB8;                    // +0xB8
};

// Viewport record written by 0x008475A0.
struct ViewportState {
    u8 pad000[0x128];                         // +0x000..+0x128
    u32 field128;                             // +0x128
    u32 field12C;                             // +0x12C
    u32 field130;                             // +0x130
    u32 field134;                             // +0x134
    f32 field138;                             // +0x138
    f32 field13C;                             // +0x13C
};
extern u32 g_cachedViewport[6];               // 0x00EC510C snapshot of the six fields

// Line-geometry helper object (0x00405B40).
extern GuestPtr g_global_EAEE80;             // 0x00EAEE80 role not established
struct LineGeometryState {
    u8 pad000[0x14];                          // +0x000..+0x14
    u32 handle14;                             // +0x14
    u8 flag18;                                // +0x18
};

// Math helper object (0x0041F130).
struct MathHelperState {
    u8 pad000[0x10628];                       // +0x000..+0x10628
    GuestPtr field10628;                     // +0x10628 interface with vtable +0x64
    u8 pad1062C[0x2C];                         // +0x1062C..+0x10658
    GuestPtr targets_10658[];                // +0x10658 indexed by the stack argument
};

// Facet id slot filled by 0x008987F0.
struct LocaleFacetId {
    u32 field0;                               // +0x00
    u32 field4;                               // +0x04
    u32 field8;                               // +0x08
};

// Import slots used by the table helpers.
extern void (*MtxLock)(void *);             // 0x008B5C79 (__Mtxlock)
extern void (*MtxUnlock)(void *);           // 0x008B5C89 (__Mtxunlock)
extern void (*DeleteGlobalLocale)(void **); // 0x008B3032 (__Deletegloballocale)

// The object addressed by the lock-guarded accessors. Fields observed so far
// across the render/scene-graph groups; the layout grows as groups land.
struct SceneGraphObject {
    u8 pad000[0x160];                          // +0x000..+0x160
    u8 field160;                              // +0x160 read by 0x0083B4D0
    u8 pad161[0x44];                          // +0x161..+0x1A5
    u8 field1A5;                              // +0x1A5 written under the lock by 0x008390C0
    u8 pad1A6[0x11A];                          // +0x1A6..+0x2C0
    u32 field2C0;                             // +0x2C0
    u8 pad2C4[0x3A];                           // +0x2C4..+0x2FE
    u8 field2FE;                              // +0x2FE
    u8 pad2FF[9];                             // +0x2FF..+0x308
    u32 field308;                             // +0x308
    u8 pad30C[2];                             // +0x30C..+0x30E
    u8 field30E;                              // +0x30E
    u8 pad30F[0x4D];                           // +0x30F..+0x35C
    u32 field35C;                             // +0x35C
    u8 pad360[0x10];                           // +0x360..+0x370
    u32 field370;                             // +0x370
};

// 3-dword range descriptor copied by 0x008982D0 (source has a 0x0C gap).
struct RangeSource {
    GuestPtr first;                           // +0x00
    u8 pad004[8];                             // +0x04..+0x0C
    GuestPtr last;                            // +0x0C
};
struct RangeDest {
    GuestPtr first;                           // +0x00
    GuestPtr field04;                         // +0x04 zeroed by the copy
    GuestPtr last;                            // +0x08
};

// 0x008982D0 - out[0] = src[0]; out[1] = 0; out[2] = src[0x0C].
void RangeCopy(RangeDest *out, const RangeSource *src); // dst EAX, src ECX

// 0x008B2F71 - store the index in the table record and lock that record.
u32 *TableAAA538Set(u32 *index, u32 value);   // this ECX, value on stack (ret 4)

// 0x008B2F99 - look the index up in the table and unlock that record.
void TableAAA538Lookup(u32 *index);           // this ECX

// 0x0083ECF0 - D3D10 resource loader hub (symbol map, confirmed).
void D3D10ResourceLoaderB();                  // 0x0083ECF0

// 0x0083AFA0 - lazy application singleton getter (see externals.tsv).
void *GetProcessSingleton();                  // 0x0083AFA0

// 0x0040F4E0 - write the deferred flag and the alpha frame counter.
void SetEffectFlags(u32 flags);               // dl = flags

// 0x00429BC0 - MSVC std::locale destructor body.
void LocaleDtor(Locale *locale);              // this arrives in ECX, used in ESI

// 0x0083B4D0 - locked read of the singleton byte at +0x160.
u8 GetSingletonByte160();                    // 0x0083B4D0

// 0x00404F80 - initialise the render sub-systems when their roots exist.
bool InitRenderSubsystem();                  // 0x00404F80

// Cross-group entry points called by the sub-system init (out of batch).
void clEffectPostEffect__create();            // 0x00406D30
void d3d10_resource_effect_registry_00412690(); // 0x00412690
void d3d10_resource_effect_registry_004107E0(); // 0x004107E0
void clVfxManager__init_tasks();               // 0x005E5270
void clTextureBoard__create();               // 0x0042C2E0

// 0x00839D90 - locked load of the object byte at +0x30E.
u8 GetObjectByte30E(SceneGraphObject *object); // 0x00839D90 (ret 4)

// 0x00428D70 - copy the locale facet reference and bump its count under the
// locale lock. Returns the out slot.
FacetTable **CopyLocaleFacet(LocaleFacetHolder *self,
                             FacetTable **out); // this EAX

// 0x00429740 - MSVC std::locale::id::operator unsigned int: lazily assign
// and return the facet id.
u32 GetLocaleFacetId(u32 *idSlot);            // this ECX

// 0x00847EB0 - release the three interface objects of a sprite batch.
void ReleaseSpriteBatch(SpriteBatch *batch, u32 arg); // batch ESI

// 0x008476C0 - cached quad draw: snapshot four globals and submit a 4-vertex
// quad through draw_quad_4v.
void DrawQuadCached(u32 arg8, u32 argC, u32 arg10);    // ret 0xC

// 0x008987F0 - initialise a facet id slot and fill it from the id pointer.
LocaleFacetId *InitLocaleFacetId(LocaleFacetId *out, u32 *id, u32 arg8,
                                 u32 argC, u32 arg10);  // out ESI, id EAX

// 0x00836510 - 4-vertex quad drawer (symbol map, confirmed). The context is
// the register argument (EAX) plus the stack arguments.
void draw_quad_4v(void *context, u32 regArg, u32 a, u32 b, u32 c, u32 d,
                  u32 one);                  // 0x00836510

// 0x0040F380 - bind one render target: OMSetRenderTargets(8, {rtv, NULL x7},
// dsv) through device vtable +0x60, then flag the render state.
void BindSingleRenderTarget(GuestPtr rtv, GuestPtr dsv); // 0x0040F380

// 0x00889CB0 - bind one scene plane: OMSetRenderTargets(8,
// {obj+0x15C, NULL x7}, NULL), flag the render state and clear obj+0x19C.
void BindSceneRenderTarget1(SceneRenderTarget *target);  // 0x00889CB0

// 0x008B2D86 - MSVC std::_Addstd: register the node in the first free slot.
void AddStd(RegistryNode *node);            // 0x008B2D86

// 0x00429780 - MSVC std::locale::_Getfacet: return the facet at an index,
// falling back to the global locale.
void *GetLocaleFacet(Locale *locale, u32 index); // 0x00429780

// 0x00847DC0 / 0x00847E10 - sprite player batch draw (mode 1 / mode 2).
void SpriteDrawBatchMode1(SpriteObject *object); // 0x00847DC0
void SpriteDrawBatchMode2(SpriteObject *object); // 0x00847E10

// 0x008B307F - returns the global pointer stored at 0xAAA5A0.
GuestPtr global_get_AAA5A0();

// 0x00889D40 - clear the scene render target [obj+0x15C] to (0,0,0,0).
void ClearSceneTarget(SceneRenderTarget *target);       // 0x00889D40

// 0x00404FD0 - shut the render sub-systems down in creation order.
bool ShutdownRenderSubsystem();             // 0x00404FD0

// 0x00847830 - register a draw-batch node in its per-type list.
void RegisterDrawBatch(DrawBatchNode *node, u32 type, u32 owner, u32 a,
                       u32 b);              // 0x00847830 (node EAX, type ECX, ret 0xC)

// 0x0088A3C0 - render helper: clamp a timing value and push it through the
// object vtable, then store the float the second slot returns.
void Helper0088A3C0(SceneEffectState *state, f32 value); // 0x0088A3C0

// Cross-group entry points called by the clear/shutdown bodies (out of batch).
void network__member_00887F40();             // 0x00887F40
void MaskedSetDrawer__helper_00887DE0(void *object); // 0x00887DE0 (this EAX)
void clTextureBoard__release();             // 0x0042C4B0
void clVfxManager__destroy(GuestPtr manager); // 0x005E5620
void clEventGrd__helper_00412DB0();          // 0x00412DB0
void render_subsystem_deinit_00410950(GuestPtr object); // 0x00410950
void clRenderManager__dtor(GuestPtr root);   // 0x00407FF0

// 0x0040F2A0 - bind the +0x4E8 view set through the device.
void BindTargetSet4E8(Renderer *renderer);    // 0x0040F2A0 (this EAX)

// 0x0040F310 - bind the G-buffer MRT through the device.
void BindGBufferMRT(Renderer *renderer);      // 0x0040F310 (this EAX)

// 0x0088A370 - store helper: push the float through vtable +0x2C, read the
// float back from +0x04, keep it clamped against an int at +0x1C.
void Helper0088A370(SceneEffectState *state, f32 value); // 0x0088A370

// 0x004062D0 - push four floats into the four sub-object interfaces at
// +0xAC..+0xB8 through vtable slot +0x64.
void SetSubobjectFloats(FloatSetters *setters, f32 v0, f32 v1, f32 v2,
                        f32 v3);              // this EAX, ret 0x10

// 0x008475A0 - snapshot the six viewport fields to 0xEC510C, store the new
// rect and call RSSetViewports(1, &rect) through device vtable +0x78.
u32 *SetViewport(ViewportState *state, u32 x, u32 y, u32 w, u32 h); // this ECX, ret 0x10

// 0x00405B40 - line-geometry subsystem helper (symbol map, likely).
void LineGeometrySubsystem(LineGeometryState *state, u32 arg); // this ESI, ret 4

// 0x0041F130 - release one indexed target through vtable +0x10/+0x1C after an
// optional bind through +0x64; re-apply pass 0x1E0 first.
void MathHelper0041F130(MathHelperState *state, u32 index, void *resource); // this ESI, ret 4

// Cross-group entry points called by these bodies (out of batch).
u32 clmakelinemanager__00431990(u32 handle, u32 arg, u32 previous, u32 negA,
                                u32 A);       // 0x00431990 (this ECX)
u8 scene_graph__helper_00431560(void *object, void *record); // 0x00431560 (this ECX)
void render_apply_technique_pass(void *target, u32 size, u32 a, u32 b,
                                 u32 c);       // 0x0040F3E0

// 0x008B3053 - MSVC std::_Tidy_global: guard a local table index, delete the
// global locale and clear it, then unlock the record.
void StdTidyGlobal();

} // namespace render
