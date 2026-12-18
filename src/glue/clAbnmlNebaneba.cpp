// ---------------------------------------------------------------------------
// clAbnmlNebaneba.cpp - reconstructed glue sources, group "clAbnmlNebaneba" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clAbnmlNebaneba.h"
#include "mkdx/glue/clAbnmlCndRubs.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00646CF0 - clAbnmlNebaneba__vtable_init_00646CF0
// symbol-map: class clAbnmlNebaneba, confirmed, thiscall
// installs the clAbnmlNebaneba vtable 0x9be0ac (constructor/destructor)
// @lift 00646CF0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_00646CF0(uint32_t in_eax, uint32_t self, uint32_t d0)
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
    gmem<uint32_t>(in_eax) = 0x9BE0AC;
    field<uint32_t>(in_eax, 0x3c) = 0;
    field<uint32_t>(in_eax, 0x40) = 0;
    return in_eax;
}
// 0x00646D30 - clAbnmlNebaneba__dtor_009BE0AC
// symbol-map: class clAbnmlNebaneba, confirmed, thiscall, 4 args
// vtable slot 0 of clAbnmlNebaneba (RTTI vftable 0x9be0ac)
// @lift 00646D30
// @this ecx
// @branches 1
// @indirect 1
// @calls 006416E0
uint32_t clAbnmlNebaneba__dtor_009BE0AC(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    gmem<uint32_t>(self) = 0x9BE0AC;
    sub_006416E0(self, in_esi, a2);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00646D70 - clAbnmlNebaneba__vslot2_009BE0AC
// symbol-map: class clAbnmlNebaneba, confirmed, thiscall, 4 args
// vtable slot 2 of clAbnmlNebaneba (RTTI vftable 0x9be0ac)
// @lift 00646D70
// @this ecx
// @branches 39
// @indirect 6
// @calls 00641850, 0065E8F0, 00690760, 006696F0
uint32_t clAbnmlNebaneba__vslot2_009BE0AC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t r129;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r135;
    uint32_t t137;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m14;
    uint32_t v_m10;
    (void)a4;
    v_mC = self;
    sub_00641850(self, a0, in_edi, in_esi, in_ebx);
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m8 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e4) != 4) {
        v_m14 = 1;
        v_m10 = 6;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 0x10) != 6) {
                if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00646DEF;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 4;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m8 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4ec) != 4) {
        v_m14 = 3;
        v_m10 = 5;
        do {
            if (gmem<uint32_t>(frame + ebx_unk * 4 - 0x10) != 6) {
                if (gmem<uint32_t>(edi_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(edi_unk, 0x108) == 0) goto L_00646E6D;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 4;
            }
        } while (ebx_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m8 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e0) != 4) {
        if (field<uint32_t>(edx_unk, 0x228) == 3) goto L_00646F14;
        if (field<uint32_t>(edx_unk, 0x228) == 15) goto L_00646F14;
        if (field<uint32_t>(edx_unk, 0x228) == 0x14) goto L_00646F14;
        v_m14 = 0;
        v_m10 = 6;
        goto L_00646ED0;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 0x10) != 6) {
                if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00646EFD;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 4;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m8 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e8) != 4) {
        v_m14 = 2;
        v_m10 = 4;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 0x10) != 6) {
                if (gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00646F73;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 0);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 4;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(a0, 0xd0) == 0) {
        if (field<uint32_t>(a0, 0xc3c) != 5) goto L_00646FDA;
        sub_0065E8F0(a0);
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108)) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108))) + 0x70), eax_unk);
            goto L_00646FDC;
        }
    }
    if (g_00EAEE68 == 0) {
        r129 = sub_00690760();
        if ((uint8_t)r129 != 0) goto L_00647017;
        sub_006696F0(field<uint32_t>(a0, 0xf8) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(a0, 0xf8), 0x348) & 0xFF, field<uint32_t>(a0, 0xf8), a0 + 0x6D8, ebx_unk, 1);
    }
    field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff8), 0x3c) = eax_unk;
    if (field<uint32_t>(a0, 0xd0) == 0) {
        if (field<uint32_t>(a0, 0xc3c) != 5) goto L_0064706F;
        sub_0065E8F0(a0);
        if (gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108)) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc) + field<uint32_t>(field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc), 0x8a4) * 4 + 0x894) + 0x108))) + 0x70), eax_unk);
            goto L_00647071;
        }
    }
    if (g_00EAEE68 == 0) {
        r135 = sub_00690760();
        if ((uint8_t)r135 != 0) goto L_006470AC;
        sub_006696F0(field<uint32_t>(a0, 0xf8) & 0xFFFFFF00 | field<uint8_t>(field<uint32_t>(a0, 0xf8), 0x348) & 0xFF, field<uint32_t>(a0, 0xf8), a0 + 0x6D8, ebx_unk, 1);
    }
    t137 = field<uint32_t>(ebp_unk, 0xfffffff8);
    field<uint32_t>(field<uint32_t>(ebp_unk, 0xfffffff8), 0x40) = eax_unk;
    if (field<uint32_t>(t137, 0x3c) != 0) {
        field<uint8_t>(eax_unk, 0x9) = 1;
    }
    if (field<uint32_t>(ecx_unk, 0x40) != 0) {
        field<uint8_t>(eax_unk, 0x9) = 1;
    }
    return guest_undefined();
    L_00646DEF:;
    L_00646E6D:;
    L_00646ED0:;
    L_00646EFD:;
    L_00646F14:;
    L_00646F73:;
    L_00646FDA:;
    L_00646FDC:;
    L_00647017:;
    L_0064706F:;
    L_00647071:;
    L_006470AC:;
}
// 0x006470E0 - clAbnmlNebaneba__vslot3_009BE0AC
// symbol-map: class clAbnmlNebaneba, confirmed, thiscall, 4 args
// vtable slot 3 of clAbnmlNebaneba (RTTI vftable 0x9be0ac)
// @lift 006470E0
// @this ecx
// @branches 27
// @indirect 4
// @calls 00641D90, 00690B40
uint32_t clAbnmlNebaneba__vslot3_009BE0AC(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edi_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m14;
    uint32_t v_m10;
    (void)a4;
    v_mC = self;
    sub_00641D90(self, a0, in_edi, in_esi, in_ebx);
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m8 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e4) != 0) {
        v_m14 = 1;
        v_m10 = 6;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 0x10) != 6) {
                if ((int32_t)gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_0064715D;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 1);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 0;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m8 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e0) != 0) {
        if (field<uint32_t>(edx_unk, 0x228) == 3) goto L_006471FF;
        if (field<uint32_t>(edx_unk, 0x228) == 15) goto L_006471FF;
        if (field<uint32_t>(edx_unk, 0x228) == 0x14) goto L_006471FF;
        v_m14 = 0;
        v_m10 = 6;
        goto L_006471C0;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 0x10) != 6) {
                if ((int32_t)gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_006471ED;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 1);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 0;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        v_m8 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        v_m8 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4ec) != 0) {
        v_m14 = 3;
        v_m10 = 5;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 0x10) != 6) {
                if ((int32_t)gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_00647264;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 1);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 0;
            }
        } while (edi_unk + 1 < 2);
    }
    if (field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4) == 0) {
        a0 = field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0xd0), 0x4), 0xc);
    } else {
        a0 = 0;
    }
    if (field<uint32_t>(edx_unk, 0x4e8) != 0) {
        v_m14 = 2;
        v_m10 = 4;
        do {
            if (gmem<uint32_t>(frame + edi_unk * 4 - 0x10) != 6) {
                if ((int32_t)gmem<uint32_t>(ebx_unk + esi_unk * 4 + 0x168) >= 0) {
                    if (field<uint32_t>(ebx_unk, 0x108) == 0) goto L_006472DD;
                    invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk) + 0x7C), eax_unk, 1);
                }
                gmem<uint32_t>(edx_unk + esi_unk * 4 + 0x4E0) = 0;
            }
        } while (edi_unk + 1 < 2);
    }
    sub_00690B40(self + 0x3C, self + 0x3C);
    return sub_00690B40(self + 0x40);
    L_0064715D:;
    L_006471C0:;
    L_006471ED:;
    L_006471FF:;
    L_00647264:;
    L_006472DD:;
}
    }
}
