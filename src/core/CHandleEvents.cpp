// CHandleEvents.cpp - the CHandle-facing event/vtable objects of group
// CHandle.  See include/mkdx/core/CHandle.h.
#include "mkdx/core/CHandle.h"
namespace mkdx {
u32 g_eaef64;
float g_ebf328[256];
// ---------------------------------------------------------------------------
// 0x007A4C80 - service handshake and CHandle release for one event object.
//
// When the +0xCC flag is clear the service at +0x64 is driven three times
// (ids 0x88FC3B4B / 0xEB06C9DC / 0x16AF3EA1), a stack CHandle is constructed
// and handed to the sound layer (0x008F0CD0), then released.  Afterwards the
// float at +0x04 is tested against a constant; on timeout (or when the scene
// gate is open) the mode word +0x8C is set to 0x0B and two more service ids
// are sent.
// @lift 007A4C80
// @this edi
// @class CHandleEvent
// @extra 0x04
// @branches 12
// @indirect 3
// ---------------------------------------------------------------------------
void CHandleVtableInit_007A4C80(CHandleEvent *self)
{
    u8 sceneFlag = ((SceneManager *)g_sceneManager)->flag6B; // 0x00EAEE6C +0x6B
    RenderGlobal *render = (RenderGlobal *)g_renderGlobal;   // 0x00EC2A08

    if (self->fieldCC == 0) {                                 // +0xCC
        CardServiceSlot *slot =
            *(CardServiceSlot **)((u8 *)self->field64 + 0x14); // +0x64
        slot->slot5(&self->field64, 0x88FC3B4B, 1);
        self->fieldB8 = g_eaef64;                             // +0xB8, 0x00EAEF64
        slot = *(CardServiceSlot **)((u8 *)self->field64 + 0x14);
        slot->slot5(&self->field64, 0xEB06C9DC, 0);
        self->fieldD4 += self->fieldB8;                       // +0xD4
        slot = *(CardServiceSlot **)((u8 *)self->field64 + 0x14);
        slot->slot5(&self->field64, 0x16AF3EA1, 1);

        if (g_netGlobalA != nullptr)                          // 0x00EC2A34
            ForwardToSub4B75D0(g_netGlobalA, 0x74A);

        CHandle tmp;
        tmp.vtable = (void *)kCHandleVtableBase;              // 0x009B3700
        tmp.target = nullptr;
        tmp.target_type = 0;
        tmp.magic = kCHandleMagic;                           // 0x00876500
        tmp.valid = 0;
        tmp.vtable = (void *)kCHandleVtableLive;              // 0x009B3708

        u32 index = ((RenderNode *)
            ((RenderSlot *)render->slot190)->node34)->field20; // +0x20
        ForwardToSub4B75D0(g_netGlobalA, 0x688);              // ECX = &tmp, EDX = 0
        float base = ((NetGlobalA *)g_netGlobalA)->field18f;  // +0x18
        float value = g_ebf328[index] - base + *(const double *)0x00A17C60;
        Sub8F0CD0(value);                                    // 0x008F0CD0, ECX = &tmp

        g_eaef64 = 0;                                        // 0x00EAEF64
        tmp.vtable = (void *)kCHandleVtableBase;
        void *target = tmp.target;
        if (target != nullptr && g_soundEnabled &&           // 0x00EAF507
            tmp.target_type == g_chandleTypeId) {            // 0x00EAFA0C
            CHandleTarget *ref = (CHandleTarget *)target;
            if (ref->refCount != 0)                          // +0x1C
                --ref->refCount;
        }
        tmp.target = nullptr;
        tmp.valid = 0;
    }

    render->flag165 = 1;                                     // +0x165
    if (!(self->field04f < *(const double *)0x00A17748) || sceneFlag != 0) {
        render->flag165 = 0;
        self->field04f = 0.0f;                                // +0x04
        self->field8C = 0x0B;                                 // +0x8C
        self->fieldC0 = 0;                                    // +0xC0
        self->field08 = 1;                                    // +0x08
        if (self->fieldBD != 0 && g_netGlobalA != nullptr)    // +0xBD
            ForwardToSub4B75D0(g_netGlobalA, 0x74B);
        if (sceneFlag != 0 && g_netGlobalA != nullptr)
            ForwardToSub4B75D0(g_netGlobalA, ((NetService *)g_netService)->field98);
    }
    StackCookieCheck();                                      // 0x008C68A1
}
}
