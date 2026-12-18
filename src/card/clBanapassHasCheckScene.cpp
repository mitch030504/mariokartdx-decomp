// ---------------------------------------------------------------------------
// clBanapassHasCheckScene.cpp - see clBanapassHasCheckScene.h.
// ---------------------------------------------------------------------------
#include "mkdx/card/clBanapassHasCheckScene.h"
// 0x007D5BF0 - vtable slot 6: lazily assign the default name and return the
// string data (heap block when the capacity left SSO, buffer otherwise).
// @lift 007D5BF0
// @this edi   (edi = ecx at entry)
// @class clBanapassHasCheckScene
// @branches 2
// @indirect 0
// @extra 0xA4 (the buffer address is taken with lea, not read as a field)
const char *clBanapassHasCheckScene::GetString()
{
    if (popup_text_size == 0)
        AssignString(popup_text_buffer,
                     "F:\\workspace\\rom\\branches\\jpn\\update8\\Source\\Menu/Scene/clBanapassHasCheckScene.h"); // 0x00A04F18, string in ESI
    if (popup_text_capacity >= 0x10)
        return *reinterpret_cast<const char **>(popup_text_buffer);
    return reinterpret_cast<const char *>(popup_text_buffer);
}
// 0x007D5C30 - constructor: build the menu scene, install the vtable, init the
// popup text and create the 0x9C-byte popup object. The object is passed on
// the stack ([ebp+8]) and returned in EAX (`ret 4`).
// @lift 007D5C30
// @this esi   (esi = [ebp+8]: the object is passed on the stack)
// @class clBanapassHasCheckScene
// @branches 1
// @indirect 0
// @extra 0x00 (the vtable store is `[esi] = ...`, no explicit +0 offset)
clBanapassHasCheckScene::clBanapassHasCheckScene()
{
    ConstructMenuScene(this, true);      // 0x007E89D0, flag in DL
    vtable = 0x00A04F74;
    popup_text_capacity = 0xF;
    popup_text_size = 0;
    popup_text_buffer[0] = 0;
    clCardPopup *created =
        static_cast<clCardPopup *>(guest_new(0x9C)); // 0x00830CA0
    if (created != 0)
        created = ConstructCardPopup(created);       // 0x00790D10
    popup = created;
}
// 0x007D5D00 - destructor body: release the popup through its vtable, free the
// text heap block, reset the string and run the menu-scene base destructor.
// @lift 007D5D00
// @this esi   (esi = [ebp+8]: the object is passed on the stack)
// @class clBanapassHasCheckScene
// @branches 2
// @indirect 2   (the release call and the `call [0x943480]` free-function pointer)
// @extra 0x00 (the vtable store is `[esi] = ...`, no explicit +0 offset)
clBanapassHasCheckScene::~clBanapassHasCheckScene()
{
    vtable = 0x00A04F74;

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
// 0x007D5DF0 - vtable slot 11: shown when the scene-manager query and the
// popup's own query both report true.
// @lift 007D5DF0
// @this esi   (esi = ecx at entry)
// @class clBanapassHasCheckScene
// @branches 2
// @indirect 1
bool clBanapassHasCheckScene::IsShown()
{
    // The scene manager is queried with this object in ECX and its field at
    // +0x14 in EDI (ABI of 0x007FB6C0).
    void *sceneField = g_sceneManager->menu;
    if (!QueryMenuSceneFlag(this, sceneField)) // 0x007FB6C0
        return false;

    void **popupVtable = *reinterpret_cast<void ***>(popup);
    return ((bool (*)(clCardPopup *)) popupVtable[2])(popup);
}
// 0x007D5E40 - vtable slot 18: forward a float parameter to popup slot 3
// (`ret 4`: the float is the stack argument).
// @lift 007D5E40
// @this ecx
// @class clBanapassHasCheckScene
// @branches 0
// @indirect 1
void clBanapassHasCheckScene::SetParam(float value)
{
    void **popupVtable = *reinterpret_cast<void ***>(popup);
    ((void (*)(clCardPopup *, float)) popupVtable[3])(popup, value);
}
// 0x007D5E60 - vtable slot 19: tail-forward to popup slot 4.
// @lift 007D5E60
// @this ecx
// @class clBanapassHasCheckScene
// @branches 0
// @indirect 0   (the tail `jmp edx` is a dispatch_jmp, not counted by the checker)
// @extra 0xC0 (the popup load goes through c->ecx, which the field extractor does not see)
void clBanapassHasCheckScene::ForwardQuery()
{
    void **popupVtable = *reinterpret_cast<void ***>(popup);
    ((void (*)(clCardPopup *)) popupVtable[4])(popup);
}
// 0x007D5CD0 - MSVC scalar deleting destructor.
// @lift 007D5CD0
// @this esi   (esi = ecx at entry)
// @class clBanapassHasCheckScene
// @branches 1
// @indirect 1
void *clBanapassHasCheckScene::Release(bool deleteThis)
{
    this->~clBanapassHasCheckScene();   // 0x007D5D00
    if (deleteThis & 1) {
        --g_liveBlockCount;
        g_free(this);
    }
    return this;
}
