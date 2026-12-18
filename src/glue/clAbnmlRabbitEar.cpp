// ---------------------------------------------------------------------------
// clAbnmlRabbitEar.cpp - reconstructed glue sources, group "clAbnmlRabbitEar" (8 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnmlRabbitEar.h"
#include "mkdx/glue/clAbnmlCndRubs.h"
#include "mkdx/glue/draw.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00647F50 - clAbnmlRabbitEar__vtable_init_00647F50
// symbol-map: class clAbnmlRabbitEar, confirmed, thiscall
// installs the clAbnmlRabbitEar vtable 0x9be23c (constructor/destructor)
// @lift 00647F50
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_00647F50(uint32_t in_eax, uint32_t self, uint32_t d0)
{
    double _fp0;
    _fp0 = 0.0;
    field<uint32_t>(in_eax, 0x4) = self;
    field<uint32_t>(in_eax, 0xc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x10) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x14) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x8) = 0;
    field<uint32_t>(in_eax, 0x1c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x18) = 0;
    field<uint32_t>(in_eax, 0x28) = 0;
    field<uint32_t>(in_eax, 0x2c) = 0;
    field<uint32_t>(in_eax, 0x30) = 0;
    field<uint32_t>(in_eax, 0x34) = 0;
    field<uint32_t>(in_eax, 0x38) = 0;
    field<uint32_t>(in_eax, 0x20) = d0 | 0xFFFFFFFF;
    field<uint32_t>(in_eax, 0x24) = d0 | 0xFFFFFFFF;
    field<uint32_t>(in_eax, 0x3c) = f2u(_fp0);
    gmem<uint32_t>(in_eax) = 0x9BE23C;
    field<uint8_t>(in_eax, 0x40) = 0;
    return in_eax;
}
// 0x00647F90 - clAbnmlRabbitEar__dtor_009BE23C
// symbol-map: class clAbnmlRabbitEar, confirmed, thiscall, 4 args
// vtable slot 0 of clAbnmlRabbitEar (RTTI vftable 0x9be23c)
// @lift 00647F90
// @this ecx
// @branches 1
// @indirect 1
// @calls 006416E0
uint32_t clAbnmlRabbitEar__dtor_009BE23C(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9BE23C;
    sub_006416E0(self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00647FD0 - clAbnmlRabbitEar__vslot2_009BE23C
// symbol-map: class clAbnmlRabbitEar, confirmed, thiscall, 4 args
// vtable slot 2 of clAbnmlRabbitEar (RTTI vftable 0x9be23c)
// @lift 00647FD0
// @this ecx
// @branches 4
// @indirect 0
// @calls 00641850, 00833030, 00677380
uint32_t clAbnmlRabbitEar__vslot2_009BE23C(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    double _fp0;
    double _fp1;
    uint32_t esp_after_call10 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t eax_unk = guest_undefined();
    sub_00641850(self, a0, in_edi, in_esi, a2);
    _fp0 = g_0098CF10;
    gmem<uint32_t>(esp_after_call10 + -4) = f2u(_fp0);
    sub_00833030(ecx_clobber);
    _ft0 = fpu_top;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = _fp0 + g_00A17738;
    field<uint32_t>(self, 0x3c) = f2u(_fp0);
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) != 0) {
    }
    if (field<uint32_t>(eax_unk, 0x300) == 0) {
        if (field<uint32_t>(eax_unk, 0x108) == 0) goto L_0064803A;
        sub_00677380(field<uint32_t>(eax_unk, 0x108), eax_unk + 0x300, field<uint32_t>(eax_unk, 0x108), 0);
    }
    gmem<uint8_t>(eax_unk + 0x300 + 8) = 1;
    L_0064803A:;
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) != 0) {
    }
    _fp0 = 0.0;
    field<uint32_t>(eax_unk, 0x314) = f2u(_fp0);
    _fp1 = g_00A17D58;
    field<uint32_t>(eax_unk, 0x318) = f2u(_fp1);
    return guest_undefined();
}
// 0x00648070 - clAbnmlRabbitEar__vslot3_009BE23C
// symbol-map: class clAbnmlRabbitEar, confirmed, stdcall, 4 args
// vtable slot 3 of clAbnmlRabbitEar (RTTI vftable 0x9be23c)
// @lift 00648070
// @branches 1
// @indirect 0
// @calls 00641D90
uint32_t clAbnmlRabbitEar__vslot3_009BE23C(uint32_t in_esi, uint32_t a1, uint32_t a0)
{
    uint32_t t8;
    sub_00641D90(a0, in_esi, a1);
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) != 0) {
        t8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0x8);
        field<uint8_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0x8), 0x308) = 0;
        return t8;
    }
    g_00000308 = 0;
    return 0;
}
// 0x006480B0 - clAbnmlRabbitEar__vslot12_009BE23C
// symbol-map: class clAbnmlRabbitEar, confirmed, thiscall, 8 args
// vtable slot 12 of clAbnmlRabbitEar (RTTI vftable 0x9be23c)
// @lift 006480B0
// @this ecx
// @branches 8
// @indirect 1
// @calls 00833030, 004B75D0, 00641FD0
uint32_t clAbnmlRabbitEar__vslot12_009BE23C(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    double _fp0;
    double _fp1;
    double _fp2;
    uint32_t fpu_sw;
    uint32_t t20 = guest_undefined();
    uint32_t esp_after_call13 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    if (field<uint32_t>(a1, 0x48c) != 1) {
        if ((int32_t)field<uint32_t>(a1, 0x9c) <= 0) goto L_0064813A;
        _fp0 = field<uint32_t>(self, 0x3c);
        _fp0 = _fp0 - a0;
        a1 = _fp0;
        _fp1 = _fp0;
        field<uint32_t>(self, 0x3c) = f2u(_fp1);
        _fp2 = 0.0;
        fpu_sw = fcompare(_fp2, _fp1);
        if (((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_0064813A;
        field<uint32_t>(a1, 0x810) |= 0x1000000;
        invoke(t20, 0);
        _fp0 = g_0098CF10;
        gmem<uint32_t>(esp_after_call13 + -4) = f2u(_fp0);
        sub_00833030(ecx_clobber);
        _ft0 = fpu_top;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = _fp0 + g_00A17738;
        field<uint32_t>(self, 0x3c) = f2u(_fp0);
        if (field<uint8_t>(a1, 0x348) == 0) goto L_0064813A;
        if (g_00EC2A34 == 0) goto L_0064813A;
        sub_004B75D0(0, g_00EC2A34, 0x1F7);
    }
    if (field<uint8_t>(self, 0x40) == 0) {
        _fp0 = field<uint32_t>(self, 0x14);
        _fp1 = field<uint32_t>(self, 0xc);
        _fp1 = _fp1 + g_00A18070;
        fpu_sw = fcompare(_fp1, _fp0);
        if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_00648179;
        if (field<uint32_t>(field<uint32_t>(a1, 0xd0), 0x4) != 0) {
        }
        _fp0 = g_00A17FC4;
        field<uint32_t>(eax_unk, 0x318) = f2u(_fp0);
        field<uint8_t>(self, 0x40) = 1;
    }
    _fp0 = field<uint32_t>(ebp_unk, 0x8);
    gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
    return sub_00641FD0(self, ecx_unk, a1);
    L_0064813A:;
    L_00648179:;
}
// 0x00833030 - clAbnmlRabbitEar__update
// symbol-map: class clAbnmlRabbitEar, likely, cdecl
// rabbit-ear abnormal effect update: advances the ear animation and its effect state
// @lift 00833030
// @this ecx
// @branches 0
// @indirect 0
uint32_t clAbnmlRabbitEar__update(uint32_t self, uint32_t a0, uint32_t a1)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t _ft0;
    uint32_t v_m8;
    int64_t _n = guest_undefined();
    int32_t _d = guest_undefined();
    double _fp0;
    double _fp1;
    (void)self;
    (void)a1;
    _ft0 = fpu_top;
    ++g_00EAF480;
    g_00A9F294 = g_00A9F298;
    g_00A9F298 = g_00A9F29C;
    g_00A9F2A0 = (int32_t)c >> ((int32_t)c >> g_00A9F2A0 ^ (c << g_00A9F294 ^ g_00A9F294)) ^ g_00A9F2A0 ^ (c << g_00A9F294 ^ g_00A9F294);
    g_00A9F29C = g_00A9F2A0;
    v_m8 = _n % _d;
    _fp0 = _n % _d;
    _fp0 = _fp0 * g_00A179D8;
    _fp0 = _fp0 * a0;
    a0 = _fp0;
    _fp1 = _fp0;
    return _n / _d;
}
// 0x00878190 - clAbnmlRabbitEar__helper_00878190
// symbol-map: class clAbnmlRabbitEar, likely, cdecl
// helper used only by clAbnmlRabbitEar methods (1/1 named callers)
// @lift 00878190
// @this ecx
// @branches 64
// @indirect 0
// @calls 00879CB0, 00879CE0, 00849C90, 008F1BFA, 008F1C00, 005E3EB0, 00838050, 00837CA0, 00412300, 0040F960, 0040F9C0, 00849CB0, 008F1C06, 0087F430, 008C69E3, 008C68A1
uint32_t sub_00878190(uint32_t self, uint32_t in_ebx, uint32_t a10, uint32_t a5, uint32_t a6, uint32_t a27, uint32_t a28, uint32_t a29, uint32_t a32, uint32_t a59, uint32_t a60, uint32_t a61)
{
    uint32_t esp_unk = guest_undefined();
    uint32_t t422;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t424;
    uint32_t t425;
    uint32_t t427;
    uint32_t t428;
    uint32_t t429;
    uint32_t t430;
    uint32_t r431;
    uint32_t esp_after_call103 = guest_undefined();
    uint32_t t434;
    uint32_t t432;
    uint32_t r435;
    uint32_t esp_after_call104 = guest_undefined();
    uint32_t t436;
    uint32_t t438;
    uint32_t t439;
    uint32_t t440;
    uint32_t t441;
    uint32_t r442;
    uint32_t esp_after_call105 = guest_undefined();
    uint32_t t445;
    uint32_t t443;
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t t448;
    uint32_t t447;
    uint32_t fpu_sw;
    uint32_t t450;
    uint32_t t451;
    uint32_t t452;
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t458;
    uint32_t esp_after_call106 = guest_undefined();
    uint32_t esp_after_call107 = guest_undefined();
    uint32_t t461;
    uint32_t esp_after_call108 = guest_undefined();
    uint32_t esp_after_call109 = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t esp_after_call110 = guest_undefined();
    uint32_t t476;
    uint32_t esp_after_call111 = guest_undefined();
    uint32_t r482;
    uint32_t t485;
    uint32_t t486;
    uint32_t t484;
    uint32_t __zf__ = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t r487;
    uint32_t esp_after_call113 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r489;
    uint32_t r491;
    uint32_t esp_after_call116 = guest_undefined();
    uint32_t t492;
    uint32_t t494;
    uint32_t r495;
    uint32_t esp_after_call117 = guest_undefined();
    uint32_t t496;
    uint32_t t498;
    uint32_t r499;
    uint32_t esp_after_call118 = guest_undefined();
    uint32_t t502;
    uint32_t t500;
    uint32_t t503;
    uint32_t t504;
    uint32_t t505;
    uint32_t r506;
    uint32_t esp_after_call120 = guest_undefined();
    uint32_t r508;
    uint32_t r510;
    uint32_t esp_after_call123 = guest_undefined();
    uint32_t t511;
    uint32_t t513;
    uint32_t t514;
    uint32_t r515;
    uint32_t esp_after_call124 = guest_undefined();
    uint32_t t516;
    uint32_t t518;
    uint32_t r519;
    uint32_t esp_after_call125 = guest_undefined();
    uint32_t t520;
    uint32_t t522;
    uint32_t esp_after_call126 = guest_undefined();
    uint32_t r523;
    uint32_t t524;
    uint32_t t525;
    uint32_t t526;
    uint32_t r528;
    uint32_t esp_after_call127 = guest_undefined();
    uint32_t r529;
    uint32_t esp_after_call128 = guest_undefined();
    uint32_t t532;
    uint32_t t530;
    uint32_t t533;
    uint32_t __pf__ = guest_undefined();
    uint32_t esp_after_call129 = guest_undefined();
    uint32_t r535;
    uint32_t esp_after_call130 = guest_undefined();
    uint32_t t538;
    uint32_t t536;
    uint32_t t541;
    uint32_t t542;
    uint32_t esp_after_call131 = guest_undefined();
    uint32_t r547;
    uint32_t esp_after_call132 = guest_undefined();
    uint32_t r551;
    uint32_t esp_after_call133 = guest_undefined();
    uint32_t t554;
    uint32_t t552;
    uint32_t esp_after_call134 = guest_undefined();
    uint32_t r555;
    uint32_t t558;
    uint32_t esp_after_call135 = guest_undefined();
    double _fp0;
    double _fp2;
    double _fp1;
    double _fp3;
    double _fp4;
    double _fp5;
    double _fp7;
    double _fp8;
    double _fp9;
    double _fp11;
    double _fp12;
    double _fp6;
    double _fp13;
    double _fp14;
    double _fp10;
    (void)self;
    (void)in_ebx;
    (void)a10;
    (void)a5;
    (void)a6;
    (void)a27;
    (void)a28;
    (void)a29;
    (void)a32;
    (void)a59;
    (void)a60;
    (void)a61;
    do {
        t422 = field<uint32_t>(esp_unk, 0x18) + field<uint32_t>(esp_unk, 0x18) * 2 + (field<uint32_t>(esp_unk, 0x18) + field<uint32_t>(esp_unk, 0x18) * 2) + (field<uint32_t>(esp_unk, 0x18) + field<uint32_t>(esp_unk, 0x18) * 2 + (field<uint32_t>(esp_unk, 0x18) + field<uint32_t>(esp_unk, 0x18) * 2));
        field<uint32_t>(esp_unk, 0x1c) = field<uint32_t>(esp_unk, 0x18) + field<uint32_t>(esp_unk, 0x18) * 2 + (field<uint32_t>(esp_unk, 0x18) + field<uint32_t>(esp_unk, 0x18) * 2) + (field<uint32_t>(esp_unk, 0x18) + field<uint32_t>(esp_unk, 0x18) * 2 + (field<uint32_t>(esp_unk, 0x18) + field<uint32_t>(esp_unk, 0x18) * 2));
        t424 = t422 + field<uint32_t>(ebx_unk, 0x70);
        t425 = gmem<uint32_t>(t422 + field<uint32_t>(ebx_unk, 0x70) + 0x158);
        field<uint32_t>(esp_unk, 0xf0) = gmem<uint32_t>(t422 + field<uint32_t>(ebx_unk, 0x70) + 0x154);
        t427 = field<uint32_t>(t424, 0x15c);
        field<uint32_t>(esp_unk, 0xf4) = t425;
        t428 = field<uint32_t>(t424, 0x124);
        field<uint32_t>(esp_unk, 0xf8) = t427;
        t429 = field<uint32_t>(t424, 0x12c);
        t430 = field<uint32_t>(t424, 0x128);
        field<uint32_t>(esp_unk, 0x70) = t428;
        field<uint32_t>(esp_unk, 0x78) = t429;
        field<uint32_t>(esp_unk, 0x74) = t430;
        r431 = sub_00879CB0(esp_unk + 0xF0);
        t432 = field<uint32_t>(r431, 0x8);
        t434 = field<uint32_t>(r431, 0x4);
        gmem<uint32_t>(esp_after_call103 + 0xAC) = gmem<uint32_t>(r431);
        gmem<uint32_t>(esp_after_call103 + -4 + 0xB4) = t434;
        gmem<uint32_t>(esp_after_call103 + -4 + 0xB8) = t432;
        r435 = sub_00879CE0(esp_after_call103 + -4 + 0xF4, esp_after_call103 + 0x120);
        t436 = field<uint32_t>(r435, 0x4);
        gmem<uint32_t>(esp_after_call104 + 0x68) = gmem<uint32_t>(r435);
        t438 = field<uint32_t>(r435, 0x8);
        gmem<uint32_t>(esp_after_call104 + 0x6C) = t436;
        t439 = gmem<uint32_t>(r435);
        gmem<uint32_t>(esp_after_call104 + 0x70) = t438;
        t440 = field<uint32_t>(r435, 0x8);
        t441 = field<uint32_t>(r435, 0x4);
        gmem<uint32_t>(esp_after_call104 + 0x28) = t439;
        gmem<uint32_t>(esp_after_call104 + 0x30) = t440;
        gmem<uint32_t>(esp_after_call104 + 4 + 0x28) = t441;
        r442 = sub_00849C90(esp_after_call104 + 4 + 0x180);
        t443 = field<uint32_t>(r442, 0x8);
        t445 = field<uint32_t>(r442, 0x4);
        gmem<uint32_t>(esp_after_call105 + 0x24) = gmem<uint32_t>(r442);
        gmem<uint32_t>(esp_after_call105 + 0x28) = t445;
        gmem<uint32_t>(esp_after_call105 + 0x2C) = t443;
        if ((gmem<uint8_t>(gmem<uint32_t>(esp_after_call105 + 0x7C) + 0x48) & 0x40) != 0) {
            if (gmem<uint32_t>(field<uint32_t>(ebx_unk, 0x70) + field<uint32_t>(esp_unk, 0x18) * 4 + 0x114) != 0) {
                do {
                    if ((edx_unk & ecx_unk) != 0) goto L_008782B4;
                } while (eax_unk + 1 < 0x20);
            }
            if (g_00EAFF74 == 0) {
                if (g_00EAFF78 == 0) goto L_008782D5;
                if (eax_unk < 0) goto L_008782D5;
                if (eax_unk >= g_00EAFF78) goto L_008782D5;
                _fp0 = gmem<uint32_t>(g_00EAFF74 + eax_unk * 4);
            } else {
                _fp0 = 1.0;
            }
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(esp_unk, 0x14) = f2u(_fp0);
            _fp1 = field<uint32_t>(esp_unk, 0x24);
            _fp2 = field<uint32_t>(esp_unk, 0x14);
            _fp3 = _fp2;
            _fp1 = _fp1 * _fp3;
            field<uint32_t>(esp_unk, 0x24) = f2u(_fp1);
            _fp4 = field<uint32_t>(esp_unk, 0x28);
            _fp4 = _fp4 * _fp2;
            field<uint32_t>(esp_unk, 0x28) = f2u(_fp4);
            _fp2 = _fp2 * field<uint32_t>(esp_unk, 0x2c);
            field<uint32_t>(esp_unk, 0x2c) = f2u(_fp2);
        } else {
            _fp0 = 0.0;
            field<uint32_t>(esp_unk, 0xcc) = f2u(_fp0);
            t447 = field<uint32_t>(esp_unk, 0xcc);
            field<uint32_t>(esp_unk, 0xc8) = f2u(_fp0);
            t448 = field<uint32_t>(esp_unk, 0xc8);
            field<uint32_t>(esp_unk, 0xc4) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x24) = field<uint32_t>(esp_unk, 0xc4);
            field<uint32_t>(esp_unk, 0x28) = t448;
            field<uint32_t>(esp_unk, 0x2c) = t447;
        }
        _fp0 = field<uint32_t>(esp_unk, 0x68);
        _fp1 = field<uint32_t>(esp_unk, 0x64);
        _fp2 = field<uint32_t>(esp_unk, 0x6c);
        _fp3 = field<uint32_t>(esp_unk, 0x28);
        _fp4 = field<uint32_t>(esp_unk, 0x24);
        _fp5 = field<uint32_t>(esp_unk, 0x2c);
        _fp6 = _fp5;
        _fp7 = _fp1;
        _fp1 = _fp1 * _fp7;
        _fp8 = _fp0;
        _fp0 = _fp0 * _fp8;
        _fp0 = _fp0 + _fp1;
        _fp9 = _fp2;
        _fp2 = _fp2 * _fp9;
        _fp2 = _fp2 + _fp0;
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp2);
        _fp10 = field<uint32_t>(esp_unk, 0x10);
        _fp11 = _fp3;
        _fp3 = _fp3 * _fp11;
        _fp12 = _fp4;
        _fp4 = _fp4 * _fp12;
        _fp4 = _fp4 + _fp3;
        _fp13 = _fp6;
        _fp6 = _fp6 * _fp13;
        _fp6 = _fp6 + _fp4;
        field<uint32_t>(esp_unk, 0x10) = f2u(_fp6);
        _fp14 = field<uint32_t>(esp_unk, 0x10);
        fpu_sw = fcompare(_fp14, _fp10);
        if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
            _ft0 = _ft0 + 7 & 7;
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = field<uint32_t>(esp_unk, 0x64);
            _fp0 = _fp0 - field<uint32_t>(esp_unk, 0x24);
            field<uint32_t>(esp_unk, 0x64) = f2u(_fp0);
            _fp1 = field<uint32_t>(esp_unk, 0x68);
            _fp1 = _fp1 - field<uint32_t>(esp_unk, 0x28);
            field<uint32_t>(esp_unk, 0x68) = f2u(_fp1);
            _fp2 = field<uint32_t>(esp_unk, 0x6c) - _fp2;
            field<uint32_t>(esp_unk, 0x6c) = f2u(_fp2);
        } else {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = 0.0;
            field<uint32_t>(esp_unk, 0xe4) = f2u(_fp1);
            t450 = field<uint32_t>(esp_unk, 0xe4);
            field<uint32_t>(esp_unk, 0xe8) = f2u(_fp1);
            t451 = field<uint32_t>(esp_unk, 0xe8);
            field<uint32_t>(esp_unk, 0xec) = f2u(_fp1);
            t452 = field<uint32_t>(esp_unk, 0xec);
            field<uint32_t>(esp_unk, 0x24) = t450;
            field<uint32_t>(esp_unk, 0x28) = t451;
            field<uint32_t>(esp_unk, 0x2c) = t452;
        }
        _ft0 = _ft0 + 1 & 7;
        if (!__df__) {
            if (_n) {
                if (esp_unk + 0x1F0 - (edi_unk + 0x1B8) >= _cb && edi_unk + 0x1B8 - (esp_unk + 0x1F0) >= _cb) {
                    guest_memcpy(esp_unk + 0x1F0, edi_unk + 0x1B8, _cb);
                }
                __l_loop456:;
                if (_n) {
                    gmem<uint32_t>(esp_unk + 0x1F0 + _cb) = gmem<uint32_t>(edi_unk + 0x1B8 + _cb);
                    goto __l_loop456;
                }
            }
        }
        __l_loop457:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop457;
        }
        _fp0 = gmem<uint32_t>(ebx_unk + field<uint32_t>(esp_unk, 0x18) * 4 + 0x588);
        _fp0 = _fp0 * g_00A17908;
        t458 = field<uint32_t>(esp_unk, 0x18);
        field<uint32_t>(esp_unk, 0x14) = f2u(_fp0);
        _fp1 = field<uint32_t>(esp_unk, 0x14);
        sub_008F1BFA(t458);
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call106 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call106 + 0x10);
        gmem<uint32_t>(esp_after_call106 + 0x2B0) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call106 + 0x14);
        sub_008F1C00();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call107 + 0x10) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call107 + 0x10);
        t461 = gmem<uint32_t>(esp_after_call107 + 0x18);
        gmem<uint32_t>(esp_after_call107 + 0x10) = f2u(_fp1);
        _fp2 = 0.0;
        gmem<uint32_t>(esp_after_call107 + 0x1E8) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call107 + 0x1E4) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call107 + 0x1E0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call107 + 0x1DC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call107 + 0x1D4) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call107 + 0x1D0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call107 + 0x1CC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call107 + 0x1C8) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call107 + 0x1BC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call107 + 0x1B8) = f2u(_fp2);
        _fp3 = 1.0;
        gmem<uint32_t>(esp_after_call107 + 0x1EC) = f2u(_fp3);
        gmem<uint32_t>(esp_after_call107 + 0x1D8) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(esp_after_call107 + 0x10);
        gmem<uint32_t>(esp_after_call107 + 0x1B0) = f2u(_fp4);
        _fp5 = gmem<uint32_t>(esp_after_call107 + 0x2B0);
        gmem<uint32_t>(esp_after_call107 + 0x1B4) = f2u(_fp5);
        _fp5 = -_fp5;
        gmem<uint32_t>(esp_after_call107 + 0x1C0) = f2u(_fp5);
        gmem<uint32_t>(esp_after_call107 + 0x1C4) = f2u(_fp4);
        if (!__df__) {
            if (_n) {
                if (esp_after_call107 + 0x270 - (esp_after_call107 + 0x1B0) >= _cb && esp_after_call107 + 0x1B0 - (esp_after_call107 + 0x270) >= _cb) {
                    guest_memcpy(esp_after_call107 + 0x270, esp_after_call107 + 0x1B0, _cb);
                }
                __l_loop465:;
                if (_n) {
                    gmem<uint32_t>(esp_after_call107 + 0x270 + _cb) = gmem<uint32_t>(esp_after_call107 + 0x1B0 + _cb);
                    goto __l_loop465;
                }
            }
        }
        __l_loop466:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop466;
        }
        _fp6 = gmem<uint32_t>(ebx_unk + t461 * 4 + 0x598);
        _fp6 = _fp6 * g_00A17908;
        gmem<uint32_t>(esp_after_call107 + 0x14) = f2u(_fp6);
        _fp7 = gmem<uint32_t>(esp_after_call107 + 0x14);
        sub_008F1BFA();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call108 + 0x2B0) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call108 + 0x2B0);
        gmem<uint32_t>(esp_after_call108 + 0x10) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call108 + 0x14);
        sub_008F1C00();
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call109 + 0x2B0) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call109 + 0x2B0);
        gmem<uint32_t>(esp_after_call109 + 0x2B0) = f2u(_fp1);
        _fp2 = 0.0;
        gmem<uint32_t>(esp_after_call109 + 0x1E8) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call109 + 0x1E4) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call109 + 0x1E0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call109 + 0x1DC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call109 + 0x1D4) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call109 + 0x1CC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call109 + 0x1C8) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call109 + 0x1C0) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call109 + 0x1BC) = f2u(_fp2);
        gmem<uint32_t>(esp_after_call109 + 0x1B4) = f2u(_fp2);
        _fp3 = 1.0;
        gmem<uint32_t>(esp_after_call109 + 0x1EC) = f2u(_fp3);
        gmem<uint32_t>(esp_after_call109 + 0x1C4) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(esp_after_call109 + 0x2B0);
        gmem<uint32_t>(esp_after_call109 + 0x1B0) = f2u(_fp4);
        _fp5 = gmem<uint32_t>(esp_after_call109 + 0x10);
        _fp6 = _fp5;
        _fp6 = -_fp6;
        gmem<uint32_t>(esp_after_call109 + 0x1B8) = f2u(_fp6);
        gmem<uint32_t>(esp_after_call109 + 0x1D0) = f2u(_fp5);
        gmem<uint32_t>(esp_after_call109 + 0x1D8) = f2u(_fp4);
        if (!__df__) {
            if (_n) {
                if (esp_after_call109 + 0x230 - (esp_after_call109 + 0x1B0) >= _cb && esp_after_call109 + 0x1B0 - (esp_after_call109 + 0x230) >= _cb) {
                    guest_memcpy(esp_after_call109 + 0x230, esp_after_call109 + 0x1B0, _cb);
                }
                __l_loop472:;
                if (_n) {
                    gmem<uint32_t>(esp_after_call109 + 0x230 + _cb) = gmem<uint32_t>(esp_after_call109 + 0x1B0 + _cb);
                    goto __l_loop472;
                }
            }
        }
        __l_loop473:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop473;
        }
        sub_005E3EB0(esp_after_call109 + 0x270);
        t476 = (c << gmem<uint32_t>(esp_after_call110 + 0x18)) + ebx_unk * 1 + 0xD0;
        gmem<uint32_t>(esp_after_call110 + 0x14) = (c << gmem<uint32_t>(esp_after_call110 + 0x18)) + ebx_unk * 1 + 0xD0;
        if (!__df__) {
            if (_n) {
                if (t476 - (esp_after_call110 + 0x230) >= _cb && esp_after_call110 + 0x230 - t476 >= _cb) {
                    guest_memcpy(t476, esp_after_call110 + 0x230, _cb);
                }
                __l_loop480:;
                if (_n) {
                    gmem<uint32_t>(t476 + _cb) = gmem<uint32_t>(esp_after_call110 + 0x230 + _cb);
                    goto __l_loop480;
                }
            }
        }
        __l_loop481:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop481;
        }
        r482 = sub_005E3EB0(esp_after_call110 + 0x230);
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(esp_after_call111 + 0x74);
        _fp1 = gmem<uint32_t>(esp_after_call111 + 0x70);
        _fp2 = gmem<uint32_t>(esp_after_call111 + 0x78);
        _fp3 = _fp1;
        _fp1 = _fp1 * _fp3;
        _fp4 = _fp0;
        _fp0 = _fp0 * _fp4;
        _fp0 = _fp0 + _fp1;
        _fp2 = _fp2 * _fp2;
        _fp0 = _fp0 + _fp2;
        gmem<uint32_t>(esp_after_call111 + 0x10) = f2u(_fp0);
        _fp5 = gmem<uint32_t>(esp_after_call111 + 0x10);
        _fp6 = 0.0;
        _fp7 = _fp6;
        fpu_sw = fcompare(_fp7, _fp5);
        _fp5 = _fp6;
        if (!parity8((uint8_t)((r482 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) {
            _ft0 = _ft0 + 7 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = 1.0;
            field<uint32_t>(esp_unk, 0xd4) = f2u(_fp0);
            field<uint32_t>(esp_unk, 0x30) = field<uint32_t>(esp_unk, 0xd4);
            t484 = field<uint32_t>(esp_unk, 0x18);
            field<uint32_t>(esp_unk, 0xd8) = f2u(_fp1);
            t485 = field<uint32_t>(esp_unk, 0xd8);
            field<uint32_t>(esp_unk, 0xdc) = f2u(_fp1);
            t486 = field<uint32_t>(esp_unk, 0xdc);
            field<uint32_t>(esp_unk, 0x34) = t485;
            field<uint32_t>(esp_unk, 0x38) = t486;
            if ((int32_t)t484 <= 1) {
                _ft0 = _ft0 + 1 & 7;
                _fp0 = field<uint32_t>(esp_unk, 0x20);
                _fp1 = 0.0;
                fpu_sw = fcompare(_fp1, _fp0);
                if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
                    _ft0 = _ft0 + 6 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                } else {
                    _ft0 = _ft0 + 6 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    fpu_sw = fcompare(_fp0, _fp1);
                    if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_008786BB;
                }
                if (__zf__) {
                    _ft0 = _ft0 + 1 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp0 = _fp0 * g_00A179A8;
                    field<uint32_t>(esp_unk, 0x20) = f2u(_fp0);
                    _fp1 = field<uint32_t>(esp_unk, 0x20);
                }
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                r487 = sub_00838050(ecx_unk);
                sub_005E3EB0(r487);
                _fp0 = gmem<uint32_t>(esp_after_call113 + 0x80);
                _fp0 = _fp0 * g_00A17908;
                gmem<uint32_t>(esp_after_call113 + -4 + 0x2B4) = f2u(_fp0);
                _fp1 = gmem<uint32_t>(esp_after_call113 + -4 + 0x2B4);
                gmem<uint32_t>(esp_after_call113 + -4) = f2u(_fp1);
                r489 = sub_00838050(ecx_clobber);
                sub_005E3EB0(r489);
            }
            r491 = sub_00837CA0(esp_unk + 0x1F0, esp_unk + 0x1F0);
            t492 = field<uint32_t>(r491, 0x4);
            gmem<uint32_t>(esp_after_call116 + 0x88) = gmem<uint32_t>(r491);
            t494 = field<uint32_t>(r491, 0x8);
            gmem<uint32_t>(esp_after_call116 + 0x8C) = t492;
            gmem<uint32_t>(esp_after_call116 + 0x90) = t494;
            r495 = sub_00412300(esp_after_call116 + 0x70);
            t496 = field<uint32_t>(r495, 0x8);
            t498 = field<uint32_t>(r495, 0x4);
            gmem<uint32_t>(esp_after_call117 + 0x54) = gmem<uint32_t>(r495);
            gmem<uint32_t>(esp_after_call117 + 0x5C) = t496;
            gmem<uint32_t>(esp_after_call117 + 0x58) = t498;
            r499 = sub_00849C90(esp_after_call117 + 0x150);
            t500 = field<uint32_t>(r499, 0x8);
            t502 = field<uint32_t>(r499, 0x4);
            gmem<uint32_t>(esp_after_call118 + 0x54) = gmem<uint32_t>(r499);
            gmem<uint32_t>(esp_after_call118 + 0x58) = t502;
            gmem<uint32_t>(esp_after_call118 + 0x5C) = t500;
        } else {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(esp_unk, 0xb8) = f2u(_fp0);
            t503 = field<uint32_t>(esp_unk, 0xb8);
            field<uint32_t>(esp_unk, 0xbc) = f2u(_fp0);
            _fp1 = 1.0;
            t504 = field<uint32_t>(esp_unk, 0xbc);
            field<uint32_t>(esp_unk, 0xc0) = f2u(_fp1);
            field<uint32_t>(esp_unk, 0x30) = t503;
            t505 = field<uint32_t>(esp_unk, 0xc0);
            field<uint32_t>(esp_unk, 0x34) = t504;
            field<uint32_t>(esp_unk, 0x38) = t505;
            if ((int32_t)field<uint32_t>(esp_unk, 0x18) <= 1) {
                _fp0 = field<uint32_t>(esp_unk, 0x20);
                gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                r506 = sub_00838050(ecx_unk);
                sub_005E3EB0(r506);
                _fp0 = gmem<uint32_t>(esp_after_call120 + 0x80);
                _fp0 = _fp0 * g_00A17908;
                gmem<uint32_t>(esp_after_call120 + -4 + 0x2B4) = f2u(_fp0);
                _fp1 = gmem<uint32_t>(esp_after_call120 + -4 + 0x2B4);
                gmem<uint32_t>(esp_after_call120 + -4) = f2u(_fp1);
                r508 = sub_00838050(ecx_clobber);
                sub_005E3EB0(r508);
            }
            r510 = sub_00837CA0(esp_unk + 0x1F0, esp_unk + 0x1F0);
            t511 = field<uint32_t>(r510, 0x4);
            gmem<uint32_t>(esp_after_call123 + 0x54) = gmem<uint32_t>(r510);
            t513 = field<uint32_t>(r510, 0x8);
            gmem<uint32_t>(esp_after_call123 + 0x58) = t511;
            gmem<uint32_t>(esp_after_call123 + 0x5C) = t513;
        }
        _fp0 = gmem<uint32_t>(ebx_unk + field<uint32_t>(esp_unk, 0x18) * 4 + 0xA0);
        t514 = field<uint32_t>(esp_unk, 0x18);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        r515 = sub_0040F960(esp_after_call0 + -4 + 0x58, ecx_unk);
        _fp0 = gmem<uint32_t>(ebx_unk + t514 * 4 + 0x90);
        _fp0 = -_fp0;
        t516 = field<uint32_t>(r515, 0x8);
        t518 = field<uint32_t>(r515, 0x4);
        gmem<uint32_t>(esp_after_call124 + -4 + 0x40) = gmem<uint32_t>(r515);
        gmem<uint32_t>(esp_after_call124 + -4) = f2u(_fp0);
        gmem<uint32_t>(esp_after_call124 + -4 + 0x48) = t516;
        gmem<uint32_t>(esp_after_call124 + -4 + 0x44) = t518;
        r519 = sub_0040F960(esp_after_call124 + -4 + 0x58, gmem<uint32_t>(r515));
        t520 = field<uint32_t>(r519, 0x8);
        t522 = field<uint32_t>(r519, 0x4);
        gmem<uint32_t>(esp_after_call125 + 0xA0) = gmem<uint32_t>(r519);
        gmem<uint32_t>(esp_after_call125 + 0xA8) = t520;
        gmem<uint32_t>(esp_after_call125 + -4 + 0xA8) = t522;
        r523 = sub_0040F9C0(esp_after_call125 + -4 + 0xA4, esp_after_call125 + 0x64);
        _fp0 = gmem<uint32_t>(esp_after_call126 + t514 * 4 + 0x2D4);
        _fp0 = -_fp0;
        t524 = gmem<uint32_t>(r523);
        t525 = gmem<uint32_t>(esp_after_call126 + 0x1C);
        gmem<uint32_t>(esp_after_call126 + 0x14) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call126 + 0x14);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4) = t524;
        gmem<uint32_t>(esp_after_call126 + 0x1C) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call126 + 0x1C);
        t526 = field<uint32_t>(r523, 0x4);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 4) = field<uint32_t>(r523, 0x4);
        _fp3 = _fp2;
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 8) = field<uint32_t>(r523, 0x8);
        _fp3 = _fp3 * gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 4);
        _fp4 = _fp4 * _fp2;
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 4) = f2u(_fp4);
        _fp2 = _fp2 * gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 8);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 8) = f2u(_fp2);
        _fp5 = gmem<uint32_t>(esp_after_call126 + -4 + 0xE4);
        gmem<uint32_t>(esp_after_call126 + -4) = f2u(_fp5);
        r528 = sub_0040F960(esp_after_call126 + -4 + 0x40, t526);
        _fp0 = gmem<uint32_t>(r528);
        _fp0 = _fp0 + gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4) = f2u(_fp0);
        _fp1 = field<uint32_t>(r528, 0x4);
        _fp1 = _fp1 + gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 4);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 4) = f2u(_fp1);
        _fp2 = field<uint32_t>(r528, 0x8);
        _fp2 = _fp2 + gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 8);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 8) = f2u(_fp2);
        _fp3 = gmem<uint32_t>(esp_after_call127 + 0x14);
        gmem<uint32_t>(esp_after_call127 + 0x1C) = f2u(_fp3);
        _fp4 = gmem<uint32_t>(esp_after_call127 + 0x24);
        _fp5 = gmem<uint32_t>(esp_after_call127 + 0x1C);
        _fp6 = _fp5;
        _fp4 = _fp4 * _fp6;
        gmem<uint32_t>(esp_after_call127 + 0x24) = f2u(_fp4);
        _fp7 = gmem<uint32_t>(esp_after_call127 + 0x28);
        _fp7 = _fp7 * _fp5;
        gmem<uint32_t>(esp_after_call127 + 0x28) = f2u(_fp7);
        _fp5 = _fp5 * gmem<uint32_t>(esp_after_call127 + 0x2C);
        gmem<uint32_t>(esp_after_call127 + 0x2C) = f2u(_fp5);
        _fp8 = gmem<uint32_t>(esp_after_call127 + 0x24);
        _fp8 = _fp8 + gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4) = f2u(_fp8);
        _fp9 = gmem<uint32_t>(esp_after_call127 + 0x28);
        _fp9 = _fp9 + gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 4);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 4) = f2u(_fp9);
        _fp10 = gmem<uint32_t>(esp_after_call127 + 0x2C);
        _fp10 = _fp10 + gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 8);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 8) = f2u(_fp10);
        r529 = sub_00849CB0(esp_after_call127 + 0x70);
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4);
        t530 = field<uint32_t>(r529, 0x8);
        t532 = field<uint32_t>(r529, 0x4);
        gmem<uint32_t>(esp_after_call128 + 0x30) = gmem<uint32_t>(r529);
        _fp0 = _fp0 - gmem<uint32_t>(esp_after_call128 + 0x30);
        gmem<uint32_t>(esp_after_call128 + 0x34) = t532;
        gmem<uint32_t>(esp_after_call128 + 0x38) = t530;
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 4);
        _fp1 = _fp1 - gmem<uint32_t>(esp_after_call128 + 0x34);
        t533 = gmem<uint32_t>(esp_after_call128 + 0x18);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 4) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 8);
        _fp2 = _fp2 - gmem<uint32_t>(esp_after_call128 + 0x38);
        gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 8) = f2u(_fp2);
        _fp3 = gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 4);
        _fp4 = gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4);
        _fp5 = gmem<uint32_t>(esp_after_call126 + t525 * 1 + 0x2E4 + 8);
        _fp6 = _fp4;
        _fp4 = _fp4 * _fp6;
        _fp7 = _fp3;
        _fp3 = _fp3 * _fp7;
        _fp3 = _fp3 + _fp4;
        _fp5 = _fp5 * _fp5;
        _fp3 = _fp3 + _fp5;
        gmem<uint32_t>(esp_after_call128 + 0x14) = f2u(_fp3);
        _fp8 = gmem<uint32_t>(esp_after_call128 + t533 * 4 + 0x2C4);
        _fp8 = _fp8 * _fp8;
        gmem<uint64_t>(esp_after_call128 + 0x2B0) = _fp8;
        _fp9 = gmem<uint32_t>(esp_after_call128 + 0x14);
        fpu_sw = fcompare(_fp9, _fp8);
        _fp8 = _fp9;
        if (((uint8_t)((t530 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = _fp0;
            _fp2 = 0.0;
            fpu_sw = fcompare(_fp2, _fp1);
            if (!__pf__) goto L_00878A5F;
            sub_008F1C06();
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint32_t>(esp_after_call129 + 0x1C) = f2u(_fp0);
            _fp1 = gmem<uint32_t>(esp_after_call129 + 0x1C);
            gmem<uint32_t>(esp_after_call129 + 0x14) = f2u(_fp1);
            _fp2 = gmem<uint32_t>(esp_after_call129 + 0x14);
            _fp3 = _fp2;
            _fp4 = 0.0;
            fpu_sw = fcompare(_fp4, _fp3);
            if (__pf__) {
                L_00878A5F:;
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = 0.0;
            } else {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp0 = gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x18) * 4 + 0x2C4) / _fp0;
            }
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp0);
            _fp1 = field<uint32_t>(esp_unk, 0x1c);
            _fp2 = _fp1;
            _fp2 = _fp2 * gmem<uint32_t>(esi_unk);
            gmem<uint32_t>(esi_unk) = f2u(_fp2);
            _fp3 = _fp1;
            _fp3 = _fp3 * field<uint32_t>(esi_unk, 0x4);
            field<uint32_t>(esi_unk, 0x4) = f2u(_fp3);
            _fp1 = _fp1 * field<uint32_t>(esi_unk, 0x8);
            field<uint32_t>(esi_unk, 0x8) = f2u(_fp1);
        } else {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        }
        r535 = sub_00849CB0(esp_unk + 0x88);
        _ft0 = _ft0 + 1 & 7;
        t536 = field<uint32_t>(r535, 0x8);
        t538 = field<uint32_t>(r535, 0x4);
        gmem<uint32_t>(esp_after_call130 + 0x30) = gmem<uint32_t>(r535);
        _fp0 = gmem<uint32_t>(esp_after_call130 + 0x30);
        _fp0 = _fp0 + gmem<uint32_t>(esi_unk);
        gmem<uint32_t>(esp_after_call130 + 0x34) = t538;
        gmem<uint32_t>(esp_after_call130 + 0x38) = t536;
        gmem<uint32_t>(esi_unk) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call130 + 0x34);
        _fp1 = _fp1 + field<uint32_t>(esi_unk, 0x4);
        field<uint32_t>(esi_unk, 0x4) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call130 + 0x38);
        _fp2 = _fp2 + field<uint32_t>(esi_unk, 0x8);
        field<uint32_t>(esi_unk, 0x8) = f2u(_fp2);
        _fp3 = gmem<uint32_t>(esp_after_call130 + 0x10);
        _fp4 = 0.0;
        _fp5 = _fp4;
        fpu_sw = fcompare(_fp5, _fp3);
        _fp3 = _fp4;
        if (__pf__) {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint32_t>(ebx_unk + field<uint32_t>(esp_unk, 0x18) * 4 + 0x80C) = f2u(_fp0);
        } else {
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            t541 = field<uint32_t>(esp_unk, 0xb4);
            t542 = field<uint32_t>(esp_unk, 0xac);
            field<uint32_t>(esp_unk, 0x98) = field<uint32_t>(esp_unk, 0xb0);
            field<uint32_t>(esp_unk, 0x9c) = t541;
            gmem<uint32_t>(esp_after_call0 + -4 + 0x98) = t542;
            sub_0087F430(esp_after_call0 + -4 + 0x4C, esi_unk);
            _fp0 = field<uint32_t>(field<uint32_t>(ebx_unk, 0x6c), 0x1e0);
            _fp0 = _fp0 * field<uint32_t>(esi_unk, 0x4);
            _fp1 = field<uint32_t>(field<uint32_t>(ebx_unk, 0x6c), 0x1dc);
            _fp1 = _fp1 * gmem<uint32_t>(esi_unk);
            _fp0 = _fp0 + _fp1;
            _fp2 = field<uint32_t>(field<uint32_t>(ebx_unk, 0x6c), 0x1e4);
            _fp2 = _fp2 * field<uint32_t>(esi_unk, 0x8);
            _fp0 = _fp0 + _fp2;
            gmem<uint32_t>(ebx_unk + gmem<uint32_t>(esp_after_call131 + 0x18) * 4 + 0x80C) = f2u(_fp0);
        }
        r547 = sub_0040F9C0(esp_after_call0 + -4 + 0xA4, esp_unk + 0x64);
        gmem<uint32_t>(esi_unk) = gmem<uint32_t>(r547);
        field<uint32_t>(esi_unk, 0x4) = field<uint32_t>(r547, 0x4);
        field<uint32_t>(esi_unk, 0x8) = field<uint32_t>(r547, 0x8);
        r551 = sub_00849CB0(esp_after_call132 + 0x70);
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(esi_unk);
        t552 = field<uint32_t>(r551, 0x8);
        t554 = field<uint32_t>(r551, 0x4);
        gmem<uint32_t>(esp_after_call133 + 0x30) = gmem<uint32_t>(r551);
        _fp0 = _fp0 - gmem<uint32_t>(esp_after_call133 + 0x30);
        gmem<uint32_t>(esp_after_call133 + 0x34) = t554;
        gmem<uint32_t>(esp_after_call133 + 0x38) = t552;
        gmem<uint32_t>(esi_unk) = f2u(_fp0);
        _fp1 = field<uint32_t>(esi_unk, 0x4);
        _fp1 = _fp1 - gmem<uint32_t>(esp_after_call133 + 0x34);
        field<uint32_t>(esi_unk, 0x4) = f2u(_fp1);
        _fp2 = field<uint32_t>(esi_unk, 0x8);
        _fp2 = _fp2 - gmem<uint32_t>(esp_after_call133 + 0x38);
        field<uint32_t>(esi_unk, 0x8) = f2u(_fp2);
        _fp3 = field<uint32_t>(esi_unk, 0x4);
        _fp4 = gmem<uint32_t>(esi_unk);
        _fp5 = field<uint32_t>(esi_unk, 0x8);
        _fp6 = _fp4;
        _fp4 = _fp4 * _fp6;
        _fp7 = _fp3;
        _fp3 = _fp3 * _fp7;
        _fp3 = _fp3 + _fp4;
        _fp5 = _fp5 * _fp5;
        _fp3 = _fp3 + _fp5;
        gmem<uint32_t>(esp_after_call133 + 0x14) = f2u(_fp3);
        _fp8 = gmem<uint32_t>(esp_after_call133 + 0x14);
        fpu_sw = fcompare(_fp8, gmem<uint64_t>(esp_after_call133 + 0x2B0));
        if (((uint8_t)((t552 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_00878C87;
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = _fp0;
        _fp2 = 0.0;
        _fp3 = _fp2;
        fpu_sw = fcompare(_fp3, _fp1);
        _fp1 = _fp2;
        if (!__pf__) goto L_00878C36;
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r555 = sub_008F1C06();
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_after_call134 + 0x1C) = f2u(_fp0);
        _fp1 = gmem<uint32_t>(esp_after_call134 + 0x1C);
        gmem<uint32_t>(esp_after_call134 + 0x14) = f2u(_fp1);
        _fp2 = gmem<uint32_t>(esp_after_call134 + 0x14);
        _fp3 = _fp2;
        _fp4 = 0.0;
        _fp5 = _fp4;
        fpu_sw = fcompare(_fp5, _fp3);
        _fp3 = _fp4;
        if (parity8((uint8_t)((r555 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) {
            L_00878C36:;
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = _fp0;
            _fp2 = 0.0;
            L_00878C3C:;
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp1);
            _fp2 = field<uint32_t>(esp_unk, 0x1c);
            _fp3 = _fp2;
            _fp3 = _fp3 * gmem<uint32_t>(esi_unk);
            gmem<uint32_t>(esi_unk) = f2u(_fp3);
            _fp4 = _fp2;
            _fp4 = _fp4 * field<uint32_t>(esi_unk, 0x4);
            field<uint32_t>(esi_unk, 0x4) = f2u(_fp4);
            _fp2 = _fp2 * field<uint32_t>(esi_unk, 0x8);
            field<uint32_t>(esi_unk, 0x8) = f2u(_fp2);
            _fp5 = field<uint32_t>(esp_unk, 0x3c);
            _fp6 = g_00A17D60;
            _fp5 = _fp5 * _fp6;
            field<uint32_t>(esp_unk, 0x3c) = f2u(_fp5);
            _fp7 = field<uint32_t>(esp_unk, 0x40);
            _fp7 = _fp7 * _fp6;
        } else {
            _ft0 = _ft0 + 7 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp0 = gmem<uint32_t>(esp_unk + field<uint32_t>(esp_unk, 0x18) * 4 + 0x2C4);
            _fp1 = _fp0 / _fp1;
            goto L_00878C3C;
            L_00878C87:;
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(ebx_unk + field<uint32_t>(esp_unk, 0x18) * 4 + 0x80);
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp1);
            _fp2 = field<uint32_t>(esp_unk, 0x1c);
            _fp3 = _fp2;
            _fp4 = 0.0;
            _fp5 = _fp4;
            fpu_sw = fcompare(_fp5, _fp3);
            _fp3 = _fp4;
            if (!parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) {
                _ft0 = _ft0 + 7 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = _fp0;
                field<uint32_t>(esp_unk, 0x44) = f2u(_fp1);
                field<uint32_t>(esp_unk, 0x40) = f2u(_fp1);
                field<uint32_t>(esp_unk, 0x3c) = f2u(_fp1);
                goto L_00878CE7;
            }
            _ft0 = _ft0 + 7 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = 1.0;
            _fp1 = _fp0 / _fp1;
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp1);
            _fp3 = field<uint32_t>(esp_unk, 0x1c);
            _fp4 = _fp3;
            _fp4 = _fp4 * field<uint32_t>(esp_unk, 0x3c);
            field<uint32_t>(esp_unk, 0x3c) = f2u(_fp4);
            _fp5 = field<uint32_t>(esp_unk, 0x40);
            _fp5 = _fp5 * _fp3;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        field<uint32_t>(esp_unk, 0x40) = f2u(_fp0);
        _fp1 = _fp1 * field<uint32_t>(esp_unk, 0x44);
        field<uint32_t>(esp_unk, 0x44) = f2u(_fp1);
        L_00878CE7:;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(esp_unk, 0x70);
        _fp2 = _fp1;
        fpu_sw = fcompare(_fp2, _fp0);
        _fp3 = field<uint32_t>(esp_unk, 0x44);
        _fp4 = field<uint32_t>(esp_unk, 0x40);
        _fp5 = field<uint32_t>(esp_unk, 0x3c);
        _fp6 = field<uint32_t>(esp_unk, 0x5c);
        if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) {
            _ft0 = _ft0 + 4 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 4 & 7) * 4);
            _fp0 = field<uint32_t>(esp_unk, 0x74);
            _fp2 = _fp1;
            fpu_sw = fcompare(_fp2, _fp0);
            if (parity8((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) goto L_00878D75;
            _ft0 = _ft0 + 4 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 4 & 7) * 4);
            _fp0 = field<uint32_t>(esp_unk, 0x78);
            _fp2 = _fp1;
            fpu_sw = fcompare(_fp2, _fp0);
            if (parity8((uint8_t)((((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x44)) goto L_00878D75;
            _ft0 = _ft0 + 4 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
            _fp3 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp4 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp6 = gmem<uint32_t>(cpu_st + (_ft0 + 3 & 7) * 4);
            _fp8 = gmem<uint32_t>(cpu_st + (_ft0 + 4 & 7) * 4);
            _fp0 = field<uint32_t>(esp_unk, 0x58);
            _fp0 = _fp0 * _fp1;
            _fp2 = field<uint32_t>(esp_unk, 0x54);
            _fp2 = _fp2 * _fp3;
            _fp0 = _fp0 + _fp2;
            _fp5 = _fp4;
            _fp5 = _fp5 * _fp6;
            _fp0 = _fp0 + _fp5;
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp0);
            _fp7 = field<uint32_t>(esp_unk, 0x1c);
            fpu_sw = fcompare(_fp7, _fp8);
            if (((uint8_t)(((((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) goto L_00878D75;
            _ft0 = _ft0 + 4 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp1 = _fp0;
            _fp3 = _fp2;
            _fp4 = field<uint32_t>(field<uint32_t>(ebx_unk, 0x74), 0x4);
            _fp5 = u2f(g_00EAFF4C);
            fpu_sw = fcompare(_fp5, _fp4);
            if (parity8((uint8_t)((((((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_00878DDF;
            _ft0 = _ft0 + 4 & 7;
            _fp0 = gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90);
            _fp0 = _fp0 * g_00A17EB8;
        } else {
            _ft0 = _ft0 + 4 & 7;
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp4 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
            _fp6 = gmem<uint32_t>(cpu_st + (_ft0 + 3 & 7) * 4);
            _fp0 = gmem<uint32_t>(esi_unk);
            _fp1 = _fp1 + _fp0;
            gmem<uint32_t>(esi_unk) = f2u(_fp1);
            _fp3 = field<uint32_t>(esi_unk, 0x4);
            _fp4 = _fp4 + _fp3;
            field<uint32_t>(esi_unk, 0x4) = f2u(_fp4);
            _fp5 = field<uint32_t>(esi_unk, 0x8);
            _fp6 = _fp6 + _fp5;
            field<uint32_t>(esi_unk, 0x8) = f2u(_fp6);
            _fp7 = gmem<uint32_t>(esi_unk);
            _fp7 = _fp7 - field<uint32_t>(esp_unk, 0x30);
            gmem<uint32_t>(esi_unk) = f2u(_fp7);
            _fp8 = field<uint32_t>(esi_unk, 0x4);
            _fp8 = _fp8 - field<uint32_t>(esp_unk, 0x34);
            field<uint32_t>(esi_unk, 0x4) = f2u(_fp8);
            _fp9 = field<uint32_t>(esi_unk, 0x8);
            _fp9 = _fp9 - field<uint32_t>(esp_unk, 0x38);
            field<uint32_t>(esi_unk, 0x8) = f2u(_fp9);
            _fp10 = field<uint32_t>(esp_unk, 0x58);
            _fp10 = _fp10 * field<uint32_t>(esi_unk, 0x4);
            _fp11 = field<uint32_t>(esp_unk, 0x54);
            _fp11 = _fp11 * gmem<uint32_t>(esi_unk);
            _fp10 = _fp10 + _fp11;
            _fp12 = field<uint32_t>(esi_unk, 0x8);
            _fp2 = _fp2 * _fp12;
            _fp2 = _fp2 + _fp10;
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp2);
            _fp13 = field<uint32_t>(esp_unk, 0x1c);
            _fp13 = _fp13 / g_00A18090;
            _fp13 = _fp13 + gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90);
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90) = f2u(_fp0);
        L_00878DDF:;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(esp_unk + ecx_unk * 4 + 0x2B0) = f2u(_fp0);
        if (ecx_unk > 1) {
            _fp0 = field<uint32_t>(ebx_unk, 0x62c);
            _fp0 = _fp0 * field<uint32_t>(esp_unk, 0x60);
            _fp1 = 0.0;
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
                _ft0 = _ft0 + 6 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = _fp0;
            } else {
                _ft0 = _ft0 + 6 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
                fpu_sw = fcompare(_fp2, gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90));
                _fp3 = gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90);
                if (((uint8_t)(((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                    _ft0 = _ft0 + 6 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp0 = -_fp0;
                }
                _ft0 = _ft0 + 6 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
                field<uint32_t>(esp_unk, 0x10) = f2u(_fp0);
                _fp1 = field<uint32_t>(esp_unk, 0x10);
                fpu_sw = fcompare(_fp1, _fp2);
                if (!parity8((uint8_t)((((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
                    _ft0 = _ft0 + 1 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = _fp0;
                    fpu_sw = fcompare(_fp1, gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90));
                    _fp2 = gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90);
                    if (((uint8_t)(((((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                        _ft0 = _ft0 + 1 & 7;
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _fp0 = -_fp0;
                    }
                    _ft0 = _ft0 + 1 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    field<uint32_t>(esp_unk, 0x10) = f2u(_fp0);
                    _fp1 = field<uint32_t>(esp_unk, 0x10);
                    goto L_00878E59;
                }
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            }
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp0);
            _fp1 = field<uint32_t>(esp_unk, 0x1c);
            L_00878E61:;
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            gmem<uint32_t>(esp_unk + ecx_unk * 4 + 0x2B0) = f2u(_fp0);
            fpu_sw = fcompare(_fp1, gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90));
            _fp2 = gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90);
            if (parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) goto L_00878F1F;
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = _fp1 - _fp0;
        } else {
            t558 = field<uint32_t>(esp_unk, 0x7c);
            field<uint32_t>(field<uint32_t>(esp_unk, 0x7c), 0x48) &= 0xFFF7FFFF;
            _fp0 = field<uint32_t>(ebx_unk, 0x630);
            _fp0 = _fp0 * field<uint32_t>(esp_unk, 0x60);
            _fp1 = 0.0;
            fpu_sw = fcompare(_fp1, _fp0);
            if (((uint8_t)((t558 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                _ft0 = _ft0 + 6 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = _fp0;
                field<uint32_t>(esp_unk, 0x1c) = f2u(_fp1);
                _fp2 = field<uint32_t>(esp_unk, 0x1c);
                goto L_00878E61;
            }
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
            fpu_sw = fcompare(_fp2, gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90));
            _fp3 = gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90);
            if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                _ft0 = _ft0 + 6 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp0 = -_fp0;
            }
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp2 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
            field<uint32_t>(esp_unk, 0x10) = f2u(_fp0);
            _fp1 = field<uint32_t>(esp_unk, 0x10);
            fpu_sw = fcompare(_fp1, _fp2);
            if (!parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) {
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp1 = _fp0;
                fpu_sw = fcompare(_fp1, gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90));
                _fp2 = gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90);
                if (((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
                    _ft0 = _ft0 + 1 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp0 = -_fp0;
                }
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                field<uint32_t>(esp_unk, 0x10) = f2u(_fp0);
                _fp1 = field<uint32_t>(esp_unk, 0x10);
                field<uint32_t>(esp_unk, 0x1c) = f2u(_fp1);
                _fp2 = field<uint32_t>(esp_unk, 0x1c);
                goto L_00878E61;
            }
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
            field<uint32_t>(esp_unk, 0x1c) = f2u(_fp1);
            _fp2 = field<uint32_t>(esp_unk, 0x1c);
            goto L_00878E61;
            L_00878F1F:;
            _ft0 = _ft0 + 7 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 + 2 & 7) * 4);
            _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            _fp0 = _fp0 + _fp1;
        }
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
        gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90) = f2u(_fp1);
        if (ecx_unk < 0) {
            if (field<uint32_t>(esp_unk, 0xd0) == 0) {
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                fpu_sw = fcompare(_fp0, gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90));
                if (((uint8_t)((field<uint32_t>(esp_unk, 0xd0) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_00878F6C;
                _ft0 = _ft0 + 1 & 7;
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90) = f2u(_fp0);
                goto L_00878F6E;
            }
            if (field<uint32_t>(esp_unk, 0xd0) != 1) goto L_00878F6C;
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            fpu_sw = fcompare(_fp0, gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90));
            if (parity8((uint8_t)((field<uint32_t>(esp_unk, 0xd0) & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_00878F6C;
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint32_t>(ebx_unk + ecx_unk * 4 + 0x90) = f2u(_fp0);
        } else {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        }
        field<uint32_t>(esp_unk, 0x18) = ecx_unk + 1;
    } while ((int32_t)(ecx_unk + 1) < 4);
    sub_008C69E3(ecx_unk + 1, esp_after_call0 + -12 + 0x2F0, 12, 4, 0x625D90);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call135 + 0x314) ^ esp_after_call135 + 12);
    L_008782B4:;
    L_008782D5:;
    L_008786BB:;
    L_00878D75:;
    L_00878E59:;
    L_00878F6C:;
    L_00878F6E:;
}
// 0x00878F21 - clAbnmlRabbitEar__member_00878F21
// symbol-map: class clAbnmlRabbitEar, likely, thiscall
// member of clAbnmlRabbitEar inferred from its field signature (no role recovered)
// @lift 00878F21
// @this ecx
// @branches 6
// @indirect 0
// @calls 00878190, 008C69E3, 008C68A1
uint32_t clAbnmlRabbitEar__member_00878F21(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a5, uint32_t a51)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t fpu_sw;
    uint32_t esp_after_call7 = guest_undefined();
    uint32_t esp_after_call8 = guest_undefined();
    double _fp1;
    double _fp0;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    _ft0 = fpu_top;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
    gmem<uint32_t>(in_ebx + self * 4 + 0x90) = f2u(_fp1);
    if (self < 0) {
        if (a51 == 0) {
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            fpu_sw = fcompare(_fp0, gmem<uint32_t>(in_ebx + self * 4 + 0x90));
            if (((uint8_t)((a51 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_00878F6C;
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint32_t>(in_ebx + self * 4 + 0x90) = f2u(_fp0);
            goto L_00878F6E;
        }
        if (a51 != 1) goto L_00878F6C;
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        fpu_sw = fcompare(_fp0, gmem<uint32_t>(in_ebx + self * 4 + 0x90));
        if (parity8((uint8_t)((a51 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 5)) goto L_00878F6C;
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint32_t>(in_ebx + self * 4 + 0x90) = f2u(_fp0);
    } else {
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    a5 = self + 1;
    if ((int32_t)(self + 1) < 4) {
    return sub_00878190(self + 1, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    }
    sub_008C69E3(esp_after_call7 + -12 + 0x2F0, 12, 4, 0x625D90);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call8 + 0x314) ^ esp_after_call8 + 12);
    L_00878F6C:;
    L_00878F6E:;
}
    }
}
