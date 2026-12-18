// ---------------------------------------------------------------------------
// clBanapassBuyCheckScene.cpp - see clBanapassBuyCheckScene.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clBanapassBuyCheckScene.h"
// The popup object is shared with clBanapassHasCheckScene; only its pointer is
// used here.
struct clCardPopup;
clCardPopup *ConstructCardPopup(clCardPopup *self);   // 0x00790D10
bool QueryMenuSceneFlag(void *self, void *sceneField); // 0x007FB6C0
// 0x007D56F0 - vtable slot 6: lazily assign the default name and return the
// string data (heap block when the capacity left SSO, buffer otherwise).
// @lift 007D56F0
// @this edi   (edi = ecx at entry)
// @class clBanapassBuyCheckScene
// @branches 2
// @indirect 0
// @extra 0xA4 (the buffer address is taken with lea, not read as a field)
const char *clBanapassBuyCheckScene::GetString()
{
    if (popup_text_size == 0)
        AssignString(popup_text_buffer,
                     "F:\\workspace\\rom\\branches\\jpn\\update8\\Source\\Menu/Scene/clBanapassBuyCheckScene.h"); // 0x00A04E60, string in ESI
    if (popup_text_capacity >= 0x10)
        return *reinterpret_cast<const char **>(popup_text_buffer);
    return reinterpret_cast<const char *>(popup_text_buffer);
}
// 0x007D5730 - constructor: build the menu scene, install the vtable, init the
// popup text/flag and create the 0x9C-byte popup object. The object is passed
// on the stack ([ebp+8]) and returned in EAX (`ret 4`).
// @lift 007D5730
// @this esi   (esi = [ebp+8]: the object is passed on the stack)
// @class clBanapassBuyCheckScene
// @branches 1
// @indirect 0
// @extra 0x00 (the vtable store is `[esi] = ...`, no explicit +0 offset)
clBanapassBuyCheckScene::clBanapassBuyCheckScene()
{
    ConstructMenuScene(this, true);      // 0x007E89D0, flag in DL
    vtable = 0x00A04EBC;
    popup_text_capacity = 0xF;
    popup_text_size = 0;
    popup_text_buffer[0] = 0;
    flag_c0 = 0;
    clCardPopup *created =
        static_cast<clCardPopup *>(guest_new(0x9C)); // 0x00830CA0
    if (created != 0)
        created = ConstructCardPopup(created);       // 0x00790D10
    popup = created;
}
// 0x007D57D0 - MSVC scalar deleting destructor: destroy, then free when the
// low bit of the argument is set.
// @lift 007D57D0
// @this esi   (esi = ecx at entry)
// @class clBanapassBuyCheckScene
// @branches 1
// @indirect 1
void *clBanapassBuyCheckScene::Release(bool deleteThis)
{
    this->~clBanapassBuyCheckScene();   // 0x007D5800
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
// 0x007D5800 - destructor body: release the popup through its vtable, free the
// text heap block, reset the string and run the menu-scene base destructor.
// @lift 007D5800
// @this esi   (esi = [ebp+8]: the object is passed on the stack)
// @class clBanapassBuyCheckScene
// @branches 2
// @indirect 2   (the release call and the `call [0x943480]` free-function pointer)
// @extra 0x00 (the vtable store is `[esi] = ...`, no explicit +0 offset)
clBanapassBuyCheckScene::~clBanapassBuyCheckScene()
{
    vtable = 0x00A04EBC;

    if (popup != 0) {
        void **popupVtable = *reinterpret_cast<void ***>(popup);
        ((void (*)(clCardPopup *, int)) popupVtable[1])(popup, 1);
        popup = 0;
    }

    if (popup_text_capacity >= 0x10) {
        --g_liveBlockCount;
        g_free(popup_text_buffer);
    }
    popup_text_capacity = 0xF;
    popup_text_size = 0;
    popup_text_buffer[0] = 0;

    this->clMenuSceneBase::~clMenuSceneBase(); // 0x007E8F40
}
// 0x007D59C0 - vtable slot 11: shown when the scene-manager query and the
// popup's own query both report true.
// @lift 007D59C0
// @this esi   (esi = ecx at entry)
// @class clBanapassBuyCheckScene
// @branches 2
// @indirect 1
bool clBanapassBuyCheckScene::IsShown()
{
    // 0x007FB6C0: this object in ECX, the scene-manager field at +0x14 in EDI.
    void *sceneField = g_sceneManager->menu;
    if (!QueryMenuSceneFlag(this, sceneField))
        return false;

    void **popupVtable = *reinterpret_cast<void ***>(popup);
    return ((bool (*)(clCardPopup *)) popupVtable[2])(popup);
}
// 0x007D5B70 - vtable slot 19: tail-forward to popup slot 4.
// @lift 007D5B70
// @this ecx
// @class clBanapassBuyCheckScene
// @branches 0
// @indirect 0   (the tail `jmp edx` is a dispatch_jmp, not counted by the checker)
// @extra 0xC4 (the popup load goes through c->ecx, which the field extractor does not see)
void clBanapassBuyCheckScene::ForwardQuery()
{
    void **popupVtable = *reinterpret_cast<void ***>(popup);
    ((void (*)(clCardPopup *)) popupVtable[4])(popup);
}
// 0x007D5E30 - scene-manager chain getter: [g_sceneManager+0x14]->[0x1090].
// @lift 007D5E30
// @this none
// @class clBanapassBuyCheckScene
// @branches 0
// @indirect 0
uint32_t GetSceneField1090()
{
    return g_sceneManager->menu->value_1090;
}
// Parameter interface reached through [scene+0xC04]->[0x44] + 0x58.
static uint32_t *ParamInterface(uint8_t *scene)
{
    uint32_t *iface = *reinterpret_cast<uint32_t **>(scene + 0xC04);
    iface = *reinterpret_cast<uint32_t **>(reinterpret_cast<uint8_t *>(iface) + 0x44);
    return reinterpret_cast<uint32_t *>(reinterpret_cast<uint8_t *>(iface) + 0x58);
}
static void SetParamHash(uint32_t *ifaceObject, uint32_t hash, uint32_t value)
{
    void **ifaceVtable = *reinterpret_cast<void ***>(ifaceObject);
    ((void (*)(uint32_t *, uint32_t, uint32_t)) ifaceVtable[0x14 / 4])(
        ifaceObject, hash, value);
}
// 0x007D5A20 - vtable slot 18: parameter update. Once the ready byte at +0xC0
// is set only the popup at +0xC4 receives the value; before that three hashed
// parameters are pushed, and when the cabinet value is zero the byte is set
// and two more parameters plus a final one are pushed.
// @lift 007D5A20
// @this ecx
// @class clBanapassBuyCheckScene
// @branches 4
// @indirect 9
// @delegated 0x44,0x58 (fields of the parameter-interface object carried in ECX, not of this)
void clBanapassBuyCheckScene::SetParam(float value)
{
    uint8_t *scene = nullptr;

    if (flag_c0 == 0) {
        scene = *reinterpret_cast<uint8_t **>(
            reinterpret_cast<uint8_t *>(g_sceneManager) + 0x14);
        uint8_t *arcade = g_arcadeSys;
        uint32_t result = CabinetStateValue(arcade);

        SetParamHash(ParamInterface(scene), 0x5E52F837, result);
        SetParamHash(ParamInterface(scene), 0x100F03BC, result);
        SetParamHash(ParamInterface(scene), 0x7C442D7D, result);

        if (result == 0)
            flag_c0 = 1;
    }

    if (flag_c0 == 0) {
        uint8_t *arcade = g_arcadeSys;
        uint32_t *state = *reinterpret_cast<uint32_t **>(arcade + 4);
        if (state[0x1C / 4] < 1) {
            SetParamHash(ParamInterface(scene), 0xF653898E, 0);
            SetParamHash(ParamInterface(scene), 0x1F71BFDB, 0);
            SetParamHash(ParamInterface(scene), 0xDA0CA431, 0);
        } else {
            SetParamHash(ParamInterface(scene), 0xF653898E, 1);
            SetParamHash(ParamInterface(scene), 0x1F71BFDB, 1);
            SetParamHash(ParamInterface(scene), 0xDA0CA431, 1);
        }
    }

    clCardPopup *target = popup;
    void **targetVtable = *reinterpret_cast<void ***>(target);
    ((void (*)(clCardPopup *, float)) targetVtable[0xC / 4])(target, value);
}
