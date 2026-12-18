// ---------------------------------------------------------------------------
// clItemSelectModeAnimation.cpp - reconstructed runtime sources, group "clItemSelectModeAnimation" (7 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clItemSelectModeAnimation.h"
namespace mkdx {
    namespace ui {
// 0x0079CF60 - clItemSelectModeAnimation__dtor_delete_009FA714
// @lift 0079CF60
// @this ecx
// @branches 1
// @indirect 0
// @calls 0079CF90
uint32_t clItemSelectModeAnimation__dtor_delete_009FA714(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_0079CF90(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0079CF90 - clItemSelectModeAnimation__vtable_init_0079CF90
// @lift 0079CF90
// @this ecx
// @branches 3
// @indirect 0
// @calls 00886790, 0060D900, 00402CD0
uint32_t sub_0079CF90(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t19;
    uint32_t edi_unk = guest_undefined();
    uint32_t _ct;
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m10 = guest_undefined();
    uint32_t r24;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a1;
    (void)a2;
    g_exceptionList = frame - 12;
    a0 = 0x9FA714;
    v_m8 = 0;
    if (field<uint32_t>(a0, 0x84) != 0) {
        t19 = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
        v_m14 = field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38);
        if (t19 > 0) {
            do {
                _ct = field<uint32_t>(field<uint32_t>(edi_unk, 0x58), 0x10);
                invoke(_ct, gmem<uint32_t>(field<uint32_t>(edi_unk, 0x44) + esi_unk * 4), gmem<uint32_t>(field<uint32_t>(edi_unk, 0x40) + esi_unk * 4));
            } while (esi_unk + 1 < field<uint32_t>(field<uint32_t>(a0, 0x84), 0x38));
        }
        sub_00886790();
    }
    a0 = 0x9DAB14;
    v_m8 = 1;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r24 = sub_00402CD0(a0 + 12, a0 + 12);
    g_exceptionList = v_m10;
    return r24;
}
// 0x0079D060 - clItemSelectModeAnimation__member_0079D060
// @lift 0079D060
// @this ecx
// @branches 1
// @indirect 0
// @calls 00885CC0
uint32_t clItemSelectModeAnimation__member_0079D060(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t r34;
    (void)self;
    sub_00885CC0(1, in_esi);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    invoke(_ct, 0xFDB5D84, 0);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    invoke(_ct, 0xC192C598, 0);
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0xd0), 0x213) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
        invoke(_ct, 0x4F3067F8, 0);
    } else {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
        invoke(_ct, 0x4F3067F8, 1);
    }
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    invoke(_ct, 0xF5A3DF72);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    invoke(_ct, 0x29E2C102, 0);
    _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x84), 0x58), 0x14);
    r34 = invoke(_ct, 0xCF77E766, 1);
    field<uint8_t>(in_edi, 0x91) = 1;
    return r34;
}
// 0x0079D140 - helper_clItemSelectModeAnimation_0079D140
// @lift 0079D140
// @branches 3
// @indirect 0
uint32_t helper_clItemSelectModeAnimation_0079D140(uint32_t in_eax, uint32_t in_esi, uint32_t a0)
{
    uint32_t _ct;
    (void)a0;
    if (field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0xd0), 0x213) == 0) goto L_0079D195;
    if (field<uint32_t>(in_eax, 0x8c) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
    return invoke(_ct, 0x8A43FD4F, in_esi);
    }
    if (field<uint32_t>(in_eax, 0x8c) == 1) {
        _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x84), 0x58), 0x14);
        invoke(_ct, 0xD81EC80C, in_esi);
    }
    return 0;
    L_0079D195:;
}
// 0x0079D5B0 - clItemSelectModeAnimation__dtor_009FA714
// @lift 0079D5B0
// @this ecx
// @branches 7
// @indirect 0
// @calls 0079D140
uint32_t clItemSelectModeAnimation__dtor_009FA714(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _ct;
    uint32_t phi1;
    uint32_t t27;
    uint32_t eax_unk = guest_undefined();
    double _fp0 = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) != 0) {
        if (field<uint8_t>(self, 0x90) != 0) {
            if (field<uint32_t>(self, 0x8c) != 0) {
                phi1 = 0x2A1254A7;
            } else {
                if (field<uint32_t>(self, 0x8c) != 1) goto L_0079D5F9;
                phi1 = 0x75D142CE;
            }
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, phi1, 1);
            L_0079D5F9:;
            sub_0079D140();
            t27 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
            field<uint8_t>(t27, 0xebd) = 1;
            if (field<uint8_t>(t27, 0x481) == 0) {
                field<uint8_t>(eax_unk, 0x481) = 0;
            } else {
                field<uint8_t>(eax_unk, 0x480) = 1;
                field<uint32_t>(eax_unk, 0x47c) = _fp0;
            }
            field<uint8_t>(self, 0x90) = 0;
        }
        if (g_00EAF498 == 0) goto L_0079D6A1;
        if ((field<uint32_t>(g_00EAF498, 0x4c) & 0x80000) != 0) {
            field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0xd0), 0x213) = 1;
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, 0x4F3067F8, 0);
            _ct = field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x84), 0x58), 0x14);
            invoke(_ct, 0xF5A3DF72, 1);
            sub_0079D140();
        }
    }
    return 0;
    L_0079D6A1:;
}
// 0x0079D6B0 - get_chain_0079D6B0
// @lift 0079D6B0
// @this ecx
// @branches 0
// @indirect 0
uint32_t get_chain_0079D6B0(uint32_t self)
{
    return field<uint32_t>(self, 0x84) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(self, 0x84), 0x74) & 0xFF;
}
// 0x0079D6E0 - clItemSelectModeAnimation__vslot4_009FA714
// @lift 0079D6E0
// @this ecx
// @branches 2
// @indirect 0
// @calls 00885AD0
uint32_t clItemSelectModeAnimation__vslot4_009FA714(uint32_t self)
{
    if (field<uint8_t>(self, 0x91) == 0) goto L_0079D6FB;
    if (field<uint32_t>(field<uint32_t>(self, 0x84), 0x8) != 0) {
    return sub_00885AD0(self);
    }
    return 0;
    L_0079D6FB:;
}
    }
}
