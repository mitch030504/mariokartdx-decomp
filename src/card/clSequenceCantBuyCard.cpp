// ---------------------------------------------------------------------------
// clSequenceCantBuyCard.cpp - see clSequenceCantBuyCard.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clSequenceCantBuyCard.h"
#include "mkdx/card/clCantBuyCardScene.h"
// 0x0075EBF0 - MSVC scalar deleting destructor (vtable slot 0): release the
// owned scene, restore the base vtable, free when asked.
// @lift 0075EBF0
// @this esi   (esi = ecx at entry)
// @class clSequenceCantBuyCard
// @branches 2
// @indirect 2
// @extra 0x00 (the vtable stores are `[esi] = ...`, no explicit +0 offset)
void *clSequenceCantBuyCard::Release(bool deleteThis)
{
    vtable = 0x009F4DD8;
    if (cant_buy_card_scene != 0) {
        void **sceneVtable = *reinterpret_cast<void ***>(cant_buy_card_scene);
        ((void (*)(void *, int)) sceneVtable[0])(
            reinterpret_cast<void *>(cant_buy_card_scene), 1);
        cant_buy_card_scene = 0;
    }
    vtable = 0x009F4D2C;
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x0075EC70 - create the 0xC0-byte card scene and store it at +0x28.
// @lift 0075EC70
// @this edi
// @class clSequenceCantBuyCard
// @branches 1
// @indirect 0
// @extra 0x00 (the scene vtable store; the scene is not the annotated object)
void clSequenceCantBuyCard::CreateScene()
{
    clCantBuyCardScene *scene =
        static_cast<clCantBuyCardScene *>(guest_new(0xC0));
    if (scene != nullptr) {
        ConstructMenuScene(scene, false);   // 0x007E89D0
        scene->vtable = 0x00A05704;
        scene->message_capacity = 0xF;
        scene->message_size = 0;
        scene->message_buffer[0] = 0;
        cant_buy_card_scene = reinterpret_cast<uint32_t>(scene);
    } else {
        cant_buy_card_scene = 0;
    }
}
