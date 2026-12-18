// ---------------------------------------------------------------------------
// clSequenceItemSlot.cpp - item-slot selector (RTTI clSequenceItemSlot).
// The ctor 0x007660C0 is reconstructed with the clSequenceBase group.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
struct ReleasableDestroy {
    virtual void destroy(int freeFlag) = 0;
};
// The 0xC8-byte panel built by Init; only the fields this unit writes.
struct ItemSlotPanel {
    uint8_t pad_00[0xA4];
    uint8_t field_A4;                  // +0xA4
    uint8_t pad_A5[0xB4 - 0xA5];
    int32_t field_B4;                  // +0xB4
    int32_t field_B8;                  // +0xB8
    uint8_t pad_BC[0xC0 - 0xBC];
    int32_t field_C0;                  // +0xC0
    int32_t field_C4;                  // +0xC4
};
// 0x007E89D0: panel ctor; the flag is passed in EDX.
void ConstructCCSelectPanel(ItemSlotPanel *panel, int flag);
// 0x008F0EE0: nus3 sound-object update (object, value).
void Nus3SoundObjectUpdate(void *object, int value);
// 0x004B7AC0: sound-object command (object, command, argument).
void SoundObjectCommand(void *object, int command, int argument);
// 0x004B7D00: sound-object state setter (object, value).
void SoundObjectSetState(void *object, int value);
// 0x008C68A1: /GS stack cookie check.
extern "C" void __security_check_cookie(uintptr_t cookie);
// @lift 007660F0
// @this esi
// @class clSequenceItemSlot
// @branches 2
// @indirect 2
void clSequenceItemSlot::Release(int freeFlag)
{
    // Scalar deleting destructor (slot 0).
    if (field_28) {
        static_cast<ReleasableDestroy *>(field_28)->destroy(1);
        field_28 = nullptr;
    }
    if (freeFlag & 1) {
        --g_crtBlockCount;
        FreeGuestBlock(this);
    }
}
// @lift 00766170
// @this edi
// @class clSequenceItemSlot
// @branches 5
// @indirect 0
void clSequenceItemSlot::Init()
{
    // SEH-guarded allocation (fs:[0] chain elided).
    ItemSlotPanel *panel = static_cast<ItemSlotPanel *>(AllocGuestBlock(0xC8));
    if (panel) {
        ConstructCCSelectPanel(panel, 1);
        panel->field_B8 = 0xF;
        panel->field_B4 = 0;
        panel->field_A4 = 0;
        panel->field_C0 = 0;
        panel->field_C4 = 0;
    }
    field_28 = panel;
    if (g_pMenuObject) {
        int32_t *mode =
            reinterpret_cast<int32_t *>(static_cast<uint8_t *>(g_pMenuObject) + 0x80);
        if (*mode != 0xA) {
            if (*mode == 0xB)
                Nus3SoundObjectUpdate(
                    static_cast<uint8_t *>(g_pMenuObject) + 0xB0, 0);
            *mode = 0xA;
            // [0xEC2A34] is a layout/settings owner.
            void *owner = *reinterpret_cast<void **>(0x00EC2A34);
            if (owner)
                SoundObjectCommand(owner, 0x16, -1);
        }
    }
    __security_check_cookie(0);
}
// @lift 00766270
// @this esi
// @class clSequenceItemSlot
// @branches 2
// @indirect 1
void clSequenceItemSlot::Slot2()
{
    void *owner = *reinterpret_cast<void **>(0x00EC2A34);
    if (owner)
        SoundObjectSetState(owner, 0);
    if (field_28) {
        static_cast<ReleasableDestroy *>(field_28)->destroy(1);
        field_28 = nullptr;
    }
}
}
