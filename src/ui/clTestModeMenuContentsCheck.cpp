// ---------------------------------------------------------------------------
// clTestModeMenuContentsCheck.cpp - reconstructed runtime sources, group "clTestModeMenuContentsCheck" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clTestModeMenuContentsCheck.h"
namespace mkdx {
    namespace ui {
// 0x00810300 - clTestModeMenuContentsCheck__dtor_delete_00A0FEFC
// @lift 00810300
// @this ecx
// @branches 8
// @indirect 0
// @calls 00807100, 00807290
uint32_t clTestModeMenuContentsCheck__dtor_delete_00A0FEFC(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t _n;
    uint32_t _d = guest_undefined();
    uint32_t phi1;
    uint32_t t35;
    uint32_t t37;
    _n = (field<uint32_t>(g_00EC29C0, 0x4) & 0x80000000 ? 0xFFFFFFFF : 0) << 0x20 | field<uint32_t>(g_00EC29C0, 0x4);
    sub_00807100(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), in_edi, in_esi);
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x4) = (int32_t)(_n / _d - (_n / _d & 0x80000000 ? 0xFFFFFFFF : 0)) >> 1;
    field<uint32_t>(field<uint32_t>(self, 0x4), 0x8) = 2;
    sub_00807290(0x240);
    field<uint32_t>(self, 0x10) = 0;
    field<uint8_t>(self, 0x24) = 0;
    if (g_00EC2A0C == 0) goto L_00810381;
    if (g_00EC2A20 != 0) {
        if (field<uint8_t>(g_00EC2A0C, 0xdad) == 0) goto L_0081037C;
        if (gmem<uint32_t>(gmem<uint32_t>(g_00EC2A20) + 0xAD0) != 1) goto L_0081037C;
        if (g_00EAD0D0 == 0) {
            phi1 = 1;
            goto L_0081037E;
        }
        phi1 = 0;
        L_0081037E:;
        field<uint8_t>(self, 0x24) = (uint8_t)phi1;
    }
    field<uint8_t>(self, 0x25) = 0;
    field<uint32_t>(self, 0x28) = _n / _d | 0xFFFFFFFF;
    field<uint32_t>(self, 0x2c) = _n / _d | 0xFFFFFFFF;
    field<uint32_t>(self, 0x30) = 0;
    field<uint32_t>(self, 0x34) = 0;
    if (gmem<uint8_t>(gmem<uint32_t>(g_00EC2A18) + 0x394) != 0) {
        if (gmem<uint32_t>(gmem<uint32_t>(g_00EC2A18) + 0x3C0) == 1) {
            t35 = gmem<uint32_t>(g_00EC2A18);
            field<uint32_t>(self, 0x2c) = 0x259;
            return t35;
        }
        if (gmem<uint8_t>(gmem<uint32_t>(g_00EC2A18) + 0x399) != 0) {
            t37 = (gmem<uint32_t>(gmem<uint32_t>(g_00EC2A18) + 0x3C0) == 3 & 0xFF) * 4 + 0x25A;
            field<uint32_t>(self, 0x2c) = (gmem<uint32_t>(gmem<uint32_t>(g_00EC2A18) + 0x3C0) == 3 & 0xFF) * 4 + 0x25A;
            return t37;
        }
        field<uint32_t>(self, 0x2c) = _n / _d | 0xFFFFFFFF;
    }
    return 0;
    L_0081037C:;
    L_00810381:;
}
// 0x008103E0 - clTestModeMenuContentsCheck__vslot2_00A0FEFC
// @lift 008103E0
// @this ecx
// @branches 7
// @indirect 0
// @calls 00810440, 00810A10
uint32_t clTestModeMenuContentsCheck__vslot2_00A0FEFC(uint32_t self, uint32_t in_esi)
{
    (void)in_esi;
    if (g_00EAD0C8 == 0) goto L_00810435;
    if (field<uint32_t>(g_00EAD0C8, 0x70) == 0) goto L_00810435;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0xa0), 0x40) == 0) goto L_00810435;
    if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x70), 0x94) == 0) goto L_00810435;
    if (field<uint32_t>(g_00EAD0C8, 0x74) == 0) goto L_00810435;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x74), 0xa0), 0x40) == 0) goto L_00810435;
    if (field<uint32_t>(field<uint32_t>(g_00EAD0C8, 0x74), 0x94) != 0) {
        sub_00810440(field<uint32_t>(g_00EAD0C8, 0x74), self);
        sub_00810A10(self);
    }
    return 0;
    L_00810435:;
}
// 0x0082DBB0 - clTestModeMenuContentsCheck__vtable_init_0082DBB0
// @lift 0082DBB0
// @branches 2
// @indirect 0
// @calls 00830CA0, 008071F0, 00806B50
uint32_t sub_0082DBB0(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r10;
    uint32_t esi_unk = guest_undefined();
    double _fp0 = guest_undefined();
    double _fp1 = guest_undefined();
    r10 = sub_00830CA0(0x38, in_esi);
    if (r10 != 0) {
        sub_008071F0(guest_undefined(), in_edi);
        esi_unk = 0xA0FEFC;
        field<uint32_t>(esi_unk, 0x14) = _fp0;
        field<uint32_t>(esi_unk, 0x18) = _fp1;
        field<uint32_t>(esi_unk, 0x1c) = _fp1;
        if (g_00EAD0C8 != 0) {
            sub_00806B50(esi_unk);
        }
    }
    return 0;
}
    }
}
#include "mkdx/ui/clTestModeMenuTask.h"
