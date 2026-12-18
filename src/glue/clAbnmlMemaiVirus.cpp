// ---------------------------------------------------------------------------
// clAbnmlMemaiVirus.cpp - reconstructed glue sources, group "clAbnmlMemaiVirus" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnmlMemaiVirus.h"
#include "mkdx/glue/clAbnmlCndRubs.h"
namespace mkdx {
    namespace glue {
// 0x00646B50 - clAbnmlMemaiVirus__vslot2_009BE054
// symbol-map: class clAbnmlMemaiVirus, confirmed, thiscall, 4 args
// vtable slot 2 of clAbnmlMemaiVirus (RTTI vftable 0x9be054)
// @lift 00646B50
// @this ecx
// @branches 4
// @indirect 1
// @calls 00641850, 004B75D0, 0066ECE0
uint32_t clAbnmlMemaiVirus__vslot2_009BE054(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t19;
    double _fp0;
    double _fp1;
    sub_00641850(self, a0, in_edi, in_esi, a2);
    invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 0x44), a0);
    if (field<uint8_t>(a0, 0x348) != 0) {
        if ((int32_t)field<uint32_t>(self, 0x24) < 0) {
            if (g_00EC2A34 == 0) {
                sub_004B75D0(0, g_00EC2A34, 0x2A7);
            }
            field<uint32_t>(self, 0x24) = eax_unk;
        }
        if (field<uint32_t>(a0, 0x894) == 0) goto L_00646BBE;
        _fp0 = g_009915B4;
        t19 = field<uint32_t>(a0, 0x894);
        gmem<uint32_t>(esp_unk - 8 + 4) = f2u(_fp0);
        _fp1 = g_00A18808;
        gmem<uint32_t>(esp_unk - 8) = f2u(_fp1);
        sub_0066ECE0(t19);
    }
    return guest_undefined();
    L_00646BBE:;
}
// 0x00646C40 - clAbnmlMemaiVirus__vslot16_009BE054
// symbol-map: class clAbnmlMemaiVirus, confirmed, thiscall, 4 args
// vtable slot 16 of clAbnmlMemaiVirus (RTTI vftable 0x9be054)
// @lift 00646C40
// @this ecx
// @branches 4
// @indirect 1
// @calls 00641850, 004B75D0, 0066ECE0
uint32_t clAbnmlMemaiVirus__vslot16_009BE054(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    double _fp0;
    double _fp1;
    uint32_t t24 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t t27;
    uint32_t v_m8;
    _fp0 = field<uint32_t>(self, 0x14);
    v_m8 = _fp0;
    sub_00641850(self, a0, in_edi, in_esi, self, a2);
    field<uint32_t>(self, 0x14) = f2u(_fp0);
    invoke(t24, a0);
    if (field<uint8_t>(a0, 0x348) != 0) {
        if ((int32_t)field<uint32_t>(self, 0x24) < 0) {
            if (g_00EC2A34 == 0) {
                sub_004B75D0(0, g_00EC2A34, 0x2A7);
            }
            field<uint32_t>(self, 0x24) = eax_unk;
        }
        if (field<uint32_t>(a0, 0x894) == 0) goto L_00646CBB;
        _fp0 = g_009915B4;
        t27 = field<uint32_t>(a0, 0x894);
        gmem<uint32_t>(esp_unk - 8 + 4) = f2u(_fp0);
        _fp1 = g_00A18808;
        gmem<uint32_t>(esp_unk - 8) = f2u(_fp1);
        sub_0066ECE0(t27);
    }
    return guest_undefined();
    L_00646CBB:;
}
// 0x0066ECE0 - helper_clAbnmlMemaiVirus_0066ECE0
// symbol-map: class clAbnmlMemaiVirus, likely, thiscall, 8 args
// helper in the clAbnmlMemaiVirus call-graph cluster
// @lift 0066ECE0
// @this ecx
// @branches 3
// @indirect 0
uint32_t helper_clAbnmlMemaiVirus_0066ECE0(uint32_t in_eax, uint32_t self, uint32_t a0, uint32_t a1)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t fpu_sw;
    uint32_t c = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    double _fp1;
    double _fp0;
    _ft0 = fpu_top;
    _fp0 = 0.0;
    _fp1 = a0;
    fpu_sw = fcompare(_fp1, _fp0);
    _fp0 = _fp1;
    if (((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
    }
    if (c >> field<uint32_t>(self, 0xc) == edx_unk) {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        field<uint32_t>(self, 0x4) = f2u(_fp0);
        if (edx_unk == 0) {
            _fp0 = a1;
            field<uint32_t>(self, 0x8) = f2u(_fp0);
            field<uint32_t>(self, 0xc) = eax_unk | 4;
            return eax_unk | 4;
        }
        field<uint32_t>(self, 0xc) = eax_unk & 0xFFFFFFFB;
        return eax_unk & 0xFFFFFFFB;
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    return field<uint32_t>(self, 0xc);
}
    }
}
