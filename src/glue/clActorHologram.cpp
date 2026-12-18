// ---------------------------------------------------------------------------
// clActorHologram.cpp - reconstructed glue sources, group "clActorHologram" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clActorHologram.h"
#include "mkdx/glue/clActor.h"
#include "mkdx/glue/nuobjectwrapper.h"
namespace mkdx {
    namespace glue {
// 0x0073A280 - clActorHologram__vtable_init_0073A280
// symbol-map: class clActorHologram, confirmed, cdecl
// installs the clActorHologram vtable 0x9f06ac (constructor/destructor)
// @lift 0073A280
// @branches 0
// @indirect 0
// @calls 00739B40
uint32_t sub_0073A280(uint32_t in_eax, uint32_t in_esi)
{
    double _fp0;
    sub_00739B40(guest_undefined(), guest_undefined(), in_esi, guest_undefined());
    _fp0 = 0.0;
    gmem<uint32_t>(in_eax) = 0x9F06AC;
    field<uint32_t>(in_eax, 0x178) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x174) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x170) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x16c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x168) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x164) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x160) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x15c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x158) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x154) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x150) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x14c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x148) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x144) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x140) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x13c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1b8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1b4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1b0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1ac) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1a8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1a4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1a0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x19c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x198) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x194) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x190) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x18c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x188) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x184) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x180) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x17c) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1f8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1f4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1f0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1ec) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1e8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1e4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1e0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1dc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1d8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1d4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1d0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1cc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1c8) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1c4) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1c0) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x1bc) = f2u(_fp0);
    field<uint32_t>(in_eax, 0x208) = 0;
    field<uint32_t>(in_eax, 0x1fc) = 0;
    field<uint32_t>(in_eax, 0x200) = 0;
    field<uint32_t>(in_eax, 0x204) = 0;
    return in_eax;
}
// 0x0073A400 - clActorHologram__vtable_init_0073A400
// symbol-map: class clActorHologram, confirmed, thiscall
// installs the clActorHologram vtable 0x9f06ac (constructor/destructor)
// @lift 0073A400
// @this ecx
// @branches 2
// @indirect 1
// @calls 00739C70
uint32_t sub_0073A400(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r10;
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0x9F06AC;
    v_m8 = 0;
    do {
        if (gmem<uint32_t>(esi_unk) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
            gmem<uint32_t>(esi_unk) = 0;
        }
    } while (edi_unk - 1 != 0);
    field<uint32_t>(ebp_unk, 0xfffffffc) = 0xFFFFFFFF;
    r10 = sub_00739C70(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r10;
}
// 0x0073A5D0 - helper_clActorHologram_0073A5D0
// symbol-map: class clActorHologram, likely, thiscall, 8 args
// helper in the clActorHologram call-graph cluster
// @lift 0073A5D0
// @this ecx
// @branches 4
// @indirect 4
uint32_t helper_clActorHologram_0073A5D0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1)
{
    double _fp0;
    uint32_t t35;
    uint32_t t36 = guest_undefined();
    uint32_t t41;
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t43;
    uint32_t v_m10;
    _fp0 = a0;
    field<uint32_t>(self, 0x208) = in_eax;
    t35 = gmem<uint32_t>(self + in_eax * 4 + 0x1FC);
    v_m10 = _fp0;
    invoke(t36, gmem<uint32_t>(self + in_eax * 4 + 0x1FC), in_edi, in_esi, a5);
    invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self + field<uint32_t>(self, 0x208) * 4 + 0x1FC)) + 0x18), a1);
    if (field<uint32_t>(self, 0x8) != 0) {
        if (field<uint8_t>(field<uint32_t>(self, 0x8), 0x19) != 0) {
            t41 = field<uint32_t>(self, 0x8);
            field<uint8_t>(field<uint32_t>(self, 0x8), 0x19) = 0;
            if (field<uint32_t>(t41, 0x8) == 0) goto L_0073A63E;
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
            field<uint32_t>(edi_unk, 0x8) = 0;
        }
        t43 = gmem<uint32_t>(edi_unk);
        field<uint32_t>(edi_unk, 0x8) = esi_unk;
        if (t43 == 0) goto L_0073A64F;
        invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x48), esi_unk);
    }
    return guest_undefined();
    L_0073A63E:;
    L_0073A64F:;
}
// 0x0073A660 - racemapobj_kameck__0073A660
// symbol-map: class clActorHologram, confirmed, thiscall, 4 args
// member of ..\Game\Race\Map\Objects\RaceMapObj_Kameck.cpp (function-local source path)
// @lift 0073A660
// @this ecx
// @branches 7
// @indirect 6
// @calls 00410140, 008F1BDC, 00838050, 008386E0, 00837AF0, 0072EC90, 0073A5D0, 005E3880, 0072EBA0, 005E3AE0, 008C68A1
uint32_t racemapobj_kameck__0073A660(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r67;
    uint32_t fpu_top = guest_undefined();
    uint32_t esp_after_call53 = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t esp_after_call54 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t esp_after_call55 = guest_undefined();
    uint32_t r72;
    uint32_t esp_after_call57 = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t75;
    uint32_t t74 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t esp_after_call60 = guest_undefined();
    uint32_t esp_after_call61 = guest_undefined();
    uint32_t r80;
    uint32_t fpu_sw;
    uint32_t esp_after_call63 = guest_undefined();
    uint32_t esp_after_call64 = guest_undefined();
    uint32_t r83;
    uint32_t esp_after_call67 = guest_undefined();
    double _fp0;
    double _fp1;
    double _fp2;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    gmem<uint32_t>((frame - 4 & 0xFFFFFFF8) - 0x5C + 0x58) = g_00A57ABC ^ (frame - 4 & 0xFFFFFFF8) - 0x5C;
    if (field<uint32_t>(self, 0xc4) != 0) {
        if (g_00EAEE90 != 0) {
            r67 = invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EAEE90) + 0x20));
            sub_00410140(self + 0x48, r67 + 0x354);
            _ft0 = fpu_top;
            _fp0 = gmem<uint32_t>(esp_after_call53 + 0x10);
            _fp1 = gmem<uint32_t>(esp_after_call53 + 0x18);
            sub_008F1BDC();
            _ft0 = _ft0 + 6 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint32_t>(esp_after_call54 + 0x10) = f2u(_fp0);
            _fp1 = gmem<uint32_t>(esp_after_call54 + 0x10);
            gmem<uint32_t>(esp_after_call54 + -4) = f2u(_fp1);
            sub_00838050(ecx_clobber);
            _fp0 = field<uint32_t>(self, 0x48);
            gmem<uint32_t>(esp_after_call55 + 0x54) = f2u(_fp0);
            _fp1 = field<uint32_t>(self, 0x4c);
            gmem<uint32_t>(esp_after_call55 + -4 + 0x58) = f2u(_fp1);
            _fp2 = field<uint32_t>(self, 0x50);
            gmem<uint32_t>(esp_after_call55 + -4 + 0x5C) = f2u(_fp2);
            sub_008386E0(0x2BE);
            r72 = sub_00837AF0();
            _fp0 = gmem<uint32_t>(r72);
            gmem<uint32_t>(esp_after_call57 + -4) = f2u(_fp0);
            sub_0072EC90(self, ecx_clobber);
        }
        _fp0 = a0;
        t75 = gmem<uint32_t>(self + field<uint32_t>(self, 0x208) * 4 + 0x1FC);
        gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
        invoke(t74, ecx_unk, 0);
        if (field<uint32_t>(self, 0x208) == 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x38));
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            gmem<uint64_t>(esp_after_call60 + 0x10) = _fp0;
            r80 = invoke(gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x34));
            _ft0 = _ft0 + 1 & 7;
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            fpu_sw = fcompare(_fp0, gmem<uint64_t>(esp_after_call61 + 0x10));
            if (((uint8_t)((r80 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_0073A776;
            _fp0 = 0.0;
            gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
            sub_0073A5D0(self, ecx_clobber, 1);
        }
        if (field<uint32_t>(self, 0x208) != 2) goto L_0073A7C1;
        invoke(gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x38));
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        gmem<uint64_t>(esp_after_call63 + 0x10) = _fp0;
        r83 = invoke(gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x34));
        _ft0 = _ft0 + 1 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        fpu_sw = fcompare(_fp0, gmem<uint64_t>(esp_after_call64 + 0x10));
        if (((uint8_t)((r83 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 1) != 0) goto L_0073A7C1;
        sub_005E3880(field<uint32_t>(self, 0xc0), field<uint32_t>(self, 0xc0));
        if (field<uint32_t>(self, 0x8) != 0) {
            field<uint8_t>(field<uint32_t>(self, 0x8), 0x18) = 0;
        }
        field<uint32_t>(self, 0xc4) = 0;
    }
    _fp0 = a0;
    gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
    sub_0072EBA0(self, ecx_unk, 1);
    sub_005E3AE0(field<uint32_t>(self, 0xc0));
    return sub_008C68A1(gmem<uint32_t>(esp_after_call67 + 0x64) ^ esp_after_call67 + 12);
    L_0073A776:;
    L_0073A7C1:;
}
// 0x0073A7F0 - table_dispatch_0073A7F0
// symbol-map: class clActorHologram, likely, thiscall
// address appears in a run of function pointers (indirect dispatch table)
// @lift 0073A7F0
// @this ecx
// @branches 0
// @indirect 0
// @calls 0072EC90, 008EF8D0
uint32_t table_dispatch_0073A7F0(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    double _fp0;
    uint64_t _n = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t r6;
    uint32_t v_mC;
    _fp0 = 1.0;
    v_mC = _fp0;
    sub_0072EC90(self, self, self, in_edi, in_esi);
    _d = field<uint32_t>(self, 0xa8);
    gmem<uint32_t>(field<uint32_t>(self, 0xa4) + _n / _d * 4) |= c << 1;
    r6 = sub_008EF8D0(_n % _d);
    gmem<uint8_t>(self + 0xC8 + 0x28) = 1;
    gmem<uint32_t>(self + 0xC8 + 0x30) = 1;
    return r6;
}
// 0x0073A870 - clActorHologram__vslot13_009F06AC
// symbol-map: class clActorHologram, confirmed, thiscall, 4 args
// vtable slot 13 of clActorHologram (RTTI vftable 0x9f06ac)
// @lift 0073A870
// @this ecx
// @branches 7
// @indirect 1
// @calls 0073A940, 0073A5D0, 00739D70
uint32_t clActorHologram__vslot13_009F06AC(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t _jt;
    uint32_t r26;
    uint32_t r27;
    uint32_t r28;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t30;
    double _fp0;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (a0 - 5 <= 4) {
        _jt = gmem<uint32_t>((a0 - 5) * 4 + 0x73A920);
        if (_jt != 0x73A88D) {
            if (_jt == 0x73A8A0) goto L_0073A8A0;
            if (_jt == 0x73A8B6) goto L_0073A8B6;
            if (_jt == 0x73A8CC) goto L_0073A8CC;
            if (_jt == 0x73A8F2) goto L_0073A8F2;
    return invoke(_jt, a0);
        }
        r26 = sub_0073A940();
        field<uint32_t>(self, 0xc4) = a0;
        return r26;
        L_0073A8A0:;
        r27 = sub_0073A940();
        field<uint32_t>(self, 0xc4) = a0;
        return r27;
        L_0073A8B6:;
        r28 = sub_0073A940();
        field<uint32_t>(self, 0xc4) = a0;
        return r28;
        L_0073A8CC:;
        _fp0 = 0.0;
        gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
        sub_0073A5D0(ecx_unk, 0);
        if (field<uint32_t>(self, 0x8) != 0) {
            t30 = field<uint32_t>(self, 0x8);
            field<uint8_t>(field<uint32_t>(self, 0x8), 0x18) = 1;
            field<uint32_t>(self, 0xc4) = a0;
            return t30;
            L_0073A8F2:;
            _fp0 = 0.0;
            gmem<uint32_t>(esp_after_call0 + -8) = f2u(_fp0);
            sub_0073A5D0(ecx_unk, 0);
            sub_00739D70(0, 0x12C, 0);
        }
        field<uint32_t>(self, 0xc4) = a0;
    }
    return guest_undefined();
}
    }
}
