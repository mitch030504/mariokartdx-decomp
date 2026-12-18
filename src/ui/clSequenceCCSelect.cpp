// ---------------------------------------------------------------------------
// clSequenceCCSelect.cpp - CC-select selector (RTTI clSequenceCCSelect).
// The ctor 0x0075ED10 is reconstructed with the clSequenceBase group.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clSequenceBase.h"
namespace mkdx {
struct ReleasableDestroy {
    virtual void destroy(int freeFlag) = 0;
};
// The 0x160-byte panel built by Init; only the fields this unit writes.
struct CCSelectPanel {
    uint8_t pad_00[0xA4];
    uint8_t field_A4;                  // +0xA4
    uint8_t pad_A5[0xB4 - 0xA5];
    int32_t field_B4;                  // +0xB4
    int32_t field_B8;                  // +0xB8
    uint8_t pad_BC[0xC0 - 0xBC];
    uint8_t anim_C0;                   // +0xC0
};
// 0x007E89D0: ctor of the panel; the flag is passed in EDX.
void ConstructCCSelectPanel(CCSelectPanel *panel, int flag);
// 0x00776D80: ctor of the panel's +0xC0 animation sub-object.
void ConstructCCSelectSubObject(void *sub);
// 0x00800E60: owner notification; mode passed in ECX.
void NotifyCCSelectOwner(int mode);
// @lift 0075ED40
// @this esi
// @class clSequenceCCSelect
// @branches 2
// @indirect 2
void clSequenceCCSelect::Release(int freeFlag)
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
// @lift 0075EDC0
// @this edi
// @class clSequenceCCSelect
// @branches 2
// @indirect 0
void clSequenceCCSelect::Init()
{
    // SEH-guarded allocation (fs:[0] chain elided).
    CCSelectPanel *panel =
        static_cast<CCSelectPanel *>(AllocGuestBlock(0x160));
    if (panel) {
        ConstructCCSelectPanel(panel, 1);
        panel->field_B8 = 0xF;
        panel->field_B4 = 0;
        panel->field_A4 = 0;
        ConstructCCSelectSubObject(&panel->anim_C0);
    }
    field_28 = panel;
    if (g_pMenuObject)
        NotifyCCSelectOwner(5);
}
}
