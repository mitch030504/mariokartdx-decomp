// ---------------------------------------------------------------------------
// msg_batch79.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch79.h"
namespace mkdx {
    namespace stdx {
// @lift 0065EB70
// @this esi
// @class MsgNode79
// @branches 10
// @indirect 10
void facet_results_0065EB70(MsgNode79 *self)
{
    // Every block re-resolves the same facet chain; the helper keeps it in one place.
    auto facet = [&self]() -> Facet79 * {
        return self->_OwnerD0->_Inner4->_PtrC->_Ptr108->_Facet0; // +0xD0,+4,+0xC,+0x89C,+0x108
    };

    Facet79 *f = facet();                                  // 0065EB70..0065EB88
    self->_Result238 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BE454) : -1;  // 0065EB98: call [vtable+0x5C]

    f = facet();                                           // 0065EB9F..0065EBB7
    self->_Result23C =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BE44C) : -1;  // 0065EBCD

    f = facet();                                           // 0065EBD4..0065EBEC
    self->_Result240 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BB534) : -1;  // 0065EC02

    f = facet();                                           // 0065EC09..0065EC21
    self->_Result244 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BB528) : -1;  // 0065EC37

    f = facet();                                           // 0065EC3E..0065EC56
    self->_Result234 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_text9BB520) : -1; // 0065EC6C

    f = facet();                                           // 0065EC73..0065EC8B
    self->_Result248 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_label9BB514) : -1; // 0065ECA1

    f = facet();                                           // 0065ECA8..0065ECC0
    self->_Result24C =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_label9BB508) : -1; // 0065ECD6

    f = facet();                                           // 0065ECDD..0065ECF5
    self->_Result250 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BE440) : -1;  // 0065ED0B

    f = facet();                                           // 0065ED12..0065ED2A
    self->_Result254 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BE434) : -1;  // 0065ED40

    f = facet();                                           // 0065ED47..0065ED5F
    self->_Result258 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BE420) : -1;  // 0065ED75
}
    }
}
