// ---------------------------------------------------------------------------
// clTitleAnimation.cpp - reconstructed runtime sources, group "clTitleAnimation" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTitleAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00777940 - clTitleAnimation__member_00777940
// @lift 00777940
// @this ecx
// @branches 3
// @indirect 0
uint32_t clTitleAnimation__member_00777940(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t _ct;
    (void)self;
    (void)a0;
    (void)a1;
    (void)a2;
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x6DE5A9EE, 2, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0xAC213F6, 2);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x44DCFE2B, 2);
    _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
    invoke(_ct, 0x4208373A, 2);
    if (field<uint8_t>(in_edi, 0x96) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
        invoke(_ct, 0x22AA0D56, 1);
    }
    if (field<uint8_t>(in_edi, 0x97) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
        invoke(_ct, 0xB6241BB9, 1);
    }
    if (field<uint8_t>(in_edi, 0x98) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_edi, 0x64), 0x14);
        invoke(_ct, 0x3046A832, 1);
    }
    return 0;
}
// 0x007B3AC0 - clTitleAnimation__dtor_009FB3E4
// @lift 007B3AC0
// @this ecx
// @branches 10
// @indirect 0
// @calls 004032B0
uint32_t clTitleAnimation__dtor_009FB3E4(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _jt;
    uint32_t _ct;
    uint32_t r36;
    uint32_t r40;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r41;
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(self, 0x80) == 0) goto L_007B3BC0;
    if (field<uint32_t>(self, 0x8c) - 1 > 3) goto L_007B3B78;
    _jt = gmem<uint32_t>((field<uint32_t>(self, 0x8c) - 1) * 4 + 0x7B3BC4);
    if (_jt != 0x7B3AE8) {
        if (_jt == 0x7B3B07) goto L_007B3B07;
        if (_jt == 0x7B3B3D) goto L_007B3B3D;
        if (_jt == 0x7B3B5C) goto L_007B3B5C;
    return invoke(_jt);
    }
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x1FC721B7, 1);
    field<uint32_t>(self, 0x8c) = 2;
    goto L_007B3B78;
    L_007B3B07:;
    r36 = sub_004032B0(self + 12, 0x1FC721B7);
    if ((uint8_t)r36 != 0) goto L_007B3B78;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x4EEA95AF, field<uint32_t>(self, 0x90));
    field<uint32_t>(self, 0x8c) = 3;
    goto L_007B3B78;
    L_007B3B3D:;
    _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
    invoke(_ct, 0x1FC721B7, 2);
    field<uint32_t>(self, 0x8c) = 4;
    goto L_007B3B78;
    L_007B3B5C:;
    r40 = sub_004032B0(self + 12, 0x1FC721B7);
    if ((uint8_t)r40 == 0) {
        field<uint32_t>(self, 0x8c) = 0;
    }
    if ((uint8_t)(eax_unk & 0xFFFFFF00 | field<uint8_t>(self, 0x96) & 0xFF) != field<uint8_t>(self, 0x97)) {
        if ((uint8_t)(eax_unk & 0xFFFFFF00 | field<uint8_t>(self, 0x96) & 0xFF) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            r41 = invoke(_ct, 0xFECA1A2A, 1);
            field<uint8_t>(self, 0x97) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | field<uint8_t>(self, 0x96) & 0xFF);
            return r41;
        }
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, 0xFECA1A2A, 3);
        field<uint8_t>(self, 0x97) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | field<uint8_t>(self, 0x96) & 0xFF);
    }
    return 0;
    L_007B3B78:;
    L_007B3BC0:;
}
    }
}
