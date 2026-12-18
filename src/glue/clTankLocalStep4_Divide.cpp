// ---------------------------------------------------------------------------
// clTankLocalStep4_Divide.cpp - reconstructed glue sources, group "clTankLocalStep4_Divide" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clTankLocalStep4_Divide.h"
#include "mkdx/glue/clTankLocalStep5_Broke.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x006397E0 - clTankLocalStep4_Divide__vtable_init_006397E0
// symbol-map: class clTankLocalStep4_Divide, confirmed, thiscall, 12 args
// installs the clTankLocalStep4_Divide vtable 0x9bdb94 (constructor/destructor)
// @lift 006397E0
// @branches 0
// @indirect 1
// @calls 006280D0
uint32_t sub_006397E0(uint32_t d0, uint32_t in_esi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    double _fp0;
    double _fp1;
    g_exceptionList = frame - 12;
    _fp0 = a1;
    field<uint32_t>(a0, 0x4) = f2u(_fp0);
    _fp1 = 0.0;
    field<uint8_t>(a0, 0xc) = 0;
    field<uint32_t>(a0, 0x8) = f2u(_fp1);
    field<uint32_t>(a0, 0x10) = 0xFFFFFFFF;
    field<uint32_t>(a0, 0x14) = f2u(_fp1);
    field<uint32_t>(a0, 0x18) = a2;
    field<uint32_t>(a0, 0x1c) = d0;
    v_m8 = 0;
    gmem<uint32_t>(a0) = 0x9BDB94;
    field<uint32_t>(a0, 0x20) = 0;
    field<uint32_t>(a0, 0x24) = 0;
    gmem<uint32_t>(a0 + 0x24 + 4) = 0;
    gmem<uint8_t>(a0 + 0x24 + 8) = 0;
    v_m8 = 1;
    sub_006280D0(field<uint32_t>(a0, 0x1c), g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x8F5553, 0xFFFFFFFF, a4);
    invoke(field<uint32_t>(field<uint32_t>(a0, 0x18), 0x60), field<uint32_t>(a0, 0x1c));
    g_exceptionList = v_m10;
    return a0;
}
// 0x00639870 - table_dispatch_00639870
// symbol-map: class clTankLocalStep4_Divide, likely, thiscall
// address appears in a run of function pointers (indirect dispatch table)
// @lift 00639870
// @this ecx
// @branches 2
// @indirect 0
// @calls 006277D0
uint32_t table_dispatch_00639870(uint32_t self, uint32_t in_esi)
{
    (void)in_esi;
    if (field<uint8_t>(self, 0x2c) != 0) {
        --field<uint32_t>(field<uint32_t>(self, 0x24), 0xc08);
        if ((int32_t)field<uint32_t>(field<uint32_t>(self, 0x24), 0xc08) > 0) goto L_00639893;
        sub_006277D0(self);
    }
    field<uint8_t>(self, 0x2c) = 0;
    return guest_undefined();
    L_00639893:;
}
// 0x006398A0 - clTankLocalStep4_Divide__vslot2_009BDB94
// symbol-map: class clTankLocalStep4_Divide, confirmed, thiscall, 4 args
// vtable slot 2 of clTankLocalStep4_Divide (RTTI vftable 0x9bdb94)
// @lift 006398A0
// @this ecx
// @branches 6
// @indirect 1
// @calls 0063BA80, 004B7D00, 0076A420, 00657390, 00627820
uint32_t clTankLocalStep4_Divide__vslot2_009BDB94(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    double _fp0;
    uint32_t fpu_sw;
    uint32_t r26;
    uint32_t esp_after_call26 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    (void)in_esi;
    _fp0 = field<uint32_t>(self, 0x8);
    fpu_sw = fcompare(_fp0, g_00A17738);
    if (parity8((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
        if (field<uint32_t>(self, 0x20) != 0) goto L_0063994E;
        invoke(field<uint32_t>(field<uint32_t>(self, 0x18), 0x64), field<uint32_t>(self, 0x1c), in_edi);
        r26 = sub_0063BA80();
        if ((uint8_t)r26 != 0) {
            if (field<uint8_t>(field<uint32_t>(self, 0x18), 0x14d) == 0) goto L_00639902;
            if (g_00EC2A34 == 0) goto L_006398FB;
            sub_004B7D00(g_00EC2A34, 0);
        }
        field<uint8_t>(field<uint32_t>(self, 0x18), 0x14d) = 0;
        L_00639902:;
        sub_0076A420(field<uint32_t>(self, 0x1c) + 0xB08, 0x89, 0xFFFFFFFF);
        sub_0076A420(field<uint32_t>(self, 0x1c) + 0xB08, 0x731, 0xFFFFFFFF);
        _fp0 = 1.0;
        gmem<uint32_t>(esp_after_call26 + 12) = f2u(_fp0);
        gmem<uint32_t>(esp_after_call26 + 8) = f2u(_fp0);
        gmem<uint32_t>(esp_after_call26 + 4) = f2u(_fp0);
        gmem<uint32_t>(esp_after_call26) = f2u(_fp0);
        gmem<uint32_t>(esp_after_call26 + -4) = f2u(_fp0);
        sub_00657390(field<uint32_t>(self, 0x1c), field<uint32_t>(self, 0x1c), ecx_clobber);
        ++field<uint32_t>(self, 0x20);
    }
    if (field<uint8_t>(self, 0x2c) != 0) {
        sub_00627820(field<uint32_t>(self, 0x24), field<uint32_t>(self, 0x28));
    }
    return guest_undefined();
    L_006398FB:;
    L_0063994E:;
}
// 0x00639970 - clTankLocalStep4_Divide__dtor_009BDB94
// symbol-map: class clTankLocalStep4_Divide, confirmed, thiscall, 4 args
// vtable slot 0 of clTankLocalStep4_Divide (RTTI vftable 0x9bdb94)
// @lift 00639970
// @this ecx
// @branches 4
// @indirect 1
// @calls 006277D0
uint32_t clTankLocalStep4_Divide__dtor_009BDB94(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0x9BDB94;
    if (field<uint32_t>(self, 0x24) != 0) {
        if (field<uint8_t>(self, 0x2c) == 0) goto L_006399A4;
        --field<uint32_t>(field<uint32_t>(self, 0x24), 0xc08);
        if ((int32_t)field<uint32_t>(field<uint32_t>(self, 0x24), 0xc08) <= 0) {
            sub_006277D0(self);
        }
        field<uint8_t>(self, 0x2c) = 0;
    }
    gmem<uint32_t>(self) = 0x9BDBB4;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
    L_006399A4:;
}
    }
}
