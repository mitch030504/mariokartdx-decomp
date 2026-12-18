// ---------------------------------------------------------------------------
// clCupSelectAnimation.cpp - reconstructed runtime sources, group "clCupSelectAnimation" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCupSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x0078DA80 - clCupSelectAnimation__dtor_delete_009F9F48
// @lift 0078DA80
// @this ecx
// @branches 1
// @indirect 0
// @calls 0078DAB0
uint32_t clCupSelectAnimation__dtor_delete_009F9F48(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0078DAB0(self, guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0078DAB0 - clCupSelectAnimation__vtable_init_0078DAB0
// @lift 0078DAB0
// @this ecx
// @branches 0
// @indirect 0
// @calls 008C69E3, 0060D900, 00402CD0
uint32_t sub_0078DAB0(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r6;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9F9F48;
    v_m8 = 0;
    sub_008C69E3(a0 + 0xB4, 8, 12, 0x606C50, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x912745, 0xFFFFFFFF, a1);
    a0 = 0x9DAB14;
    v_m8 = 1;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r6 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r6;
}
// 0x00790150 - clCupSelectAnimation__vslot2_009F9F48
// @lift 00790150
// @this ecx
// @branches 3
// @indirect 0
uint32_t clCupSelectAnimation__vslot2_009F9F48(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t r4;
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(self, 0x80) == 0) {
        return in_eax & 0xFFFFFF00;
    }
    L_00790166:;
    _ct = gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk)) + 0x4);
    r4 = invoke(_ct);
    if ((uint8_t)r4 != 0) {
        if ((int32_t)(esi_unk + 1) < 12) goto L_00790166;
        return eax_unk & 0xFFFFFF00 | 1;
    }
    return eax_unk & 0xFFFFFF00;
}
// 0x00790A10 - clCupSelectAnimation__dtor_009F9F48
// @lift 00790A10
// @this ecx
// @branches 14
// @indirect 0
// @calls 00790BE0, 0078EC70, 00790190, 0078FF40
uint32_t clCupSelectAnimation__dtor_009F9F48(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t t49;
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r53;
    uint32_t r54;
    uint32_t ecx_clobber = guest_undefined();
    double _fp0 = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    sub_00790BE0(guest_undefined(), self, in_ebx);
    if (field<uint8_t>(self, 0x80) != 0) {
        if (field<uint8_t>(self, 0xa0) != 0) {
            sub_0078EC70(self);
            if (field<uint32_t>(self, 0x8c) != 0) {
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0xFF7F6F76, 1);
            }
            if (field<uint32_t>(self, 0x8c) != (field<uint8_t>(self, 0xa1) != 0 & 0xFF) * 4 + 3 - 1) {
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, 0x752E7037, 1);
            }
            t49 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
            field<uint8_t>(t49, 0xebd) = 1;
            if (field<uint8_t>(t49, 0x481) == 0) {
                field<uint8_t>(eax_unk, 0x481) = 0;
            } else {
                field<uint8_t>(eax_unk, 0x480) = 1;
                field<uint32_t>(eax_unk, 0x47c) = _fp0;
            }
            field<uint8_t>(self, 0xa0) = 0;
        }
        if ((field<uint32_t>(g_00EAF498, 0x4c) & 0x200) != 0) {
            do {
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, field<uint32_t>(edi_unk, 0xa9c628), 1);
                _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
                invoke(_ct, field<uint32_t>(edi_unk, 0xa9c644), 1);
            } while ((int32_t)(edi_unk + 4) < 0x1C);
        }
        if (g_00EAEE58 != 0) {
            if (field<uint32_t>(g_00EAEE58, 0x3c) == 0x17) goto L_00790B92;
        }
        if (field<uint32_t>(g_00EAEE6C, 0x10) != 3) goto L_00790B92;
        r53 = sub_00790190(g_00EAEE6C);
        if ((uint8_t)r53 == 0) goto L_00790B92;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x20);
        r54 = invoke(_ct, 0x71817E3D);
        if ((uint8_t)r54 != 2) {
            if ((uint8_t)eax_unk != 4) goto L_00790B92;
        }
        if (field<uint8_t>(self, 0xa3) != 0) {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x71817E3D, 1);
        } else {
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, 0x71817E3D, 2);
        }
        sub_0078FF40();
        field<uint8_t>(self, 0xa3) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | field<uint8_t>(self, 0xa3) == 0 & 0xFF);
        L_00790B92:;
    }
    return 0;
}
// 0x00790BE0 - clCupSelectAnimation__helper_00790BE0
// @lift 00790BE0
// @this ecx
// @branches 9
// @indirect 0
uint32_t sub_00790BE0(uint32_t in_eax, uint32_t self, uint32_t a0)
{
    uint32_t _jt;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    (void)self;
    (void)a0;
    if (field<uint32_t>(in_eax, 0x8c) > 6) goto L_00790C44;
    _jt = gmem<uint32_t>(field<uint32_t>(in_eax, 0x8c) * 4 + 0x790C54);
    if (_jt != 0x790BF2) {
        if (_jt == 0x790BFE) goto L_00790BFE;
        if (_jt == 0x790C0A) goto L_00790C0A;
        if (_jt == 0x790C16) goto L_00790C16;
        if (_jt == 0x790C22) goto L_00790C22;
        if (_jt == 0x790C2E) goto L_00790C2E;
        if (_jt == 0x790C3A) goto L_00790C3A;
    return invoke(_jt);
    }
    field<uint32_t>(eax_unk, 0x90) = 0;
    goto L_00790C44;
    L_00790BFE:;
    field<uint32_t>(eax_unk, 0x90) = 1;
    goto L_00790C44;
    L_00790C0A:;
    field<uint32_t>(eax_unk, 0x90) = 2;
    goto L_00790C44;
    L_00790C16:;
    field<uint32_t>(eax_unk, 0x90) = 5;
    goto L_00790C44;
    L_00790C22:;
    field<uint32_t>(eax_unk, 0x90) = 6;
    goto L_00790C44;
    L_00790C2E:;
    field<uint32_t>(eax_unk, 0x90) = 3;
    goto L_00790C44;
    L_00790C3A:;
    field<uint32_t>(eax_unk, 0x90) = 4;
    L_00790C44:;
    if (field<uint8_t>(eax_unk, 0xa1) == 0) {
        field<uint32_t>(eax_unk, 0x90) = ecx_unk;
    }
    return 0;
}
    }
}
