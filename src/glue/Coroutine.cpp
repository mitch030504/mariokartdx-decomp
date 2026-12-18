// ---------------------------------------------------------------------------
// Coroutine.cpp - reconstructed glue sources, group "Coroutine" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Coroutine.h"
#include "mkdx/glue/interface.h"
#include "mkdx/glue/mutex.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0069E690 - coroutine_helper_0069E690
// symbol-map: likely
// Coroutine helper: drives the NBGPGN flow status and scene state save/restore.
// @lift 0069E690
// @this ecx
// @branches 10
// @indirect 0
// @calls 00800130, 008001B0, 007FC3E0, 0071D340, 007FC1D0, 007FC190
uint32_t coroutine_helper_0069E690(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t r22;
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (g_00EB924A != 1) {
        if ((uint8_t)(in_ebx & 0xFFFFFF00 | a0 & 0xFF) != 0) goto L_0069E6F1;
        g_00EB924B = (uint8_t)(in_ebx & 0xFFFFFF00 | a0 & 0xFF);
        if (g_00EAEE6C == 0) goto L_0069E739;
        if (field<uint32_t>(g_00EAEE6C, 0x14) == 0) goto L_0069E739;
        if (field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x10a0) != 0x24) goto L_0069E739;
        r22 = sub_00800130(0x87058538);
        sub_008001B0(0x87058538);
        if (r22 != 1) goto L_0069E730;
        sub_007FC3E0();
    } else {
        if ((uint8_t)(in_ebx & 0xFFFFFF00 | a0 & 0xFF) != 1) goto L_0069E730;
        if (g_00EB924B != 0) goto L_0069E730;
        if (field<uint32_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0x10a0) == 0x24) goto L_0069E739;
        sub_0071D340(14);
        sub_007FC3E0();
        sub_007FC1D0();
        sub_007FC190();
    }
    if (g_00EB924B != 1) {
        L_0069E739:;
        g_00EB924A = (uint8_t)(in_ebx & 0xFFFFFF00 | a0 & 0xFF);
    }
    return guest_undefined();
    L_0069E6F1:;
    L_0069E730:;
}
// 0x006F9830 - Coroutine__helper_006F9830
// symbol-map: likely, cdecl
// helper used only by Coroutine methods (1/1 named callers)
// @lift 006F9830
// @this ecx
// @branches 7
// @indirect 1
uint32_t sub_006F9830(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r30;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a2;
    if (field<uint32_t>(in_edi, 0x44) > 0) {
        --field<uint32_t>(in_edi, 0x44);
    }
    if (field<uint32_t>(in_edi, 0x48) > 0) {
        --field<uint32_t>(in_edi, 0x48);
    }
    v_m8 = gmem<uint32_t>(in_edi + field<uint32_t>(in_edi, 0x4) * 4 + 0x58);
    L_006F9860:;
    if (ebx_unk != field<uint32_t>(in_edi, 0x4)) {
        if (ebx_unk <= 3) {
            r30 = invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(esi_unk + g_00EC373C * 1)) + 4));
            if ((uint8_t)r30 == 0) goto L_006F988A;
            if (gmem<uint32_t>(in_edi + esi_unk * 1 - 0x1211C) == field<uint32_t>(ebp_unk, 0xfffffffc)) goto L_006F98A8;
        }
        if ((int32_t)(esi_unk + 4) < 0x12184) goto L_006F9860;
    return guest_undefined();
    }
    field<uint32_t>(in_edi, 0x14) = field<uint32_t>(in_edi, 0x4);
    return guest_undefined();
    L_006F98A8:;
    field<uint32_t>(in_edi, 0x14) = ebx_unk;
    return guest_undefined();
    L_006F988A:;
}
// 0x007165B0 - Coroutine__dtor_009EDDDC
// symbol-map: class Coroutine, confirmed, thiscall, 4 args
// vtable slot 0 of Coroutine (RTTI vftable 0x9edddc)
// @lift 007165B0
// @this ecx
// @branches 1
// @indirect 1
uint32_t Coroutine__dtor_009EDDDC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0x9EDDDC;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00716D60 - Coroutine__member_00716D60
// symbol-map: class Coroutine, likely, cdecl
// member of Coroutine inferred from its field signature (no role recovered)
// @lift 00716D60
// @this ecx
// @branches 3
// @indirect 0
// @calls 007181F0, 0069E690, 00716DF0, 00716FE0, 00717650, 006F9830, 00718B00
uint32_t Coroutine__member_00716D60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r32;
    sub_007181F0(g_00EC3750, g_00EC3750, g_00A7AF18, in_edi, in_ebx, self);
    if (g_00EAD0D0 == 1) {
        if (field<uint8_t>(g_00EC2A08, 0x15e) == 0) goto L_00716DAF;
        if (field<uint32_t>(g_00EC372C, 0x8) != 4) goto L_00716DAF;
        field<uint32_t>(in_esi, 0x8) = 0;
        field<uint32_t>(in_esi, 0xc) = 0;
        field<uint32_t>(in_esi, 0x10) = 0;
        sub_0069E690(g_00EC372C, 0);
    }
    ++field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x168);
    sub_00716DF0(in_esi);
    sub_00716FE0(in_esi);
    sub_00717650(in_esi);
    sub_006F9830(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    r32 = sub_00718B00(g_00EC373C + 4);
    return r32 & 0xFFFFFF00 | 1;
    L_00716DAF:;
}
// 0x00718510 - Coroutine__vtable_init_00718510
// symbol-map: class Coroutine, confirmed, cdecl
// installs the Coroutine vtable 0x9edddc (constructor/destructor)
// @lift 00718510
// @this ecx
// @branches 0
// @indirect 0
// @calls 006F8F80
uint32_t sub_00718510(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    sub_006F8F80(self, in_esi, in_edi, self);
    field<uint8_t>(in_esi, 0x15f) = 0;
    field<uint32_t>(in_esi, 0x160) = 0;
    field<uint32_t>(in_esi, 0x164) = 0;
    field<uint32_t>(in_esi, 0x168) = 0;
    field<uint8_t>(in_esi, 0x16c) = 0;
    field<uint32_t>(in_esi, 0x150) = in_edi;
    field<uint32_t>(in_esi, 0x17c) = 0;
    field<uint32_t>(in_esi, 0x178) = 0x9EDDDC;
    field<uint32_t>(in_esi, 0x154) = 0;
    field<uint16_t>(in_esi, 0x15c) = 0;
    field<uint8_t>(in_esi, 0x15e) = 0;
    field<uint32_t>(in_esi, 0x158) = 0;
    return in_esi;
}
    }
}
