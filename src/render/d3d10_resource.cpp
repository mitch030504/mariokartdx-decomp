// ---------------------------------------------------------------------------
// d3d10_resource.cpp - d3d10-resource group (continuation pass cont-backend3-res).
// ---------------------------------------------------------------------------
#include "mkdx/render/d3d10_resource.h"
namespace d3d10_res {
using render::g_sceneSub_BC;
using render::AlphaTarget;
using render::Renderer;
using render::SceneGraphObject;
// 0x006E66C0 - when the scene root exists, its +0x447C object is in state 2
// and the +0x44A0 registry is live, notify the registry with the caller's
// +0x214 sub-object and +0x224 argument.
// Original ABI: `this` in ECX.
// @lift 006E66C0
// @this edx   (this arrives in ECX and is moved to EDX)
// @class SceneSubObject
// @branches 3
// @indirect 0
// @extra 0x214   (sub-object base only reached through lea)
void NotifySceneSubobject(SceneSubObject *object)
{
    Renderer *root = reinterpret_cast<Renderer *>(AsPointer(g_pSceneRoot)); // 0x00EAD0B0
    if (root == nullptr)
        return;
    AlphaTarget *target = reinterpret_cast<AlphaTarget *>(
        AsPointer(reinterpret_cast<GuestPtr>(root->alphaTarget447C))); // +0x447C
    if (target->field1061C != 2)                 // +0x1061C
        return;
    GuestPtr registry = root->field44A0;        // +0x44A0
    if (registry == 0)
        return;
    d3d10_resource_effect_registry_0042CFC0(     // 0x0042CFC0
        registry, object->field224, object->subobject_214);
}
// 0x008390C0 - locked store of the object byte at +0x1A5.
// Original ABI: object and value on the stack (ret 8).
// @lift 008390C0
// @this none
// @branches 2
// @indirect 2   (critical-section enter/leave imports)
void SetObjectByte1A5(SceneGraphObject *object, u8 value)
{
    if (g_lockInitialized)
        g_enterCriticalSection(g_criticalSection); // [0x00943170]
    object->field1A5 = value;                   // [eax+0x1A5]
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection); // [0x0094316C]
}
// 0x006DAE90 - update one state object: always run vtable +0x1B0; when the
// +0x60 mode is 1, push the float through vtable +0x1A0.
// Original ABI: `this` in ECX, one float stack argument (ret 4).
// @lift 006DAE90
// @this esi
// @class StateObject
// @branches 1
// @indirect 2   (vtable +0x1B0 / +0x1A0)
// @extra 0x00   (offset-zero member is not seen by the checker)
void UpdateStateObject(StateObject *state, f32 value)
{
    void **vtable = state->vtable;               // [esi]
    reinterpret_cast<void (*)(void *)>(vtable[0x1B0 / 4])(state);
    if (state->field60 == 1) {                   // +0x60
        void **vtable2 = state->vtable;
        reinterpret_cast<void (*)(void *, f32)>(vtable2[0x1A0 / 4])(state, value);
    }
}
// 0x008880F0 - release the child target chain (vtable +0x30, then +0x10 and
// +0x1C on the returned object) unless the +0x19C guard is 1.
// Original ABI: object in EAX, flag pointer in EDX.
// @lift 008880F0
// @this eax
// @class TargetObject
// @branches 1
// @indirect 3   (vtable +0x30 / +0x10 / +0x1C)
void ReleaseTargetChain(TargetObject *object, u8 *flag)
{
    if (object->field19C == 1)                   // +0x19C
        return;
    void *child = AsPointer(object->field3C);    // +0x3C
    u32 flagValue = (*flag == 0) ? 1 : 0;
    void **vtable = *reinterpret_cast<void ***>(child);
    void *returned = reinterpret_cast<void *(*)(void *, u32)>(
        vtable[0x30 / 4])(child, flagValue);
    void **returnedVtable = *reinterpret_cast<void ***>(returned);
    reinterpret_cast<void (*)(void *, u32)>(returnedVtable[0x10 / 4])(returned, 0);
    returnedVtable = *reinterpret_cast<void ***>(returned);
    reinterpret_cast<void (*)(void *, u32)>(returnedVtable[0x1C / 4])(returned, 0);
}
// Out-of-batch entry points referenced by 0x0042A3E0 (symbol map names).
void *clEffectNamCam__vtable_init(void *self);            // 0x0041F7A0 (this EDX)
void clEffectNamCam__create(void *self, void *a, void *b,
                            void *c);                    // 0x0041F7F0 (this EDI)
// 0x0042BA90 - initialise a default 0x58-byte parameter block: zero, five 1.0
// floats at +0x08..+0x14, a zero word at +0x28, 1.0 at +0x2C and +0x38, and
// -1 at +0x54.
// Original ABI: object in EAX, no stack arguments.
// @lift 0042BA90
// @this eax
// @class ParamBlock58
// @branches 0
// @indirect 0
// @extra 0x00   (offset-zero store is not seen by the checker)
void InitParamBlock58(ParamBlock58 *block)
{
    *reinterpret_cast<u32 *>(block) = 0;         // +0x00
    block->field04 = 0.0f;                      // +0x04
    block->field08 = 1.0f;                      // +0x08
    block->field0C = 1.0f;                      // +0x0C
    block->field10 = 1.0f;                      // +0x10
    block->field14 = 1.0f;                      // +0x14
    block->field18 = 0.0f;                      // +0x18
    block->field1C = 0.0f;                      // +0x1C
    block->field20 = 0.0f;                      // +0x20
    block->field24 = 0.0f;                      // +0x24
    block->field28 = 0;                         // +0x28
    block->field2C = 1.0f;                      // +0x2C
    block->field30 = 0.0f;                      // +0x30
    block->field34 = 0.0f;                      // +0x34
    block->field38 = 1.0f;                      // +0x38
    block->field3C = 0.0f;                      // +0x3C
    block->field40 = 0.0f;                      // +0x40
    block->field44 = 0.0f;                      // +0x44
    block->field48 = 0.0f;                      // +0x48
    block->field4C = 0.0f;                      // +0x4C
    block->field50 = 0.0f;                      // +0x50
    block->field54 = 0xFFFFFFFF;                // +0x54
}
// 0x0060F820 - for every 0x34-byte entry of the 0x00EAD0B8 manager vector,
// stamp the entry byte at +0x2C with lookup[index + 4] when the entry index at
// +0x28 is at most 0x3F. The lookup table is the object bytes at +0xC7884 and
// is only used when the +0xC7880 flag is set.
// Original ABI: object in EAX, no stack arguments.
// @lift 0060F820
// @this eax
// @class TableStamp60F
// @branches 6
// @indirect 0
// @extra 0xC7884   (table base only reached through lea)
// @delegated 0x28 0x2C   (entry fields: the entry pointer reuses EAX)
void StampEntryIndexBytes60F(TableStamp60F *object)
{
    SceneSubB8 *manager = reinterpret_cast<SceneSubB8 *>(AsPointer(g_sceneSub_B8)); // 0x00EAD0B8
    if (manager == nullptr)
        return;
    u8 *table = (object->fieldC7880 != 0)       // +0xC7880
                    ? object->bytesC7884       // +0xC7884
                    : nullptr;
    if (table == nullptr)
        return;
    for (ManagerEntry34 *entry = manager->entries480;   // +0x480
         entry != manager->entries484;                  // +0x484
         ++entry) {
        u32 index = entry->field28;             // +0x28
        if (index <= 0x3F)
            entry->field2C = table[index + 4]; // +0x2C
    }
}
// 0x00740420 - the same stamping loop for the second table pair
// (+0x25AC flag, +0x25B0 lookup bytes).
// Original ABI: object in EAX, no stack arguments.
// @lift 00740420
// @this eax
// @class TableStamp740
// @branches 6
// @indirect 0
// @extra 0x25B0   (table base only reached through lea)
// @delegated 0x28 0x2C   (entry fields: the entry pointer reuses EAX)
void StampEntryIndexBytes740(TableStamp740 *object)
{
    SceneSubB8 *manager = reinterpret_cast<SceneSubB8 *>(AsPointer(g_sceneSub_B8)); // 0x00EAD0B8
    if (manager == nullptr)
        return;
    u8 *table = (object->field25AC != 0)       // +0x25AC
                    ? object->bytes25B0       // +0x25B0
                    : nullptr;
    if (table == nullptr)
        return;
    for (ManagerEntry34 *entry = manager->entries480;   // +0x480
         entry != manager->entries484;                  // +0x484
         ++entry) {
        u32 index = entry->field28;             // +0x28
        if (index <= 0x3F)
            entry->field2C = table[index + 4]; // +0x2C
    }
}
// 0x006874C0 - mark the holder released and, when the argument is non-zero,
// release the three interfaces of the +0x9E8 triple: the first two through
// vtable +0xE8, the third through +0x5C, each called with the argument.
// Original ABI: holder in EAX, argument in EDI, no stack arguments.
// @lift 006874C0
// @this eax
// @class InterfaceTripleHolder
// @branches 4
// @indirect 3   (vtable +0xE8 x2, +0x5C)
// @delegated 0x5C 0xE8   (interface vtable slots, not holder fields)
void ReleaseInterfaceTriple(InterfaceTripleHolder *holder, u32 flag)
{
    holder->field9F8 = 1;                       // +0x9F8
    if (flag == 0)
        return;
    InterfaceTriple *triple =
        reinterpret_cast<InterfaceTriple *>(AsPointer(holder->triple9E8)); // +0x9E8
    if (triple->object0 != 0) {                 // +0x00
        void **vtable = *reinterpret_cast<void ***>(AsPointer(triple->object0));
        reinterpret_cast<void (*)(void *, u32)>(vtable[0xE8 / 4])(
            AsPointer(triple->object0), flag);
    }
    if (triple->object4 != 0) {                 // +0x04
        void **vtable = *reinterpret_cast<void ***>(AsPointer(triple->object4));
        reinterpret_cast<void (*)(void *, u32)>(vtable[0xE8 / 4])(
            AsPointer(triple->object4), flag);
    }
    if (triple->object8 != 0) {                 // +0x08
        void **vtable = *reinterpret_cast<void ***>(AsPointer(triple->object8));
        reinterpret_cast<void (*)(void *, u32)>(vtable[0x5C / 4])(
            AsPointer(triple->object8), flag);
    }
}
// 0x0042A3E0 - zero the 0x20-byte slot, allocate the 0x10644-byte NamCam
// effect (type corpus: mkdx_cl_effect_nam_cam), run its vtable init, store the
// result at +0x1C, and when the D3D10 device exists run the create pass with
// the sub-objects at +0x14/+0x218 and the pushed +0x18.
// Original ABI: slot in ESI, no stack arguments; returns the slot.
// @lift 0042A3E0
// @this esi
// @class NamCamSlot
// @branches 2
// @indirect 0
// @extra 0x00   (offset-zero stores are not seen by the checker)
NamCamSlot *CreateNamCamEffect(NamCamSlot *slot)
{
    slot->field0 = 0;                          // +0x00
    slot->field4 = 0;                          // +0x04
    slot->field8 = 0;                          // +0x08
    slot->fieldC = 0;                          // +0x0C
    slot->field10 = 0;                         // +0x10
    slot->field14 = 0;                         // +0x14
    slot->field18 = 0;                         // +0x18
    void *effect = OperatorNew(0x10644);        // 0x00830CA0
    if (effect != nullptr)
        effect = clEffectNamCam__vtable_init(effect); // 0x0041F7A0
    else
        effect = nullptr;
    slot->effect1C = AsGuestPtr(effect);        // +0x1C
    if (g_d3d10Device != 0) {                   // 0x00EABAA8
        u8 *base = static_cast<u8 *>(effect);
        clEffectNamCam__create(effect, base + 0x14, base + 0x218,
                               base + 0x18);    // 0x0041F7F0
    }
    return slot;
}
// 0x0076DDB0 - when the byte argument is set, create the +0x3C draw-batch
// registration (0x1C-byte node, type 7, callback 0x0076DF60); when it is
// clear, free the registered node and clear +0x3C.
// Original ABI: node in EDI, byte argument at [ebp+8] (ret 4).
// @lift 0076DDB0
// @this edi
// @class Node76DDB0
// @branches 4
// @indirect 0
void Node7600_UpdateRegistration(Node76DDB0 *node, u8 create)
{
    if (create != 0) {
        if (node->batch3C != 0)                 // +0x3C
            return;
        void *batch = OperatorNew(0x1C);        // 0x00830CA0
        if (batch != nullptr) {
            void *registered = RegisterDrawBatch( // 0x00847830
                batch, 7, node, reinterpret_cast<void *>(NodeCallback76DF60), 0);
            node->batch3C = AsGuestPtr(registered); // +0x3C
            return;
        }
        node->batch3C = 0;                      // +0x3C
        return;
    }
    void *batch = AsPointer(node->batch3C);     // +0x3C
    if (batch != nullptr) {
        FreeRegistryNode(batch);               // 0x005E5CB0
        node->batch3C = 0;                      // +0x3C
    }
}
// Float parameter clamp shared by 0x00416530/0x00416580/0x00419AE0/0x00419B30:
// the value is stored unchanged unless it is not above `limit` and below 0,
// in which case 0 is stored. The comparisons keep the x87 unordered result
// (NaN stores the value).
// @lift 00416530
// @this ecx
// @class RenderParamState
// @branches 2
// @indirect 0
void ClampParam00416530(RenderParamState *state, f32 value)
{
    f32 limit = g_clampLimit94677C;             // 0x0094677C
    if (!(value > limit) && (0.0f > value))
        value = 0.0f;
    state->field107DC = value;                  // +0x107DC
}
// 0x00416580 - same clamp with the constant limit 1.0, stored at +0x107E0.
// @lift 00416580
// @this ecx
// @class RenderParamState
// @branches 2
// @indirect 0
void ClampParam00416580(RenderParamState *state, f32 value)
{
    f32 limit = 1.0f;
    if (!(value > limit) && (0.0f > value))
        value = 0.0f;
    state->field107E0 = value;                  // +0x107E0
}
// 0x00419AE0 - same clamp against [0x94677C], stored at +0x111D0.
// @lift 00419AE0
// @this ecx
// @class RenderParamState
// @branches 2
// @indirect 0
void ClampParam00419AE0(RenderParamState *state, f32 value)
{
    f32 limit = g_clampLimit94677C;             // 0x0094677C
    if (!(value > limit) && (0.0f > value))
        value = 0.0f;
    state->field111D0 = value;                  // +0x111D0
}
// 0x00419B30 - same clamp with the constant limit 1.0, stored at +0x111D4.
// @lift 00419B30
// @this ecx
// @class RenderParamState
// @branches 2
// @indirect 0
void ClampParam00419B30(RenderParamState *state, f32 value)
{
    f32 limit = 1.0f;
    if (!(value > limit) && (0.0f > value))
        value = 0.0f;
    state->field111D4 = value;                  // +0x111D4
}
// 0x004216D0 - push four texture parameters into the NamCam interfaces:
// the u scale to +0x1062C, the v scale to +0x10630, and the constant at
// 0x00A17928 divided by each to +0x10634/+0x10638, every one through
// vtable +0x64.
// Original ABI: effect in EAX, u/v at [ebp+8]/[ebp+0xC] (ret 8).
// @lift 004216D0
// @this eax
// @class clEffectNamCam
// @branches 0
// @indirect 4   (vtable +0x64 on four interfaces)
// @delegated 0x64   (vtable slot reached through the interface pointer)
// @extra 0x1062C 0x10630 0x10634 0x10638   (members reached through the ESI alias of this)
void SetRenderTargetUvScale(clEffectNamCam *effect, f32 u, f32 v)
{
    void *iface = AsPointer(effect->outline1062C); // +0x1062C
    void **vtable = *reinterpret_cast<void ***>(iface);
    reinterpret_cast<void (*)(void *, f32)>(vtable[0x64 / 4])(iface, u);

    iface = AsPointer(effect->drawUv10630);     // +0x10630
    vtable = *reinterpret_cast<void ***>(iface);
    reinterpret_cast<void (*)(void *, f32)>(vtable[0x64 / 4])(iface, v);

    iface = AsPointer(effect->volume10634);     // +0x10634
    vtable = *reinterpret_cast<void ***>(iface);
    reinterpret_cast<void (*)(void *, f32)>(vtable[0x64 / 4])(
        iface, static_cast<f32>(g_doubleA17928 / u)); // 0x00A17928

    iface = AsPointer(effect->texSize10638);    // +0x10638
    vtable = *reinterpret_cast<void ***>(iface);
    reinterpret_cast<void (*)(void *, f32)>(vtable[0x64 / 4])(
        iface, static_cast<f32>(g_doubleA17928 / v)); // 0x00A17928
}
// 0x0041F1A0 - when the texture argument exists, forward its +0x10C dword to
// the +0x10628 interface through vtable +0x64; do the same for the +0x10684
// object into +0x1062C; then execute the technique pass of +0x10664 and
// release the object it returns through vtable +0x10 then +0x1C.
// Original ABI: effect in EAX, extra object in ECX, arguments at
// [ebp+8]/[ebp+0xC] (ret 8).
// @lift 0041F1A0
// @this eax
// @class clEffectNamCam
// @branches 2
// @indirect 4   (vtable +0x64 x2, +0x10, +0x1C)
// @delegated 0x10   (vtable slot reached through the returned object)
// @extra 0x10628 0x1062C 0x10664 0x10684   (members reached through the ESI alias of this)
void ApplyNamCamPassParameters(clEffectNamCam *effect, void *textureA,
                               u32 arg8, u32 argC)
{
    void *scene = AsPointer(g_pSceneRoot);      // 0x00EAD0B0
    if (textureA != nullptr) {
        void *iface = AsPointer(effect->frameTex10628); // +0x10628
        u32 value = *reinterpret_cast<u32 *>(
            static_cast<u8 *>(textureA) + 0x10C);
        void **vtable = *reinterpret_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *, u32)>(vtable[0x64 / 4])(iface,
                                                                  value);
    }
    if (effect->field10684 != 0) {              // +0x10684
        void *iface = AsPointer(effect->outline1062C); // +0x1062C
        u32 value = *reinterpret_cast<u32 *>(
            static_cast<u8 *>(AsPointer(effect->field10684)) + 0x10C);
        void **vtable = *reinterpret_cast<void ***>(iface);
        reinterpret_cast<void (*)(void *, u32)>(vtable[0x64 / 4])(iface,
                                                                  value);
    }
    render_apply_technique_pass(scene, arg8, argC, 0, 0, 0xFFFFFFFF); // 0x0040F3E0
    void *pass = AsPointer(effect->pass10664);  // +0x10664
    void **vtable = *reinterpret_cast<void ***>(pass);
    void *returned =
        reinterpret_cast<void *(*)(void *, u32)>(vtable[0x10 / 4])(pass, 0);
    void **returnedVtable = *reinterpret_cast<void ***>(returned);
    reinterpret_cast<void (*)(void *, u32)>(returnedVtable[0x1C / 4])(
        returned, 0);
}
// 0x0040F750 - texture save resource: under the render lock read the
// singleton's +0x17C resource object; ask its vtable +0x24 slot for the
// parameter (name at 0x0099CE90) into a local; when that returned nothing,
// hand the local to the 0x94378C import with (local, 0, arg) and release the
// local object through vtable +0x08. Returns 1 when the import returned 0.
// Original ABI: one stack argument (ret 4).
// @lift 0040F750
// @this none   (the object is the process singleton fetched by 0x0083AFA0)
// @branches 4
// @indirect 5   (critical-section enter/leave, vtable +0x24, [0x94378C], vtable +0x08)
u8 TextureSaveResource(u32 arg)
{
    void *singleton = GetProcessSingleton();    // 0x0083AFA0
    if (g_lockInitialized)                     // 0x00A5C33F
        g_enterCriticalSection(g_criticalSection); // 0x00943170 / 0x00EABAAC
    void *resource = *reinterpret_cast<void **>(
        static_cast<u8 *>(singleton) + 0x17C);
    if (g_lockInitialized)
        g_leaveCriticalSection(g_criticalSection); // 0x0094316C
    if (resource == nullptr)
        return 0;
    void **vtable = *reinterpret_cast<void ***>(resource);
    u32 local = 0;
    u32 found = reinterpret_cast<u32 (*)(void *, u32, GuestPtr, u32 *)>(
        vtable[0x24 / 4])(resource, 0, g_string99CE90, &local); // 0x0099CE90
    if (found != 0)
        return 0;
    u32 handle = reinterpret_cast<u32 (*)(u32, u32, u32)>(
        g_import94378C)(local, 0, arg);          // 0x0094378C
    void *object = AsPointer(local);
    void **objectVtable = *reinterpret_cast<void ***>(object);
    reinterpret_cast<void (*)(void *)>(objectVtable[0x08 / 4])(object);
    return (handle == 0) ? 1 : 0;
}
// 0x0042A880 - clEffectRetouch vtable init: clear the base fields at
// +0x04..+0x14 and +0x24..+0x34, allocate the 0x10650-byte effect, run the
// xelib::clEffectBase ctor, install the vtable 0x0099EDAC, store it at +0x3C,
// and when the D3D10 device exists run the create pass with +0x14/+0x18/+0x218.
// Then run the STL runtime helper on the object, and when the +0x08 count is
// positive reset the child transform at +0x14.
// Original ABI: object in ESI; returns the object.
// @lift 0042A880
// @this esi
// @class clEffectRetouch
// @branches 3
// @indirect 0
clEffectRetouch *clEffectRetouch__vtable_init(clEffectRetouch *object)
{
    object->field04 = 0;                       // +0x04
    object->field08 = 0;                       // +0x08
    object->field0C = 0;                       // +0x0C
    object->field10 = 0;                       // +0x10
    object->field14 = 0;                       // +0x14
    object->field24 = 0;                       // +0x24
    object->field28 = 0;                       // +0x28
    object->field2C = 0;                       // +0x2C
    object->field30 = 0;                       // +0x30
    object->field34 = 0;                       // +0x34
    void *effect = OperatorNew(0x10650);        // 0x00830CA0
    if (effect != nullptr) {
        clEffectBase__ctor(effect);            // 0x00838B20 (this EDX)
        *reinterpret_cast<void **>(effect) = &clEffectRetouch_vtable; // 0x0099EDAC
        object->field3C = AsGuestPtr(effect);   // +0x3C
        if (g_d3d10Device != 0) {               // 0x00EABAA8
            u8 *base = static_cast<u8 *>(effect);
            clEffectRetouch__create(effect, base + 0x18, base + 0x14,
                                    base + 0x218); // 0x00421470
        }
    } else {
        object->field3C = 0;                   // +0x3C
    }
    stl_runtime_0042AA40(object, 1);            // 0x0042AA40
    if (static_cast<s32>(object->field08) > 0) { // +0x08
        EffectChild *child =
            reinterpret_cast<EffectChild *>(AsPointer(object->field14)); // +0x14
        child->field0C = 0.0f;                  // +0x0C
        child->field10 = 0.0f;                  // +0x10
        child->field20 = 1.0f;                  // +0x20
        child->field24 = 0.0f;                  // +0x24
        child->field34 = 0.0f;                  // +0x34
        child->field38 = 1.0f;                  // +0x38
        child->field48 = 1.0f;                  // +0x48
        child->field4C = 1.0f;                  // +0x4C
    }
    return object;
}
// 0x00885BA0 - mask-flag refresh: for every row of the +0x10 mesh, fetch the
// record pointer from the index array, recompute the +0x40 flag byte from the
// +0x64 bit mask, and when a flag changes 0 -> 1 call the pool entry with the
// continuation 0x885C60. Sets +0x120 to 4 and returns 1.
// Original ABI: object in ESI, no stack arguments.
// @lift 00885BA0
// @this esi
// @class MaskObject
// @branches 4
// @indirect 0
// @extra 0x00   (offset-zero array base is not seen by the checker)
u8 RefreshMaskFlags(MaskObject *object)
{
    Mesh10 *mesh = reinterpret_cast<Mesh10 *>(AsPointer(object->field10)); // +0x10
    MeshInner *inner = mesh->inner2C;           // +0x2C
    u8 result = 1;
    if (inner->count28 == 0) {                  // +0x28
        object->field120 = 4;                  // +0x120
        return result;
    }
    u32 offset = 0;
    u32 index = 0;
    do {
        mesh = reinterpret_cast<Mesh10 *>(AsPointer(object->field10)); // +0x10
        u32 element = *reinterpret_cast<u32 *>(
            static_cast<u8 *>(AsPointer(mesh->array5C)) + offset); // +0x5C
        u32 row = mesh->field60 * object->field124; // +0x60 * +0x124
        u32 *bitmask = reinterpret_cast<u32 *>(AsPointer(mesh->bitmask64)); // +0x64
        MaskEntry38 *record = *reinterpret_cast<MaskEntry38 **>(
            static_cast<u8 *>(AsPointer(object->entries0)) + element * 0x38 + 8); // +0x00
        u8 oldFlag = record->field40;           // +0x40
        u32 bit = 1u << (index & 0x1F);
        bool set = (bitmask[row + (index >> 5)] & bit) != 0;
        record->field40 = set ? 1 : 0;          // +0x40
        if (oldFlag == 0 && set)
            pool_create_entry(object,
                              reinterpret_cast<void *>(pool_entry_callback_00885C60)); // 0x00885FA0
        offset += 0x18;
        ++index;
    } while (index < inner->count28);          // +0x28
    object->field120 = 4;                      // +0x120
    return result;
}
// 0x0063EB90 - compact the 8-byte entry array at +0x254 of the object passed
// on the stack: keep an entry when its +0x00 word is non-zero and the
// 0x00EAEE9C global's vtable +0x30 predicate accepts its +0x04 word; copy the
// kept prefix back over the array and store the new count at +0x2D4.
// Original ABI: object at [ebp+8] (ret 4); /GS frame.
// @lift 0063EB90
// @this none   (the object arrives on the stack)
// @branches 5
// @indirect 1   (vtable +0x30 on the 0xEAEE9C global)
// @delegatedGlobals 0xA57ABC   (/GS cookie read in the prologue)
void FilterEntries(FilterObject *object)
{
    if (static_cast<s32>(object->count2D4) > 0) { // +0x2D4
        Entry8 buffer[0x10];
        Memset(buffer, 0, 0x80);                // 0x008C6F7E
        u32 kept = 0;
        for (s32 i = 0; i < static_cast<s32>(object->count2D4); ++i) { // +0x2D4
            Entry8 *entry = &object->entries254[i]; // +0x254
            if (entry->field0 == 0)             // +0x00
                continue;
            GlobalEAEE9C *global =
                reinterpret_cast<GlobalEAEE9C *>(AsPointer(g_globalEAEE9C)); // 0x00EAEE9C
            void **vtable = global->vtable;
            u8 accepted = reinterpret_cast<u8 (*)(void *, u32)>(
                vtable[0x30 / 4])(global, entry->field4);
            if (accepted == 0)
                continue;
            buffer[kept] = *entry;
            ++kept;
        }
        for (u32 i = 0; i < 0x20; ++i)          // rep movsd, 0x80 bytes
            object->entries254[i] = buffer[i]; // +0x254
        object->count2D4 = kept;                // +0x2D4
    }
    SecurityCheckCookie();                     // 0x008C68A1
}
// 0x00657D80 - state selector: read the state at +0x490, and for the states
// 0x0F-0x12/0x14/0x15 (or 0x13) decide whether the state is "selected"; when
// the 0x00EB90A8 override flag is set and the state is selected, or the state
// is outside the set, skip the 0x16 search. Otherwise search the 18-value
// local selector table for 0x16 and return when it is present. Finally, when
// the +0x48C guard differs from 0x16, store 0x16 at +0x490.
// Original ABI: object in ECX, no stack arguments; /GS frame.
// @lift 00657D80
// @this ecx
// @class StateObject657
// @branches 15
// @indirect 0
// @delegatedGlobals 0xA57ABC   (/GS cookie read in the prologue)
void SelectState00657D80(StateObject657 *object)
{
    u32 state = object->field490;               // +0x490
    const u32 next = 0x16;
    bool selected;
    bool searchTable = true;
    switch (state) {
    case 0x0F: case 0x10: case 0x11: case 0x12: case 0x14: case 0x15:
        selected = (state == 0x14 || state == 0x15); // 0x13 is not reachable here
        break;
    case 0x13:
        selected = true;
        break;
    default:
        selected = false;
        searchTable = false;
        break;
    }
    if (searchTable) {
        if (g_flagEB90A8 != 0 && selected)      // 0x00EB90A8
            goto tail;
        {
            const u32 table[0x12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0x1D,
                                    0xB, 0xC, 0xD, 0xE, 0x1E, 0x1F, 0x1C};
            for (u32 i = 0; i < 0x12; ++i)
                if (table[i] == next)
                    return;
        }
    }
tail:
    if (object->field48C == next)               // +0x48C
        return;
    object->field490 = next;                   // +0x490
}
// 0x0065C7C0 - state selector sharing the shape of 0x00657D80: settle +0x490
// towards 0x0F, honouring the 0x00EB90A8 override and the 18-value table.
// Original ABI: object in ECX, no stack arguments; /GS frame.
// @lift 0065C7C0
// @this esi   (this arrives in ECX and is moved to ESI)
// @class StateObject657
// @branches 16
// @indirect 0
// @delegatedGlobals 0xA57ABC   (/GS cookie read in the prologue)
void SelectState0065C7C0(StateObject657 *object)
{
    if (clMakeCarBase__test_lock_bits(object) != 0) // 0x00655410
        return;
    u32 state = object->field490;               // +0x490
    const u32 next = 0x0F;
    bool selected;
    bool searchTable = true;
    switch (state) {
    case 0x0F: case 0x10: case 0x11: case 0x12: case 0x14: case 0x15:
        selected = (state == 0x13 || state == 0x14 || state == 0x15);
        break;
    case 0x13:
        selected = true;
        break;
    default:
        selected = false;
        searchTable = false;
        break;
    }
    if (searchTable) {
        if (g_flagEB90A8 != 0 && selected)      // 0x00EB90A8
            goto tail;
        {
            const u32 table[0x12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0x1D,
                                    0xB, 0xC, 0xD, 0xE, 0x1E, 0x1F, 0x1C};
            for (u32 i = 0; i < 0x12; ++i)
                if (table[i] == next)
                    return;
        }
    }
tail:
    if (object->field48C == next)               // +0x48C
        return;
    object->field490 = next;                   // +0x490
}
// 0x0065C8F0 - state selector sharing the shape of 0x00657D80: settle +0x490
// towards 0x10, honouring the 0x00EB90A8 override and the 18-value table.
// Original ABI: object in ECX, no stack arguments; /GS frame.
// @lift 0065C8F0
// @this esi   (this arrives in ECX and is moved to ESI)
// @class StateObject657
// @branches 16
// @indirect 0
// @delegatedGlobals 0xA57ABC   (/GS cookie read in the prologue)
void SelectState0065C8F0(StateObject657 *object)
{
    if (clMakeCarBase__test_lock_bits(object) != 0) // 0x00655410
        return;
    u32 state = object->field490;               // +0x490
    const u32 next = 0x10;
    bool selected;
    bool searchTable = true;
    switch (state) {
    case 0x0F: case 0x10: case 0x11: case 0x12: case 0x14: case 0x15:
        selected = (state == 0x13 || state == 0x14 || state == 0x15);
        break;
    case 0x13:
        selected = true;
        break;
    default:
        selected = false;
        searchTable = false;
        break;
    }
    if (searchTable) {
        if (g_flagEB90A8 != 0 && selected)      // 0x00EB90A8
            goto tail;
        {
            const u32 table[0x12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0x1D,
                                    0xB, 0xC, 0xD, 0xE, 0x1E, 0x1F, 0x1C};
            for (u32 i = 0; i < 0x12; ++i)
                if (table[i] == next)
                    return;
        }
    }
tail:
    if (object->field48C == next)               // +0x48C
        return;
    object->field490 = next;                   // +0x490
}
// 0x0065CC00 - state selector sharing the shape of 0x00657D80: settle +0x490
// towards 0x12, honouring the 0x00EB90A8 override and the 18-value table.
// Original ABI: object in ECX, no stack arguments; /GS frame.
// @lift 0065CC00
// @this esi   (this arrives in ECX and is moved to ESI)
// @class StateObject657
// @branches 16
// @indirect 0
// @delegatedGlobals 0xA57ABC   (/GS cookie read in the prologue)
void SelectState0065CC00(StateObject657 *object)
{
    if (clMakeCarBase__test_lock_bits(object) != 0) // 0x00655410
        return;
    u32 state = object->field490;               // +0x490
    const u32 next = 0x12;
    bool selected;
    bool searchTable = true;
    switch (state) {
    case 0x0F: case 0x10: case 0x11: case 0x12: case 0x14: case 0x15:
        selected = (state == 0x13 || state == 0x14 || state == 0x15);
        break;
    case 0x13:
        selected = true;
        break;
    default:
        selected = false;
        searchTable = false;
        break;
    }
    if (searchTable) {
        if (g_flagEB90A8 != 0 && selected)      // 0x00EB90A8
            goto tail;
        {
            const u32 table[0x12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0x1D,
                                    0xB, 0xC, 0xD, 0xE, 0x1E, 0x1F, 0x1C};
            for (u32 i = 0; i < 0x12; ++i)
                if (table[i] == next)
                    return;
        }
    }
tail:
    if (object->field48C == next)               // +0x48C
        return;
    object->field490 = next;                   // +0x490
}
// 0x0065CD30 - state selector sharing the shape of 0x00657D80: settle +0x490
// towards 0x13, honouring the 0x00EB90A8 override and the 18-value table.
// Original ABI: object in ECX, no stack arguments; /GS frame.
// @lift 0065CD30
// @this ecx
// @class StateObject657
// @branches 15
// @indirect 0
// @delegatedGlobals 0xA57ABC   (/GS cookie read in the prologue)
void SelectState0065CD30(StateObject657 *object)
{
    u32 state = object->field490;               // +0x490
    const u32 next = 0x13;
    bool selected;
    bool searchTable = true;
    switch (state) {
    case 0x0F: case 0x10: case 0x11: case 0x12: case 0x14: case 0x15:
        selected = (state == 0x13 || state == 0x14 || state == 0x15);
        break;
    case 0x13:
        selected = true;
        break;
    default:
        selected = false;
        searchTable = false;
        break;
    }
    if (searchTable) {
        if (g_flagEB90A8 != 0 && selected)      // 0x00EB90A8
            goto tail;
        {
            const u32 table[0x12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0x1D,
                                    0xB, 0xC, 0xD, 0xE, 0x1E, 0x1F, 0x1C};
            for (u32 i = 0; i < 0x12; ++i)
                if (table[i] == next)
                    return;
        }
    }
tail:
    if (object->field48C == next)               // +0x48C
        return;
    object->field490 = next;                   // +0x490
}
// 0x0065CE50 - state selector sharing the shape of 0x00657D80: settle +0x490
// towards 0x14, honouring the 0x00EB90A8 override and the 18-value table.
// Original ABI: object in ECX, no stack arguments; /GS frame.
// @lift 0065CE50
// @this ecx
// @class StateObject657
// @branches 15
// @indirect 0
// @delegatedGlobals 0xA57ABC   (/GS cookie read in the prologue)
void SelectState0065CE50(StateObject657 *object)
{
    u32 state = object->field490;               // +0x490
    const u32 next = 0x14;
    bool selected;
    bool searchTable = true;
    switch (state) {
    case 0x0F: case 0x10: case 0x11: case 0x12: case 0x14: case 0x15:
        selected = (state == 0x13 || state == 0x14 || state == 0x15);
        break;
    case 0x13:
        selected = true;
        break;
    default:
        selected = false;
        searchTable = false;
        break;
    }
    if (searchTable) {
        if (g_flagEB90A8 != 0 && selected)      // 0x00EB90A8
            goto tail;
        {
            const u32 table[0x12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0x1D,
                                    0xB, 0xC, 0xD, 0xE, 0x1E, 0x1F, 0x1C};
            for (u32 i = 0; i < 0x12; ++i)
                if (table[i] == next)
                    return;
        }
    }
tail:
    if (object->field48C == next)               // +0x48C
        return;
    object->field490 = next;                   // +0x490
}
// 0x0065CF60 - state selector sharing the shape of 0x00657D80: settle +0x490
// towards 0x15, honouring the 0x00EB90A8 override and the 18-value table.
// Original ABI: object in ECX, no stack arguments; /GS frame.
// @lift 0065CF60
// @this ecx
// @class StateObject657
// @branches 15
// @indirect 0
// @delegatedGlobals 0xA57ABC   (/GS cookie read in the prologue)
void SelectState0065CF60(StateObject657 *object)
{
    u32 state = object->field490;               // +0x490
    const u32 next = 0x15;
    bool selected;
    bool searchTable = true;
    switch (state) {
    case 0x0F: case 0x10: case 0x11: case 0x12: case 0x14: case 0x15:
        selected = (state == 0x13 || state == 0x14 || state == 0x15);
        break;
    case 0x13:
        selected = true;
        break;
    default:
        selected = false;
        searchTable = false;
        break;
    }
    if (searchTable) {
        if (g_flagEB90A8 != 0 && selected)      // 0x00EB90A8
            goto tail;
        {
            const u32 table[0x12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0xA, 0x1D,
                                    0xB, 0xC, 0xD, 0xE, 0x1E, 0x1F, 0x1C};
            for (u32 i = 0; i < 0x12; ++i)
                if (table[i] == next)
                    return;
        }
    }
tail:
    if (object->field48C == next)               // +0x48C
        return;
    object->field490 = next;                   // +0x490
}
// 0x0042BAF0 - initialise a 0x70-byte buffer object: store 0x20 at +0x00,
// init the parameter block at +0x04, clear +0x5C..+0x6C, and when the D3D10
// device exists create the 0x500-byte and 0x80-byte buffers through device
// vtable +0x11C (descriptor sizes 0x500 and 0x80) and store them at
// +0x68/+0x6C.
// Original ABI: object in ESI, no stack arguments; returns the object.
// @lift 0042BAF0
// @this esi
// @class BufferObject70
// @branches 1
// @indirect 2   (device vtable +0x11C twice)
// @extra 0x00 0x60 0x64   (offset zero and the two members reached through register aliases)
// @delegatedGlobals 0xA57ABC   (/GS cookie read in the prologue)
BufferObject70 *CreateBufferObject(BufferObject70 *object)
{
    *reinterpret_cast<u32 *>(object) = 0x20;    // +0x00
    InitParamBlock58(reinterpret_cast<ParamBlock58 *>(
        reinterpret_cast<u8 *>(object) + 4));   // +0x04 (0x0042BA90)
    void *device = AsPointer(g_d3d10Device);    // 0x00EABAA8
    object->field5C = 0;                        // +0x5C
    object->field60 = 0;                        // +0x60
    object->field64 = 0;                        // +0x64
    object->field68 = 0;                        // +0x68
    object->field6C = 0;                        // +0x6C
    if (device != nullptr) {
        BufferDesc18 desc;
        desc.size = 0x500;                     // +0x00
        desc.field4 = 0;                       // +0x04
        desc.field8 = 1;                       // +0x08
        desc.fieldC = 0;                       // +0x0C
        desc.field10 = 0;                      // +0x10
        void **vtable = *reinterpret_cast<void ***>(device);
        reinterpret_cast<void (*)(void *, BufferDesc18 *, u32, BufferDesc18 *)>(
            vtable[0x11C / 4])(device, &desc, 0, &desc);
        desc.size = 0x80;                      // +0x00
        reinterpret_cast<void (*)(void *, BufferDesc18 *, u32, GuestPtr *)>(
            vtable[0x11C / 4])(device, &desc, 0, &object->field64); // +0x64
        object->field68 = AsGuestPtr(OperatorNew(0x20 * 0x28)); // +0x68 0x00830CA0
        object->field6C = AsGuestPtr(OperatorNew(0x20 * 4));    // +0x6C 0x00830CA0
    }
    return object;
}
// ---------------------------------------------------------------------------
// Local helpers
// ---------------------------------------------------------------------------
// One vtable slot of a guest interface object.
static void CallVtableSlot(GuestPtr object, u32 offset)
{
    void *self = AsPointer(object);
    void **vtable = *reinterpret_cast<void ***>(self);
    reinterpret_cast<void (*)(void *)>(vtable[offset / 4])(self);
}
// Call a vtable slot on the object stored in a pointer slot, passing the slot
// address as this (embedded sub-objects whose vtable lives on the pointee).
static void CallEmbeddedVtableSlot(GuestPtr *slot, u32 offset)
{
    void *self = slot;
    void **vtable = *reinterpret_cast<void ***>(slot);
    reinterpret_cast<void (*)(void *)>(vtable[offset / 4])(self);
}
// Data pointer of an MSVC std::string (SSO buffer or heap pointer).
static const char *StringData(const GuestString *string)
{
    if (string->capacity < 0x10)
        return string->buffer;
    return *reinterpret_cast<const char *const *>(string->buffer);
}
// Element of the dword array at +0x894 (indexed by the +0x8A4 count).
static GuestPtr Element894(ResourceOwner *owner, u32 index)
{
    return *reinterpret_cast<GuestPtr *>(
        reinterpret_cast<u8 *>(owner) + 0x894 + index * 4);
}
// x87 "unordered" test (a NaN compares unordered).
static bool IsNan(f32 value)
{
    return value != value;
}
// x87 compare outcome "unordered": exactly what the parity flag reports
// after fcom/fcomp (neither less, greater nor equal).
static bool CompareUnordered(f32 a, f32 b)
{
    return !(a < b) && !(a > b) && !(a == b);
}
// ---------------------------------------------------------------------------
// 0x0073EBF0 - classify two floats against four constants
// ---------------------------------------------------------------------------
// 0x00413270 fills out3[0] and out3[2] from the renderer node (custom ABI: out
// pointer EAX, node EDX).
// 0x0073EBF0 - when the actor's +0x253D enable byte and +0x2604 state dword are
// set and the scene root exists, read two floats from the renderer camera node
// and set the scene root classification at +0x34C: 2 when both values are
// above their constants and neither is NaN, 1 otherwise.
// Original ABI: actor on the stack only (ret 4); no this register.
// @lift 0073EBF0
// @branches 7
// @indirect 0
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void ClassifyActorFloats(SceneActor73 *actor)
{
    f32 out3[3];                            // out3[0]/out3[2] written by the callee

    if (actor->field253D == 0)               // +0x253D
        return;
    if (actor->field2604 == 0)              // +0x2604
        return;
    SceneRoot73 *sceneRoot =
        reinterpret_cast<SceneRoot73 *>(AsPointer(g_pSceneRoot)); // 0x00EAD0B0
    if (sceneRoot == nullptr)
        return;
    Renderer73 *renderer =
        reinterpret_cast<Renderer73 *>(AsPointer(g_renderer));     // 0x00EAF4B0
    CopyTwoFloatFields(out3, AsPointer(renderer->nodeEE8));        // +0xEE8, 0x00413270

    // x87: fcom against 0xA17E74 -> C0 set when out3[0] < constant or NaN
    // (jump to state 1); then fcomp against 0xA17E70 with only the parity flag
    // tested (NaN); the same pair for out3[2] against 0xA17E6C / 0xA17E68.
    if (out3[0] >= g_floatA17E74 &&
        !CompareUnordered(out3[0], g_floatA17E70) &&
        out3[2] >= g_floatA17E6C &&
        !CompareUnordered(out3[2], g_floatA17E68))
        sceneRoot->field34C = 2;            // +0x34C
    else
        sceneRoot->field34C = 1;            // +0x34C
}
// ---------------------------------------------------------------------------
// 0x004866F0 - release the registry entry arrays
// ---------------------------------------------------------------------------
// 0x004866F0 - walk the registry entries of the object: six blocks of four
// 0x14-byte records starting at +0x38 (block stride 0xF8, the loop walks each
// record's +0x04 object field), then four contiguous records at +0x608, then
// the +0x658 pair. For every non-null object whose virtual release (vtable
// +0x08) returns false, dispose the record through 0x008F0E60. Finally call
// the +0x604 setter and clear +0x6AC / the +0x6B4 word.
// Original ABI: object on the stack (ret 4); no this register.
// @lift 004866F0
// @branches 10
// @indirect 3
void ReleaseEntryArrays(RenderObject486 *object)
{
    // Six 0xF8-byte blocks of four 0x14-byte entries.
    for (u32 block = 0; block < 6; ++block) {
        for (u32 i = 0; i < 4; ++i) {
            RegistryEntry14 *entry = reinterpret_cast<RegistryEntry14 *>(
                object->blockArea + block * 0xF8 + i * 0x14); // +0x38 base
            if (entry->object == 0)                     // +0x04
                continue;
            void *self = AsPointer(entry->object);
            void **vtable = *reinterpret_cast<void ***>(self);
            if (!reinterpret_cast<bool (*)(void *)>(vtable[0x08 / 4])(self))
                DisposeRecord008F0E60(entry, 0);       // record base in ESI
        }
    }
    // Four contiguous entries at +0x608.
    for (u32 i = 0; i < 4; ++i) {
        RegistryEntry14 *entry = &object->extra608[i];  // +0x608
        if (entry->object == 0)                         // +0x04
            continue;
        void *self = AsPointer(entry->object);
        void **vtable = *reinterpret_cast<void ***>(self);
        if (!reinterpret_cast<bool (*)(void *)>(vtable[0x08 / 4])(self))
            DisposeRecord008F0E60(entry, 0);
    }
    // The +0x658 pair: object at +0x65C, record base at +0x658.
    if (object->object65C != 0) {                       // +0x65C
        void *self = AsPointer(object->object65C);
        void **vtable = *reinterpret_cast<void ***>(self);
        if (!reinterpret_cast<bool (*)(void *)>(vtable[0x08 / 4])(self))
            DisposeRecord008F0E60(&object->field658, 0); // +0x658 record base
    }
    SetField604(object);                               // 0x00486930, +0x604
    object->field6AC = 0;                               // +0x6AC
    object->field6B4 = 0;                               // +0x6B4
}
// ---------------------------------------------------------------------------
// 0x0042CB80 - release the 40 resource slots at +0x2C
// ---------------------------------------------------------------------------
// 0x0042CB80 - release the two head interfaces (+0x00 through vtable +0x08,
// +0x08 through +0x08 after clearing +0x04), then 40 slots of 0x30 bytes: a
// slot's +0x24 guard releases its +0x00 interface through vtable +0x2C, its
// +0x28 guard releases its +0x18 interface through +0x2C, then the +0x18 and
// +0x00 interfaces are released through vtable +0x08. The head block
// +0x0C..+0x28 is zeroed last.
// Original ABI: object on the stack (ret 4); no this register.
// @lift 0042CB80
// @branches 7
// @indirect 6
void ReleaseSlotArray(SlotArrayObject *object)
{
    if (object->field00 != 0)                           // +0x00
        CallVtableSlot(object->field00, 0x08);
    object->field00 = 0;                               // +0x00
    object->field04 = 0;                               // +0x04
    if (object->field08 != 0) {                         // +0x08
        CallVtableSlot(object->field08, 0x08);
        object->field08 = 0;                           // +0x08
    }
    for (u32 i = 0; i < 0x28; ++i) {
        ResourceSlot30 *slot = &object->slots[i];       // +0x2C + i*0x30
        if (slot->field24 != 0) {                       // +0x24
            GuestPtr owned = slot->field00;            // +0x00
            slot->field24 = 0;                         // +0x24 (cleared first)
            CallVtableSlot(owned, 0x2C);
        }
        if (slot->field28 != 0) {                       // +0x28
            GuestPtr owned = slot->field18;            // +0x18
            slot->field28 = 0;                         // +0x28 (cleared first)
            CallVtableSlot(owned, 0x2C);
        }
        if (slot->field18 != 0) {                       // +0x18
            CallVtableSlot(slot->field18, 0x08);
            slot->field18 = 0;                         // +0x18 (cleared after)
        }
        if (slot->field00 != 0) {                       // +0x00
            CallVtableSlot(slot->field00, 0x08);
            slot->field00 = 0;                         // +0x00 (cleared after)
        }
    }
    for (u32 i = 0; i < 8; ++i)
        object->fields0C[i] = 0;                        // +0x0C..+0x28
}
// ---------------------------------------------------------------------------
// 0x004107E0 - initialise the 0x3AC render object and its index buffer
// ---------------------------------------------------------------------------
// 0x004107E0 - initialise the 0xEAD0BC object: four identical 0x90-byte
// sub-blocks (enable byte 1, state 2, one shared float constant, 1.0, 0.0,
// 0.0), the +0x250..+0x25C tail, construct the +0x240 sub-object with argument
// 0x32, expand the 0x150-word table at 0x99BC88 to dwords and create a
// 0x540-byte index buffer from it through device vtable +0x11C.
// Original ABI: no arguments.
// @lift 004107E0
// @branches 1
// @indirect 1
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void InitRenderObject3AC()
{
    RenderObject3AC *object =
        reinterpret_cast<RenderObject3AC *>(AsPointer(g_renderObject3AC)); // 0x00EAD0BC
    void *device = AsPointer(g_d3d10Device);                        // 0x00EABAA8

    // Four identical sub-blocks (the original writes their fields
    // interleaved; no call observes the intermediate states).
    for (u32 i = 0; i < 4; ++i) {
        SubBlock90 *block = &object->blocks[i];
        block->field00 = 1;                     // +0x00
        block->field04 = 2;                     // +0x04
        block->field50 = g_floatA17770;         // +0x50 (documented 500.0)
        block->field58 = 1.0f;                  // +0x58
        block->field5C = 0.0f;                  // +0x5C
        block->field60 = 0.0f;                  // +0x60
    }
    object->field250 = 0;                      // +0x250
    object->field254 = 0;                      // +0x254
    object->field258 = 0;                      // +0x258
    object->field25C = 0;                      // +0x25C

    Vector1CReserve(&object->vector240, 0x32);  // 0x00411C30, this ECX

    // Expand the static word table (0x99BC88..0x99BF28) to dwords.
    u32 table[0x150];
    for (u32 i = 0; i < 0x150; ++i)
        table[i] = g_wordTable99BC88[i];        // 0x0099BC88

    // D3D10 index buffer: 0x540 bytes, default usage, index-buffer binding.
    SubresourceData10 init;                    // pitch/slicePitch not written
    init.sysMem = table;
    BufferDesc10 desc;
    desc.byteWidth = 0x540;                     // +0x00
    desc.usage = 0;                            // +0x04
    desc.bindFlags = 2;                        // +0x08 (index buffer)
    desc.cpuAccess = 0;                        // +0x0C
    desc.misc = 0;                             // +0x10

    void **vtable = *reinterpret_cast<void ***>(device);
    reinterpret_cast<CreateBufferFn>(vtable[0x11C / 4])(
        device, &desc, &init, &object->buffer398); // +0x398
}
// ---------------------------------------------------------------------------
// 0x00418CD0 - create the render-target texture and its two views
// ---------------------------------------------------------------------------
// 0x00418CD0 - lazily create the texture: dimensions +0x10770 * +0x10774 by
// +0x10774, format 0x2C, one mip, one sample, bind flags 0x48; then two shader
// resource views (formats 0x2E and 0x2D). Every creation result is checked
// signed (failure returns without setting the created byte). On success
// +0x1075C = width*height, +0x10760 = height, +0x10755 = 1.
// Original ABI: this in ECX, moved to ESI at entry; no stack arguments.
// @lift 00418CD0
// @this ecx
// @class RenderTargetOwner
// @branches 5
// @indirect 4
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
// @extra 0x10620 0x1072C 0x10734 0x10755 0x10758 0x1075C 0x10760 0x10770 0x10774   (all reached through the ESI alias of this)
void CreateTextureAndViews(RenderTargetOwner *object)
{
    if (object->field10758 != 0)             // +0x10758 already created
        return;
    u32 height = object->field10774;        // +0x10774
    u32 size = object->field10770 * height; // +0x10770 * +0x10774 (as in the lift)
    void *device = AsPointer(g_d3d10Device); // 0x00EABAA8
    if (device == nullptr)
        return;
    CallEmbeddedVtableSlot(&object->field10620, 0x04); // +0x10620

    Texture2DDesc desc;
    desc.width = size;                      // the product, as in the lift
    desc.height = height;
    desc.mipLevels = 1;
    desc.arraySize = 1;
    desc.format = 0x2C;
    desc.sampleCount = 1;
    desc.sampleQuality = 0;
    desc.usage = 0;
    desc.bindFlags = 0x48;
    desc.cpuAccessFlags = 0;
    desc.miscFlags = 0;

    void **vtable = *reinterpret_cast<void ***>(device);
    if (reinterpret_cast<CreateTexture2DFn>(vtable[0x124 / 4])(
            device, &desc, nullptr, &object->field10758) < 0) // +0x10758
        return;

    ShaderResourceViewDesc view1;
    view1.format = 0x2E;
    view1.viewDimension = 4;
    view1.mostDetailedMip = 0;
    view1.mipLevels = 1;
    vtable = *reinterpret_cast<void ***>(device);
    if (reinterpret_cast<CreateSrvFn>(vtable[0x12C / 4])(
            device, object->field10758, &view1, &object->field1072C) < 0) // +0x1072C
        return;

    ShaderResourceViewDesc view2;
    view2.format = 0x2D;
    view2.viewDimension = 3;
    view2.mostDetailedMip = 0;
    // view2.mipLevels is not written by the original.
    vtable = *reinterpret_cast<void ***>(device);
    if (reinterpret_cast<CreateSrvFn>(vtable[0x134 / 4])(
            device, object->field10758, &view2, &object->field10734) < 0) // +0x10734
        return;

    object->field1075C = size;               // +0x1075C
    object->field10760 = height;             // +0x10760
    object->field10755 = 1;                 // +0x10755
}
// ---------------------------------------------------------------------------
// 0x004199D0 - resolve a named resource through the global lookup table
// ---------------------------------------------------------------------------
// 0x004199D0 - when the D3D10 device exists, run the deferred renderer create
// pass on the +0x218 sub-object. Then build the 0x1C-byte resource name from
// 0x99CACC, open it, take the opened string's data pointer, look it up in the
// table owned by 0xEC29D4 and store either 0 or the looked-up value at
// +0x111B4. Both temporary strings are destroyed (heap storage counted down
// through 0xEAF02C and freed through 0x943480).
// Original ABI: this in ECX, no stack arguments.
// @lift 004199D0
// @this ecx
// @class EffectObject111B4
// @branches 5
// @indirect 2
// @extra 0x14 0x18 0x218 0x111B4   (all reached through the ESI alias of this)
// @delegatedGlobals 0xA57ABC       (/GS cookie, compiler prologue only)
void ResolveNamedResource(EffectObject111B4 *object)
{
    void *device = AsPointer(g_d3d10Device); // 0x00EABAA8
    if (device != nullptr)
        DeferredRendererCreate(&object->renderer218, object, // +0x218
                               &object->field14, &object->field18); // +0x14/+0x18

    GuestString name;                       // local at -0x2C
    GuestString path;                       // local at -0x48
    name.capacity = 0xF;
    name.size = 0;
    name.buffer[0] = 0;
    StdStringAssign(&name, g_string99CACC, 0x1C); // 0x0099CACC

    GuestString *opened = OpenResource00806010(&path); // 0x00806010
    const char *text = StringData(opened);

    u32 value = 0;
    if (text != nullptr) {
        u32 looked = 0;
        if (LookupItem0084AF40(
                *reinterpret_cast<void **>(AsPointer(g_lookupOwnerEC29D4)), // 0x00EC29D4
                &looked, text, 0) != 0)      // 0x0084AF40
            value = looked;
    }
    object->field111B4 = value;             // +0x111B4

    if (path.capacity >= 0x10) {
        --g_heapAllocCount;                // 0x00EAF02C
        g_free943480(*reinterpret_cast<void **>(path.buffer)); // 0x00943480
    }
    path.capacity = 0xF;
    path.size = 0;
    path.buffer[0] = 0;
    if (name.capacity >= 0x10) {
        --g_heapAllocCount;
        g_free943480(*reinterpret_cast<void **>(name.buffer));
    }
}
// ---------------------------------------------------------------------------
// 0x004212D0 - release the effect resources
// ---------------------------------------------------------------------------
// 0x004212D0 - release the head interfaces (+0x14, then +0x218 after clearing
// +0x18/+0x1C), walk the 0x80 parallel slots: release +0x21C[i], clear record
// i's two dwords at +0x41C/+0x420, release +0x1041C[i]; finally release
// +0x10628, +0x1062C and +0x10624 through their vtable +0x08, and free
// +0x10620 through the 0x943480 pointer (counted down at 0xEAF02C).
// Original ABI: this in EDI, no stack arguments.
// @lift 004212D0
// @this edi
// @class BigEffect212
// @branches 9
// @indirect 8
// @extra 0x21C 0x41C 0x1041C   (array bases reached through ESI/EBX aliases)
void ReleaseEffectResources212(BigEffect212 *object)
{
    if (object->field14 != 0) {              // +0x14
        CallVtableSlot(object->field14, 0x08);
        object->field14 = 0;                // +0x14
    }
    GuestPtr head218 = object->field218;    // +0x218
    object->field18 = 0;                    // +0x18
    object->field1C = 0;                    // +0x1C
    if (head218 != 0) {
        CallVtableSlot(head218, 0x08);
        object->field218 = 0;               // +0x218
    }
    for (u32 i = 0; i < 0x80; ++i) {
        if (object->array21C[i] != 0) {      // +0x21C
            CallVtableSlot(object->array21C[i], 0x08);
            object->array21C[i] = 0;
        }
        object->records[i].field000 = 0;     // +0x41C
        object->records[i].field004 = 0;     // +0x420
        if (object->array1041C[i] != 0) {    // +0x1041C
            CallVtableSlot(object->array1041C[i], 0x08);
            object->array1041C[i] = 0;
        }
    }
    if (object->field10628 != 0) {           // +0x10628
        CallVtableSlot(object->field10628, 0x08);
        object->field10628 = 0;
    }
    if (object->field1062C != 0) {           // +0x1062C
        CallVtableSlot(object->field1062C, 0x08);
        object->field1062C = 0;
    }
    if (object->field10624 != 0) {           // +0x10624
        CallVtableSlot(object->field10624, 0x08);
        object->field10624 = 0;
    }
    if (object->field10620 != 0) {           // +0x10620
        --g_heapAllocCount;                // 0x00EAF02C
        g_free943480(AsPointer(object->field10620)); // 0x00943480
        object->field10620 = 0;
    }
}
// ---------------------------------------------------------------------------
// 0x0073FA30 - upload the per-instance constant matrices
// ---------------------------------------------------------------------------
// 0x0073FA30 - run the +0x267C interface update (vtable +0x14 on the embedded
// sub-object), then for every entry of the 0xEAEE90 manager: fetch it through
// vtable +0x18, skip it when its binding's owner is flagged at +0x10, resolve
// the owner slot, copy the 16-dword matrix at element(owner, +0x8A4)+0xC4 into
// a local, bind it to the constant block (+0x0C) after pointing +0x08 at the
// scene root helper, call the block's +0x64 slot, and when the bitmap test of
// owner +0x04 + 0x20 succeeds run the geometry update on the constant block.
// Original ABI: object on the stack (ret 4); no this register.
// @lift 0073FA30
// @branches 8
// @indirect 4
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void UploadItemMatrices(EffectSlot267C *slot)
{
    CallEmbeddedVtableSlot(&slot->interface267C, 0x14); // +0x267C
    InstanceManager *manager =
        reinterpret_cast<InstanceManager *>(AsPointer(g_instanceManager)); // 0x00EAEE90
    if (manager == nullptr)
        return;
    if (manager->count78 <= 0)               // +0x78 signed compare
        return;

    u32 matrix[16];                         // reused across iterations
    for (s32 i = 0; i < manager->count78; ++i) {
        void **vtable = *reinterpret_cast<void ***>(manager);
        InstanceEntry *entry = reinterpret_cast<InstanceEntry *>(
            reinterpret_cast<void *(*)(void *, s32)>(vtable[0x18 / 4])(manager, i));
        InstanceBinding *binding =
            reinterpret_cast<InstanceBinding *>(AsPointer(entry->bindingD0)); // +0xD0
        ResourceOwner *owner =
            reinterpret_cast<ResourceOwner *>(AsPointer(binding->owner4));    // +0x04
        if ((owner->flags10 & 1) != 0)       // +0x10
            continue;

        vtable = *reinterpret_cast<void ***>(manager);
        entry = reinterpret_cast<InstanceEntry *>(
            reinterpret_cast<void *(*)(void *, s32)>(vtable[0x18 / 4])(manager, i));
        binding = reinterpret_cast<InstanceBinding *>(AsPointer(entry->bindingD0));
        owner = reinterpret_cast<ResourceOwner *>(AsPointer(binding->owner4));
        ResourceOwner *slotOwner = (owner != nullptr)
            ? reinterpret_cast<ResourceOwner *>(AsPointer(owner->field0C)) // +0x0C
            : nullptr;

        ConstantBlock1128 *constant =
            reinterpret_cast<ConstantBlock1128 *>(AsPointer(slotOwner->constant1128)); // +0x1128
        if (constant == nullptr)
            continue;
        SceneRoot73 *sceneRoot =
            reinterpret_cast<SceneRoot73 *>(AsPointer(g_pSceneRoot)); // 0x00EAD0B0
        if (sceneRoot == nullptr)
            continue;
        constant->field08 = sceneRoot->field4468 + 0x109F0; // +0x08, +0x4468

        GuestPtr element = Element894(slotOwner, slotOwner->count8A4); // +0x894/+0x8A4
        const u8 *source = reinterpret_cast<const u8 *>(AsPointer(element)) + 0xC4;
        for (u32 k = 0; k < 16; ++k)
            matrix[k] = *reinterpret_cast<const u32 *>(source + k * 4);

        constant->field0C = AsGuestPtr(matrix); // +0x0C
        void *target = AsPointer(constant->field6C); // +0x6C
        void **targetVtable = *reinterpret_cast<void ***>(target);
        reinterpret_cast<void (*)(void *, u32 *)>(targetVtable[0x64 / 4])(target, matrix);

        if (HandleBitmapTest(
                reinterpret_cast<void *>(static_cast<uintptr_t>(slotOwner->field04 + 0x20))) != 0)
            UpdateConstantGeometry(constant);
    }
}
// ---------------------------------------------------------------------------
// 0x0040F510 - effect parameter setup on the scene root
// ---------------------------------------------------------------------------
// 0x0040F510 - see the header. The x87 compare against the 0xA176A0 double
// chooses between the float argument and the cached +0x5EFC value; the value
// is then clamped into the +0x4468 host and the +0x447C host. The triple in
// EDI is copied only when the enabled path was taken and EDI is non-null.
// Original ABI: this in EAX; (byte, float, byte) on the stack (ret 0xC);
// triple pointer in EDI.
// @lift 0040F510
// @this eax
// @class SceneRoot73
// @branches 4
// @indirect 2
// @delegated 0x30 0x1061C   (vtable slots / state of the +0x447C object, not of this)
// @extra 0x4468 0x4478 0x447C 0x5E61 0x5E64 0x5E68 0x5E6C 0x5EFC   (all through the ESI alias of this)
void SetupEffectParameters(SceneRoot73 *root, u8 enabled, f32 value,
                           u8 clearFlag, const u32 *tripleRegEdi)
{
    void *host447C = AsPointer(root->field447C); // +0x447C
    void **vtable447C = *reinterpret_cast<void ***>(host447C);
    reinterpret_cast<void (*)(void *)>(vtable447C[0x30 / 4])(host447C);

    RenderTargetOwner *target =
        reinterpret_cast<RenderTargetOwner *>(host447C);
    target->field1061C = 0;                  // +0x1061C of the +0x447C object
    root->field5E61 = enabled;               // +0x5E61

    if (enabled == 0) {
        RenderTargetOwner *host4478 =
            reinterpret_cast<RenderTargetOwner *>(AsPointer(root->field4478)); // +0x4478
        CallEmbeddedVtableSlot(&host4478->field10620, 0x04);
        return;
    }

    CreateTextureAndViews(
        reinterpret_cast<RenderTargetOwner *>(AsPointer(root->field4478))); // 0x00418CD0
    RenderParamState *state4468 =
        reinterpret_cast<RenderParamState *>(AsPointer(root->field4468));  // +0x4468
    RenderParamState *state447C =
        reinterpret_cast<RenderParamState *>(AsPointer(root->field447C));  // +0x447C
    f32 clamped = value;
    if (!(value < static_cast<f32>(g_doubleA176A0))) { // x87 fcom: C0 clear
        ClampParam00419AE0(state4468, value);          // 0x00419AE0
    } else {
        ClampParam00419AE0(state4468, root->field5EFC); // +0x5EFC
        clamped = root->field5EFC;
    }
    ClampParam00416530(state447C, clamped);            // 0x00416530

    if (clearFlag != 0) {
        ClampParam00419B30(state4468, 0.0f);           // 0x00419B30
        ClampParam00416580(state447C, 0.0f);           // 0x00416580
    }

    if (tripleRegEdi != nullptr) {
        root->field5E64 = tripleRegEdi[0];             // +0x5E64
        root->field5E68 = tripleRegEdi[1];             // +0x5E68
        root->field5E6C = tripleRegEdi[2];             // +0x5E6C
    }
}
// ---------------------------------------------------------------------------
// 0x00419400 - apply the camera block and viewport for one element
// ---------------------------------------------------------------------------
// 0x00419400 - only when the +0x10758 texture exists. Binds one buffer/view
// through device vtable +0x60, copies the camera effect state for the
// element at +0x1076C + index*0x1A8, selects the camera block of the renderer
// (state +0xEEC: 2 keeps the selection; otherwise force 2 and pick +0x350,
// +0xD40 when the +0xEF0 extent is positive, or +0x9F0 when the +0xF00
// override is set and the state is 1), updates the camera manager and sets a
// one-entry viewport of the +0x10774 extent.
// Original ABI: this in ECX, index on the stack (ret 4).
// @lift 00419400
// @this ecx
// @class RenderTargetOwner
// @branches 6
// @indirect 2
// @extra 0x10734 0x10758 0x1076C 0x10774 0x10778   (all through the ESI alias of this)
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void ApplyCameraAndViewport(RenderTargetOwner *object, u32 index)
{
    if (object->field10758 == 0)             // +0x10758
        return;

    void *device = AsPointer(g_d3d10Device); // 0x00EABAA8
    RenderContext49C *context =
        reinterpret_cast<RenderContext49C *>(AsPointer(g_renderContext49C)); // 0x00EAF49C

    u32 desc[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    void **vtable = *reinterpret_cast<void ***>(device);
    reinterpret_cast<void (*)(void *, u32, u32 *, GuestPtr)>(
        vtable[0x60 / 4])(device, 8, desc, object->field10734); // +0x10734

    context->fieldB4 = 0;                    // +0xB4

    Renderer73 *renderer =
        reinterpret_cast<Renderer73 *>(AsPointer(g_renderer)); // 0x00EAF4B0
    u8 *rendererBase = reinterpret_cast<u8 *>(renderer);
    u32 elementOffset = index * 0x1A8 + object->field1076C; // +0x1076C
    CameraEffectStateCopy(rendererBase + 0x350, elementOffset); // 0x00405160

    u32 state = renderer->fieldEEC;          // +0xEEC
    if (state != 2) {
        bool previousIs2 = (renderer->fieldEFC == 2); // +0xEFC
        renderer->fieldEEC = 2;             // +0xEEC
        renderer->nodeEE8 = AsGuestPtr(rendererBase + 0x350); // +0xEE8
        // jp after fcomp: take the +0xD40 block unless 0.0 < extent.
        if (previousIs2 && !(0.0f < renderer->fieldEF0)) // +0xEF0
            renderer->nodeEE8 = AsGuestPtr(rendererBase + 0xD40);
        if (renderer->fieldF00 != 0 && renderer->fieldEEC == 1) // +0xF00
            renderer->nodeEE8 = AsGuestPtr(rendererBase + 0x9F0);
        clAppCameraManager__update(renderer); // 0x008324F0
    }

    object->field10778 = state;             // +0x10778
    u32 extent = object->field10774;        // +0x10774
    f32 viewport[6];
    viewport[0] = static_cast<f32>(extent * index); // first field, as in the lift
    viewport[1] = 0.0f;
    viewport[2] = static_cast<f32>(extent);
    viewport[3] = static_cast<f32>(extent);
    viewport[4] = 0.0f;
    viewport[5] = 1.0f;

    vtable = *reinterpret_cast<void ***>(device);
    reinterpret_cast<void (*)(void *, u32, const f32 *)>(
        vtable[0x78 / 4])(device, 1, viewport);
}
// ---------------------------------------------------------------------------
// 0x0042A760 - bind the render targets and issue the pass calls
// ---------------------------------------------------------------------------
// 0x0042A760 - early-out when +0x00, +0x04 or +0x1C is null. Fetch a value
// from the +0x1C interface (vtable +0x18), release the 0xEC29C4 chain with a
// stack flag of 1, clear the +0x80 target of the 0xEAF49C context with a zero
// colour when the device exists, bind it at +0xA4, then run the device slots
// +0x88 (with the +0x00/+0x14 objects), +0x30 (with a 0x14/0 descriptor), +0x34
// (with +0x04 and 0x2A), +0x48 (4) and +0x20 (+0x10 * 3), and the +0x1C
// interface slots +0x20 and +0x24.
// Original ABI: object in EDI, no stack arguments.
// @lift 0042A760
// @this edi
// @class PassSetupObject
// @branches 4
// @indirect 9
// @extra 0x00   (offset-zero member reached without an add)
void SetupRenderPass(PassSetupObject *object)
{
    if (object->field00 == 0)               // +0x00
        return;
    if (object->field04 == 0)               // +0x04
        return;
    if (object->field1C == 0)               // +0x1C
        return;

    u32 fetched = 0;
    void *iface1C = AsPointer(object->field1C); // +0x1C
    void **ifaceVtable = *reinterpret_cast<void ***>(iface1C);
    reinterpret_cast<void (*)(void *, u32, u32 *)>(
        ifaceVtable[0x18 / 4])(iface1C, 0, &fetched);

    u8 flag = 1;
    ReleaseTargetChain(AsPointer(g_targetChainEC29C4), &flag); // 0x008880F0, 0x00EC29C4

    void *device = AsPointer(g_d3d10Device); // 0x00EABAA8
    RenderContext49C *context =
        reinterpret_cast<RenderContext49C *>(AsPointer(g_renderContext49C)); // 0x00EAF49C
    GuestPtr target = context->field80;      // +0x80
    if (device != nullptr) {
        f32 colour[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        void **vtable = *reinterpret_cast<void ***>(device);
        reinterpret_cast<void (*)(void *, GuestPtr, const f32 *, u32)>(
            vtable[0x64 / 4])(device, target, colour, 0xFFFFFFFF);
        device = AsPointer(g_d3d10Device);
    }
    context->fieldA4 = target;              // +0xA4

    void **vtable = *reinterpret_cast<void ***>(device);
    reinterpret_cast<void (*)(void *, GuestPtr, u32, u32, GuestPtr, u32, u32)>(
        vtable[0x88 / 4])(device, object->field00, 0, 0,
                         object->field14, 0, 0); // +0x14

    u32 localC = 0x14;
    u32 local8 = 0;
    vtable = *reinterpret_cast<void ***>(device);
    reinterpret_cast<void (*)(void *, u32, u32, PassSetupObject *, u32 *, u32 *)>(
        vtable[0x30 / 4])(device, 0, 1, object, &localC, &local8);

    vtable = *reinterpret_cast<void ***>(device);
    reinterpret_cast<void (*)(void *, GuestPtr, u32, u32)>(
        vtable[0x34 / 4])(device, object->field04, 0x2A, 0); // +0x04

    vtable = *reinterpret_cast<void ***>(device);
    reinterpret_cast<void (*)(void *, u32)>(vtable[0x48 / 4])(device, 4);

    void *iface = AsPointer(object->field1C); // +0x1C
    ifaceVtable = *reinterpret_cast<void ***>(iface);
    reinterpret_cast<void (*)(void *, GuestPtr, u32)>(
        ifaceVtable[0x20 / 4])(iface, object->field18, 0); // +0x18

    vtable = *reinterpret_cast<void ***>(device);
    reinterpret_cast<void (*)(void *, u32, u32, u32)>(
        vtable[0x20 / 4])(device, object->field10 * 3, 0, 0); // +0x10

    iface = AsPointer(object->field1C);      // +0x1C
    ifaceVtable = *reinterpret_cast<void ***>(iface);
    reinterpret_cast<void (*)(void *, u32)>(ifaceVtable[0x24 / 4])(iface, 0);
}
// ---------------------------------------------------------------------------
// 0x0042CC30 - find and configure one resource slot
// ---------------------------------------------------------------------------
// 0x0042CC30 - scan the 0x28 slots for the first with +0x04 == 0 and +0x18
// != 0 (return -1 when none). Store the four float constants at
// 0xA9F374..0xA9F380 in slot +0x08..+0x14 and the three floats of the second
// argument in +0x08..+0x10 of the configuration copy; when the slot buffer at
// +0x2C is missing allocate count*0x20 bytes (0xFFFFFFFF on multiplication
// overflow) and replace it; copy eight configuration dwords into the buffer
// and mark the slot +0x04 = 0x1E. Returns the slot index.
// Original ABI: object and source on the stack (ret 8); no this register.
// @lift 0042CC30
// @branches 6
// @indirect 1
u32 FindAndConfigureSlot(SlotArrayObject *object, const f32 *source)
{
    void *device = AsPointer(g_d3d10Device); // 0x00EABAA8
    if (device == nullptr)
        return 0xFFFFFFFFu;

    u32 index = 0;
    for (; index < 0x28; ++index) {
        ResourceSlot30 *slot = &object->slots[index]; // +0x2C + index*0x30
        if (slot->field04 == 0 && slot->field18 != 0) // +0x04, +0x18
            break;
    }
    if (index == 0x28)
        return 0xFFFFFFFFu;

    ResourceSlot30 *slot = &object->slots[index];
    u32 config[8];
    config[0] = *reinterpret_cast<const u32 *>(&g_floatA9F374); // 0x00A9F374
    config[1] = *reinterpret_cast<const u32 *>(&g_floatA9F378); // 0x00A9F378
    config[2] = *reinterpret_cast<const u32 *>(&g_floatA9F37C); // 0x00A9F37C
    config[3] = *reinterpret_cast<const u32 *>(&g_floatA9F380); // 0x00A9F380
    config[4] = *reinterpret_cast<const u32 *>(&source[0]);
    config[5] = *reinterpret_cast<const u32 *>(&source[1]);
    config[6] = *reinterpret_cast<const u32 *>(&source[2]);
    // config[7] is not written by the original.
    slot->field08 = config[0];             // +0x08
    slot->field0C = config[1];             // +0x0C
    slot->field10 = config[2];             // +0x10
    slot->field14 = config[3];             // +0x14

    if (slot->field2C == 0) {               // +0x2C
        uint64_t wide = static_cast<uint64_t>(object->field7AC) * 0x20; // +0x7AC
        u32 size = (wide >> 32) != 0 ? 0xFFFFFFFFu
                                    : static_cast<u32>(wide);
        void *buffer = OperatorNew(size);   // 0x00830CA0
        void *old = AsPointer(slot->field2C);
        if (buffer != old) {
            --g_heapAllocCount;            // 0x00EAF02C
            g_free943480(old);             // 0x00943480
            slot->field2C = AsGuestPtr(buffer);
        }
    }
    u32 *destination = reinterpret_cast<u32 *>(AsPointer(slot->field2C));
    for (u32 k = 0; k < 8; ++k)
        destination[k] = config[k];
    slot->field20 = 0;                     // +0x20
    slot->field1C = 0;                     // +0x1C
    slot->field04 = 0x1E;                  // +0x04
    return index;
}
// ---------------------------------------------------------------------------
// 0x008B12A0 - load one packaged resource entry
// ---------------------------------------------------------------------------
// 0x008B12A0 - build the path from the 0xA17258 wide base string plus the
// name argument, open the file, read 0x4C bytes into a zeroed header, call the
// entry decoder with the header fields and the handle (EDX), then close the
// handle. Returns 1 only when the decode call returned non-zero.
// Original ABI: cdecl, nine stack arguments ([ebp+8]..[ebp+0x28]).
// @lift 008B12A0
// @branches 5
// @indirect 3
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
u32 LoadResourceEntry(u32 arg08, u32 arg0C, u32 arg10, u32 arg14, u32 arg18,
                      u32 arg1C, u32 arg20, u32 arg24, const u16 *name28)
{
    u16 path[0xFC];                        // bounded only by the SEH frame
    u8 header[0x4C];
    u32 outValue;

    // Copy the base wide string including its terminator.
    u32 i = 0;
    do {
        path[i] = g_wordsA17258[i];         // 0x00A17258
    } while (path[i++] != 0);

    // Append the name at the terminator (the lift copies the remaining
    // (len+1) wide chars as dwords plus tail bytes; the word loop writes the
    // same bytes).
    u16 *dst = path;
    while (*dst != 0)
        ++dst;
    const u16 *src = name28;
    do {
        *dst++ = *src;
    } while (*src++ != 0);

    s32 handle = g_openFile943084(path, 0x40000000, 2, nullptr, 3, 0); // 0x00943084
    if (handle == -1)                      // cmp esi, -1
        return 0;

    Memset(header, 0, 0x4C);                // 0x008C6F7E
    u32 decoded = g_parse943080(handle, 0x220408, header, 0x4C,
                               header, 0x4C, &outValue, 0); // 0x00943080
    if (decoded != 0)
        DecodePakEntry(handle, arg24, arg08, arg0C, arg10, arg14, arg18,
                       arg1C, arg20, header[0x42]); // 0x008B0EE0
    g_close9431A4(handle);                 // 0x009431A4
    return decoded != 0 ? 1 : 0;           // setne al
}
}
