// ---------------------------------------------------------------------------
// clTipScene.cpp - tips scene slots from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTipScene.h"
namespace mkdx {
// Raw globals of the tips subsystem (owner not established).
extern void *g_tipScene;              // 0x00EBBB78
extern uint16_t g_tipSceneWord;        // 0x00EBBB7C
extern uint8_t g_tipSceneFlag;         // 0x00EBBB7D
// 0x00722650 - when the +0x44 byte is set, pushes two hashed ids into the
// +0xE0 widget, one into the +0x158 widget, marks +0x60 and clears the menu
// byte when +0x54 is set. `this` arrives in EDI.
// @lift 00722650
// @this edi
// @class clTipScene
// @branches 2
// @indirect 3
void clTipScene::UpdateWidgets()
{
    if (field44 == 0)                              // +0x44
        return;
    void *widget = fieldE0;                         // +0xE0
    void **vt = *reinterpret_cast<void ***>(widget);
    reinterpret_cast<void (*)(void *, uint32_t, int)>(vt[0x14 / 4])(
        widget, 0x13BEE139, 2);                     // [vtable+0x14]
    vt = *reinterpret_cast<void ***>(fieldE0);
    reinterpret_cast<void (*)(void *, uint32_t, int)>(vt[0x14 / 4])(
        fieldE0, 0x2C33F8BD, 0);                    // [vtable+0x14]
    void *widget2 = field158;                       // +0x158
    void **vt2 = *reinterpret_cast<void ***>(widget2);
    reinterpret_cast<void (*)(void *, uint32_t, int)>(vt2[0x14 / 4])(
        widget2, 0x4E1D69ED, 2);                    // [vtable+0x14]
    field60 = 1;                                   // +0x60
    if (field54 != 0) {                            // +0x54
        uint8_t *menu = static_cast<uint8_t *>(g_menuRoot); // 0x00EC2A08
        menu[0x165] = 0;
    }
}
// 0x007238D0 - vtable slot 9: updates the widgets and clears the flag.
// @lift 007238D0
// @this none
// @class clTipScene
// @branches 1
// @indirect 0
void clTipScene::TipSlot9()
{
    if (g_tipScene != nullptr)
        static_cast<clTipScene *>(g_tipScene)->UpdateWidgets(); // 0x00722650
    g_tipSceneFlag = 0;
}
// 0x007F8A30 - vtable slot 6: returns the type constant 0x00A09A98.
// @lift 007F8A30
// @this none
// @class clTipScene
// @branches 0
// @indirect 0
void *clTipScene::TipSlot6()
{
    return reinterpret_cast<void *>(0x00A09A98);
}
// 0x007F8A40 - scalar deleting destructor (slot 0): install vtable
// 0x00A09AAC, release [0xEBBB78], clear the word, run 0x007E8F40 and free on
// flag bit 0.
// @lift 007F8A40
// @this esi   (esi = ecx at entry)
// @class clTipScene
// @branches 2
// @indirect 2
void clTipScene::Release(bool deleteThis)
{
    g_tipSceneWord = 0;
    if (g_tipScene != nullptr) {
        void *object = g_tipScene;
        void **vt = *reinterpret_cast<void ***>(object);
        reinterpret_cast<void (*)(void *, int)>(vt[0])(object, 1); // slot 0
        g_tipScene = nullptr;
    }
    ReleaseTipScene(this);                          // 0x007E8F40
    if (deleteThis & 1) {
        --g_liveBlockCount;                        // 0x00EAF02C
        ::operator delete(this);                   // [0x00943480]
    }
}
// 0x007F8AD0 - vtable slot 7: tail call into the tips animation task.
// @lift 007F8AD0
// @this none
// @class clTipScene
// @branches 0
// @indirect 0
void clTipScene::TipSlot7()
{
    TipsAnimationTask_instance();                  // 0x00723820
}
// 0x007F8AE0 - vtable slot 8: starts the tips animation and sets the flag.
// @lift 007F8AE0
// @this none
// @class clTipScene
// @branches 1
// @indirect 0
void clTipScene::TipSlot8()
{
    if (g_tipScene != nullptr)
        TipsAnimationTask_init();                  // 0x007224C0
    g_tipSceneFlag = 1;
}
// 0x007F8B00 - vtable slot 11: returns the +0x44 byte, or 0 when the scene is
// absent.
// @lift 007F8B00
// @this eax   (eax = [0xEBBB78])
// @class clTipScene
// @branches 1
// @indirect 0
uint8_t clTipScene::TipSlot11()
{
    clTipScene *scene = static_cast<clTipScene *>(g_tipScene);
    if (scene == nullptr)
        return 0;
    return scene->field44;                         // +0x44
}
}
