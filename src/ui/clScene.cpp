// ---------------------------------------------------------------------------
// clScene.cpp - reconstructed runtime sources, group "clScene" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clScene.h"
#include "mkdx/ui/clSequenceManager.h"
namespace mkdx {
// 0x007FB820: elapsed frames of a scene (scene passed in ESI).
int GetSceneElapsedFrames(clScene *scene);
// 0x00717AD0 / 0x007180D0: network peer query / release for one slot.
bool QueryNetworkPeer(int slot);
bool ReleaseNetworkPeer(void *network, int slot);
// Calls slot 5 of the object stored at *slot with two arguments.
static void CallHandleSlot5(void *slot, uint32_t a, int b)
{
    void *object = *reinterpret_cast<void **>(slot);
    void **vtable = *reinterpret_cast<void ***>(object);
    using Fn = void (*)(void *, uint32_t, int);
    reinterpret_cast<Fn>(vtable[5])(slot, a, b);
}
// @lift 007B6520
// @branches 19
// @indirect 0
int GetSequenceDuration()
{
    // Per-selector scene duration in seconds; the selector table lives on
    // clSequenceManager +0x3C (mkdx_cl_sequence_manager::selector).
    if (!g_pSequenceManager)
        return 0xA;
    int32_t selector = static_cast<int32_t>(static_cast<clSequenceManager *>(g_pSequenceManager)->selector);
    uint8_t modeFlag = *reinterpret_cast<uint8_t *>(0x00EAD0D0);
    switch (selector) {
    case 0x0F:
        return modeFlag != 0 ? 0x1E : 0xF;
    case 0x13: case 0x16: case 0x18: case 0x25: case 0x2E: case 0x2F:
        return 0xA;
    case 0x14: case 0x15: case 0x1B:
        return 0xF;
    case 0x17: case 0x19: case 0x3C:
        return 0x14;
    case 0x30: case 0x1E:
        return 0x1E;
    case 0x38:
        return 3;
    case 0x10:
        return modeFlag != 0 ? 0x14 : 0xA;
    default:
        return 0xA;
    }
}
// @lift 007B65C0
// @this esi
// @class clScene
// @branches 5
// @indirect 0
int GetSceneTransitionSeconds()
{
    clScene *scene = static_cast<clSceneManager *>(g_sceneManager)->activeScene;
    if (!scene)
        return 0xA;
    if (g_pSequenceManager) {
        int32_t selector = static_cast<int32_t>(static_cast<clSequenceManager *>(g_pSequenceManager)->selector);
        if (selector == 0x39 || selector == 6 || selector == 5 || selector == 4)
            return 5;
    }
    int32_t state = scene->state_10A0;
    if (state == -1 || state >= 0x26)
        return 0xA;
    // 0x0098F030 is a per-state duration table.
    return *reinterpret_cast<int32_t *>(0x0098F030 + state * 4);
}
// @lift 007BDAA0
// @this ecx
// @class clSceneManager
// @branches 1
// @indirect 0
void clSceneManager::AdvancePhase()
{
    if (field_10 == 6)
        field_10 = -1;
    else
        ++field_10;
}
// @lift 007E94F0
// @this ebx
// @class clSceneEvent
// @branches 14
// @indirect 0
// @extra 0x48
bool CheckNetworkSlot(clSceneEvent *event)
{
    // `event` is [ebp+8]; the object in EBX is its owner.
    if (event->flag_42 == 0)
        return true;
    if (!g_sceneManager)
        return false;
    for (int i = 0; i < 4; ++i) {
        clSceneEvent::Slot &slot = event->slots[i];
        bool check = (g_netOwnSlot == i);
        if (!check) {
            uint8_t netFlagD4 = *reinterpret_cast<uint8_t *>(0x00EAEED4);
            uint8_t netFlagD6 = *reinterpret_cast<uint8_t *>(0x00EAEED6);
            if (netFlagD4 && g_pNetwork) {
                if (QueryNetworkPeer(i)) {
                    if (netFlagD6 &&
                        *reinterpret_cast<uint8_t *>(0x00EAEEE0 + i)) {
                        check = true;
                    } else {
                        check = ReleaseNetworkPeer(g_pNetwork, i);
                    }
                }
            }
        }
        if (check) {
            int32_t selector =
                g_pSequenceManager
                    ? static_cast<int32_t>(static_cast<clSequenceManager *>(g_pSequenceManager)->selector)
                    : -1;
            if (slot.field_8 != selector || slot.field_0 == 0)
                return false;
        }
    }
    return event->result_40 != 0;
}
// @lift 007FC470
// @this esi
// @class clScene
// @branches 3
// @indirect 1
void clScene::ApplyTransitionFlag()
{
    if (GetSceneTransitionSeconds() == -1)
        return;
    if (field_482) {
        CallHandleSlot5(&handle_450, 0x7EAE8651, 2);
        field_480 = 0;
        field_481 = 0;
        field_482 = 0;
    }
    if (flag_EBD) {
        field_480 = 0;
        field_481 = 0;
        return;
    }
    flag_EBC = 0;
}
// @lift 00759E40
// @this esi
// @class clScene
// @branches 7
// @indirect 3
void UpdateSceneSelector(clSceneTask *task)
{
    clSceneManager *manager = static_cast<clSceneManager *>(g_sceneManager);
    clScene *scene = manager->activeScene;
    if (GetSceneTransitionSeconds() != -1) {
        int32_t state = scene->state_10A0;
        bool ready;
        if (state == 2 || state == 3 || state == 4)
            ready = scene->field_1088 == 3;
        else
            ready = GetSceneElapsedFrames(scene) <= 0;
        if (!ready)
            return;
    }
    int32_t state = scene->state_10A0;
    if (state != -1) {
        // Per-state handler table at 0x00A621D8.
        using StateHandler = void (*)(clScene *);
        StateHandler handler = reinterpret_cast<StateHandler>(
            *reinterpret_cast<void **>(0x00A621D8 + state * 4));
        handler(scene);
        scene->field_1098 = 3;
        scene->field_1088 = 3;
    }
    scene->state_10A0 = 0xA;
    scene->flag_EC0 = 1;
    // Global scene callback table at 0x00A62168.
    reinterpret_cast<void (*)(clScene *)>(
        *reinterpret_cast<void **>(0x00A62168))(scene);
    scene->field_1098 = 1;
    scene->field_1088 = 0;
    scene->field_1090 = 0;
    if (scene->field_482) {
        CallHandleSlot5(&scene->handle_450, 0x7EAE8651, 2);
        scene->field_480 = 0;
        scene->field_482 = 0;
    }
    manager->field_D4 = 1;
    manager->field_D8 = 0;
    manager->field_D9 = 1;
    manager->field_DC = 0;
    manager->field_E0 = 0;
    task->field_3C = 0xA;
    scene->ApplyTransitionFlag();
    task->field_2C = 0;
}
// @lift 0075C080
// @this esi
// @class clScene
// @branches 9
// @indirect 3
// @extra 0x47C 0x483
void UpdateSceneWithFade(clSceneTask *task)
{
    clSceneManager *manager = static_cast<clSceneManager *>(g_sceneManager);
    clScene *scene = manager->activeScene;
    if (*reinterpret_cast<uint8_t *>(0x00EAD0D0) == 1) {
        // x87: fldz * qword[0xA17738], store to +0x47C, then a compare that
        // stores 0 back unless the product is zero.
        float value = 0.0f * *reinterpret_cast<double *>(0x00A17738);
        scene->field_47C = value;
        if (value != 0.0f)
            scene->field_47C = 0.0f;
        scene->field_483 = 0;
    }
    if (GetSceneTransitionSeconds() != -1) {
        int32_t state = scene->state_10A0;
        bool ready;
        if (state == 2 || state == 3 || state == 4)
            ready = scene->field_1088 == 3;
        else
            ready = GetSceneElapsedFrames(scene) <= 0;
        if (!ready)
            return;
    }
    int32_t state = scene->state_10A0;
    if (state != -1) {
        using StateHandler = void (*)(clScene *);
        StateHandler handler = reinterpret_cast<StateHandler>(
            *reinterpret_cast<void **>(0x00A621D8 + state * 4));
        handler(scene);
        scene->field_1098 = 3;
        scene->field_1088 = 3;
    }
    scene->state_10A0 = 0xA;
    scene->flag_EC0 = 1;
    reinterpret_cast<void (*)(clScene *)>(
        *reinterpret_cast<void **>(0x00A62168))(scene);
    scene->field_1098 = 1;
    scene->field_1088 = 0;
    scene->field_1090 = 0;
    if (scene->field_482) {
        CallHandleSlot5(&scene->handle_450, 0x7EAE8651, 2);
        scene->field_480 = 0;
        scene->field_482 = 0;
    }
    manager->field_D4 = 1;
    manager->field_D8 = 0;
    manager->field_D9 = 1;
    manager->field_DC = 0;
    manager->field_E0 = 0;
    task->field_C4 = 0xC;
    scene->ApplyTransitionFlag();
    task->field_34 = 0;
}
    namespace ui {
// 0x007FB820 - clScene__elapsed_frames
// @lift 007FB820
// @this ecx
// @branches 3
// @indirect 0
// @calls 008F1A20, 007B65C0
uint32_t clScene__elapsed_frames(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t r11;
    uint32_t r12;
    uint32_t v_m8;
    double _fp0;
    (void)a2;
    (void)a0;
    if (field<uint8_t>(in_esi, 0xebd) != 0) {
        _fp0 = field<uint32_t>(in_esi, 0x47c);
        sub_008F1A20(self);
        if ((int32_t)field<uint32_t>(in_esi, 0x474) >= 0) goto L_007FB850;
        L_007FB850:;
        return ecx_unk;
    }
    r11 = sub_007B65C0(self);
    v_m8 = r11;
    _fp0 = _fp0 - field<uint32_t>(in_esi, 0xeb8);
    r12 = sub_008F1A20();
    if ((int32_t)r12 >= 0) goto L_007FB878;
    L_007FB878:;
    return 0;
}
// 0x007FB880 - clScene__flag_pair_clear_007FB880
// @lift 007FB880
// @this ecx
// @branches 1
// @indirect 0
uint32_t clScene__flag_pair_clear_007FB880(uint32_t in_eax, uint32_t self)
{
    if (field<uint8_t>(in_eax, 0xebd) != (uint8_t)(self & 0xFFFFFF00)) {
        field<uint8_t>(in_eax, 0x480) = (uint8_t)(self & 0xFFFFFF00);
        field<uint8_t>(in_eax, 0x481) = (uint8_t)(self & 0xFFFFFF00);
        return in_eax;
    }
    field<uint8_t>(in_eax, 0xebc) = (uint8_t)(self & 0xFFFFFF00);
    return in_eax;
}
    }
}
