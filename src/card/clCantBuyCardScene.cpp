// ---------------------------------------------------------------------------
// clCantBuyCardScene.cpp - see clCantBuyCardScene.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clCantBuyCardScene.h"
bool QueryMenuSceneFlag(void *self, void *sceneField); // 0x007FB6C0
// Sends one keyed parameter to the interface object embedded at +0x450 of a
// scene: the object's vtable slot 5 takes (hash, value).
static void SetSceneHashParam(clScene *scene, uint32_t hash, int value)
{
    void **vtable = *reinterpret_cast<void ***>(&scene->submenu);
    ((void (*)(uint32_t *, uint32_t, int)) vtable[5])(
        &scene->submenu, hash, value);
}
// 0x007D6850 - MSVC scalar deleting destructor (vtable slot 0 body plus the
// conditional free): release the message string, run the menu-scene dtor.
// @lift 007D6850
// @this esi   (esi = ecx at entry)
// @class clCantBuyCardScene
// @branches 2
// @indirect 2
// @extra 0x00 (the vtable store is `[esi] = ...`)
void *clCantBuyCardScene::Release(bool deleteThis)
{
    vtable = 0x00A05704;

    if (message_capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(message_buffer);
    }
    message_capacity = 0xF;
    message_size = 0;
    message_buffer[0] = 0;

    this->clMenuSceneBase::~clMenuSceneBase();   // 0x007E8F40
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x007D6810 - vtable slot 6: lazily assign the default name and return the
// string data (heap block when the capacity left SSO, buffer otherwise).
// @lift 007D6810
// @this edi   (edi = ecx at entry)
// @class clCantBuyCardScene
// @branches 2
// @indirect 0
// @extra 0xA4 (the buffer address is taken with lea, not read as a field)
const char *clCantBuyCardScene::GetString()
{
    if (message_size == 0)
        AssignString(message_buffer,
                     "F:\\workspace\\rom\\branches\\jpn\\update8\\Source\\Menu/Scene/clCantBuyCardScene.h"); // 0x00A056B0, string in ESI
    if (message_capacity >= 0x10)
        return *reinterpret_cast<const char **>(message_buffer);
    return reinterpret_cast<const char *>(message_buffer);
}
// 0x007D68C0 - vtable slot 8: arm the scene state machine and the transition
// bytes, then initialise the race-camera flags when the cabinet flag is set.
// @lift 007D68C0
// @this none
// @class clCantBuyCardScene
// @branches 4
// @indirect 1
void clCantBuyCardScene::EnterScene()
{
    if (g_sceneManager != 0) {
        clScene *scene = g_sceneManager->menu;
        if (scene != 0) {
            scene->mode_10A0 = 0x25;
            scene->enable_EC0 = 1;
            g_sceneCallbackLeave(scene);    // 0x00A621D4
            scene->state_1098 = 1;
            scene->state_1088 = 0;
            scene->value_1090 = 0;
            ChallengeClearAnimationUpdate(scene, 1); // 0x007FB330
            scene->flag_EC2 = 1;
            scene->flag_EBD = 1;
            if (scene->flag_481 != 0) {
                scene->flag_481 = 0;
            } else {
                scene->flag_480 = 1;
                scene->timer_47C = 0.0f;
            }
        }
    }
    if (g_bootFlags[0x18] != 0)
        RaceSettingFlagInit(1.0f, 0.0f); // 0x00606B20
}
// 0x007D6960 - vtable slot 9: restore the previous state id and reset the
// transition interface.
// @lift 007D6960
// @this none
// @class clCantBuyCardScene
// @branches 4
// @indirect 2
void clCantBuyCardScene::LeaveScene()
{
    if (g_sceneManager != 0) {
        clScene *scene = g_sceneManager->menu;
        if (scene != 0) {
            if (scene->mode_10A0 != -1) {
                g_sceneModeTable[scene->mode_10A0](scene); // 0x00A621D8
                scene->state_1098 = 3;
                scene->state_1088 = 3;
            }
            if (scene->flag_482 != 0) {
                SetSceneHashParam(scene, 0x7EAE8651, 2);
                scene->word_480 = 0;
                scene->flag_482 = 0;
            }
        }
    }
}
// 0x007D69D0 - vtable slot 11: ready when the scene query says so; with no
// scene object the answer defaults to true.
// @lift 007D69D0
// @this none
// @class clCantBuyCardScene
// @branches 2
// @indirect 0
bool clCantBuyCardScene::IsSceneReady()
{
    if (g_sceneManager != 0 && g_sceneManager->menu != 0)
        return QueryMenuSceneFlag(this, g_sceneManager->menu); // 0x007FB6C0
    return true;
}
// 0x007D69F0 - vtable slot 18: advance the menu state counter once the
// current transition has elapsed (or input is locked).
// @lift 007D69F0
// @this none
// @class clCantBuyCardScene
// @branches 6
// @indirect 0
void clCantBuyCardScene::UpdateState(bool)
{
    bool transitionDone = false;
    if (g_sceneManager != 0 && g_sceneManager->menu != 0)
        transitionDone = (SceneElapsedFrames(g_sceneManager->menu) <= 0); // 0x007FB820

    if (g_sceneManager->state_counter != 3)
        return;

    g_arcadeSys[0x165] = 1;
    if (!PlayerInputLocked() && !transitionDone) // 0x006CAF80
        return;

    g_arcadeSys[0x165] = 0;
    if (g_sceneManager->state_counter == 6) {
        g_sceneManager->state_counter = -1;
        return;
    }
    ++g_sceneManager->state_counter;
}
// 0x007579C0 - card-reader menu state machine: waits for the transition
// seconds, restores the state id, switches to mode 0xA and resets the scene
// transition fields.
// @lift 007579C0
// @this none   (the entry ecx is spilled to [ebp-4]; base fields are read from that copy)
// @class clCantBuyCardScene
// @branches 7
// @indirect 3
void clCantBuyCardScene::UpdateMenuTransition()
{
    clScene *scene = g_sceneManager->menu;
    int32_t transition = SceneTransitionSeconds(scene); // 0x007B65C0

    bool proceed = (transition == -1);
    if (!proceed) {
        bool flag;
        if (scene->mode_10A0 == 2 || scene->mode_10A0 == 3 ||
            scene->mode_10A0 == 4)
            flag = (scene->state_1088 == 3);
        else
            flag = (SceneElapsedFrames(scene) <= 0); // 0x007FB820
        proceed = flag;
    }
    if (!proceed)
        return;

    if (scene->mode_10A0 != -1) {
        g_sceneModeTable[scene->mode_10A0](scene); // 0x00A621D8
        scene->state_1098 = 3;
        scene->state_1088 = 3;
    }

    scene->mode_10A0 = 0xA;
    scene->enable_EC0 = 1;
    g_sceneCallbackEnter(scene); // 0x00A62168
    scene->state_1098 = 1;
    scene->state_1088 = 0;
    scene->value_1090 = 0;

    scene = g_sceneManager->menu;
    if (scene->flag_482 != 0) {
        SetSceneHashParam(scene, 0x7EAE8651, 2);
        scene->word_480 = 0;
        scene->flag_482 = 0;
    }

    g_sceneManager->field_D4 = 1;
    g_sceneManager->field_D8 = 0;
    g_sceneManager->field_D9 = 1;
    g_sceneManager->field_DC = 0;
    g_sceneManager->field_E0 = 0;
    timer = 0xD;                        // base +0x44
    SceneTransitionFlagSet(g_sceneManager); // 0x007FC470, this in ECX
    current_item_index = 0;             // base +0x2C
}
// 0x0075DB10 - when the menu state is idle or done, finish the transition:
// reset the +0x480 interface and advance the sequence manager to the next
// scene (0x3A on the CRT path, 0x3B otherwise).
// @lift 0075DB10
// @this none
// @class clCantBuyCardScene
// @branches 4
// @indirect 1
void clCantBuyCardScene::PollTransitionEnd()
{
    int32_t state = g_sceneManager->menu->state_1098;
    if (state == 4 || state == 0) {
        if (UsesCrt()) { // 0x007C00F0, ECX = 0
            clScene *scene = g_sceneManager->menu;
            if (scene->flag_482 != 0) {
                SetSceneHashParam(scene, 0x7EAE8651, 2);
                scene->word_480 = 0;
                scene->flag_482 = 0;
            }
            *reinterpret_cast<uint32_t *>(
                static_cast<uint8_t *>(g_sequenceManager) + 0x40) = 0x3A;
        } else {
            *reinterpret_cast<uint32_t *>(
                static_cast<uint8_t *>(g_sequenceManager) + 0x40) = 0x3B;
        }
    }
}
