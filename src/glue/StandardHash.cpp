// ---------------------------------------------------------------------------
// StandardHash.cpp - reconstructed glue sources, group "StandardHash" (13 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/StandardHash.h"
#include "mkdx/glue/length_error.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008A6610 - StandardHash__vtable_init_008A6610
// symbol-map: class StandardHash, confirmed, thiscall
// installs the StandardHash vtable 0xa16984 (constructor/destructor)
// @lift 008A6610
// @this ecx
// @branches 2
// @indirect 0
// @calls 00830CA0, 00402280, 008C6E44
uint32_t sub_008A6610(uint32_t self, uint32_t in_esi, uint32_t a1)
{
    uint32_t r34;
    uint32_t eax_unk = guest_undefined();
    uint32_t t36;
    uint32_t t37;
    uint32_t r39;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    (void)a1;
    gmem<uint32_t>(self) = 0xA16984;
    field<uint32_t>(self, 0xc) = 0;
    r34 = sub_00830CA0(self, 0x18, in_esi);
    if (r34 != 0) {
        field<uint32_t>(self, 0x8) = eax_unk;
        gmem<uint32_t>(eax_unk) = eax_unk;
        field<uint32_t>(field<uint32_t>(self, 0x8), 0x4) = field<uint32_t>(self, 0x8);
        t36 = field<uint32_t>(self, 0x8);
        field<uint32_t>(field<uint32_t>(self, 0x8), 0x8) = field<uint32_t>(self, 0x8);
        t37 = field<uint32_t>(self, 0x8);
        field<uint8_t>(field<uint32_t>(self, 0x8), 0x14) = (uint8_t)(t36 & 0xFFFFFF00 | 1);
        field<uint8_t>(field<uint32_t>(self, 0x8), 0x15) = (uint8_t)(t36 & 0xFFFFFF00 | 1);
        field<uint32_t>(self, 0x18) = 0;
        r39 = sub_00830CA0(t37, 0x24);
        if (r39 != 0) {
            field<uint32_t>(self, 0x14) = eax_unk;
            gmem<uint32_t>(eax_unk) = eax_unk;
            field<uint32_t>(field<uint32_t>(self, 0x14), 0x4) = field<uint32_t>(self, 0x14);
            return self;
        }
        sub_00402280(frame - 12, 0);
        sub_008C6E44(frame - 12, 0xA32608);
    }
    sub_00402280(frame - 12, 0);
    sub_008C6E44(frame - 12, frame - 12, 0xA32608);
}
// 0x008A66B0 - StandardHash__dtor_00A16984
// symbol-map: class StandardHash, confirmed, thiscall, 4 args
// vtable slot 0 of StandardHash (RTTI vftable 0xa16984)
// @lift 008A66B0
// @this ecx
// @branches 1
// @indirect 1
// @calls 008A6710
uint32_t StandardHash__dtor_00A16984(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_008A6710(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x008A6710 - StandardHash__vtable_init_008A6710
// symbol-map: class StandardHash, confirmed, thiscall
// installs the StandardHash vtable 0xa16984 (constructor/destructor)
// @lift 008A6710
// @this ecx
// @branches 0
// @indirect 2
// @calls 008A6A50, 00891470
uint32_t sub_008A6710(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1)
{
    uint32_t t8;
    uint32_t t11;
    uint32_t r12;
    (void)a0;
    (void)a1;
    gmem<uint32_t>(self) = 0xA16984;
    sub_008A6A50(self, self + 0x14, in_edi, in_esi, in_ebx, self, a2);
    t8 = field<uint32_t>(self, 0x14);
    --g_00EAF02C;
    free(t8);
    sub_00891470(field<uint32_t>(self, 0x8), field<uint32_t>(self, 0x8), field<uint32_t>(self, 0x8));
    t11 = gmem<uint32_t>(self + 4 + 4);
    --g_00EAF02C;
    r12 = free(t11, t11);
    gmem<uint32_t>(self) = 0xA16968;
    return r12;
}
// 0x008A6770 - StandardHash__dtor_delete_00A16984
// symbol-map: class StandardHash, confirmed, thiscall, 8 args
// vtable slot 1 of StandardHash (RTTI vftable 0xa16984)
// @lift 008A6770
// @this ecx
// @branches 3
// @indirect 1
// @calls 004100B0, 008A6CD0, 008B2BC6, 0040FAD0, 008A6940, 008C68A1
uint32_t StandardHash__dtor_delete_00A16984(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r31;
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t35;
    uint32_t r39;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m28;
    (void)a3;
    v_m8 = g_00A57ABC ^ frame;
    r31 = invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 0x10), a0, in_edi, in_esi);
    if ((uint8_t)r31 == 0) {
        sub_004100B0(frame - 0x20, a0);
        sub_008A6CD0(field<uint32_t>(field<uint32_t>(self, 0x14), 0x4), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(self, 0x14), field<uint32_t>(field<uint32_t>(self, 0x14), 0x4), frame - 0x20);
        if (0x9249248 - field<uint32_t>(self, 0x18) < 1) {
            sub_008B2BC6(field<uint32_t>(self, 0x18), guest_undefined(), guest_undefined(), 0x99C778);
        }
        t35 = field<uint32_t>(self, 0x14);
        field<uint32_t>(self, 0x18) = ecx_unk + 1;
        field<uint32_t>(t35, 0x4) = eax_unk;
        field<uint32_t>(eax_unk, 0x4) = eax_unk;
        sub_0040FAD0(frame - 0x20);
        if (gmem<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x14), 0x4) + 8 + 0x14) < 8) goto L_008A67EB;
        L_008A67EB:;
        v_m28 = eax_unk;
        r39 = sub_008A6940(frame - 0x24, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), frame - 0x24);
        gmem<uint32_t>(r39) = a1;
    }
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffffc) ^ ebp_unk);
}
// 0x008A6820 - StandardHash__vslot2_00A16984
// symbol-map: class StandardHash, confirmed, thiscall, 4 args
// vtable slot 2 of StandardHash (RTTI vftable 0xa16984)
// @lift 008A6820
// @this ecx
// @branches 0
// @indirect 0
// @calls 008A6B40, 00891470, 004100B0, 008A6AA0, 0040FAD0, 008C68A1
uint32_t StandardHash__vslot2_00A16984(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m30 = guest_undefined();
    uint32_t v_m2C = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m28;
    (void)a3;
    v_m8 = g_00A57ABC ^ frame;
    v_m28 = a0;
    sub_008A6B40(frame - 0x24, guest_undefined(), self + 4, frame - 0x2C, frame - 0x24, in_edi, in_esi, in_ebx);
    sub_00891470(v_m30, v_m30, v_m2C);
    sub_004100B0(frame - 0x20, a0);
    sub_008A6AA0(self + 0x14, frame - 0x20);
    sub_0040FAD0(frame - 0x20);
    return sub_008C68A1(g_00A57ABC);
}
// 0x008A6890 - StandardHash__vslot3_00A16984
// symbol-map: class StandardHash, confirmed, thiscall
// vtable slot 3 of StandardHash (RTTI vftable 0xa16984)
// @lift 008A6890
// @this ecx
// @branches 0
// @indirect 0
// @calls 00697950, 008A6A50
uint32_t StandardHash__vslot3_00A16984(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    sub_00697950(self + 4, field<uint32_t>(field<uint32_t>(self, 0x8), 0x4), in_edi, in_esi);
    field<uint32_t>(field<uint32_t>(self, 0x8), 0x4) = field<uint32_t>(self, 0x8);
    field<uint32_t>(self, 0x8) = field<uint32_t>(self, 0x8);
    field<uint32_t>(field<uint32_t>(self, 0x8), 0x8) = field<uint32_t>(self, 0x8);
    field<uint32_t>(self, 0xc) = 0;
    return sub_008A6A50(self + 0x14);
}
// 0x008A68D0 - StandardHash__vslot4_00A16984
// symbol-map: class StandardHash, confirmed, thiscall, 4 args
// vtable slot 4 of StandardHash (RTTI vftable 0xa16984)
// @lift 008A68D0
// @this ecx
// @branches 0
// @indirect 0
// @calls 008A69D0
uint32_t StandardHash__vslot4_00A16984(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r2;
    r2 = sub_008A69D0(self, frame - 4, in_edi, in_esi, self, a1);
    return gmem<uint32_t>(r2) != field<uint32_t>(self, 0x8) & 0xFF;
}
// 0x008A6900 - StandardHash__vslot5_00A16984
// symbol-map: class StandardHash, confirmed, thiscall, 8 args
// vtable slot 5 of StandardHash (RTTI vftable 0xa16984)
// @lift 008A6900
// @this ecx
// @branches 1
// @indirect 0
// @calls 008A69D0
uint32_t StandardHash__vslot5_00A16984(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m8;
    sub_008A69D0(self, frame - 4, in_edi, in_esi, self, a2);
    if (v_m8 == field<uint32_t>(self, 0x8)) {
        return a1;
    }
    return field<uint32_t>(v_m8, 0x10);
}
// 0x008A6940 - StandardHash__helper_008A6940
// symbol-map: likely, stdcall, 4 args
// helper used only by StandardHash methods (1/1 named callers)
// @lift 008A6940
// @this ecx
// @branches 6
// @indirect 0
// @calls 008A6C70, 008A7040, 008A6D90
uint32_t sub_008A6940(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t r13;
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t esi_unk = guest_undefined();
    uint32_t r15;
    uint32_t v_mC;
    uint32_t v_m8;
    (void)self;
    (void)a3;
    r13 = sub_008A6C70(guest_undefined(), a0, guest_undefined(), in_esi, in_ebx, guest_undefined(), guest_undefined());
    if (r13 != field<uint32_t>(in_edi, 0x4)) {
        L_008A6960:;
        if ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != gmem<uint16_t>(ecx_unk)) {
            if ((uint16_t)edx_unk != 0) {
                if ((uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x2) & 0xFFFF) != field<uint16_t>(ecx_unk, 0x2)) goto L_008A6986;
                if ((uint16_t)edx_unk != 0) goto L_008A6960;
            }
        }
        if ((int32_t)eax_unk >= 0) goto L_008A69BF;
    }
    v_mC = gmem<uint32_t>(a0);
    v_m8 = 0;
    r15 = sub_008A7040(frame - 8);
    sub_008A6D90(esi_unk, r15);
    return a0 + 0x10;
    L_008A69BF:;
    return esi_unk + 0x10;
    L_008A6986:;
}
// 0x008A69D0 - helper_StandardHash_008A69D0
// symbol-map: class StandardHash, likely, stdcall, 4 args
// helper in the StandardHash call-graph cluster
// @lift 008A69D0
// @this ecx
// @branches 6
// @indirect 0
// @calls 008A6C70
uint32_t helper_StandardHash_008A69D0(uint32_t in_eax, uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a10)
{
    uint32_t r7;
    uint32_t t8;
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t a0_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m8;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a10;
    r7 = sub_008A6C70(guest_undefined(), in_edi, guest_undefined(), in_esi, in_ebx, self, a4);
    t8 = field<uint32_t>(in_eax, 0x4);
    a0 = r7;
    if (r7 != t8) {
        L_008A69F1:;
        if ((uint16_t)(edx_unk & 0xFFFF0000 | gmem<uint16_t>(eax_unk) & 0xFFFF) != gmem<uint16_t>(ecx_unk)) {
            if ((uint16_t)edx_unk != 0) {
                if ((uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(eax_unk, 0x2) & 0xFFFF) != field<uint16_t>(ecx_unk, 0x2)) goto L_008A6A17;
                if ((uint16_t)edx_unk != 0) goto L_008A69F1;
            }
        }
        if ((int32_t)eax_unk < 0) goto L_008A6A31;
        gmem<uint32_t>(a0) = a0_unk;
        return a0;
    }
    v_m8 = esi_unk;
    gmem<uint32_t>(a0) = esi_unk;
    return a0;
    L_008A6A17:;
    L_008A6A31:;
}
// 0x008A6B40 - StandardHash__helper_008A6B40
// symbol-map: likely, stdcall, 12 args
// helper used only by StandardHash methods (1/1 named callers)
// @lift 008A6B40
// @this ecx
// @branches 21
// @indirect 0
uint32_t sub_008A6B40(uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t t13;
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t v_mC_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    (void)self;
    (void)in_esi;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    t13 = field<uint32_t>(a0, 0x4);
    v_mC = field<uint32_t>(a0, 0x4);
    v_m8 = t13;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(a0, 0x4), 0x4), 0x15) == 0) {
        do {
            L_008A6B70:;
            if ((uint16_t)(esi_unk & 0xFFFF0000 | gmem<uint16_t>(ecx_unk) & 0xFFFF) != gmem<uint16_t>(edx_unk)) {
                if ((uint16_t)esi_unk != 0) {
                    if ((uint16_t)(esi_unk & 0xFFFF0000 | field<uint16_t>(ecx_unk, 0x2) & 0xFFFF) != field<uint16_t>(edx_unk, 0x2)) goto L_008A6B96;
                    if ((uint16_t)esi_unk != 0) goto L_008A6B70;
                }
            }
            if (ecx_unk < 0) {
                if (field<uint8_t>(v_m8_unk, 0x15) != 0) {
                    L_008A6BB1:;
                    if ((uint16_t)(esi_unk & 0xFFFF0000 | gmem<uint16_t>(ecx_unk) & 0xFFFF) != gmem<uint16_t>(edx_unk)) {
                        if ((uint16_t)esi_unk != 0) {
                            if ((uint16_t)(esi_unk & 0xFFFF0000 | field<uint16_t>(ecx_unk, 0x2) & 0xFFFF) != field<uint16_t>(edx_unk, 0x2)) goto L_008A6BD7;
                            if ((uint16_t)esi_unk != 0) goto L_008A6BB1;
                        }
                    }
                    if (ecx_unk >= 0) goto L_008A6BE3;
                    v_m8 = ebx_unk;
                }
                v_mC = ebx_unk;
            }
        } while (field<uint8_t>(ebx_unk, 0x15) == 0);
    }
    if (field<uint8_t>(ecx_unk, 0x15) != 0) {
    }
    if (field<uint8_t>(edi_unk, 0x15) == 0) {
        do {
            L_008A6C18:;
            if ((uint16_t)(esi_unk & 0xFFFF0000 | gmem<uint16_t>(ecx_unk) & 0xFFFF) != gmem<uint16_t>(edx_unk)) {
                if ((uint16_t)esi_unk != 0) {
                    if ((uint16_t)(esi_unk & 0xFFFF0000 | field<uint16_t>(ecx_unk, 0x2) & 0xFFFF) != field<uint16_t>(edx_unk, 0x2)) goto L_008A6C3E;
                    if ((uint16_t)esi_unk != 0) goto L_008A6C18;
                }
            }
            if (ecx_unk >= 0) {
                v_m8 = edi_unk;
            }
        } while (field<uint8_t>(edi_unk, 0x15) == 0);
    }
    gmem<uint32_t>(a1) = v_mC_unk;
    field<uint32_t>(a1, 0x4) = ecx_unk;
    return a1;
    L_008A6B96:;
    L_008A6BD7:;
    L_008A6BE3:;
    L_008A6C3E:;
}
// 0x008A6C70 - StandardHash__helper_008A6C70
// symbol-map: likely, thiscall
// helper used only by StandardHash methods (1/1 named callers)
// @lift 008A6C70
// @this ecx
// @branches 7
// @indirect 0
uint32_t sub_008A6C70(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    (void)self;
    (void)in_esi;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x4), 0x4), 0x15) == 0) {
        do {
            L_008A6C86:;
            if ((uint16_t)(esi_unk & 0xFFFF0000 | gmem<uint16_t>(ecx_unk) & 0xFFFF) != gmem<uint16_t>(edx_unk)) {
                if ((uint16_t)esi_unk != 0) {
                    if ((uint16_t)(esi_unk & 0xFFFF0000 | field<uint16_t>(ecx_unk, 0x2) & 0xFFFF) != field<uint16_t>(edx_unk, 0x2)) goto L_008A6CAC;
                    if ((uint16_t)esi_unk != 0) goto L_008A6C86;
                }
            }
            if (ecx_unk < 0) {
            }
        } while (field<uint8_t>(edi_unk, 0x15) == 0);
    }
    return guest_undefined();
    L_008A6CAC:;
}
// 0x008A6CD0 - StandardHash__helper_008A6CD0
// symbol-map: likely, stdcall, 12 args
// helper used only by StandardHash methods (1/1 named callers)
// @lift 008A6CD0
// @this ecx
// @branches 1
// @indirect 0
// @calls 00830CA0, 008A6D68, 0046A470
uint32_t sub_008A6CD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a6, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r5;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m18;
    uint32_t v_m8;
    (void)self;
    (void)a6;
    g_exceptionList = frame - 12;
    v_m14 = frame - 52;
    r5 = sub_00830CA0(0x24, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    v_m18 = r5;
    if (r5 == 0) {
    return sub_008A6D68();
    }
    v_m8 = 0;
    gmem<uint32_t>(r5) = a0;
    field<uint32_t>(r5, 0x4) = a1;
    sub_0046A470(r5 + 8, a2);
    v_m8 = 0xFFFFFFFF;
    g_exceptionList = v_m10;
    return r5;
}
    }
}
