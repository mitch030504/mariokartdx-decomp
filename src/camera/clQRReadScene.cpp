// ---------------------------------------------------------------------------
// clQRReadScene.cpp - short members of the QR read scene.
// ---------------------------------------------------------------------------
#include "mkdx/camera/clQRReadScene.h"
#include "mkdx/camera/clNamCamSelectScene.h"   // Sub_00833670
#include "mkdx/camera/clSequenceQRRead.h"    // g_activeQRScene
namespace mkdx {
// 0x007F2120 - vtable slot 6: the string-pool accessor (same shape as
// 0x007EA090): initialise the text string from 0xA09550 when empty, then
// return the heap pointer for capacity >= 0x10, else the SSO buffer.
// @lift 007F2120
// @this edi
// @class clQRReadScene
// @branches 2
// @indirect 0
// @extra 0xA4 (the buffer is reached through a lea into eax, never as [edi+0xA4])
void *clQRReadScene::GetTextBuffer()
{
    if (qr_text_size == 0)                // +0xB4
        Sub_00833670(&qr_text_buf, (void *)0x00A09550); // 0x00833670
    if (qr_text_capacity >= 0x10)          // +0xB8
        return *(void **)&qr_text_buf;     // +0xA4
    return &qr_text_buf;                  // +0xA4
}
// 0x008E6D60 - set the timer-running flag, set the base flag at +0x49 and
// clear the dword at +0x28C (field_28c, qr_mode and the reserved pair).
// @lift 008E6D60
// @this ecx
// @class clQRReadScene
// @branches 0
// @indirect 0
void clQRReadScene::SetTimerFlags()
{
    timer_running = 1;                    // +0x289
    field_49 = 1;                        // +0x49
    *(u32 *)&field_28c = 0;                // +0x28C (field_28c, qr_mode +0x28D, reserved)
}
// 0x007F2550 - vtable slot 7: when the sequence manager is on the QR read
// sequence (id 0x12) and the QR context exists, notify it (0x007E9490(1));
// then reset the two embedded animations and clear +0x2C4.
// @lift 007F2550
// @this esi
// @class clQRReadScene
// @branches 3
// @indirect 0
// @extra 0xC0 0x154 (both sub-objects are passed by address with lea)
void clQRReadScene::ResetAnimations()
{
    void *seq = *(void **)0x00EAEE58;      // sequence manager singleton (not declared)
    if (seq && *(u32 *)((char *)seq + 0x3C) == 0x12 && g_activeQRScene) // 0x00EAEE74
        Sub_007E9490(1);                  // 0x007E9490
    Sub_007AC740(&anim_frame);               // 0x007AC740, +0xC0 anim_frame
    Sub_007AC4A0(&anim_qr);              // 0x007AC4A0, +0x154 anim_qr
    field_2c4 = 0;                        // +0x2C4
}
// 0x007F2400 - MSVC scalar deleting destructor (slot 0): run the dtor body
// and release the block when the delete flag is 1.
// @lift 007F2400
// @this esi
// @class clQRReadScene
// @branches 1
// @indirect 1
void *clQRReadScene::Release(bool deleteThis)
{
    Sub_007F2430(this);                   // 0x007F2430 (dtor body)
    if (deleteThis & 1) {
        --g_liveBlockCount;               // 0x00EAF02C
        g_free(this);                     // 0x00943480
    }
    return this;
}
// 0x007F27F0 - vtable slot 10: while the QR read sequence (0x12) is active,
// tail-call its handler 0x007E9440; otherwise report true.
// @lift 007F27F0
// @branches 3
// @indirect 0
bool clQRReadScene::Slot10()
{
    void *seq = *(void **)0x00EAEE58;      // sequence manager singleton (not declared)
    if (!seq || *(u32 *)((char *)seq + 0x3C) != 0x12 || !g_activeQRScene) // 0x00EAEE74
        return true;
    return Sub_007E9440();                // 0x007E9440 (tail jump)
}
// 0x007F2810 - vtable slot 11: ready only when all three embedded animations
// report ready through their vtable slot 2.
// @lift 007F2810
// @this esi
// @class clQRReadScene
// @branches 3
// @indirect 3
bool clQRReadScene::Slot11()
{
    if (!anim_frame.QueryReady())         // +0xC0
        return false;
    if (!anim_qr.QueryReady())             // +0x154
        return false;
    if (!anim_overlay.QueryReady())        // +0x1F8
        return false;
    return true;
}
// 0x007AC620 - push one or two parameter pairs into the parameter map at
// +0x64: when the state at +0x8C is zero only key 0x2EBF051B, otherwise keys
// 0x87058538 and 0x55434B18 (all with value 2).
// @lift 007AC620
// @this ecx
// @class clQRReadScene
// @branches 1
// @indirect 3
void clQRReadScene::ApplyParameterSet()
{
    ParamMap *map = (ParamMap *)(uintptr_t)field_64;  // +0x64
    if (field_8c == 0) {                  // +0x8C
        map->SetParameter(0x2EBF051B, 2);
        return;
    }
    map->SetParameter(0x87058538, 2);
    map->SetParameter(0x55434B18, 2);
}
// 0x007AC740 - submit the HUD effect for +0x14 then push four parameter
// pairs into the map at +0x64.
// @lift 007AC740
// @this edi
// @class clQRReadScene
// @branches 0
// @indirect 4
void clQRReadScene::SubmitParameters()
{
    SubmitHudEffect(5, (void *)(uintptr_t)field_14); // 0x00885CC0, +0x14
    ParamMap *map = (ParamMap *)(uintptr_t)field_64;  // +0x64
    map->SetParameter(0xEED0BDAC, 0);
    map->SetParameter(0xA241578F, 1);
    map->SetParameter(0xDC821B61, 0);
    map->SetParameter(0xE1065DF8, 1);
}
}
