// ---------------------------------------------------------------------------
// d3d10_resource.h - d3d10-resource group (continuation pass cont-backend3-res).
//
// Classes and globals for the reconstructed D3D10 resource/effect registry
// bodies. Field offsets are guest byte offsets from the lifts.
// ---------------------------------------------------------------------------
#pragma once
#include "Common.h"
#include "render_core.h"
namespace d3d10_res {
// ---------------------------------------------------------------------------
// 0x0042A3E0 - clEffectNamCam effect creation
// ---------------------------------------------------------------------------
// Forward declaration only: the 0x10644-byte effect object is out of this
// slice (type corpus: mkdx_cl_effect_nam_cam, sizeof 0x10644 CONFIRMED).
struct clEffectNamCam;
// Sub-object passed to the effect registry by 0x006E66C0.
struct SceneSubObject {
    u8 pad000[0x214];                         // +0x000..+0x214
    u8 subobject_214[0x10];                    // +0x214 base passed in ECX
    u32 field224;                             // +0x224 argument pushed first
};
// State object updated by 0x006DAE90.
struct StateObject {
    void **vtable;                            // +0x00
    u8 pad004[0x5C];                          // +0x004..+0x60
    u32 field60;                              // +0x60 mode compared with 1
};
// Target object released by 0x008880F0.
struct TargetObject {
    u8 pad000[0x3C];                          // +0x000..+0x3C
    GuestPtr field3C;                        // +0x3C child object
    u8 pad040[0x15C];                          // +0x040..+0x19C
    u32 field19C;                             // +0x19C guard compared with 1
};
// 0x006E66C0 - when the scene root is up and the +0x447C object is in state 2
// with a live +0x44A0 registry, notify the registry with the sub-object.
void NotifySceneSubobject(SceneSubObject *object); // this ECX
// 0x008390C0 - locked store of the object byte at +0x1A5.
void SetObjectByte1A5(render::SceneGraphObject *object, u8 value); // ret 8
// 0x006DAE90 - update one state object: always run vtable +0x1B0, and when
// +0x60 is 1 push the float through vtable +0x1A0.
void UpdateStateObject(StateObject *state, f32 value); // this ECX, ret 4
// 0x008880F0 - release the child target chain unless the +0x19C guard is 1.
void ReleaseTargetChain(TargetObject *object, u8 *flag); // this EAX
// 0x0042CFC0 - D3D10 resource/effect registry access (symbol map, likely).
void d3d10_resource_effect_registry_0042CFC0(GuestPtr registry, u32 arg,
                                             void *subobject);
// ---------------------------------------------------------------------------
// Shared globals
// ---------------------------------------------------------------------------
// Sub-system root at 0x00EAD0B8 (also reached by the render group; its role
// is not established beyond the vector members below).
extern GuestPtr g_sceneSub_B8;               // 0x00EAD0B8
extern GuestPtr g_d3d10Device;               // 0x00EABAA8
// ---------------------------------------------------------------------------
// Shared globals
// ---------------------------------------------------------------------------
// Render subsystem singletons (0x00404CF0 render_subsystem_create allocates
// them: 0x5FB4 at 0xEAD0B0, 0x3AC at 0xEAD0BC).
extern GuestPtr g_pSceneRoot;                // 0x00EAD0B0
// Critical-section state shared with the render group.
extern u8 g_lockInitialized;                 // 0x00A5C33F
extern u8 g_criticalSection[0x18];            // 0x00EABAAC
extern void (*g_enterCriticalSection)(void *); // 0x00943170
extern void (*g_leaveCriticalSection)(void *); // 0x0094316C
// Manager reached through 0x00EAD0B8: a vector of 0x34-byte entries between
// +0x480 (begin) and +0x484 (end).
struct ManagerEntry34 {
    u8 pad000[0x28];                          // +0x000..+0x28
    u32 field28;                              // +0x28 index into the lookup table
    u8 pad2C[4];                              // +0x2C..+0x30
    u8 field2C;                               // +0x2C stamped byte
    u8 pad2D[7];                              // +0x2D..+0x34
};
struct SceneSubB8 {
    u8 pad000[0x480];                         // +0x000..+0x480
    ManagerEntry34 *entries480;               // +0x480 vector begin
    ManagerEntry34 *entries484;               // +0x484 vector end
};
// ---------------------------------------------------------------------------
// 0x0042BA90 - default parameter block (0x58 bytes)
// ---------------------------------------------------------------------------
struct ParamBlock58 {
    u8 pad000[4];                             // +0x000..+0x04
    f32 field04;                              // +0x04
    f32 field08;                              // +0x08
    f32 field0C;                              // +0x0C
    f32 field10;                              // +0x10
    f32 field14;                              // +0x14
    f32 field18;                              // +0x18
    f32 field1C;                              // +0x1C
    f32 field20;                              // +0x20
    f32 field24;                              // +0x24
    u16 field28;                              // +0x28
    u8 pad2A[2];                              // +0x2A..+0x2C
    f32 field2C;                              // +0x2C
    f32 field30;                              // +0x30
    f32 field34;                              // +0x34
    f32 field38;                              // +0x38
    f32 field3C;                              // +0x3C
    f32 field40;                              // +0x40
    f32 field44;                              // +0x44
    f32 field48;                              // +0x48
    f32 field4C;                              // +0x4C
    f32 field50;                              // +0x50
    u32 field54;                              // +0x54
};
// ---------------------------------------------------------------------------
// 0x0060F820 / 0x00740420 - per-entry index stamping
// ---------------------------------------------------------------------------
struct TableStamp60F {
    u32 fieldC7880;                           // +0xC7880 lookup-table present flag
    u8 bytesC7884[1];                          // +0xC7884 0x40-byte lookup table
};
struct TableStamp740 {
    u32 field25AC;                            // +0x25AC lookup-table present flag
    u8 bytes25B0[1];                           // +0x25B0 0x40-byte lookup table
};
// ---------------------------------------------------------------------------
// 0x006874C0 - release a triple of interface objects
// ---------------------------------------------------------------------------
struct InterfaceTripleHolder {
    u8 pad000[0x9E8];                          // +0x000..+0x9E8
    GuestPtr triple9E8;                       // +0x9E8 three interface pointers
    u8 pad9EC[0xC];                            // +0x9EC..+0x9F8
    u8 field9F8;                              // +0x9F8 released flag
};
struct InterfaceTriple {
    GuestPtr object0;                        // +0x00 vtable +0xE8
    GuestPtr object4;                        // +0x04 vtable +0xE8
    GuestPtr object8;                        // +0x08 vtable +0x5C
};
struct NamCamSlot {
    u32 field0;                               // +0x00
    u32 field4;                               // +0x04
    u32 field8;                               // +0x08
    u32 fieldC;                               // +0x0C
    u32 field10;                              // +0x10
    u32 field14;                              // +0x14
    u32 field18;                              // +0x18
    GuestPtr effect1C;                       // +0x1C created effect
};
// ---------------------------------------------------------------------------
// 0x0076DDB0 - create/release the +0x3C draw-batch registration
// ---------------------------------------------------------------------------
struct Node76DDB0 {
    u8 pad000[0x3C];                          // +0x000..+0x3C
    GuestPtr batch3C;                        // +0x3C registered draw-batch node
};
// 0x0076DF60 - callback pushed as the registration argument (role not
// established; address only).
void NodeCallback76DF60();
// 0x00847830 - register a draw-batch node (render group, reconstructed).
void *RegisterDrawBatch(void *node, u32 type, void *owner, void *callback,
                        u32 zero);
// 0x005E5CB0 - unlink and free a registry node (externals).
void FreeRegistryNode(void *node);
// ---------------------------------------------------------------------------
// Shared with the previous continuation pass (cont-backend2-res)
// ---------------------------------------------------------------------------
// Parameter state written by the four clamp helpers (one field per helper).
struct RenderParamState
{
    u8 pad000[0x107DC];                       // +0x000..+0x107DC
    f32 field107DC;                          // +0x107DC
    f32 field107E0;                          // +0x107E0
    u8 pad107E4[0x9EC];                        // +0x107E4..+0x111D0
    f32 field111D0;                          // +0x111D0
    f32 field111D4;                          // +0x111D4
};
// Shared float limit read by the clamp pair (0x0094677C, a single float).
extern f32 g_clampLimit94677C;                // 0x0094677C
// ---------------------------------------------------------------------------
// 0x004216D0 / 0x0041F1A0 - clEffectNamCam texture parameter helpers
// ---------------------------------------------------------------------------
// Type corpus: mkdx_cl_effect_nam_cam, sizeof 0x10644 CONFIRMED; only the
// members these two bodies touch are modelled.
struct clEffectNamCam {
    u8 pad000[0x10628];                       // +0x000..+0x10628
    GuestPtr frameTex10628;                 // +0x10628 g_frame_tex interface
    GuestPtr outline1062C;                  // +0x1062C g_outline interface
    GuestPtr drawUv10630;                   // +0x10630 g_drawUV interface
    GuestPtr volume10634;                   // +0x10634 g_volume interface
    GuestPtr texSize10638;                  // +0x10638 g_texSize interface
    u8 pad1063C[0x28];                         // +0x1063C..+0x10664
    GuestPtr pass10664;                     // +0x10664 technique pass object
    u8 pad10668[0x1C];                         // +0x10668..+0x10684
    GuestPtr field10684;                    // +0x10684 second bound interface
};
// Double constant divided by the uv arguments (0x00A17928).
extern double g_doubleA17928;                 // 0x00A17928
// Technique executor called by 0x0041F1A0 (out of batch, symbol map
// confirmed). Custom ABI: the last two arguments arrive in EDX and EAX.
void render_apply_technique_pass(void *target, u32 regEdx, u32 regEax, u32 a,
                                 u32 b, u32 c);
// ---------------------------------------------------------------------------
// 0x0040F750 - texture save resource helper
// ---------------------------------------------------------------------------
struct TextureSaveObject {
    u8 pad000[0x17C];                         // +0x000..+0x17C
    GuestPtr field17C;                       // +0x17C resource object
};
// The resource object's vtable slot +0x24 is called with (this, 0, name, &out)
// and its slot +0x08 with (this).
extern GuestPtr g_import94378C;              // 0x0094378C import slot (role not established)
extern GuestPtr g_string99CE90;               // 0x0099CE90 parameter name string
// 0x0083AFA0 - lazy application singleton getter (externals).
void *GetProcessSingleton();
// ---------------------------------------------------------------------------
// 0x0042A880 - clEffectRetouch vtable init
// ---------------------------------------------------------------------------
// Type corpus: mkdx_cl_effect_retouch, base xelib::clEffectBase, vtable
// 0x0099EDAC CONFIRMED. Only the base members this body touches are modelled.
struct clEffectBase {
    u8 pad000[4];                             // +0x000..+0x04
    u32 field04;                              // +0x04
    u32 field08;                              // +0x08
    u32 field0C;                              // +0x0C
    u32 field10;                              // +0x10
    u32 field14;                              // +0x14 child object
    u8 pad18[0xC];                            // +0x18..+0x24
    u32 field24;                              // +0x24
    u32 field28;                              // +0x28
    u32 field2C;                              // +0x2C
    u32 field30;                              // +0x30
    u32 field34;                              // +0x34
    u8 pad38[4];                              // +0x38..+0x3C
    GuestPtr field3C;                        // +0x3C created effect object
};
struct clEffectRetouch : clEffectBase {
};
// Child object at +0x14 whose transform fields are reset by the init.
struct EffectChild {
    u8 pad000[0xC];                           // +0x000..+0x0C
    f32 field0C;                              // +0x0C
    f32 field10;                              // +0x10
    u8 pad014[0xC];                           // +0x14..+0x20
    f32 field20;                              // +0x20
    f32 field24;                              // +0x24
    u8 pad028[0xC];                           // +0x28..+0x34
    f32 field34;                              // +0x34
    f32 field38;                              // +0x38
    u8 pad03C[0xC];                           // +0x3C..+0x48
    f32 field48;                              // +0x48
    f32 field4C;                              // +0x4C
};
// Vtable installed at +0x00 (0x0099EDAC). Not a g_ global: it is a vtable
// address constant, so the checker's global universe does not hold it.
extern void *clEffectRetouch_vtable;
// 0x00838B20 - xelib::clEffectBase constructor (symbol map confirmed).
void clEffectBase__ctor(void *self);
// 0x00421470 - clEffectRetouch effect-variable create pass (symbol map
// confirmed): fills the 12 pointers at +0x10620..+0x1064C.
void clEffectRetouch__create(void *self, void *a, void *b, void *c);
// 0x0042AA40 - STL runtime helper (symbol map, likely).
void stl_runtime_0042AA40(void *self, u32 arg); // this ECX, arg EAX
// ---------------------------------------------------------------------------
// 0x00885BA0 - mask-flag refresh over the +0x10 mesh
// ---------------------------------------------------------------------------
struct MeshInner {
    u8 pad000[0x28];                          // +0x000..+0x28
    u32 count28;                              // +0x28 element count
};
struct Mesh10 {
    u8 pad000[0x2C];                          // +0x000..+0x2C
    MeshInner *inner2C;                       // +0x2C
    u8 pad030[0x2C];                          // +0x30..+0x5C
    GuestPtr array5C;                        // +0x5C index array
    u32 field60;                              // +0x60 row stride
    GuestPtr bitmask64;                      // +0x64 bit mask
};
struct MaskEntry38 {
    u8 pad000[0x40];                          // +0x000..+0x40
    u8 field40;                               // +0x40 flag byte
};
struct MaskObject {
    GuestPtr entries0;                       // +0x00 array of 0x38-byte records
    u8 pad004[0xC];                           // +0x04..+0x10
    GuestPtr field10;                        // +0x10 mesh object
    u8 pad014[0x10C];                         // +0x14..+0x120
    u32 field120;                             // +0x120 state set to 4
    u32 field124;                             // +0x124 row multiplier
};
// 0x00885FA0 - pool entry creation (symbol map: pool_create_entry).
void pool_create_entry(void *object, void *continuation);
// 0x00885C60 - continuation address pushed to pool_create_entry (role not
// established; address only).
void pool_entry_callback_00885C60();
// 0x00885BA0 - walk the +0x10 mesh rows, recompute each mask-flag byte at
// record +0x40 from the bit mask, and for every flag that changed 0 -> 1 call
// the pool entry with the continuation 0x885C60. Sets +0x120 to 4 and
// returns 1.
u8 RefreshMaskFlags(MaskObject *object);     // this ESI
// ---------------------------------------------------------------------------
// 0x0063EB90 - compact the 8-byte entry array of an object
// ---------------------------------------------------------------------------
struct Entry8 {
    u32 field0;                               // +0x00
    u32 field4;                               // +0x04
};
struct FilterObject {
    u8 pad000[0x254];                         // +0x000..+0x254
    Entry8 entries254[0x20];                  // +0x254 8-byte entries
    u32 count2D4;                             // +0x2D4 entry count
};
// Global object reached at 0x00EAEE9C (role not established beyond its vtable).
extern GuestPtr g_globalEAEE9C;               // 0x00EAEE9C
struct GlobalEAEE9C {
    void **vtable;                            // +0x00
};
// /GS cookie (compiler global, only read by the prologue/epilogue).
extern u32 g_securityCookie;                 // 0x00A57ABC
// 0x008C6F7E - memset (externals).
void Memset(void *dst, int value, std::size_t count);
// 0x008C68A1 - __security_check_cookie (/GS epilogue).
void SecurityCheckCookie();
// 0x0063EB90 - compact the first 0x20 8-byte entries: keep an entry when its
// +0x00 word is non-zero and the global's vtable +0x30 predicate accepts its
// +0x04 word, then copy the kept prefix back and store the new count.
void FilterEntries(FilterObject *object);     // ret 4
// ---------------------------------------------------------------------------
// 0x0042BAF0 - 0x70-byte buffer object
// ---------------------------------------------------------------------------
struct BufferDesc18 {
    u32 size;                                 // +0x00 buffer size
    u32 field4;                               // +0x04
    u32 field8;                               // +0x08
    u32 fieldC;                               // +0x0C
    u32 field10;                              // +0x10
};
struct BufferObject70 {
    u8 pad000[4];                             // +0x000..+0x04
    u8 params04[0x58];                         // +0x04 ParamBlock58
    u32 field5C;                              // +0x5C
    u32 field60;                              // +0x60
    u32 field64;                              // +0x64
    GuestPtr field68;                        // +0x68 first buffer
    GuestPtr field6C;                        // +0x6C second buffer
};
// 0x0042BAF0 - initialise the buffer object and create its two device buffers.
BufferObject70 *CreateBufferObject(BufferObject70 *object); // this ESI
// ---------------------------------------------------------------------------
// 0x00657D80 - state selector with a forced state
// ---------------------------------------------------------------------------
struct StateObject657 {
    u8 pad000[0x48C];                         // +0x000..+0x48C
    u32 field48C;                             // +0x48C guard state
    u32 field490;                             // +0x490 current state
};
extern u8 g_flagEB90A8;                       // 0x00EB90A8 override flag
// 0x00655410 - clMakeCarBase lock-bit predicate (symbol map, likely).
u8 clMakeCarBase__test_lock_bits(StateObject657 *object);
// 0x00657D80 - force the state at +0x490 to 0x16 unless it is already the
// +0x48C guard, the override flag is set together with one of the 0x13-0x15
// states, or 0x16 is one of the 18 local selector values.
void SelectState00657D80(StateObject657 *object); // this ECX
// ---------------------------------------------------------------------------
// Reconstructed functions
// ---------------------------------------------------------------------------
// 0x0076DDB0 - create the +0x3C draw-batch registration when the byte argument
// is set, release it otherwise.
void Node7600_UpdateRegistration(Node76DDB0 *node, u8 create); // this EDI, ret 4
// 0x0040F750 - under the render lock, fetch the singleton's +0x17C resource,
// query its +0x24 vtable slot, and when that finds nothing call the
// 0x94378C import with (local, 0, arg), then release the local object through
// vtable +0x08. Returns 1 when the import returned 0.
u8 TextureSaveResource(u32 arg);              // ret 4
// 0x0042A880 - initialise a clEffectRetouch: clear the base fields, allocate
// the 0x10650-byte effect, run the base ctor, install the vtable, store it at
// +0x3C, run the create pass when the device exists, then reset the child
// transform when the +0x08 count is positive.
clEffectRetouch *clEffectRetouch__vtable_init(clEffectRetouch *object); // this ESI
void ClampParam00416530(RenderParamState *state, f32 value); // 0x00416530
void ClampParam00416580(RenderParamState *state, f32 value); // 0x00416580
void ClampParam00419AE0(RenderParamState *state, f32 value); // 0x00419AE0
void ClampParam00419B30(RenderParamState *state, f32 value); // 0x00419B30
// 0x004216D0 - push the u/v scales into the four texture interfaces
// (+0x1062C..+0x10638) through vtable +0x64, dividing the constant by each.
void SetRenderTargetUvScale(clEffectNamCam *effect, f32 u, f32 v); // this EAX, ret 8
// 0x0041F1A0 - forward two texture values into +0x10628/+0x1062C, run the
// technique pass of +0x10664 and release its returned object.
void ApplyNamCamPassParameters(clEffectNamCam *effect, void *textureA,
                               u32 arg8, u32 argC); // this EAX, ret 8
// 0x0042BA90 - initialise a default 0x58-byte parameter block.
void InitParamBlock58(ParamBlock58 *block);            // this EAX
// 0x0060F820 - stamp the index byte of every 0x34-byte manager entry from the
// 0x40-byte lookup table.
void StampEntryIndexBytes60F(TableStamp60F *object);    // this EAX
// 0x00740420 - same stamping for the second table (fields +0x25AC/+0x25B0).
void StampEntryIndexBytes740(TableStamp740 *object);    // this EAX
// 0x006874C0 - release the three interface objects of the +0x9E8 triple.
void ReleaseInterfaceTriple(InterfaceTripleHolder *holder, u32 flag); // this EAX
// 0x0042A3E0 - allocate and create the NamCam effect, storing it in the slot.
NamCamSlot *CreateNamCamEffect(NamCamSlot *slot);       // this ESI
extern GuestPtr g_renderObject3AC;           // 0x00EAD0BC the 0x3AC-byte object
extern GuestPtr g_renderer;                  // 0x00EAF4B0 renderer/view singleton
// Static word table converted to dwords and uploaded as the index buffer by
// 0x004107E0 (0x150 words, 0x99BC88..0x99BF28).
extern const u16 g_wordTable99BC88[0x150];    // 0x0099BC88
// Float constants (roles not established beyond their use).
extern f32 g_floatA17770;                     // 0x00A17770 (documented: 500.0)
extern f32 g_floatA17E68;                     // 0x00A17E68
extern f32 g_floatA17E6C;                     // 0x00A17E6C
extern f32 g_floatA17E70;                     // 0x00A17E70
extern f32 g_floatA17E74;                     // 0x00A17E74
// ---------------------------------------------------------------------------
// 0x0073EBF0 - classify two floats against four constants
// ---------------------------------------------------------------------------
// Big render object owning the +0x253D enable byte and the +0x2604 state
// dword (passed on the stack; the extent beyond these members is not
// established).
struct SceneActor73
{
    u8 pad000[0x253C];                        // +0x000..+0x253C
    u8 field253C;                             // +0x253C enable byte (0x0073F0C0)
    u8 field253D;                             // +0x253D enable byte
    u8 pad253E[3];                            // +0x253E..+0x2541
    u8 field2541;                             // +0x2541 direction byte (0x0073F0C0)
    u8 pad2542[0xC2];                         // +0x2542..+0x2604
    u32 field2604;                            // +0x2604
};
// 0x00EAD0B0 scene root, only the +0x34C state dword is touched here.
struct SceneRoot73
{
    u8 pad000[0x34C];                         // +0x000..+0x34C
    u32 field34C;                             // +0x34C classification state 1/2
    u8 pad350[0x4118];                         // +0x350..+0x4468
    GuestPtr field4468;                       // +0x4468 render helper chain
    u8 pad446C[0xC];                          // +0x446C..+0x4478
    GuestPtr field4478;                       // +0x4478 resource/effect host
    GuestPtr field447C;                       // +0x447C resource/effect host
    u8 pad4480[0xFE1];                        // +0x4480..+0x5E61
    u8 field5E61;                            // +0x5E61 enable byte
    u8 pad5E62[2];                            // +0x5E62..+0x5E64
    u32 field5E64;                            // +0x5E64 source triple
    u32 field5E68;                            // +0x5E68
    u32 field5E6C;                            // +0x5E6C
    u8 pad5E70[0x8C];                         // +0x5E70..+0x5EFC
    f32 field5EFC;                            // +0x5EFC cached float
};
// 0x00EAF4B0 renderer, only the camera node at +0xEE8 is used.
struct Renderer73
{
    u8 pad000[0xEE8];                         // +0x000..+0xEE8
    GuestPtr nodeEE8;                         // +0xEE8 selected camera node
    u32 fieldEEC;                             // +0xEEC camera block state
    f32 fieldEF0;                             // +0xEF0 compared extent
    u8 padEF4[8];                             // +0xEF4..+0xEFC
    u32 fieldEFC;                             // +0xEFC previous state
    u8 fieldF00;                              // +0xF00 override byte
};
// 0x00413270 - fills out[0] and out[2] of a 3-float output from a renderer
// node (custom ABI: out pointer in EAX, node in EDX; symbol map shape:
// mem_copy). Only the two written floats are used by the caller.
void CopyTwoFloatFields(f32 *out3, void *node);
// 0x0073EBF0 - when the actor is enabled and armed and the scene root is up,
// classify two floats: state 2 when both are inside the half-open range
// (>= the two low constants, not NaN), state 1 otherwise (including NaN).
void ClassifyActorFloats(SceneActor73 *actor); // ret 4
// ---------------------------------------------------------------------------
// 0x004866F0 - release the registry entry arrays
// ---------------------------------------------------------------------------
// A 0x14-byte registry record: the object pointer sits at +0x04, the loop
// walks &record->object (the original passes record-4 to the dispose helper,
// i.e. the record base - LIKELY layout).
struct RegistryEntry14
{
    u32 field00;                             // +0x00
    GuestPtr object;                         // +0x04
    u8 pad008[0xC];                          // +0x08..+0x14
};
struct RenderObject486
{
    u8 pad000[0x38];                         // +0x000..+0x38
    u8 blockArea[0x5D0];                     // +0x038 six 0xF8-byte blocks of
                                             //       four 0x14 entries each
    RegistryEntry14 extra608[4];             // +0x608 four contiguous entries
    u32 field658;                            // +0x658
    GuestPtr object65C;                      // +0x65C
    u8 pad660[0x4C];                         // +0x660..+0x6AC
    u32 field6AC;                            // +0x6AC
    u32 field6B0;                            // +0x6B0
    u16 field6B4;                            // +0x6B4
};
// 0x008F0E60 - dispose helper (symbol map: nus3_sound_command_send_b; shared
// with other dtors, exact ABI not established: first argument in ESI, one
// stack argument).
void DisposeRecord008F0E60(void *record, u32 arg);
// 0x00486930 - writes the dword at [object+0x604] (symbol map:
// d3d10-resource set_field_0x604).
void SetField604(RenderObject486 *object);
// 0x004866F0 - for every 0x14-byte registry entry in the six 0xF8 blocks and
// the four contiguous entries at +0x608: when the object pointer is set and
// its virtual release (vtable +0x08) returns false, dispose the record; then
// the same for the +0x658 pair, reset +0x6AC/+0x6B4 and call the +0x604 setter.
void ReleaseEntryArrays(RenderObject486 *object); // ret 4
// ---------------------------------------------------------------------------
// 0x0042CB80 - release the 40 resource slots at +0x2C
// ---------------------------------------------------------------------------
// A 0x30-byte slot with four interface pointers (the code walks the slot
// through its +0x18 field, so the accesses are slot+0x00/+0x18/+0x24/+0x28).
struct ResourceSlot30
{
    GuestPtr field00;                        // +0x00
    u32 field04;                             // +0x04 state (0x1E once configured)
    u32 field08;                             // +0x08 configuration constant
    u32 field0C;                             // +0x0C configuration constant
    u32 field10;                             // +0x10 configuration constant
    u32 field14;                             // +0x14 configuration constant
    GuestPtr field18;                        // +0x18 interface
    u32 field1C;                             // +0x1C cleared on configure
    u32 field20;                             // +0x20 cleared on configure
    GuestPtr field24;                        // +0x24 guard for field00
    GuestPtr field28;                        // +0x28 guard for field18
    GuestPtr field2C;                        // +0x2C per-slot buffer
};
struct SlotArrayObject
{
    GuestPtr field00;                        // +0x00
    GuestPtr field04;                        // +0x04
    GuestPtr field08;                        // +0x08
    u32 fields0C[8];                         // +0x0C..+0x2C zeroed at the end
    ResourceSlot30 slots[0x28];               // +0x2C forty slots
    u32 field7AC;                            // +0x7AC element count
};
// 0x0042CB80 - release the two head interfaces and all 40 slots (each slot's
// +0x24/+0x28 pairs through vtable +0x2C, then its +0x18/+0x00 interfaces
// through vtable +0x08), zero the head block +0x0C..+0x28.
void ReleaseSlotArray(SlotArrayObject *object); // ret 4
// ---------------------------------------------------------------------------
// 0x004107E0 - initialise the 0x3AC render object and its index buffer
// ---------------------------------------------------------------------------
// Four identical 0x90-byte sub-blocks at +0x00/+0x90/+0x120/+0x1B0.
struct SubBlock90
{
    u8 field00;                              // +0x00 enable byte, set to 1
    u8 pad001[3];                            // +0x01..+0x04
    u32 field04;                             // +0x04 set to 2
    u8 pad008[0x48];                          // +0x08..+0x50
    f32 field50;                             // +0x50
    f32 field58;                             // +0x58
    f32 field5C;                             // +0x5C
    f32 field60;                             // +0x60
    u8 pad064[0x2C];                          // +0x64..+0x90
};
// 0x1C-byte element vector (begin/end/capacity); reserved by 0x00411C30.
struct Vector1C
{
    u8 *begin;                               // +0x00
    u8 *end;                                 // +0x04
    u8 *capacityEnd;                         // +0x08
};
struct RenderObject3AC
{
    SubBlock90 blocks[4];                    // +0x000..+0x240
    Vector1C vector240;                      // +0x240 reserved with count 0x32
    u8 pad24C[4];                            // +0x24C..+0x250
    u32 field250;                            // +0x250
    u32 field254;                            // +0x254
    u32 field258;                            // +0x258
    u32 field25C;                            // +0x25C
    u8 pad260[0x138];                         // +0x260..+0x398
    GuestPtr buffer398;                      // +0x398 created index buffer
};
// D3D10 buffer descriptor and initial data (only the fields the original
// writes are named; pitch/slice pitch of the initial data are left
// uninitialised by the original).
struct BufferDesc10
{
    u32 byteWidth;                           // +0x00
    u32 usage;                               // +0x04
    u32 bindFlags;                           // +0x08
    u32 cpuAccess;                           // +0x0C
    u32 misc;                                // +0x10
};
struct SubresourceData10
{
    const void *sysMem;                      // +0x00
    u32 pitch;                               // +0x04 (not written)
    u32 slicePitch;                          // +0x08 (not written)
};
// Device vtable +0x11C create-buffer call (device in ECX is not used by the
// original: the vtable function receives every argument on the stack).
typedef void (*CreateBufferFn)(void *device, const BufferDesc10 *desc,
                               const SubresourceData10 *data, GuestPtr *out);
// 0x004107E0 - initialise the four sub-blocks and the tail fields of the
// 0xEAD0BC object, construct the +0x240 sub-object (arg 0x32), expand the
// 0x150-word static table to dwords and create a 0x540-byte index buffer from
// it through device vtable +0x11C.
void InitRenderObject3AC();
// ---------------------------------------------------------------------------
// Shared string/heap vocabulary for the teardown and lookup bodies
// ---------------------------------------------------------------------------
// MSVC std::string layout: SSO buffer (or heap pointer) at +0x00, size at
// +0x10, capacity at +0x14.
struct GuestString
{
    char buffer[0x10];                       // +0x00 SSO buffer or heap pointer
    u32 size;                                // +0x10
    u32 capacity;                            // +0x14
};
// Heap allocation counter decremented before every heap string is freed.
extern u32 g_heapAllocCount;                  // 0x00EAF02C
// Free function pointer (operator delete).
extern void (*g_free943480)(void *);           // 0x00943480
// Resource name literal used by the lookup at 0x004199D0 (0x1C bytes).
extern const char g_string99CACC[0x1C];        // 0x0099CACC
// Owner of the lookup table used by 0x004199D0.
extern GuestPtr g_lookupOwnerEC29D4;           // 0x00EC29D4
// 0x00404BA0 - std::string::assign(const char *, length) (symbol map:
// std_string_assign, confirmed thiscall).
void StdStringAssign(GuestString *self, const char *text, u32 length);
// 0x00806010 - open a resource file relative to the base path; custom ABI
// with the destination string in ECX, returns the string handle (symbol map:
// file_open_with_base_path, confirmed thiscall, argument registers not
// established here).
GuestString *OpenResource00806010(GuestString *out);
// 0x0084AF40 - map/table lookup helper (symbol map:
// helper_clItemCharaKanban_0084AF40): (this, out, key, 0), returns a byte.
u8 LookupItem0084AF40(void *self, u32 *out, const char *key, u32 zero);
// 0x004212D0 - teardown object
// ---------------------------------------------------------------------------
struct StridedRecord200
{
    u32 field000;                            // +0x00
    u32 field004;                            // +0x04
    u8 pad008[0x1F8];                         // +0x08..+0x200
};
struct BigEffect212
{
    u8 pad000[0x14];                         // +0x000..+0x14
    GuestPtr field14;                        // +0x14
    GuestPtr field18;                        // +0x18
    GuestPtr field1C;                        // +0x1C
    u8 pad020[0x1F8];                         // +0x20..+0x218
    GuestPtr field218;                      // +0x218
    GuestPtr array21C[0x80];                  // +0x21C released in the loop
    StridedRecord200 records[0x80];           // +0x41C cleared in the loop
    GuestPtr array1041C[0x80];                // +0x1041C released in the loop
    u32 pad1061C;                            // +0x1061C
    GuestPtr field10620;                    // +0x10620 freed through 0x943480
    GuestPtr field10624;                    // +0x10624
    GuestPtr field10628;                    // +0x10628
    GuestPtr field1062C;                    // +0x1062C
};
// 0x004212D0 - release the head interfaces, walk 0x80 parallel slots (release
// +0x21C[i], clear the two dwords of record i, release +0x1041C[i]), then
// release +0x10624..+0x1062C and free +0x10620.
void ReleaseEffectResources212(BigEffect212 *object); // this EDI
// ---------------------------------------------------------------------------
// 0x004199D0 - resolve a named resource through the global lookup table
// ---------------------------------------------------------------------------
struct EffectObject111B4
{
    u8 pad000[0x14];                         // +0x000..+0x14
    u32 field14;                             // +0x14
    u32 field18;                             // +0x18
    u8 pad01C[0x1FC];                         // +0x1C..+0x218
    GuestPtr renderer218;                   // +0x218 deferred renderer sub-object
    u8 pad21C[0x10F98];                       // +0x21C..+0x111B4
    u32 field111B4;                          // +0x111B4 resolved value
};
// 0x00419C00 - deferred renderer create pass (symbol map:
// deferred_renderer_create, confirmed thiscall).
void DeferredRendererCreate(void *self, void *owner, u32 *a, u32 *b);
// 0x004199D0 - when the device exists, run the deferred renderer create pass;
// then build the 0x1C-byte resource name, open it, look the opened name up in
// the global table and store either 0 or the looked-up value at +0x111B4;
// destroy both strings. Original this in ECX.
void ResolveNamedResource(EffectObject111B4 *object); // this ECX
// ---------------------------------------------------------------------------
// 0x00418CD0 - create the render-target texture and its two views
// ---------------------------------------------------------------------------
struct Texture2DDesc
{
    u32 width;                               // +0x00
    u32 height;                              // +0x04
    u32 mipLevels;                           // +0x08
    u32 arraySize;                           // +0x0C
    u32 format;                              // +0x10
    u32 sampleCount;                         // +0x14
    u32 sampleQuality;                       // +0x18
    u32 usage;                               // +0x1C
    u32 bindFlags;                           // +0x20
    u32 cpuAccessFlags;                      // +0x24
    u32 miscFlags;                           // +0x28
};
struct ShaderResourceViewDesc
{
    u32 format;                              // +0x00
    u32 viewDimension;                       // +0x04
    u32 mostDetailedMip;                     // +0x08
    u32 mipLevels;                           // +0x0C (not written for the second view)
};
typedef s32 (*CreateTexture2DFn)(void *device, const Texture2DDesc *desc,
                                  const void *initialData, GuestPtr *out);
typedef s32 (*CreateSrvFn)(void *device, GuestPtr resource,
                            const ShaderResourceViewDesc *desc, GuestPtr *out);
struct RenderTargetOwner
{
    u8 pad000[0x1061C];                       // +0x000..+0x1061C
    u32 field1061C;                          // +0x1061C state cleared by 0x0040F510
    GuestPtr field10620;                    // +0x10620 interface run before creation
    u8 pad10624[0x108];                       // +0x10624..+0x1072C
    GuestPtr field1072C;                    // +0x1072C first view
    u8 pad10730[4];                          // +0x10730..+0x10734
    GuestPtr field10734;                    // +0x10734 second view
    u8 pad10738[0x1D];                        // +0x10738..+0x10755
    u8 field10755;                          // +0x10755 created byte
    u8 pad10756[2];                          // +0x10756..+0x10758
    GuestPtr field10758;                    // +0x10758 texture
    u32 field1075C;                          // +0x1075C width*height
    u32 field10760;                          // +0x10760 height
    u8 pad10764[8];                          // +0x10764..+0x1076C
    u32 field1076C;                          // +0x1076C element base
    u32 field10770;                          // +0x10770 width
    u32 field10774;                          // +0x10774 height
    u32 field10778;                          // +0x10778 last camera state
};
// 0x00418CD0 - lazily create the texture (width +0x10770, height +0x10774,
// format 0x2C) and two shader resource views; record +0x1075C = w*h,
// +0x10760 = h and the +0x10755 created byte. Original this in ECX (moved to
// ESI at entry).
void CreateTextureAndViews(RenderTargetOwner *object); // this ECX
// ---------------------------------------------------------------------------
// 0x0073FA30 - upload the per-instance constant matrices
// ---------------------------------------------------------------------------
struct InstanceManager
{
    void **vtable;                           // +0x00
    u8 pad004[0x74];                         // +0x04..+0x78
    s32 count78;                             // +0x78
};
struct InstanceEntry
{
    u8 pad000[0xD0];                         // +0x000..+0xD0
    GuestPtr bindingD0;                     // +0xD0
};
struct InstanceBinding
{
    u8 pad000[4];                            // +0x00..+0x04
    GuestPtr owner4;                        // +0x04
};
struct ResourceOwner
{
    u8 pad000[4];                            // +0x00..+0x04
    u32 field04;                             // +0x04
    u8 pad008[4];                            // +0x08..+0x0C
    u32 field0C;                             // +0x0C
    u8 flags10;                              // +0x10
    u8 pad011[0x893];                         // +0x11..+0x8A4
    u32 count8A4;                            // +0x8A4
    GuestPtr array894;                      // +0x894 array of 4-dword matrices
    u8 pad898[0x890];                         // +0x898..+0x1128
    GuestPtr constant1128;                  // +0x1128 constant block
};
struct ConstantBlock1128
{
    u8 pad000[8];                            // +0x00..+0x08
    GuestPtr field08;                       // +0x08
    GuestPtr field0C;                       // +0x0C
    u8 pad010[0x5C];                         // +0x10..+0x6C
    GuestPtr field6C;                       // +0x6C
};
struct EffectSlot267C
{
    u8 pad000[0x267C];                       // +0x000..+0x267C
    GuestPtr interface267C;                 // +0x267C
};
// 0x00405AF0 - bitmap bit test (symbol map: handle_bitmap_test_00405AF0);
// argument in EAX, returns bool.
u8 HandleBitmapTest(void *handle);
// 0x00769E10 - FPU transform/geometry update (symbol map:
// fpu_transform_geometry_00769E10), this in ECX.
void UpdateConstantGeometry(ConstantBlock1128 *constant);
extern GuestPtr g_instanceManager;            // 0x00EAEE90
// 0x0073FA30 - run the +0x267C interface update, then for every manager entry
// whose resource is not flagged, copy the 16-dword matrix of its owner slot
// into a local, bind it to the constant block, call the +0x64 slot, and run
// the bitmap test / geometry update. Original ABI: object on the stack (ret 4).
void UploadItemMatrices(EffectSlot267C *slot); // ret 4
// 0x008880F0 - release the child target chain (reconstructed in cont-backend).
void ReleaseTargetChain(void *object, u8 *flag);
// ---------------------------------------------------------------------------
// 0x0040F510 - effect parameter setup on the scene root
// ---------------------------------------------------------------------------
// Double constant compared against the float argument (0x00A176A0).
extern double g_doubleA176A0;                 // 0x00A176A0
// 0x0040F510 - set the effect parameters of the two hosts at +0x4478/+0x447C
// of the scene root: run the +0x447C interface slot +0x30, clear its +0x1061C
// state, store the enable byte at +0x5E61; when enabled create the texture and
// views (0x00418CD0), clamp the float argument (or the cached +0x5EFC when it
// is below the double constant) into +0x111D0 of +0x4468, clamp it into
// +0x107DC of +0x447C, and clear both when the flag byte is set; finally copy
// the register-supplied triple into +0x5E64..+0x5E6C.
// Original ABI: this in EAX, (byte, float, byte) on the stack (ret 0xC), the
// triple pointer in EDI.
void SetupEffectParameters(SceneRoot73 *root, u8 enabled, f32 value,
                           u8 clearFlag, const u32 *tripleRegEdi);
// ---------------------------------------------------------------------------
// 0x00419400 - apply the camera block and viewport for one element
// ---------------------------------------------------------------------------
// Render context reached at 0xEAF49C.
struct RenderContext49C
{
    u8 pad000[0x80];                         // +0x000..+0x80
    GuestPtr field80;                       // +0x80
    u8 pad084[0x20];                         // +0x84..+0xA4
    GuestPtr fieldA4;                       // +0xA4
    u8 pad0A8[0xC];                          // +0xA8..+0xB4
    u32 fieldB4;                             // +0xB4
};
extern GuestPtr g_renderContext49C;           // 0x00EAF49C
// 0x00405160 - camera effect state copy (symbol map, render group).
void CameraEffectStateCopy(void *renderer, u32 offset);
// 0x008324F0 - camera manager update (symbol map, clAppCameraManager).
void clAppCameraManager__update(void *manager);
// 0x00419400 - when the +0x10758 texture exists: run the +0x10734 interface,
// select the camera block of the renderer (state machine over +0xEE8/+0xEEC/
// +0xEFC/+0xF00), update the camera manager, then set a one-viewport rect from
// the +0x10774 extent and the stack argument. Original this in ECX.
void ApplyCameraAndViewport(RenderTargetOwner *object, u32 index); // this ECX, ret 4
// ---------------------------------------------------------------------------
// 0x0042A760 - bind the render targets and issue the pass calls
// ---------------------------------------------------------------------------
struct PassSetupObject
{
    GuestPtr field00;                       // +0x00
    GuestPtr field04;                       // +0x04
    u8 pad008[8];                            // +0x08..+0x10
    u32 field10;                             // +0x10
    GuestPtr field14;                       // +0x14
    GuestPtr field18;                       // +0x18
    GuestPtr field1C;                       // +0x1C
};
// Object reached at 0xEC29C4 (released through 0x008880F0 with a stack flag).
extern GuestPtr g_targetChainEC29C4;          // 0x00EC29C4
// 0x0042A760 - early-out unless +0x00/+0x04/+0x1C are set; fetch a value from
// the +0x1C interface (vtable +0x18), release the 0xEC29C4 chain, clear the
// device target with a zero colour, bind the +0x14 target, run the device
// slots +0x88/+0x30/+0x34/+0x48, then the +0x1C interface slots +0x20/+0x24
// and the device slot +0x20. Original ABI: object in EDI, no stack arguments.
void SetupRenderPass(PassSetupObject *object); // this EDI
// ---------------------------------------------------------------------------
// 0x0042CC30 - find and configure one resource slot
// ---------------------------------------------------------------------------
extern f32 g_floatA9F374;                      // 0x00A9F374
extern f32 g_floatA9F378;                      // 0x00A9F378
extern f32 g_floatA9F37C;                      // 0x00A9F37C
extern f32 g_floatA9F380;                      // 0x00A9F380
// 0x0042CC30 - find the first slot with +0x04 == 0 and +0x18 != 0 (returns
// -1 when none), write the four float constants and the three floats of the
// second argument into the slot, allocate the per-slot buffer of
// count*0x20 bytes when missing, copy eight configuration dwords into it and
// mark the slot +0x04 = 0x1E. Returns the slot index. ret 8.
u32 FindAndConfigureSlot(SlotArrayObject *object, const f32 *source); // ret 8
// ---------------------------------------------------------------------------
// 0x008B12A0 - load one packaged resource entry
// ---------------------------------------------------------------------------
// Base path wide string at 0xA17258 (zero terminated).
extern const u16 g_wordsA17258[];             // 0x00A17258
typedef s32 (*OpenFileFn)(const u16 *path, u32 access, u32 share, void *sa,
                          u32 disposition, u32 flags);
typedef u32 (*ParseFileFn)(s32 handle, u32 magic, void *a, u32 aSize,
                           void *b, u32 bSize, void *out, u32 zero);
typedef void (*CloseFileFn)(s32 handle);
extern OpenFileFn g_openFile943084;           // 0x00943084 open import slot
extern ParseFileFn g_parse943080;             // 0x00943080 parse import slot
extern CloseFileFn g_close9431A4;             // 0x009431A4 close import slot
// 0x008B0EE0 - packaged-entry decoder (in-group; named for the call, not
// reconstructed in this pass). Custom ABI: handle in EDX, one register
// argument in ECX, eight stack arguments.
void DecodePakEntry(u32 handleRegEdx, u32 ecxArg, u32 a1, u32 a2, u32 a3,
                    u32 a4, u32 a5, u32 a6, u32 a7, u32 a8);
// 0x008B12A0 - copy the base path wide string, append the name argument,
// open the file (access 0x40000000, share 2, disposition 3), read and decode
// the 0x4C-byte header into the entry decoder, close the handle and return
// whether the decode succeeded. cdecl with nine stack arguments.
u32 LoadResourceEntry(u32 arg08, u32 arg0C, u32 arg10, u32 arg14, u32 arg18,
                      u32 arg1C, u32 arg20, u32 arg24, const u16 *name28);
// ---------------------------------------------------------------------------
// Reconstructed functions
// ---------------------------------------------------------------------------
// (rows for the earlier continuation passes live in their own directories)
// ---------------------------------------------------------------------------
// Continuation pass cont-backend4-res
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// MSVC vector instantiations (0x1C, 0x34, 0x144, 0x1A8 byte elements)
// ---------------------------------------------------------------------------
// Generic MSVC vector: three pointers. The element type is in the name of the
// operation, not of the struct (the same layout is instantiated for every T).
struct TextureVector
{
    u8 *begin;                               // +0x00
    u8 *end;                                 // +0x04
    u8 *capacityEnd;                         // +0x08
};
struct Record34Vector
{
    u8 *begin;                               // +0x00
    u8 *end;                                 // +0x04
    u8 *capacityEnd;                         // +0x08
};
struct AppCameraVector
{
    u8 *begin;                               // +0x00
    u8 *end;                                 // +0x04
    u8 *capacityEnd;                         // +0x08
};
// Out-of-batch vector primitives (template instantiations reached by VA;
// several share one VA through identical-code folding, so the ABI recorded
// here is the one this call site uses).
void ThrowLengthError(const char *message);            // 0x008B2BC6
u8 *AllocateRecord34(u32 count);                        // 0x00414420 (count in ECX)
u8 *AllocateRecord1C(u32 count);                        // 0x004291B0 (count in EAX)
void TransferRecord34(u8 *dest, u8 *first, u8 *last, u32 count); // 0x00415380
void TransferRecord1C(u8 *dest, u8 *first, u8 *last, u32 count); // 0x00412200
void EraseTextureRange(TextureVector *vector, u32 *out, u8 *first, u8 *last); // 0x00414480
void ReserveTextureMore(TextureVector *vector, u32 count);      // 0x004144E0
void ConstructTextureArray(u8 *dest, u32 count, u32 value);     // 0x00414C70 (ICF-merged instantiation; ABI at this call site)
u8 *EraseCameraElements(u8 *firstEcx, u8 *lastStack, u32 valueStack); // 0x004150F0
void ReserveCameraMore(AppCameraVector *vector, u32 count);     // 0x004145B0
void ConstructCameraRange(u8 *dest, u32 count, u32 value);      // 0x00414D90
// 0x00411C30 - reserve `count` elements for a 0x1C-byte element vector:
// max_size guard (0x9249249), grow only when the capacity is smaller,
// allocate (0x4291B0), transfer the old range (0x412200), free the old buffer
// (0x943480 with the 0xEAF02C counter), reset begin/end/capacity.
// Original ABI: vector in ECX, count on the stack (ret 4).
void Vector1CReserve(Vector1C *self, u32 count);
// 0x00414090 - reserve `count` elements for a 0x34-byte record vector: the
// same shape with max_size 0x4EC4EC4, allocation 0x414420, transfer 0x415380.
// Original ABI: vector in ECX, count on the stack (ret 4).
void Vector34Reserve(Record34Vector *self, u32 count);
// 0x004141B0 - resize a clTexture (0x144-byte) vector to `count` elements:
// shrink through 0x414480, grow through 0x4144E0 (reserve the difference) and
// 0x414C70 (construct the new range), then rewrite end.
// Original ABI: vector in EDI, count in EAX, element value in ECX.
void Vector144Resize(TextureVector *self, u32 count, u32 value);
// 0x00414260 - resize a clAppCameraBase (0x1A8-byte) vector to `count`
// elements: shrink through 0x4150F0, grow through 0x4145B0 and 0x414D90.
// Original ABI: vector in EDI, count in EAX, element value in ECX.
void Vector1A8Resize(AppCameraVector *self, u32 count, u32 value);
// ---------------------------------------------------------------------------
// 0x0089B630 - relocate the stored offsets of a loaded resource object
// ---------------------------------------------------------------------------
// Every offset field is either -1 (not present: becomes 0) or a file offset
// that is rebased. Most fields are rebased by the base value (first register
// argument), a few by the second stack argument.
struct ResourceReloc
{
    u8 pad000[4];                            // +0x00..+0x04
    u32 arrayBase04;                         // +0x04 array base added to the result
    u8 pad008[0xC];                          // +0x08..+0x14
    u32 field14;                             // +0x14 rebased by delta
    u32 field18;                             // +0x18 rebased by base
    u8 pad01C[0x34];                         // +0x1C..+0x50
    u32 sub50;                               // +0x50 fixed up by 0x0089A690
    u8 pad054[8];                            // +0x54..+0x5C
    u32 field5C;                             // +0x5C rebased by base
    u8 pad060[0x28];                         // +0x60..+0x88
    u32 field88;                             // +0x88 rebased by base
    u32 field8C;                             // +0x8C rebased by base
    u8 pad090[0xD0];                         // +0x90..+0x160
    u32 field160;                            // +0x160 rebased by delta
    u8 pad164[0x18];                         // +0x164..+0x17C
    u32 field17C;                            // +0x17C rebased by base
    u32 field180;                            // +0x180 rebased by base
    u32 field184;                            // +0x184 rebased by base
    u32 field188;                            // +0x188 rebased by base
    u8 pad18C[0x1C];                         // +0x18C..+0x1A8
    u32 field1A8;                            // +0x1A8 rebased by delta
    u8 pad1AC[4];                            // +0x1AC..+0x1B0
    u32 field1B0;                            // +0x1B0 rebased by base
    u32 field1B4;                            // +0x1B4 rebased by base
    u8 pad1B8[0x50];                         // +0x1B8..+0x208
    u32 field208;                            // +0x208 rebased by base
    u32 field20C;                            // +0x20C rebased by base
};
// 0x0089A690 - fix up the sub-object at +0x50 (this in ECX).
void SubObjectFixup50(u32 *sub);
// 0x0089C2C0 - relocate the resource array (object, base, delta on the stack).
u32 RelocateResourceArray(ResourceReloc *object, u32 base, u32 delta);
// 0x0089B630 - rebase every offset field: -1 becomes 0, anything else is
// increased by the base (first register argument) or by the second stack
// argument for the +0x14/+0x160/+0x1A8 fields; the +0x50 sub-object is fixed
// up through 0x0089A690. Returns the array relocation result plus the
// +0x04 array base.
// Original ABI: base value in EAX, object and delta on the stack (ret 8).
u32 RelocateResourceOffsets(ResourceReloc *object, u32 base, u32 delta);
// ---------------------------------------------------------------------------
// 0x0075C780 - scan the 0x24-byte record array and fill the flag tables
// ---------------------------------------------------------------------------
// One 0x24-byte record of the array at [0xEC2A28]+0xC->+0x18. Only the fields
// the scan tests are named.
struct Record24
{
    u32 field00;                             // +0x00 compared against the inner index
    u32 field04;                             // +0x04 compared against 1
    u8 pad008[4];                            // +0x08..+0x0C
    u32 field0C;                             // +0x0C non-zero gate
    u32 field10;                             // +0x10 non-zero gate
    u8 pad014[4];                            // +0x14..+0x18
    u32 field18;                             // +0x18 compared against 1
    u32 field1C;                             // +0x1C compared against 1
};
struct RecordHolder
{
    u8 pad000[0x16AC];                       // +0x000..+0x16AC
    Record24 *recordBegin;                   // +0x16AC
    Record24 *recordEnd;                     // +0x16B0
};
struct FlagPair
{
    u8 flag;                                 // +0x00 set when a record matched
    u8 match1;                               // +0x01 record[+0x04] == 1
};
struct FlagEntry6
{
    u16 flag;                                // +0x00 set when a record matched
    u8 flag6AE;                              // +0x02 record[+0x0C] != 0
    u8 match6;                               // +0x03 record[+0x18] == 1
    u8 flag6B0;                              // +0x04 record[+0x10] != 0
    u8 match7;                               // +0x05 record[+0x1C] == 1
};
struct FlagTableObject
{
    u8 pad000[0x670];                        // +0x000..+0x670
    FlagPair pairs[0x1E];                    // +0x670
    FlagEntry6 entries[0x1E];                // +0x6AC
};
extern GuestPtr g_recordOwnerEC2A28;          // 0x00EC2A28
extern GuestPtr g_flagTableEAEE5C;            // 0x00EAEE5C
// 0x0075C780 - for every 0x24-byte record and every inner index 0..0x1D: when
// the record's +0x00 equals the index, mark the pair and the 6-byte entry,
// and when the record's +0x0C/+0x10 gates are set record the +0x18/+0x1C
// equality with 1. No this register, no arguments.
void ScanRecords75C780();
// ---------------------------------------------------------------------------
// 0x0041D7D0 - create the seven texture/view slots
// ---------------------------------------------------------------------------
// The slot array is based at +0x10624: each slot is a 0x144-byte record whose
// first field is an interface object. The record flags/fields written by the
// create calls sit at the end of the slot.
struct ResourceSlot144
{
    void **vtable;                           // +0x00 interface vtable
    u8 pad004[0x131];                         // +0x04..+0x135
    u8 field135;                             // +0x135 created flag
    u8 pad136[2];                            // +0x136..+0x138
    GuestPtr texture;                        // +0x138 created texture
    u32 width;                               // +0x13C
    u32 height;                              // +0x140
};
// 0x0041D7D0 - for each of the seven slots: call the interface at the slot
// through its vtable +0x04, pick the per-slot format ({0x1C,0x1C,0x1C,2,
// 0x1C,0x1C,0xA}, 0x2E/0x2D remapped to 0x2C), create the 2D texture
// (descriptor {width,height,1,1,format,1,0,0,0x28,0,0}) through the device
// vtable +0x124, then the two shader resource views ({format,4,0,1} and
// {format,4,0} with 0x2C/0x2D remapped to 0x2E) through +0x12C/+0x130; on
// success store width/height and set the created byte.
// Original ABI: this in ECX, (width, height) on the stack (ret 8).
void CreateSlotTextures(void *self, u32 width, u32 height);
// ---------------------------------------------------------------------------
// 0x00406A90 - destroy the texture subsystem (destructor body)
// ---------------------------------------------------------------------------
// Minimal clTexture declaration: the full layout lives in the clTexture
// group's header.
struct clTexture
{
    void **vtable;                           // +0x00
    u8 pad004[0x140];                         // +0x04..+0x144
    ~clTexture();                            // 0x00836B40
void LoadSlots(void*, void*); // recovered from clTexture.cpp
void RegisterName(void*, u32, void*); // recovered from clTexture.cpp
};
struct Block68
{
    u8 pad000[0x68];                         // +0x00..+0x68
};
// The object owns a long run of clTexture members from +0x3D8 to +0x5E60
// (with a 0xAC-byte non-texture gap at +0x4464) and eight 0x68-byte blocks
// at +0x0C. The member extents are the destruction order's.
struct TextureSubsystem
{
    u8 pad000[0xC];                          // +0x00..+0x0C
    Block68 blocksC[8];                      // +0x0C
    u8 pad34C[0x8C];                          // +0x34C..+0x3D8
    clTexture textures3D8[15];               // +0x3D8
    clTexture textures16D4[0x20];            // +0x16D4
    clTexture textures3F54[4];               // +0x3F54
    u8 pad4464[0xAC];                         // +0x4464..+0x4510
    clTexture textures4510[20];              // +0x4510
};
// 0x00407FF0 - base class destructor called first.
void BaseDtor407FF0(void *self);
// 0x008C69E3 - MSVC EH vector destructor iterator: destroy `count` elements
// of `elementSize` bytes at `elements` through `elementDtor`.
void DestroyArrayElements(void *elements, u32 elementSize, u32 count,
                          void (*elementDtor)(void *));
// 0x00625D90 - destructor of one 0x68-byte block element.
void DestroyBlock68(Block68 *self);
// 0x00406A90 - destroy the subsystem: the base destructor, then every
// clTexture member from the top of the run down (arrays through the EH
// iterator, single members through ~clTexture), and finally the eight
// 0x68-byte blocks at +0x0C. The SEH state stored in [ebp-4] tracks the
// destruction progress; it carries no data.
// Original ABI: this on the stack (ret 4).
void DestroyTextureSubsystem(TextureSubsystem *self);
// ---------------------------------------------------------------------------
// 0x0073F0C0 - animate the two effect values from the timer
// ---------------------------------------------------------------------------
// Global object used as this by 0x00430150 (three-float getter).
extern GuestPtr g_objectEAEE88;               // 0x00EAEE88
// High-resolution timer function pointer (returns a tick count in EAX).
extern u32 (*g_timerFn9434D0)();               // 0x009434D0
// Timer state: bit 0 marks "period initialised", the period is a float.
extern u32 g_timerFlagsEC542C;                 // 0x00EC542C
extern f32 g_timerPeriodEC5428;                // 0x00EC5428
// Animated value pair (phase and step).
extern f32 g_animPhaseAA5888;                  // 0x00AA5888
extern f32 g_animStepAA588C;                   // 0x00AA588C
// Reset values and period constants.
extern f32 g_animResetA98BCD8;                 // 0x0098BCD8
extern f32 g_animResetB98BCE4;                 // 0x0098BCE4
extern double g_doubleA17C48;                  // 0x00A17C48
extern double g_doubleA17C40;                  // 0x00A17C40
extern double g_doubleA17C38;                  // 0x00A17C38
extern f32 g_floatA17C30;                     // 0x00A17C30
extern double g_doubleA17C28;                  // 0x00A17C28
extern double g_doubleA17868;                  // 0x00A17868
extern double g_doubleA17880;                  // 0x00A17880
// 0x00430150 - three-float getter (this ECX, out pointer in EAX, returns a
// pointer the caller copies from).
Vec4 *GetVector430150(void *self, Vec4 *out);
// Host object at scene root +0x4468 written by 0x0073F0C0.
struct EffectParamHost
{
    u8 pad000[0x111A4];                       // +0x000..+0x111A4
    f32 field111A4;                           // +0x111A4 animated value
    u8 pad111A8[8];                           // +0x111A8..+0x111B0
    f32 field111B0;                           // +0x111B0 direction flag as float
};
// 0x004096B0 - scene timer update (scene in EDX, phase in EAX).
void UpdateSceneTimer4096B0(SceneRoot73 *scene, s32 phase);
// 0x0073F0C0 - when the actor's +0x253C byte is set and the scene root
// exists: read a three-float vector (from 0xEAEE88 when present), gate it by
// the +0x2541 direction byte against two double thresholds (setting the
// +0x4468 host's +0x111B0 flag), advance the timer-driven animation pair
// (0xAA5888/0xAA588C), and when the period elapses reset it and notify the
// scene; finally store the phase (or 0) into the host's +0x111A4.
// Original ABI: object in EAX, no stack arguments.
void AnimateEffectValues73F0C0(SceneActor73 *actor);
// ---------------------------------------------------------------------------
// 0x00412690 - initialise the effect subsystem slots and index buffer
// ---------------------------------------------------------------------------
// One 0x90-byte effect slot block (eight of them at +0x00..+0x480).
struct EffectBlock90
{
    u8 field00;                              // +0x00 enable byte
    u8 pad001[3];                            // +0x01..+0x04
    u32 field04;                             // +0x04 = 3
    u8 pad008[0x48];                         // +0x08..+0x50
    f32 field50;                             // +0x50 500.0
    f32 field58;                             // +0x58 1.0
    f32 field5C;                             // +0x5C 0.0
    f32 field60;                             // +0x60 0.0
    f32 field64;                             // +0x64 [0x98CE18]
    f32 field68;                             // +0x68 [0x99239C]
    u8 pad06C[0x24];                          // +0x6C..+0x90
};
struct EffectSubsystem
{
    EffectBlock90 blocks[8];                 // +0x00..+0x480
    Record34Vector vector480;                // +0x480 reserved with count 0x32
    u32 field48C;                            // +0x48C untouched here
    u32 fields490[8];                        // +0x490..+0x4B0 zeroed
    u8 pad4B0[0x2B0];                         // +0x4B0..+0x760
    GuestPtr indexBuffer760;                 // +0x760 created index buffer
};
extern GuestPtr g_effectSubsystemEAD0B8;      // 0x00EAD0B8
extern f32 g_float98CE18;                     // 0x0098CE18
extern f32 g_float99239C;                     // 0x0099239C
// D3D10 buffer descriptor and subresource data (same shape as BufferDesc10).
struct BufferDesc5
{
    u32 byteWidth;                           // +0x00
    u32 usage;                               // +0x04
    u32 bindFlags;                           // +0x08
    u32 cpuAccess;                           // +0x0C
    u32 misc;                                // +0x10
};
// 0x00412690 - initialise the [0xEAD0B8] subsystem: eight 0x90-byte blocks
// (enable byte, state 3, 500.0, 1.0, 0.0, 0.0, two float constants), eight
// zero dwords at +0x490, reserve the +0x480 vector of 0x34-byte records with
// count 0x32, build the 66-dword triangle-fan index table (12 fan triangles,
// a rewritten last index, then (k,k-1,0) pairs ending in a truncated pair)
// and create the 0x108-byte index buffer through device vtable +0x11C into
// +0x760. No arguments, no this register.
void InitEffectSubsystem();
// ---------------------------------------------------------------------------
// 0x00410D00 - build the 29 scaled vertex records and upload them
// ---------------------------------------------------------------------------
// One 0x30-byte vertex record: position + 1.0, two unwritten dwords, then
// three more scaled values + 1.0. The +0x28 tail is never written.
struct VertexRecord30
{
    f32 field00;                             // +0x00
    f32 field04;                             // +0x04
    f32 field08;                             // +0x08
    f32 field0C;                             // +0x0C = 1.0
    u8 pad010[8];                            // +0x10..+0x18 (never written)
    f32 field18;                             // +0x18
    f32 field1C;                             // +0x1C
    f32 field20;                             // +0x20
    f32 field24;                             // +0x24 = 1.0
    u8 pad028[8];                            // +0x28..+0x30 (never written)
};
// Output object: the created/updated buffer lives at +0x00.
struct VertexBufferOut
{
    GuestPtr buffer;                         // +0x00
};
// Source object: only the scale at +0x50 is read.
struct EffectSource
{
    u8 pad000[0x50];                         // +0x00..+0x50
    f32 scale50;                             // +0x50
};
// Static float table: the loop consumes a 7-float sliding window with a
// 6-float stride from the immediate base 0xA950C8 up to the named end.
extern const f32 g_tableEndA95384;             // 0x00A95384
extern double g_doubleA17740;                  // 0x00A17740
extern double g_doubleA17A98;                  // 0x00A17A98
// 0x00410D00 - when the output object is non-null: build 29 0x30-byte
// records from the sliding table window, each written value being
// table[k] * source scale * 0xA17740 * 0xA17A98 (x87 extended precision,
// one dword store) with 1.0 in the two w slots; then either create the
// 0x570-byte vertex buffer through device vtable +0x11C (descriptor
// {0x570,0,1,0,0}, initial data {records,0,0}) or update it through
// vtable +0x88 with the same records. No this register (out in EDI, source
// in EDX), no stack arguments.
void BuildEffectVertexData(VertexBufferOut *out, EffectSource *source);
}
