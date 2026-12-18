// CHandleSteps.cpp - the 0x0075xxxx step family of group CHandle.
//
// These are per-state update handlers of one engine object family: each
// reads a step counter, compares it with a threshold, drives the scene mode
// through the fixed dispatch table 0x00A621D8 / the slots 0x00A6214C..BC,
// and writes a state code.  Field roles are LIKELY; offsets are the lift's.
#include "mkdx/core/CHandle.h"
namespace mkdx {
// The table dispatch shared by every step: when a mode is set, call it with
// the scene state in ECX.
void SceneState::DispatchModeSlot()
{
    if (mode10A0 != -1)
        g_modeTable[mode10A0](this);
}
// ---------------------------------------------------------------------------
// 0x00757AF0 - threshold 0xB4 on +0x2C, state code 0x0B at +0x44.
// @lift 00757AF0
// @this edi
// @class CHandleStep
// @branches 3
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_00757AF0(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    render->flag165 = 1;
    if ((s32)self->counter2C > 0xB4 || ((SceneManager *)g_sceneManager)->flag6B != 0) {
        render->flag165 = 0;
        self->state44 = 0x0B;
        SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
        scene->DispatchModeSlot();
        scene->mode10A0 = 4;
        scene->flagEC0 = 1;
        g_modeSlotA62150();                     // ECX = scene
        scene->state1088 = 0;
        scene->state1090 = 0;
        scene->state1098 = 1;
        self->counter2C = 0;
        self->counter2C += 1;
    } else {
        ++self->counter2C;
    }
}
// ---------------------------------------------------------------------------
// 0x00759F70 - threshold 0xB4 on +0x2C, state code 0x08 at +0x3C.
// @lift 00759F70
// @this edi
// @class CHandleStep
// @branches 3
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_00759F70(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    render->flag165 = 1;
    if ((s32)self->counter2C > 0xB4 || ((SceneManager *)g_sceneManager)->flag6B != 0) {
        render->flag165 = 0;
        self->state3C = 8;
        SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
        scene->DispatchModeSlot();
        scene->mode10A0 = 4;
        scene->flagEC0 = 1;
        g_modeSlotA62150();                     // ECX = scene
        scene->state1088 = 0;
        scene->state1090 = 0;
        scene->state1098 = 1;
        self->counter2C = 0;
        self->counter2C += 1;
    } else {
        ++self->counter2C;
    }
}
// ---------------------------------------------------------------------------
// 0x0075C200 - threshold 0xB4 on +0x34, state code 5 at +0xC4.
// @lift 0075C200
// @this edi
// @class CHandleStep
// @branches 3
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_0075C200(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    render->flag165 = 1;
    if ((s32)self->counter34 > 0xB4 || ((SceneManager *)g_sceneManager)->flag6B != 0) {
        render->flag165 = 0;
        self->stateC4 = 5;
        SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
        scene->DispatchModeSlot();
        scene->mode10A0 = 4;
        scene->flagEC0 = 1;
        g_modeSlotA62150();                     // ECX = scene
        scene->state1088 = 0;
        scene->state1090 = 0;
        scene->state1098 = 1;
        self->counter34 = 0;
        self->counter34 += 1;
    } else {
        ++self->counter34;
    }
}
// ---------------------------------------------------------------------------
// 0x00758870 - threshold 0xB4 on +0x2C, state code 0x11 at +0x44.
// @lift 00758870
// @this esi
// @class CHandleStep
// @branches 3
// @indirect 1
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_00758870(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    render->flag165 = 1;
    if ((s32)self->counter2C > 0xB4 || ((SceneManager *)g_sceneManager)->flag6B != 0) {
        self->state44 = 0x11;
        SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
        scene->DispatchModeSlot();
        scene->mode10A0 = 4;
        scene->flagEC0 = 1;
        scene->state1088 = 0;
        scene->state1090 = 0;
        scene->state1098 = 1;
        self->counter2C = 0;
        self->counter2C += 1;
    } else {
        ++self->counter2C;
    }
}
// ---------------------------------------------------------------------------
// 0x00758090 - threshold 0xB4 on +0x2C, input gate, state code 0x19 at +0x44.
// @lift 00758090
// @this ebx
// @class CHandleStep
// @branches 3
// @indirect 1
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_00758090(CHandleStep *self)
{
    if ((s32)self->counter2C <= 0xB4 && !InputLockedQuery()) { // EDI = [0xEAEE60]
        ++self->counter2C;
        return;
    }
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    render->flag165 = 0;
    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    scene->DispatchModeSlot();
    scene->state1098 = 3;
    scene->state1088 = 3;

    u32 stateOwner = self->counter38;                    // +0x38
    self->state44 = 0x19;
    *(u8 *)(*(u32 *)(stateOwner + 0xC4) + 0x90) = 1;
    self->counter2C = 0;
}
// ---------------------------------------------------------------------------
// 0x007561C0 - mode gate driven by the render/scene flags.
// @lift 007561C0
// @this eax
// @class CHandleStep
// @delegated 0x40,0x50,0xC5,0xEC2
// @branches 9
// @indirect 1
// ---------------------------------------------------------------------------
void CHandleMember_007561C0(CHandleStep *self)
{
    u8 bl = ((SequenceManager *)g_sequenceManager)->flag50;  // 0x00EAEE58
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    RenderNode *node = render->slot190->node34;

    // Labels of the lift: stage 1 = L_56212, stage 2 = L_56216, stage 4 = L_56232.
    int stage = 1;
    if (node->flag19 != 0 && render->flag1AB != 0 && render->flag1AA == 0 &&
        (s32)((Playdata *)g_playdata)->field108 < -1) {   // 0x00EAEE5C
        if (BootCheckQuery() != 0)                       // 0x0071DAD0
            stage = 1;
        else
            stage = 2;
    }
    if (stage == 1)
        stage = (bl != 0) ? 2 : 4;
    if (stage == 2) {
        if (node->flag1A != 0 && render->flag1A8 == 0)
            stage = 3;
        else
            stage = (bl != 0) ? 3 : 4;
    }
    if (stage == 4) {
        ((SequenceManager *)g_sequenceManager)->selector40 = 0x38; // +0x40
        return;
    }

    self->state44 = 1;                                   // +0x44
    self->counter2C = 0;                                 // +0x2C
    render->mode16C = 2;                                 // +0x16C
    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    scene->mode10A0 = 0x1F;
    scene->flagEC0 = 1;
    g_modeSlotA621BC();                                 // ECX = scene
    scene->state1098 = 1;
    scene->state1088 = 0;
    scene->state1090 = 0;
    scene->flagEC2 = 1;
    NotifySubsystem();                                  // 0x007FC410
    ((SceneManager *)g_sceneManager)->flagC5 = 0;       // +0xC5
}
// ---------------------------------------------------------------------------
// 0x007562C0 - threshold 0x0A on +0x2C, state code 2 at +0x44.
// @lift 007562C0
// @this edi
// @class CHandleStep
// @branches 5
// @indirect 1
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_007562C0(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    if ((s32)self->counter2C <= 0x0A) {
        ++self->counter2C;
        return;
    }
    render->flag165 = 1;
    if (SceneQueryStatus() > 0 && ((SceneManager *)g_sceneManager)->flag6B == 0)
        return;
    render->flag165 = 0;
    if (g_netGlobalA != nullptr)                          // 0x00EC2A34
        ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
    self->state44 = 2;
    self->counter2C = 0;
    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    scene->DispatchModeSlot();
    scene->state1098 = 3;
    scene->state1088 = 3;
}
// ---------------------------------------------------------------------------
// 0x00756370 - threshold 0x0A on +0x2C, state code 3 at +0x44.
// @lift 00756370
// @this edi
// @class CHandleStep
// @branches 1
// @indirect 1
// ---------------------------------------------------------------------------
void CHandleMember_00756370(CHandleStep *self)
{
    if ((s32)self->counter2C <= 0x0A) {
        ++self->counter2C;
        return;
    }
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    render->mode16C = 1;                                 // +0x16C
    DisplayConfig *display = (DisplayConfig *)g_displayConfig;
    display->fieldF0 = 2;                                // +0xF0
    display->field108 = 0x01000000;                      // +0x108
    display->fieldFC = 0;                                // +0xFC
    self->state44 = 3;                                   // +0x44
    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    scene->mode10A0 = 3;
    scene->flagEC0 = 1;
    g_modeSlotA6214C();                                 // ECX = scene
    scene->state1098 = 1;
    scene->state1088 = 0;
    scene->state1090 = 0;
    self->counter2C = 0;
    scene->flagEC2 = 1;
    NotifySubsystem();                                  // 0x007FC410
    SceneParamOp((u8 *)scene + 0x3F8, 1, -0x14);        // 0x00786F30
    ScenePostOp();                                      // 0x0078C910, this = [0xEAEE6C]+0x1C
}
// ---------------------------------------------------------------------------
// 0x00756FD0 - card-vendor gate; state code 7 at +0x44.
// @lift 00756FD0
// @this edi
// @class CHandleStep
// @branches 6
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_00756FD0(CHandleStep *self)
{
    DisplayConfig *display = (DisplayConfig *)g_displayConfig;
    CardVendor *vendor = (CardVendor *)g_cardVendor;
    ++self->counter2C;
    if (vendor->flag11A != 0) {                           // +0x11A
        if (vendor->flag116 == 0x33) {                    // +0x116
            if ((s32)self->counter40 > 0x3C) {            // +0x40
                self->counter2C = 0;
                display->fieldFC = 1;
                display->fieldF0 = 2;
                display->field108 = 0x01000000;
                ((Playdata *)g_playdata)->flag26F4 = 1;   // 0x00EAEE5C
                BumpCounter();                           // 0x005F9D10
                self->state44 = 7;
                SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
                scene->DispatchModeSlot();
                scene->mode10A0 = 0x0A;
                scene->flagEC0 = 1;
                g_modeSlotA62168();                      // ECX = scene
                scene->state1098 = 1;
                scene->state1088 = 0;
                scene->state1090 = 0;
                self->counter40 = 0;
                RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
                ClampCounters(render->slot190->counter3C);
            }
        } else if (vendor->field04 == 6) {                // +0x04
            vendor->field04 = 3;
            vendor->flag11A = 0;
        }
    }
    if ((s32)self->counter2C > 0x1E0) {
        u32 *queue = *(u32 **)g_errorQueue;               // 0x00AAAC3C
        (void)queue;
        Sub6095C0(0x64);                                 // 0x006095C0
    }
}
// ---------------------------------------------------------------------------
// 0x00759800 - card-vendor gate; state code 5 at +0x3C.
// @lift 00759800
// @this edi
// @class CHandleStep
// @branches 7
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_00759800(CHandleStep *self)
{
    DisplayConfig *display = (DisplayConfig *)g_displayConfig;
    CardVendor *vendor = (CardVendor *)g_cardVendor;
    ++self->counter2C;
    if (vendor->flag11A != 0) {                           // +0x11A
        if (vendor->flag116 == 0x33) {                    // +0x116
            if ((s32)self->counter38 > 0x3C) {            // +0x38
                self->counter2C = 0;
                display->fieldFC = 1;
                display->fieldF0 = 2;
                display->field108 = 0x01000000;
                ((Playdata *)g_playdata)->flag26F4 = 1;   // 0x00EAEE5C
                BumpCounter();                           // 0x005F9D10
                self->state3C = 5;                       // +0x3C
                SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
                scene->DispatchModeSlot();
                scene->mode10A0 = 0x0A;
                scene->flagEC0 = 1;
                g_modeSlotA62168();                      // ECX = scene
                scene->state1098 = 1;
                scene->state1088 = 0;
                scene->state1090 = 0;
                self->counter38 = 0;
                RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
                RenderCounter *counter = render->slot190->counter3C;
                ClampCounters(counter);
                u32 value = counter->counter3AC + 1;      // +0x3AC
                counter->counter3AC = value;
                if ((s32)value > 0x05F5E0FF)
                    counter->counter3AC = 0x05F5E0FF;
                counter->flag9E0 = 1;                    // +0x9E0
            }
        } else if (vendor->field04 == 6) {                // +0x04
            vendor->field04 = 3;
            vendor->flag11A = 0;
        }
    }
    if ((s32)self->counter2C > 0x1E0) {
        u32 *queue = *(u32 **)g_errorQueue;               // 0x00AAAC3C
        (void)queue;
        Sub6095C0(0x64);                                 // 0x006095C0
    }
}
// ---------------------------------------------------------------------------
// 0x0075A350 - threshold 0x0A on +0x2C, state code 0x0F at +0x3C.
// @lift 0075A350
// @this ebx
// @class CHandleStep
// @branches 9
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_0075A350(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    if ((s32)self->counter2C > 0x0A) {
        render->flag165 = 1;
        if (((SceneManager *)g_sceneManager)->flag6B != 0) {
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            SceneFlushNotify();                          // 0x007FC470
            render->flag165 = 0;
            scene->DispatchModeSlot();
            scene->state1098 = 3;
            scene->state1088 = 3;
            ((SequenceManager *)g_sequenceManager)->selector40 = 0x3B;
            CardEventFlush(g_raceSettings);              // 0x006FD7F0, this = [0x00EC2A28]
            if (g_cardService != nullptr)                // 0x00EC2A0C
                GlobalRelease1(g_cardService);           // 0x00464760
        }
    } else {
        ++self->counter2C;
    }

    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    if (SceneQueryStatus() <= 0) {                        // 0x007FB820
        if (g_netGlobalA != nullptr)
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
        scene->DispatchModeSlot();
        scene->state1098 = 3;
        scene->state1088 = 3;
        CardEventFlush(g_raceSettings);                  // 0x006FD7F0
        if (g_cardService != nullptr)
            GlobalRelease1(g_cardService);               // 0x00464760
        self->state3C = 0x0F;                            // +0x3C
    }
}
// ---------------------------------------------------------------------------
// 0x0075ACA0 - mode selector driven by the boot/scene flags.
// @lift 0075ACA0
// @this edi
// @class CHandleStep
// @branches 10
// @indirect 2
// ---------------------------------------------------------------------------
void CHandleMember_0075ACA0(CHandleStep *self)
{
    if (self->flag42 == 0) {                              // +0x42
        ++self->state3C;                                 // +0x3C
        u32 gate = *(u32 *)g_bootGateObject;             // 0x00EAF4BC
        if (*(u8 *)(gate + 0x19) == 0 && (s32)self->state3C >= 0x78)
            Sub606B20(1.0f, 0.0f);                        // 0x00606B20
        if ((s32)self->state3C < 0xB4)
            return;
        self->flag42 = 1;
    }

    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    RenderNode *node = render->slot190->node34;
    bool useFirstMode = true;                             // L_AD1C
    if (node->flag19 != 0 && render->flag1AB != 0 && render->flag1AA == 0) {
        if (BootCheckQuery() != 0)                        // 0x0071DAD0
            useFirstMode = (((SequenceManager *)g_sequenceManager)->flag50 != 0);
        else
            useFirstMode = true;
    } else {
        useFirstMode = (((SequenceManager *)g_sequenceManager)->flag50 != 0);
    }

    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    if (useFirstMode) {
        DisplayConfig *display = (DisplayConfig *)g_displayConfig;
        display->fieldFC = 0;
        display->fieldF0 = 2;
        display->field108 = 0x01000000;
        scene->mode10A0 = 2;
        scene->flagEC0 = 1;
        g_modeSlotA62148();                              // ECX = scene
        scene->state1098 = 1;
        scene->state1088 = 0;
        scene->state1090 = 0;
        self->stateC4 = 1;                               // +0xC4
    } else {
        scene->mode10A0 = 0x15;
        scene->flagEC0 = 1;
        g_modeSlotA62194();                              // ECX = scene
        scene->state1098 = 1;
        scene->state1088 = 0;
        scene->state1090 = 0;
        self->stateC4 = 0x0F;                             // +0xC4
    }
    self->counter34 = 0;                                 // +0x34
    if (g_eventMode == 0)                                // 0x00EAD0D0
        NotifySubsystem();                               // tail jump 0x007FC410
}
// ---------------------------------------------------------------------------
// 0x0075A4F0 - threshold 0x0A on +0x2C, state code 0x0F at +0x3C.
// @lift 0075A4F0
// @this edi
// @class CHandleStep
// @branches 7
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_0075A4F0(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    if ((s32)self->counter2C <= 0x0A) {
        ++self->counter2C;
    } else {
        render->flag165 = 1;
        if (((SceneManager *)g_sceneManager)->flag6B != 0) {
            if (g_netGlobalA != nullptr)
                ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
            self->counter2C = 0;
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            scene->DispatchModeSlot();
            scene->state1098 = 3;
            scene->state1088 = 3;
            self->state3C = 0x0F;
            render->flag165 = 0;
        }
    }

    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    if (SceneQueryStatus() <= 0) {                        // 0x007FB820
        if (g_netGlobalA != nullptr)
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
        scene->DispatchModeSlot();
        scene->state1098 = 3;
        scene->state1088 = 3;
        self->state3C = 0x0F;
    }
}
// ---------------------------------------------------------------------------
// 0x0075A6E0 - threshold 0x0A on +0x2C, state code 0x0F at +0x3C.
// @lift 0075A6E0
// @this edi
// @class CHandleStep
// @branches 7
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_0075A6E0(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    if ((s32)self->counter2C <= 0x0A) {
        ++self->counter2C;
    } else {
        render->flag165 = 1;
        if (((SceneManager *)g_sceneManager)->flag6B != 0) {
            if (g_netGlobalA != nullptr)
                ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
            self->counter2C = 0;
            self->state3C = 0x0F;
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            scene->DispatchModeSlot();
            scene->state1098 = 3;
            scene->state1088 = 3;
            render->flag165 = 0;
        }
    }

    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    if (SceneQueryStatus() <= 0) {                        // 0x007FB820
        if (g_netGlobalA != nullptr)
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
        scene->DispatchModeSlot();
        scene->state1098 = 3;
        scene->state1088 = 3;
        self->state3C = 0x0F;
    }
}
// ---------------------------------------------------------------------------
// 0x007584B0 - threshold 0x0A on +0x2C, state code 0x13 at +0x44.
// @lift 007584B0
// @this edi
// @class CHandleStep
// @branches 7
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_007584B0(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    if ((s32)self->counter2C <= 0x0A) {
        ++self->counter2C;
    } else {
        render->flag165 = 1;
        if (((SceneManager *)g_sceneManager)->flag6B != 0) {
            render->flag165 = 0;
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            scene->DispatchModeSlot();
            scene->state1098 = 3;
            scene->state1088 = 3;
            SceneFlushNotify();                          // 0x007FC470
            ((SequenceManager *)g_sequenceManager)->selector40 = 0x38;
        }
    }

    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    if (SceneQueryStatus() <= 0) {                        // 0x007FB820
        if (g_netGlobalA != nullptr)
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
        scene->DispatchModeSlot();
        scene->state1098 = 3;
        scene->state1088 = 3;
        self->state44 = 0x13;
    }
}
// ---------------------------------------------------------------------------
// 0x007585D0 - threshold 0x0A on +0x2C, state code 3 at +0x44.
// @lift 007585D0
// @this ebx
// @class CHandleStep
// @branches 7
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_007585D0(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    if ((s32)self->counter2C <= 0x0A) {
        ++self->counter2C;
    } else {
        render->flag165 = 1;
        if (((SceneManager *)g_sceneManager)->flag6B != 0) {
            render->flag165 = 0;
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            scene->DispatchModeSlot();
            scene->state1098 = 3;
            scene->state1088 = 3;
            self->state44 = 3;
            SetMode3();                                  // 0x007D58B0
            DisplayConfig *display = (DisplayConfig *)g_displayConfig;
            Memset(display->buffer20, 0, 0xD0);           // 0x008C6F7E
            display->fieldFC = 0;
            display->fieldF0 = 2;
            display->field108 = 0x01000000;
            render->flag165 = 0;
        }
    }

    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    if (SceneQueryStatus() <= 0) {                        // 0x007FB820
        if (g_netGlobalA != nullptr)
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
        scene->DispatchModeSlot();
        scene->state1098 = 3;
        scene->state1088 = 3;
        self->state44 = 0x13;
    }
}
// ---------------------------------------------------------------------------
// 0x00758750 - threshold 0x0A on +0x2C, state code 0x13 at +0x44.
// @lift 00758750
// @this edi
// @class CHandleStep
// @branches 7
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_00758750(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    render->flag165 = 1;
    if ((s32)self->counter2C > 0x0A) {
        if (((SceneManager *)g_sceneManager)->flag6B != 0) {
            self->counter2C = 0;
            if (g_netGlobalA != nullptr)
                ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
            self->state44 = 0x13;
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            scene->DispatchModeSlot();
            scene->state1098 = 3;
            scene->state1088 = 3;
            render->flag165 = 0;
        }
    } else {
        ++self->counter2C;
    }

    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    if (SceneQueryStatus() <= 0) {                        // 0x007FB820
        if (g_netGlobalA != nullptr)
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
        scene->DispatchModeSlot();
        scene->state1098 = 3;
        scene->state1088 = 3;
        self->state44 = 0x13;
    }
}
// ---------------------------------------------------------------------------
// 0x0075DFB0 - threshold 0x0A on +0x34, state code 9 at +0xC4.
// @lift 0075DFB0
// @this edi
// @class CHandleStep
// @branches 8
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_0075DFB0(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    u32 three = 3;
    if ((s32)self->counter34 > 0x0A) {
        render->flag165 = 1;
        if (((SceneManager *)g_sceneManager)->flag6B != 0) {
            if (g_netGlobalA != nullptr)
                ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
            self->stateC4 = 1;
            self->counter34 = 0;
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            scene->DispatchModeSlot();
            scene->state1098 = three;
            scene->state1088 = three;
            SceneFlushNotify();                          // 0x007FC470
            ((SequenceManager *)g_sequenceManager)->selector40 = 0x3B;
        }
    } else {
        ++self->counter34;
    }

    if (g_eventMode == 0) {                              // 0x00EAD0D0
        SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
        if ((s32)SceneQueryStatus() <= 0) {               // 0x007FB820
            if (g_netGlobalA != nullptr)
                ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
            scene->DispatchModeSlot();
            scene->state1098 = three;
            scene->state1088 = three;
            self->stateC4 = 9;
        }
    }
}
// ---------------------------------------------------------------------------
// 0x0075DDC0 - threshold 0x0A on +0x34, state code 9 at +0xC4.
// @lift 0075DDC0
// @this edi
// @class CHandleStep
// @branches 12
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_0075DDC0(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    u8 one = 1;
    if ((s32)self->counter34 > 0x0A) {
        render->flag165 = one;
        if (((SceneManager *)g_sceneManager)->flag6B != 0) {
            if (g_netGlobalA != nullptr)
                ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
            render->flag165 = 0;
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            scene->DispatchModeSlot();
            scene->state1098 = 3;
            scene->state1088 = 3;
            SceneFlushNotify();                          // 0x007FC470
            ((SequenceManager *)g_sequenceManager)->selector40 = 0x3B;
            if (self->state44 == 0) {                     // +0x44
                PlaydataFlush(g_playdata);                // 0x0069EB90, EAX = playdata
                CardEventFlush(g_raceSettings);          // 0x006FD7F0
                if (g_cardService != nullptr)
                    GlobalRelease1(g_cardService);       // 0x00464760
                g_displayState = 0x12;                   // 0x00EB8FE4
                *(u32 *)0x00EB8FE8 = 0x38;
                *(u32 *)0x00EB8FEC = 0x29;
                *(u8 *)0x00EB8FF0 = one;
                *(u8 *)0x00EB8FF1 = one;
                *(u8 *)0x00EB8FF2 = one;
            }
        }
    } else {
        ++self->counter34;
    }

    if (g_eventMode == 0) {                              // 0x00EAD0D0
        SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
        if ((s32)SceneQueryStatus() <= 0) {               // 0x007FB820
            if (g_netGlobalA != nullptr)
                ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
            scene->DispatchModeSlot();
            scene->state1098 = 3;
            scene->state1088 = 3;
            self->stateC4 = 9;
        }
    }
}
// ---------------------------------------------------------------------------
// 0x0075E160 - threshold 0x0A on +0x34, state code 0x11 at +0xC4.
// @lift 0075E160
// @this edi
// @class CHandleStep
// @branches 9
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_0075E160(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    DisplayConfig *display = (DisplayConfig *)g_displayConfig;
    if ((s32)self->counter34 > 0x0A) {
        render->flag165 = 1;
        if (((SceneManager *)g_sceneManager)->flag6B != 0) {
            if (g_netGlobalA != nullptr)
                ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
            self->stateC4 = 1;
            self->counter34 = 0;
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            scene->DispatchModeSlot();
            scene->state1098 = 3;
            scene->state1088 = 3;
            SetMode2();                                  // 0x007D5DB0
            Memset(display->buffer20, 0, 0xD0);           // 0x008C6F7E
            render->flag165 = 0;
            display->fieldFC = 0;
            display->fieldF0 = 2;
            display->field108 = 0x01000000;
            if (g_eventMode == 0) {                      // 0x00EAD0D0
                SceneState *state = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
                state->flagEC2 = 1;                      // +0xEC2
                state->word480 = 1;                      // +0x480
            }
        }
    } else {
        ++self->counter34;
    }

    if (g_eventMode == 0) {                              // 0x00EAD0D0
        SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
        if ((s32)SceneQueryStatus() <= 0) {               // 0x007FB820
            if (g_netGlobalA != nullptr)
                ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
            scene->DispatchModeSlot();
            scene->state1098 = 3;
            scene->state1088 = 3;
            self->stateC4 = 0x11;
        }
    }
}
// ---------------------------------------------------------------------------
// 0x00758C90 - scene mode select around the card/boot state.
// @lift 00758C90
// @this edi
// @class CHandleStep
// @branches 5
// @indirect 1
// ---------------------------------------------------------------------------
void CHandleMember_00758C90(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    RenderSlot *root = render->slot190;                   // +0x190
    Sub71D870();                                         // 0x0071D870
    if (Sub71D870() >= 2) {                              // 0x0071D870
        ((SequenceManager *)g_sequenceManager)->selector40 = 0x3B;
        RenderNode *node = root->node34;                  // +0x34
        if (node->flag1A != 0 && render->flag1A8 == 0) {  // +0x1A, +0x1A8
            void *value = Sub6088C0(g_usbDongle);         // EAX = [0x00EC2A04]
            Sub4BA8F0(value);                            // EDI = &local
            Sub6FDCC0(g_raceSettings);                   // EAX = [0x00EC2A28]
            Sub404710();                                 // ECX = &local
        }
    } else {
        RenderNode *node = root->node34;                  // +0x34
        if (node->flag1A != 0 && render->flag1A8 == 0) {  // +0x1A, +0x1A8
            SetMode3();                                  // 0x007D58B0
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            scene->flagEC2 = 1;                          // +0x0EC2
            NotifySubsystem();                           // 0x007FC410
            SceneParamOp((u8 *)scene + 0x3F8, 1, -0x14); // 0x00786F30
            self->state3C = 1;                           // +0x3C
        } else {
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            scene->mode10A0 = 0x11;
            scene->flagEC0 = 1;
            g_modeSlotA62184();                          // ECX = scene
            scene->state1098 = 1;
            scene->state1088 = 0;
            scene->state1090 = 0;
            scene->flagEC2 = 1;
            NotifySubsystem();                           // 0x007FC410
            self->state3C = 0x11;                        // +0x3C
            self->counter2C = 0;                         // +0x2C
        }
    }
    StackCookieCheck();                                  // 0x008C68A1
}
// ---------------------------------------------------------------------------
// 0x00757400 - threshold 0x0A on +0x2C, state code 0x13 at +0x44.
// @lift 00757400
// @this edi
// @class CHandleStep
// @branches 9
// @indirect 2
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_00757400(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    u32 three = 3;
    if ((s32)self->counter2C > 0x0A) {
        render->flag165 = 1;
        if (((SceneManager *)g_sceneManager)->flag6B != 0) {
            render->flag165 = 0;
            SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
            scene->DispatchModeSlot();
            scene->state1098 = three;
            scene->state1088 = three;
            SceneFlushNotify();                          // 0x007FC470
            if (g_netGlobalA != nullptr)                  // 0x00EC2A34
                ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
            CardEventFlush(g_raceSettings);              // 0x006FD7F0, EAX = [0x00EC2A28]
            if (g_cardService != nullptr)                // 0x00EC2A0C
                GlobalRelease1(g_cardService);           // 0x00464760
            ((SequenceManager *)g_sequenceManager)->selector40 = 0x38;
        }
    } else {
        ++self->counter2C;
    }

    SceneState *scene = (SceneState *)((SceneManager *)g_sceneManager)->sub14;
    if (SceneQueryStatus() <= 0) {                        // 0x007FB820
        CardEventFlush(g_raceSettings);                  // 0x006FD7F0
        if (g_cardService != nullptr)
            GlobalRelease1(g_cardService);               // 0x00464760
        if (g_netGlobalA != nullptr)
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
        scene->DispatchModeSlot();
        scene->state1098 = three;
        scene->state1088 = three;
        self->state44 = 0x13;
    }
}
// ---------------------------------------------------------------------------
// 0x00757730 - scene transition guard; state code 0x0C at +0x44.
//
// Two halves selected by the flag at +0x32. Each half polls 0x007B65C0 and
// only changes mode when the scene is not "ready" (mode 2/3/4 with state
// 1088 == 3, or SceneQueryStatus() <= 0) or when the scene manager gate is
// open. The first half also copies a 0x14-byte sound record tagged 0x4E from
// the static table 0x00A7CE00..0x00A7DC74 into [0x00EAEEB8].
// @lift 00757730
// @this edi
// @class CHandleStep
// @delegated 0x14,0x6B
// @branches 19
// @indirect 4
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_00757730(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    render->flag165 = 1;
    SceneManager *sceneMgr = (SceneManager *)g_sceneManager;
    SceneState *scene = (SceneState *)sceneMgr->sub14;

    if (self->flag32 == 0) {                              // +0x32
        if (Sub7B65C0() != -1) {                          // 0x007B65C0
            u8 ready;
            if (scene->mode10A0 == 2 || scene->mode10A0 == 3 || scene->mode10A0 == 4)
                ready = (scene->state1088 == 3);
            else
                ready = (SceneQueryStatus() <= 0);       // 0x007FB820
            if (ready == 0 && sceneMgr->flag6B == 0)
                return;
        }
        ((Playdata *)g_playdata)->field94 = 8;            // 0x00EAEE5C +0x94
        ((Playdata *)g_playdata)->field98 = 0x4E;         // +0x98
        u32 record = 0x00A7CE00;
        bool found = false;
        while (true) {
            if (*(u32 *)record == 0x4E) { found = true; break; }
            record += 0x14;
            if (record >= 0x00A7DC74) break;
        }
        if (found) {
            u32 *dest = (u32 *)g_eaeeb8;                  // 0x00EAEEB8
            for (int i = 0; i < 5; ++i)
                dest[i] = ((u32 *)record)[i];
        }
        if (g_netGlobalA != nullptr)                      // 0x00EC2A34
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
        render->flag165 = 0;
        scene->DispatchModeSlot();
        scene->mode10A0 = 9;
        scene->flagEC0 = 1;
        g_modeSlotA62164();                              // ECX = scene
        scene->state1098 = 1;
        scene->state1088 = 0;
        scene->state1090 = 0;
        scene->flagEC2 = 1;
        NotifySubsystem();                               // 0x007FC410
        self->flag32 = 1;
    } else {
        if (Sub7B65C0() != -1) {                          // 0x007B65C0
            u8 ready;
            if (scene->mode10A0 == 2 || scene->mode10A0 == 3 || scene->mode10A0 == 4)
                ready = (scene->state1088 == 3);
            else
                ready = (SceneQueryStatus() <= 0);       // 0x007FB820
            if (ready == 0 && sceneMgr->flag6B == 0)
                return;
        }
        if (g_netGlobalA != nullptr)
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
        render->flag165 = 0;
        SceneFlushNotify();                              // 0x007FC470
        self->state44 = 0x0C;
        scene->DispatchModeSlot();
        scene->mode10A0 = 7;
        scene->flagEC0 = 1;
        g_modeSlotA6215C();                              // ECX = scene
        scene->state1098 = 1;
        scene->state1088 = 0;
        scene->state1090 = 0;
        self->counter2C = 0;
        self->flag32 = 0;
    }
}
// ---------------------------------------------------------------------------
// 0x0075BDF0 - scene transition guard; state code 6 at +0xC4.
//
// Twin of 0x00757730 with the flag at +0x41 instead of +0x32 and the second
// half driving mode 7 with state code 6. It additionally honours the event
// mode byte before notifying the scene.
// @lift 0075BDF0
// @this edi
// @class CHandleStep
// @delegated 0x14,0x6B
// @branches 20
// @indirect 4
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_0075BDF0(CHandleStep *self)
{
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
    render->flag165 = 1;
    SceneManager *sceneMgr = (SceneManager *)g_sceneManager;
    SceneState *scene = (SceneState *)sceneMgr->sub14;

    if (self->flag41 == 0) {                              // +0x41
        if (Sub7B65C0() != -1) {                          // 0x007B65C0
            u8 ready;
            if (scene->mode10A0 == 2 || scene->mode10A0 == 3 || scene->mode10A0 == 4)
                ready = (scene->state1088 == 3);
            else
                ready = (SceneQueryStatus() <= 0);       // 0x007FB820
            if (ready == 0 && sceneMgr->flag6B == 0)
                return;
        }
        ((Playdata *)g_playdata)->field94 = 8;            // 0x00EAEE5C +0x94
        ((Playdata *)g_playdata)->field98 = 0x4E;         // +0x98
        u32 record = 0x00A7CE00;
        bool found = false;
        while (true) {
            if (*(u32 *)record == 0x4E) { found = true; break; }
            record += 0x14;
            if (record >= 0x00A7DC74) break;
        }
        if (found) {
            u32 *dest = (u32 *)g_eaeeb8;                  // 0x00EAEEB8
            for (int i = 0; i < 5; ++i)
                dest[i] = ((u32 *)record)[i];
        }
        if (g_netGlobalA != nullptr)                      // 0x00EC2A34
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
        render->flag165 = 0;
        scene->DispatchModeSlot();
        scene->mode10A0 = 9;
        scene->flagEC0 = 1;
        g_modeSlotA62164();                              // ECX = scene
        scene->state1098 = 1;
        scene->state1088 = 0;
        scene->state1090 = 0;
        if (g_eventMode == 0) {                          // 0x00EAD0D0
            scene->flagEC2 = 1;
            NotifySubsystem();                           // 0x007FC410
        }
        self->flag41 = 1;
    } else {
        if (Sub7B65C0() != -1) {                          // 0x007B65C0
            u8 ready;
            if (scene->mode10A0 == 2 || scene->mode10A0 == 3 || scene->mode10A0 == 4)
                ready = (scene->state1088 == 3);
            else
                ready = (SceneQueryStatus() <= 0);       // 0x007FB820
            if (ready == 0 && sceneMgr->flag6B == 0)
                return;
        }
        if (g_netGlobalA != nullptr)
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field90);
        render->flag165 = 0;
        self->stateC4 = 6;                               // +0xC4
        scene->DispatchModeSlot();
        scene->mode10A0 = 7;
        scene->flagEC0 = 1;
        g_modeSlotA6215C();                              // ECX = scene
        scene->state1098 = 1;
        scene->state1088 = 0;
        scene->state1090 = 0;
        SceneFlushNotify();                              // 0x007FC470
        self->flag41 = 0;
    }
}
// ---------------------------------------------------------------------------
// 0x0075C2C0 - scene-mode step; state code 0x0D / 0x0B at +0xC4.
//
// When the scene mode at [0x00EAEE6C]+0xD4 is 0 or 2 it advances the +0x34
// counter; past 0x3C it flushes the 0x450 service, dispatches the scene mode,
// enters mode 0x0B and rebuilds the string handed to 0x00849910.  The second
// half always dispatches [0x00A77B94][mode] and, for mode 2, enters mode 0x17.
// @lift 0075C2C0
// @this edi
// @class CHandleStep
// @branches 10
// @indirect 6
// @delegatedGlobals 0xA621D8
// ---------------------------------------------------------------------------
void CHandleMember_0075C2C0(CHandleStep *self)
{
    SceneManager *manager = (SceneManager *)g_sceneManager; // 0x00EAEE6C
    u32 mode = manager->fieldD4;                            // +0xD4
    if (mode == 0 || mode == 2) {
        ++self->counter34;                                 // +0x34
        if ((s32)self->counter34 > 0x3C) {
            SceneState *scene = (SceneState *)manager->sub14;
            if (scene->flag482 != 0) {                      // +0x482
                CardServiceSlot *slot =
                    *(CardServiceSlot **)((u8 *)scene->field450 + 0x14); // +0x450
                slot->slot5((u8 *)scene + 0x450, 0x7EAE8651, 2);
                scene->word480 = 0;                        // +0x480 (word)
                scene->flag482 = 0;
            }
            self->stateC4 = 0x0D;                           // +0xC4
            scene = (SceneState *)manager->sub14;
            scene->DispatchModeSlot();
            scene->state1098 = 3;
            scene->state1088 = 3;
            if (g_netGlobalA != nullptr)                    // 0x00EC2A34
                ForwardToSub4B75D0(g_netGlobalA, 0x616);   // ECX = 0, EDX = 5
            scene = (SceneState *)manager->sub14;
            scene->mode10A0 = 0x0B;
            scene->flagEC0 = 1;
            g_modeSlotA6216C();                            // ECX = scene
            scene->state1098 = 1;
            scene->state1088 = 0;
            scene->state1090 = 0;
            RenderGlobal *render = (RenderGlobal *)g_renderGlobal;
            render->flag165 = 1;
            self->counter34 = 0;
            RenderSlot *root = render->slot190;            // +0x190
            Sub5FDF60((u8 *)root + 0x38);                   // 0x005FDF60, EAX
            RenderCounter *counter = root->counter3C;      // +0x3C
            counter->flag9E1 = 1;                          // +0x9E1
            counter->field798 = ((Playdata *)g_playdata)->field108; // +0x798, 0x00EAEE5C
            u8 stringBuf[0x1C];
            *(u32 *)(stringBuf + 0x14) = 0xF;
            *(u32 *)(stringBuf + 0x10) = 0;
            stringBuf[0] = 0;
            Sub4047D0(stringBuf, g_playdata, 0, -1);       // 0x004047D0, ECX = string
            Sub5FE020((u8 *)root + 0x38);                   // 0x005FE020, ECX
            Sub69FCE0();                                   // 0x0069FCE0
        }
    }

    manager = (SceneManager *)g_sceneManager;
    u32 index = manager->fieldD4;                          // +0xD4
    g_sceneDispatchTable[index]();                        // 0x00A77B94 [mode]
    if (manager->fieldD4 == 2) {
        if (g_eventMode == 0) {                            // 0x00EAD0D0
            SceneState *scene = (SceneState *)manager->sub14;
            Sub7FB330(1);                                  // 0x007FB330
            if (g_eventMode == 0) {
                scene->flagEC2 = 1;
                NotifySubsystem();                         // 0x007FC410
            }
        }
        self->stateC4 = 0x0B;
        SceneState *scene = (SceneState *)manager->sub14;
        scene->DispatchModeSlot();
        scene->state1098 = 3;
        scene->state1088 = 3;
        scene = (SceneState *)manager->sub14;
        scene->mode10A0 = 0x17;
        scene->flagEC0 = 1;
        g_modeSlotA6219C();                                // ECX = scene
        scene->state1098 = 1;
        scene->state1088 = 0;
        scene->state1090 = 0;
        self->counter34 = 0;
    }

    void *owner = g_eaf4a4;                                // 0x00EAF4A4
    (void)owner;
    u8 string[0x104];
    Sub607A30(string, (const char *)0x009F4A40);           // 0x00607A30, EDX = &string
    Sub849910(0xAA, 0x64, string, 1.0f, 1.0f, 1.0f, 1.0f); // 0x00849910
    StackCookieCheck();                                    // 0x008C68A1
}
}
