// ---------------------------------------------------------------------------
// clSequenceMarioCoin.cpp - see clSequenceMarioCoin.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clSequenceMarioCoin.h"
#include "mkdx/card/clMarioCoinScene.h"
// 0x007641D0 - MSVC scalar deleting destructor (vtable slot 0).
// @lift 007641D0
// @this esi   (esi = ecx at entry)
// @class clSequenceMarioCoin
// @branches 2
// @indirect 2
// @extra 0x00 (the vtable stores are `[esi] = ...`, no explicit +0 offset)
void *clSequenceMarioCoin::Release(bool deleteThis)
{
    vtable = 0x009F5780;
    if (child_sequence != 0) {
        void **sceneVtable = *reinterpret_cast<void ***>(child_sequence);
        ((void (*)(void *, int)) sceneVtable[0])(
            reinterpret_cast<void *>(child_sequence), 1);
        child_sequence = 0;
    }
    vtable = 0x009F4D2C;
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x00764250 - create the 0x198-byte Mario Coin scene (menu scene plus the
// embedded 0xD8-byte coin animation at +0xC0) and store it at +0x28.
// @lift 00764250
// @this edi
// @class clSequenceMarioCoin
// @branches 2
// @indirect 0
// @extra 0x00 (the scene vtable store; the scene is not the annotated object)
void clSequenceMarioCoin::CreateScene()
{
    clMarioCoinScene *scene = static_cast<clMarioCoinScene *>(guest_new(0x198));
    if (scene != nullptr) {
        ConstructMenuScene(scene, true);    // 0x007E89D0
        scene->vtable = 0x00A085D4;
        scene->string_capacity = 0xF;
        scene->string_size = 0;
        scene->string_buffer[0] = 0;
        ConstructMarioCoinAnimation(&scene->animation); // 0x007A38A0
    } else {
        scene = nullptr;
    }
    child_sequence = reinterpret_cast<uint32_t>(scene);

    if (g_continueMenu != nullptr)
        MenuCommand(3);                     // 0x00800E60, argument in ECX
}
// 0x00764300 - vtable slot 2: release the shared scene object and the child
// scene.
// @lift 00764300
// @this esi
// @class clSequenceMarioCoin
// @branches 2
// @indirect 1
void clSequenceMarioCoin::Leave()
{
    if (g_continueMenu != nullptr)
        ReleaseSceneObject(g_continueMenu, 0);   // 0x00800B20

    if (child_sequence != 0) {
        void **sceneVtable = *reinterpret_cast<void ***>(child_sequence);
        ((void (*)(void *, int)) sceneVtable[0])(
            reinterpret_cast<void *>(child_sequence), 1);
        child_sequence = 0;
    }
}
// 0x00764330 - vtable slot 3: poll the scene; on completion run its finish
// slots once, otherwise hand off through the scene phase.
// @lift 00764330
// @this esi
// @class clSequenceMarioCoin
// @branches 3
// @indirect 3
void clSequenceMarioCoin::Update()
{
    void **sceneVtable = *reinterpret_cast<void ***>(child_sequence);
    bool finished = ((bool (*)(void *)) sceneVtable[0x2C / 4])(
        reinterpret_cast<void *>(child_sequence));

    if (finished && flag_2c == 0) {
        ((void (*)(void *)) sceneVtable[0x1C / 4])(
            reinterpret_cast<void *>(child_sequence));
        ((void (*)(void *)) sceneVtable[0x20 / 4])(
            reinterpret_cast<void *>(child_sequence));
        flag_2c = 1;
    } else if (*reinterpret_cast<uint8_t *>(child_sequence + 0x17E) != 0) {
        uint32_t phase = ScenePhaseQuery(g_sceneManager); // 0x007BDD30
        *reinterpret_cast<uint32_t *>(
            static_cast<uint8_t *>(g_sequenceManager) + 0x40) = phase;
    }
}
