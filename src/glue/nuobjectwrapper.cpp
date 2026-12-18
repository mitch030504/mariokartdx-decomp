// ---------------------------------------------------------------------------
// nuobjectwrapper.cpp - reconstructed glue sources, group "nuobjectwrapper" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/nuobjectwrapper.h"
namespace mkdx {
    namespace glue {
// 0x0073A940 - nuobjectwrapper__0073A940
// symbol-map: confirmed, thiscall
// member of ..\AppSystem\Sound\NuObjectWrapper.cpp (function-local source path)
// @lift 0073A940
// @this ecx
// @branches 2
// @indirect 1
// @calls 0072EC90, 00739D70, 00838840, 008F15E0, 0076A420
uint32_t nuobjectwrapper__0073A940(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4)
{
    double _fp0;
    double _fp1;
    double _fp2;
    uint32_t esp_after_call18 = guest_undefined();
    uint32_t r22;
    uint32_t esp_unk = guest_undefined();
    (void)in_eax;
    _fp0 = field<uint32_t>(self, 0x5c);
    gmem<uint32_t>(esp_after_call18 + -20) = f2u(_fp0);
    sub_0072EC90(self, self, self, in_edi, in_esi, in_ebx, self, a4);
    sub_00739D70(0, 0x12B, 0);
    sub_00838840(0x236);
    if (gmem<uint32_t>(self + 0xC8 + 4) != 0) {
        r22 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + 0xC8 + 4)) + 8));
        if ((uint8_t)r22 != 0) goto L_0073A9C3;
        _fp0 = gmem<uint32_t>(self + 0x48 + 8);
        _fp0 = -_fp0;
        gmem<uint32_t>(esp_unk - 12 + 8) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(self + 0x48 + 4);
        gmem<uint32_t>(esp_unk - 12 + 4) = f2u(_fp1);
        _fp2 = field<uint32_t>(self, 0x48);
        gmem<uint32_t>(esp_unk - 12) = f2u(_fp2);
        sub_008F15E0();
    }
    return sub_0076A420(self + 0xC8, 0x69F, 0xFFFFFFFF);
    L_0073A9C3:;
}
    }
}
