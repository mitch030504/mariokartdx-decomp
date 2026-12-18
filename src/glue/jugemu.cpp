// ---------------------------------------------------------------------------
// jugemu.cpp - reconstructed glue sources, group "jugemu" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/jugemu.h"
namespace mkdx {
    namespace glue {
// 0x006F77E0 - jugemu__006F77E0
// symbol-map: confirmed, thiscall
// member of ..\Game\Misc\Jugemu\Jugemu.cpp (function-local source path)
// @lift 006F77E0
// @this ecx
// @branches 6
// @indirect 0
// @calls 00838050, 008379F0, 005E3EB0, 008386E0, 008C68A1
uint32_t jugemu__006F77E0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esp_after_call15 = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t t41;
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    double _fp0;
    double _fp1;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x4C + 0x48) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x4C;
    _fp0 = field<uint32_t>(self, 0x7c);
    _fp0 = _fp0 * g_00A17908;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x10) = f2u(_fp0);
    _fp1 = gmem<uint32_t>(esp_after_call15 + -16 + 0x10);
    gmem<uint32_t>(esp_after_call15 + -16) = f2u(_fp1);
    sub_00838050(self, self, in_edi, in_esi, in_ebx, a1);
    sub_008379F0(self + 0x70, esp_after_call15 + -16 + 0x14);
    sub_005E3EB0(field<uint32_t>(g_00EAF4B0, 0xee8) + 0x74);
    sub_008386E0(0x123);
    if (field<uint32_t>(self, 0x48) != 0) {
        if (!__df__) {
            if (_n) {
                if (field<uint32_t>(self, 0x48) + 0x44 - (esp_unk + 0x10) >= _cb && esp_unk + 0x10 - (field<uint32_t>(self, 0x48) + 0x44) >= _cb) {
                    t41 = field<uint32_t>(self, 0x48) + 0x44;
                    guest_memcpy(field<uint32_t>(self, 0x48) + 0x44, esp_unk + 0x10, _cb);
                }
                __l_loop42:;
                if (_n) {
                    gmem<uint32_t>(t41 + _cb) = gmem<uint32_t>(esp_unk + 0x10 + _cb);
                    goto __l_loop42;
                }
            }
        }
        __l_loop43:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop43;
        }
    }
    return sub_008C68A1(field<uint32_t>(esp_unk, 0x54) ^ esp_after_call0 + 12);
}
    }
}
