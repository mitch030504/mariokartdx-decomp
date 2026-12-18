// ---------------------------------------------------------------------------
// render5.cpp - render group (continuation pass cont-backend5-res): the
// scene-actor frame update and the application draw-state sync.
// ---------------------------------------------------------------------------
#include "mkdx/render/render5.h"
namespace render {
// Call vtable slot 4 (+0x10) of an embedded interface with one float.
static void InterfaceCall10(EmbeddedInterface *iface, f32 value)
{
    void **vtable = *reinterpret_cast<void ***>(iface);
    typedef void (*Fn)(EmbeddedInterface *, f32);
    reinterpret_cast<Fn>(vtable[0x10 / 4])(iface, value);
}
// ---------------------------------------------------------------------------
// 0x0073E9F0 - scene actor frame update
// ---------------------------------------------------------------------------
// 0x0073E9F0 - early-outs on +0x265D (always) and +0x265C (delegating the
// whole update to 0x73D010), then runs the parameter chain (0x73F520,
// 0x73FD80 with the delta, 0x73F280 with the delta), feeds the five item
// pointers at +0x256C through 0x76DDB0 (index byte from the +0x25B0 table,
// or 1 when the table is absent), updates the +0x2618 display
// (0x746310/0x7461C0/0x745FA0), drives both embedded interfaces
// (+0x267C/+0xC77BC) through vtable +0x10 with the delta, runs
// 0x73EBF0/0x73F0C0/0x73EED0/0x73ECD0, and finally when +0x253F is set and
// 0x71D870 returns >= 2 sets the scene root's +0x44A7 and (unless 0x749280
// returns 3) +0x44A8 after a float-bound gate on the three-float vector.
// Original ABI: object in EAX (moved to ESI), delta at [esp+4] (ret 4).
// Note: the gate's jp tests are the classic x87 "test ah,0x41" idiom:
// jp means "greater or unordered", so the C++ conditions below are the
// negated ordered comparisons.
// @lift 0073E9F0
// @branches 20
// @indirect 2
void SceneActorUpdate(SceneActor *actor, f32 delta)
{
    if (actor->field265D != 0)                       // +0x265D
        return;
    if (actor->field265C == 0) {                     // +0x265C
        SceneActorCall73D010(actor);                // 0x0073D010
        return;
    }
    SceneActorSetup73F520();                        // 0x0073F520 (this ECX)
    EffectParamSetup73FD80(actor, delta);            // 0x0073FD80
    EffectParam73F280(delta);                        // 0x0073F280

    if (actor->field265E == 0) {                     // +0x265E
        for (u32 i = 0; i < 5; ++i) {
            void *item = AsPointer(actor->slots256C[i]); // +0x256C
            if (item == nullptr)
                continue;
            u32 index;
            if (actor->field25AC == 0) {             // +0x25AC
                index = 1;
            } else {
                u32 key = *reinterpret_cast<u32 *>(
                    static_cast<u8 *>(item) + 0x40);
                index = key < actor->count25B0        // +0x25B0
                            ? actor->entries25B4[key] // +0x25B4
                            : 0;
            }
            ItemSlotCall76DDB0(index);              // 0x0076DDB0
        }
        u8 *table = actor->field25AC != 0
                        ? reinterpret_cast<u8 *>(&actor->count25B0)
                        : nullptr;
        DisplayCall746310(actor->display2618, table); // 0x00746310, +0x2618
    }
    GuestPtr display = actor->display2618;           // +0x2618
    if (*(reinterpret_cast<const u8 *>(AsPointer(display)) + 8) == 0)
        DisplayCall7461C0(display);                  // 0x007461C0
    DisplaySet745FA0(display, delta);                 // 0x00745FA0
    InterfaceCall10(&actor->iface267C, delta);       // +0x267C vtable +0x10
    InterfaceCall10(&actor->ifaceC77BC, delta);      // +0xC77BC vtable +0x10
    SceneActorCall73EBF0(actor);                     // 0x0073EBF0
    SceneActorCall73F0C0(actor);                     // 0x0073F0C0
    SceneActorCall73EED0();                         // 0x0073EED0 (this EDI)
    SceneActorCall73ECD0();                         // 0x0073ECD0

    if (actor->field253F == 0)                       // +0x253F
        return;
    if (QueryState71D870() < 2)                      // 0x0071D870
        return;
    SceneRoot739 *root = reinterpret_cast<SceneRoot739 *>(
        AsPointer(g_pSceneRoot));                    // 0x00EAD0B0
    if (root == nullptr)
        return;
    Vec4 vector = {0.0f, 0.0f, 0.0f, 0.0f};          // [ebp-0x14..-0x08]
    root->field44A7 = 1;                             // +0x44A7
    if (g_objectEAEE88 != 0) {                       // 0x00EAEE88
        Vec4 *result = GetVector430150(AsPointer(g_objectEAEE88), &vector);
        vector.x = result->x;
        vector.y = result->y;
        vector.z = result->z;
    }
    // Float-bound gate, keeping the x87 operand order:
    //   fcomp [A18758] vs x  -> jp = A18758 > x or unordered
    //   fcomp x vs [A17A68]  -> jp = x > A17A68 or unordered
    //   fcom  z vs [A18754]  -> C0 = z < A18754
    //   fcomp z vs [A18750]  -> jnp = z <= A18750 (ordered)
    bool setFlag = true;
    if (g_objectEAEE88 != 0 && !(g_floatA18758 <= vector.x))
        setFlag = true;
    else if (!(vector.x <= g_doubleA17A68))
        setFlag = true;
    else if (vector.z < g_floatA18754)
        setFlag = true;
    else if (vector.z <= g_floatA18750)
        return;                                     // in range: no flag
    if (setFlag) {
        if (QueryState749280(AsPointer(g_raceStateEAEE80)) != 3) // 0x00749280
            root->field44A8 = 1;                     // +0x44A8
    }
}
// ---------------------------------------------------------------------------
// 0x00841720 - application draw-state sync
// ---------------------------------------------------------------------------
// 0x00841720 - sync the draw target of the application singleton: clear the
// +0x313 flag, re-fetch the singleton, read the draw target (+0x08) and the
// +0x17C interface state into a local block, and either update the recorded
// extent (+0x10/+0x14) from the local rectangles or drive the target through
// its vtable +0x28/+0x38 slots. The three comparison pairs are the local
// block's +0x00/+0x04/+0x10 against the target's +0x10/+0x14/+0x20; the
// local +0x30 dword is compared against the target's +0x40. Every failure
// of a virtual call returns its signed HRESULT.
// No this register, no stack arguments (ret 0).
// Note: the 0xA5C33F guard pairs every singleton access with the 0x943170/
// 0x94316C import calls; the roles of the guarded section (0xEABAAC) are not
// established beyond that.
// @lift 00841720
// @branches 23
// @indirect 16
// @delegatedGlobals 0xA57ABC   (/GS cookie, compiler prologue only)
void SyncDrawTarget()
{
    void (*import170)(void *) = reinterpret_cast<void (*)(void *)>(g_import943170);
    void (*import16C)(void *) = reinterpret_cast<void (*)(void *)>(g_import94316C);
    void *section = &g_sectionEABAAC;                // 0x00EABAAC

    AppSingleton *app = reinterpret_cast<AppSingleton *>(
        AsPointer(GetProcessSingleton()));          // 0x0083AFA0
    if (g_sectionGuard != 0)                         // 0x00A5C33F
        import170(section);
    app->field313 = 0;                              // +0x313
    if (g_sectionGuard != 0)
        import16C(section);
    Call844100(1, 1);                                // 0x00844100

    AppSingleton *app2 = reinterpret_cast<AppSingleton *>(
        AsPointer(GetProcessSingleton()));
    if (g_sectionGuard != 0)
        import170(section);
    AppDrawTarget *target = reinterpret_cast<AppDrawTarget *>(
        AsPointer(app2->object08));                 // +0x08
    if (g_sectionGuard != 0)
        import16C(section);

    AppSingleton *app3 = reinterpret_cast<AppSingleton *>(
        AsPointer(GetProcessSingleton()));
    if (g_sectionGuard != 0)
        import170(section);
    EmbeddedInterface *iface = reinterpret_cast<EmbeddedInterface *>(
        AsPointer(app3->object17C));                // +0x17C
    if (g_sectionGuard != 0)
        import16C(section);

    ViewportState state;                            // [ebp-0x50]
    void **vtable = *reinterpret_cast<void ***>(iface);
    typedef void (*GetStateFn)(EmbeddedInterface *, ViewportState *);
    reinterpret_cast<GetStateFn>(vtable[0x30 / 4])(iface, &state);

    if (target->state40 != 0 && state.field30 != 0) {
        s32 rect[4];                                // [ebp-0x14]
        Call83B1A0(rect);                           // 0x0083B1A0
        g_import943654(rect);                       // 0x00943654
        target->width10 = static_cast<u32>(
            state.rectRight44 - state.rectLeft3C);   // +0x10
        target->height14 = static_cast<u32>(
            state.rectBottom48 - state.rectTop40);   // +0x14
    }

    u32 current = target->state40;                   // +0x40
    if (state.field30 != current) {
        if (current != 0) {
            typedef s32 (*Fn28)(EmbeddedInterface *, u32, u32);
            if (reinterpret_cast<Fn28>(vtable[0x28 / 4])(iface, 0, 0) < 0)
                return;
        } else {
            AppSingleton *app4 = reinterpret_cast<AppSingleton *>(
                AsPointer(GetProcessSingleton()));
            if (g_sectionGuard != 0)
                import170(section);
            app4->field1A5 = 1;                     // +0x1A5
            if (g_sectionGuard != 0)
                import16C(section);
            typedef s32 (*Fn28)(EmbeddedInterface *, u32, u32);
            if (reinterpret_cast<Fn28>(vtable[0x28 / 4])(iface, 1, 0) < 0)
                return;
            Call8390C0(AsPointer(GetProcessSingleton(0))); // 0x008390C0
            typedef s32 (*Fn38)(EmbeddedInterface *, void *);
            if (reinterpret_cast<Fn38>(vtable[0x38 / 4])(
                    iface, &target->width10) < 0)
                return;
            Call844880(1);                          // 0x00844880
        }
    } else if (target->width10 != state.field00) {   // +0x10 vs +0x00
        typedef s32 (*Fn38)(EmbeddedInterface *, void *);
        if (reinterpret_cast<Fn38>(vtable[0x38 / 4])(
                iface, &target->width10) < 0)
            return;
    } else if (target->height14 != state.field04) {  // +0x14 vs +0x04
        typedef s32 (*Fn38)(EmbeddedInterface *, void *);
        if (reinterpret_cast<Fn38>(vtable[0x38 / 4])(
                iface, &target->width10) < 0)
            return;
    } else if (target->field20 == state.field10) {   // +0x20 vs +0x10
        AppSingleton *app5 = reinterpret_cast<AppSingleton *>(
            AsPointer(GetProcessSingleton()));
        if (g_sectionGuard != 0)
            import170(section);
        app5->field313 = 1;                          // +0x313
        if (g_sectionGuard != 0)
            import16C(section);
    } else {
        Call844880(current == 0 ? 1 : 0);            // 0x00844880
    }
    Call844100(0, 0);                                // 0x00844100
}
}
