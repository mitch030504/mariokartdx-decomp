// ---------------------------------------------------------------------------
// msg_batch51.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch51.h"
namespace mkdx {
    namespace stdx {
// @lift 00783300
// @this edi   (this is already in edi; the extent never saves or sets it)
// @class PopupHost51
// @branches 5
// @indirect 9
// @extra 0x0C   (lea-only: the append destination this + 0xC)
void popup_get_qr_swtex_panel_00783300(PopupHost51 *self,
                                       std::uint32_t selector)
{
    self->_Selector8C = selector;                           // 00783306

    switch (selector) {
    case 0:                                                // 0078330F: je
        self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0xBC233684u, 0);
        return;                                            // 0078342B

    case 1:                                                // 00783318: je
        self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0xBC233684u, 0);
        self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0xA37071E2u, 2);
        record20_rgba_append(&self->_FieldC, g_text9F64C0,
                             self->_Ptr90->_Field40);        // 0x004032E0
        return;                                            // 00783414

    case 2: {                                              // 0078331F
        SceneStateEAEE5C *scene =
            reinterpret_cast<SceneStateEAEE5C *>(g_ptrEAEE5C); // 0x00EAEE5C
        std::uint8_t flag = 1;                              // [ebp-1] = 1
        std::int32_t *value = &scene->_Value2778;           // [ebp-8]
        if (scene->_Value2778 > 0 &&                        // 0078333F: jle
            scene->_Value277C > 0)                          // 00783348: jle
            flag = 0;                                      // 0078334A
        self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0xBC233684u, 0);
        self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0xDC9ECB0Du, flag);
        self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0x426D7257u, *value);
        self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0x7A77E05Bu, 0x1E);
        self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0x45AD3497u, 0x1F4);
        self->_Dispatch64._Vtbl0->_Slot14(&self->_Dispatch64, 0xA37071E2u, 3);
        record20_rgba_append(&self->_FieldC, g_text9F64C0,
                             self->_Ptr98->_Field40);        // 0x004032E0
        return;                                            // 00783414
    }

    default:                                               // 0078331F: jne 0x78340F
        return;
    }
}
    }
}
