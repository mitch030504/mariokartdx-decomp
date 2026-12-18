// ---------------------------------------------------------------------------
// msg_batch83.cpp - continuation B04-std (cont-msg17), msg group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "mkdx/std/msg_batch83.h"
namespace mkdx {
    namespace stdx {
// @lift 008B6D13
// @this esi   (this arrives in ecx and is copied to esi)
// @class MsgLocaleInfo83
// @extra 0x20 0x24 0x2C   (0x20/0x24 only by lea, 0x2C by lea as a pair)
// @branches 7
// @indirect 0
void construct_008B6D13(MsgLocaleInfo83 *self, std::uint32_t unused8,
                        std::uint8_t flagC)
{
    (void)unused8;                                         // [ebp+8] is never read
    seh_prolog_8C6E8F(8, reinterpret_cast<void *>(0x008F1F0E)); // 008B6D1A (scaffolding)

    PtdObject83 *ptd = static_cast<PtdObject83 *>(helper_8C6B34()); // 008B6D24..008B6D36 (edi)
    self->_Pair2C = crt_getcoll_pair_008B3631();            // 008B6D2C / 008B6D2E (eax, edx)

    self->_Field08 = 0;                                    // 008B6D3C
    self->_Field10 = 0;                                    // 008B6D3F
    self->_Field14 = 0;                                    // 008B6D42
    self->_Field18 = 0;                                    // 008B6D45
    void *alloc = operator_new_004BDE10(ptd->_Size1C);     // 008B6D4E
    self->_Field08 = reinterpret_cast<std::uint32_t>(alloc); // 008B6D5A

    const void *text = self->_Byte28 != 0                 // 008B6D56 / 008B6D5D
        ? ptd->_Field0C                                   // 008B6D5F
        : ptd->_Field10;                                  // 008B6D64
    self->_Field10 = reinterpret_cast<std::uint32_t>(
        std_maklocstr_008B5F43(text, 0, &self->_Pair2C));  // 008B6D6B

    text = ptd->_Byte2E > 4                               // 008B6D76 / 008B6D7F: ja
        ? g_text99CEA0                                    // 008B6D7A
        : ptd->_Field20;                                  // 008B6D81
    self->_Field14 = reinterpret_cast<std::uint32_t>(
        std_maklocstr_008B5F43(text, 0, &self->_Pair2C));  // 008B6D88

    text = ptd->_Byte2F > 4                               // 008B6D93 / 008B6D9C
        ? g_text9B538C                                    // 008B6D97
        : ptd->_Field24;                                  // 008B6D9E
    self->_Field18 = reinterpret_cast<std::uint32_t>(
        std_maklocstr_008B5F43(text, 0, &self->_Pair2C));  // 008B6DA5

    self->_Word0C = static_cast<std::uint16_t>(
        std_maklocchr_008B5F15(*ptd->_Field14, 0, &self->_Pair2C)); // 008B6DBA / 008B6DBF
    self->_Word0E = static_cast<std::uint16_t>(
        std_maklocchr_008B5F15(*ptd->_Field18, 0, &self->_Pair2C)); // 008B6DCD / 008B6DD9

    std::int32_t value = self->_Byte28 != 0               // 008B6DD5 / 008B6DDD
        ? ptd->_Byte28                                   // 008B6DDF
        : ptd->_Byte29;                                  // 008B6DE4
    value = static_cast<std::int8_t>(value);               // 008B6DE7: movsx
    self->_Field1C = value;                                // 008B6DEA
    if (value < 0 || value >= 0x7F)                        // 008B6DEF: js / 008B6DF4: jl
        self->_Field1C = 0;                                // 008B6DF6

    Makpat(self, &self->_Field20,                         // 008B6E0F: ecx = esi
           ptd->_Byte2B, ptd->_Byte2A, ptd->_Byte2E);      // 008B6E08..008B6DFE
    Makpat(self, &self->_Field24,                         // 008B6E2C
           ptd->_Byte2D, ptd->_Byte2C, ptd->_Byte2F);      // 008B6E25..008B6E18

    if (flagC != 0) {                                      // 008B6E31 / 008B6E35
        thunk_memcpy_008C6E50(&self->_Field20, g_ptr9449EC, 4); // 008B6E40
        thunk_memcpy_008C6E50(&self->_Field24, g_ptr9449EC, 4); // 008B6E4B
    }
    security_check_cookie_8C6EFB();                        // 008B6E53 (scaffolding)
}
    }
}
