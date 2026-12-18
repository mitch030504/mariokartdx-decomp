// ---------------------------------------------------------------------------
// msg_csm.cpp - reconstructed glue sources, group "msg_csm" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/msg_csm.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00690390 - msg_csm__helper_00690390
// symbol-map: likely
// CSM message helper (stride 0x34).
// @lift 00690390
// @branches 14
// @indirect 0
uint32_t sub_00690390(uint32_t in_ebx, uint32_t in_edi)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    int64_t _p = guest_undefined();
    (void)in_ebx;
    if (in_edi != 0) {
        do {
            if (field<uint32_t>(esi_unk, 0x4) != 0) {
                L_006903B0:;
                if ((uint8_t)(ebx_unk & 0xFFFFFF00 | gmem<uint8_t>(ecx_unk) & 0xFF) != gmem<uint8_t>(edx_unk)) {
                    if ((uint8_t)ebx_unk != 0) {
                        if ((uint8_t)(ebx_unk & 0xFFFFFF00 | field<uint8_t>(ecx_unk, 0x1) & 0xFF) != field<uint8_t>(edx_unk, 0x1)) goto L_006903D0;
                        if ((uint8_t)ebx_unk != 0) goto L_006903B0;
                    }
                }
                if (ecx_unk == 0) goto L_0069041B;
            }
            if (gmem<uint32_t>(esi_unk) != 0) {
                L_006903E1:;
                if ((uint8_t)(ebx_unk & 0xFFFFFF00 | gmem<uint8_t>(ecx_unk) & 0xFF) != gmem<uint8_t>(edx_unk)) {
                    if ((uint8_t)ebx_unk != 0) {
                        if ((uint8_t)(ebx_unk & 0xFFFFFF00 | field<uint8_t>(ecx_unk, 0x1) & 0xFF) != field<uint8_t>(edx_unk, 0x1)) goto L_00690401;
                        if ((uint8_t)ebx_unk != 0) goto L_006903E1;
                    }
                }
                if (ecx_unk == 0) goto L_0069041B;
            }
        } while ((int32_t)(esi_unk + 0x34) < 0xA9A874);
    }
    return 0;
    L_0069041B:;
    return _p + 0xA95970;
    L_006903D0:;
    L_00690401:;
}
// 0x00745AA0 - msg_csm__helper_00745AA0
// symbol-map: likely
// Map-object model setup: strstr's the model name, assigns the std::string, and initializes the
//   PakkunFlowerA decoration record (+0x414/+0x418).
// @lift 00745AA0
// @this ecx
// @branches 21
// @indirect 3
// @calls 00429D30, 00745070, 0072E5E0, 00745E30, 00404BA0, 00746A40, 008C68A1
uint32_t sub_00745AA0(uint32_t self, uint32_t d0, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t82;
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r83;
    uint32_t t84;
    uint32_t r86;
    uint32_t r91;
    uint32_t edx_unk = guest_undefined();
    uint32_t t97;
    uint32_t t99;
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m58;
    uint32_t v_m5C;
    uint32_t v_m60;
    uint32_t v_m68;
    uint32_t v_m51;
    uint32_t v_m64;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    t82 = field<uint32_t>(a0, 0x414);
    v_m58 = a0;
    v_m5C = a1;
    v_m60 = self;
    v_m68 = d0;
    v_m51 = 0;
    v_m64 = 0;
    if (t82 == field<uint32_t>(a0, 0x418)) goto L_00745B69;
    L_00745AF6:;
    do {
    } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
    if (field<uint32_t>(esi_unk, 0x10) >= field<uint32_t>(esi_unk, 0x10)) goto L_00745B14;
    L_00745B14:;
    if (edi_unk < ebx_unk) goto L_00745B1C;
    L_00745B1C:;
    if (field<uint32_t>(esi_unk, 0x14) >= 0x10) {
    }
    r83 = sub_00429D30(field<uint32_t>(ebp_unk, 0xffffffa8), eax_unk);
    if (r83 != 0) goto L_00745B4A;
    if (edi_unk < ebx_unk) goto L_00745B4A;
    if ((eax_unk & 0xFFFFFF00 | edi_unk != ebx_unk & 0xFF) != 0) goto L_00745B4A;
    if (field<uint32_t>(ebp_unk, 0xffffffa4) != eax_unk) {
        L_00745B4A:;
        if (esi_unk + 0x3C != field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffffac), 0x418)) goto L_00745AF6;
    } else {
        t84 = field<uint32_t>(esi_unk, 0x38);
        field<uint8_t>(ebp_unk, 0xffffffb3) = 1;
        field<uint32_t>(ebp_unk, 0xffffffa0) = t84;
    }
    r86 = sub_00745070(field<uint32_t>(field<uint32_t>(ebp_unk, 0xffffff9c), 0x4));
    field<uint32_t>(ebp_unk, 0xffffffac) = r86;
    if (r86 != 0) {
        sub_0072E5E0(field<uint32_t>(ebp_unk, 0xffffffa8), edi_unk);
        if (field<uint8_t>(ebp_unk, 0xffffffb3) != 0) {
            field<uint32_t>(edi_unk, 0xb8) = field<uint32_t>(ebp_unk, 0xffffffa0);
        }
        sub_00745E30(field<uint32_t>(ebp_unk, 0xffffff9c));
        gmem<uint32_t>(ebx_unk + field<uint32_t>(ebx_unk, 0xc) * 4 + 0x10) = edi_unk;
        ++field<uint32_t>(ebx_unk, 0xc);
        field<uint8_t>(ebp_unk, 0xffffffb2) = 0;
        L_00745BC0:;
        r91 = strstr(gmem<uint32_t>(esi_unk), field<uint32_t>(ebp_unk, 0xffffffa8), gmem<uint32_t>(esi_unk));
        if (r91 != 0) {
            if ((int32_t)(esi_unk + 4) < 0xAA5BD0) goto L_00745BC0;
        }
        if (field<uint8_t>(ebp_unk, 0xffffffb3) != 0) goto L_00745CAD;
        if ((uint8_t)eax_unk == 0) goto L_00745CAD;
        field<uint32_t>(ebp_unk, 0xffffffc8) = 15;
        field<uint32_t>(ebp_unk, 0xffffffc4) = 0;
        field<uint8_t>(ebp_unk, 0xffffffb4) = 0;
        field<uint32_t>(ebp_unk, 0xffffffe4) = 15;
        field<uint32_t>(ebp_unk, 0xffffffe0) = 0;
        field<uint8_t>(ebp_unk, 0xffffffd0) = 0;
        field<uint32_t>(ebp_unk, 0xffffffec) = 0;
        field<uint32_t>(ebp_unk, 0xfffffffc) = 0;
        do {
        } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
        sub_00404BA0(ebp_unk - 0x4C, edi_unk, eax_unk - edx_unk);
        if (field<uint32_t>(ebp_unk, 0xffffffa4) != 0) {
            do {
            } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
            sub_00404BA0(ebp_unk - 0x30, field<uint32_t>(ebp_unk, 0xffffffa4), eax_unk - (field<uint32_t>(ebp_unk, 0xffffffa4) + 1));
        }
        field<uint32_t>(ebp_unk, 0xffffffec) = field<uint32_t>(ebp_unk, 0xffffffac);
        sub_00746A40(ebp_unk - 0x4C, ebx_unk + 0x414);
        if (field<uint32_t>(ebp_unk, 0xffffffe4) >= 0x10) {
            t97 = field<uint32_t>(ebp_unk, 0xffffffd0);
            --g_00EAF02C;
            free(t97);
        }
        field<uint32_t>(ebp_unk, 0xffffffe4) = 15;
        field<uint32_t>(ebp_unk, 0xffffffe0) = 0;
        field<uint8_t>(ebp_unk, 0xffffffd0) = 0;
        if (field<uint32_t>(ebp_unk, 0xffffffc8) < 0x10) goto L_00745CAD;
        t99 = field<uint32_t>(ebp_unk, 0xffffffb4);
        --g_00EAF02C;
        free(t99, t99);
    }
    field<uint8_t>(ebx_unk, 0x8) = 0;
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
    L_00745B69:;
    L_00745CAD:;
}
// 0x00745CD0 - msg_csm__helper_00745CD0
// symbol-map: likely
// Creates the PakkunFlowerA vfx resource (clVfxManager__create_resource) and initializes the
//   decoration.
// @lift 00745CD0
// @branches 1
// @indirect 0
// @calls 00745070, 005E5900, 00690390, 00745E30
uint32_t sub_00745CD0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t r19;
    uint32_t esi_unk = guest_undefined();
    uint32_t r20;
    uint32_t r22;
    r19 = sub_00745070(field<uint32_t>(a2, 0x4), in_edi, in_esi, in_ebx, a4);
    if (r19 != 0) {
        r20 = sub_005E5900(a1, g_00EAD0C0, a1, 1, 1, 1);
        field<uint32_t>(esi_unk, 0x14) = field<uint32_t>(a2, 0x1c);
        field<uint32_t>(esi_unk, 0xc) = r20;
        r22 = sub_00690390(guest_undefined(), guest_undefined());
        field<uint32_t>(esi_unk, 0xb4) = r22;
        sub_00745E30(a2);
        gmem<uint32_t>(a0 + field<uint32_t>(a0, 0xc) * 4 + 0x10) = esi_unk;
        ++field<uint32_t>(a0, 0xc);
    }
    field<uint8_t>(a0, 0x8) = 0;
    return guest_undefined();
}
    }
}
