// ---------------------------------------------------------------------------
// msg_batch80.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch80.h"
namespace mkdx {
    namespace stdx {
// @lift 0065ED90
// @this esi
// @class MsgNode80
// @branches 10
// @indirect 10
void facet_results_0065ED90(MsgNode80 *self)
{
    // Every block re-resolves the same facet chain; the helper keeps it in one place.
    auto facet = [&self]() -> Facet80 * {
        return self->_OwnerD0->_Inner4->_PtrC->_Ptr108->_Facet0; // +0xD0,+4,+0xC,+0x8A0,+0x108
    };

    Facet80 *f = facet();                                  // 0065ED90..0065EDA8
    self->_Result284 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BE454) : -1;  // 0065EDB8: call [vtable+0x5C]

    f = facet();                                           // 0065EDBF..0065EDD7
    self->_Result288 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BE44C) : -1;  // 0065EDED

    f = facet();                                           // 0065EDF4..0065EE0C
    self->_Result28C =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BB534) : -1;  // 0065EE22

    f = facet();                                           // 0065EE29..0065EE41
    self->_Result290 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BB528) : -1;  // 0065EE57

    f = facet();                                           // 0065EE5E..0065EE76
    self->_Result280 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_text9BB520) : -1; // 0065EE8C

    f = facet();                                           // 0065EE93..0065EEAB
    self->_Result294 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_label9BB514) : -1; // 0065EEC1

    f = facet();                                           // 0065EEC8..0065EEE0
    self->_Result298 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_label9BB508) : -1; // 0065EEF6

    f = facet();                                           // 0065EEFD..0065EF15
    self->_Result29C =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BE440) : -1;  // 0065EF2B

    f = facet();                                           // 0065EF32..0065EF4A
    self->_Result2A0 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BE434) : -1;  // 0065EF60

    f = facet();                                           // 0065EF67..0065EF7F
    self->_Result2A4 =
        f != 0 ? f->_Vtbl0->_Slot5C(f, g_str9BE420) : -1;  // 0065EF95
}
    }
}
