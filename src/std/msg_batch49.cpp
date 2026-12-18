// ---------------------------------------------------------------------------
// msg_batch49.cpp - continuation B04-std (cont-msg15), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch49.h"
namespace mkdx {
    namespace stdx {
// @lift 008B69AF
// @this esi   (thiscall: this arrives in ecx and is copied to esi; ret 8)
// @class CollateObject
// @branches 2
// @indirect 0
void collate_init_008B69AF(CollateObject *self, std::uint32_t arg1,
                           std::uint8_t flag)
{
    (void)arg1;                                            // [ebp+8] is never read
    crt_eh_prolog3_catch_008C6E8F(0x8F1EF3, 0x14);          // 008B69B6 (SEH prolog, scaffolding)

    GuestLconv *lconv =
        static_cast<GuestLconv *>(thunk_localeconv_008C6B34()); // 0x008C6B34
    self->_Field8 = nullptr;                               // 008B69C9
    self->_Field10 = nullptr;                              // 008B69CC
    self->_Field14 = nullptr;                              // 008B69CF

    void *source = flag != 0 ? static_cast<void *>(g_text99CEA0)
                             : static_cast<void *>(lconv->_Grouping8); // 008B69D5
    std::uint32_t local = 0;                                // [ebp-0x20]
    self->_Field8 = operator_new_004BDE10(&local, 0, source); // 0x004BDE10

    local = reinterpret_cast<std::uint32_t>(crt_getcoll_008B3631()); // 0x008B3631
    self->_Field10 = std_maklocstr_008B5F43(&local, 0, g_text9B2338); // 0x008B5F43

    local = reinterpret_cast<std::uint32_t>(crt_getcoll_008B3631()); // 0x008B3631
    self->_Field14 = std_maklocstr_008B5F43(&local, 0, g_text9B2340); // 0x008B5F43

    local = reinterpret_cast<std::uint32_t>(crt_getcoll_008B3631()); // 0x008B3631
    self->_HalfC = static_cast<std::uint16_t>(
        std_maklocchr_008B5F15(&local, 0,
                              static_cast<std::uint8_t>(*lconv->_DecimalPoint0))); // 0x008B5F15

    local = reinterpret_cast<std::uint32_t>(crt_getcoll_008B3631()); // 0x008B3631
    self->_HalfE = static_cast<std::uint16_t>(
        std_maklocchr_008B5F15(&local, 0,
                              static_cast<std::uint8_t>(*lconv->_ThousandsSep4))); // 0x008B5F15

    if (flag != 0) {                                       // 008B6A86: je
        local = reinterpret_cast<std::uint32_t>(crt_getcoll_008B3631()); // 0x008B3631
        self->_HalfC = static_cast<std::uint16_t>(
            std_maklocchr_008B5F15(&local, 0, '.'));        // 008B6A95: push 0x2E

        local = reinterpret_cast<std::uint32_t>(crt_getcoll_008B3631()); // 0x008B3631
        self->_HalfE = static_cast<std::uint16_t>(
            std_maklocchr_008B5F15(&local, 0, ','));        // 008B6AB0: push 0x2C
    }

    security_check_cookie_8C6EFB();                        // 0x008C6EFB (scaffolding)
}
    }
}
