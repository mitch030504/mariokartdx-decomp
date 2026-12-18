// ---------------------------------------------------------------------------
// clLiveWaitCamData.cpp - reconstructed glue sources, group "clLiveWaitCamData" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clLiveWaitCamData.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00750D80 - clLiveWaitCamData__dtor_delete_009F4324
// symbol-map: class clLiveWaitCamData, confirmed, thiscall, 4 args
// vtable slot 1 of clLiveWaitCamData (RTTI vftable 0x9f4324)
// @lift 00750D80
// @this ecx
// @branches 2
// @indirect 2
uint32_t clLiveWaitCamData__dtor_delete_009F4324(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    gmem<uint32_t>(self) = 0x9BC5B4;
    if (field<uint32_t>(self, 0xc) != 0) {
        --g_00EAF02C;
        free(self);
    }
    field<uint32_t>(self, 0xc) = 0;
    field<uint32_t>(self, 0x10) = 0;
    field<uint32_t>(self, 0x14) = 0;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free();
    }
    return self;
}
// 0x00751E20 - clLiveWaitCamData__dtor_009F4324
// symbol-map: class clLiveWaitCamData, confirmed, thiscall, 4 args
// vtable slot 0 of clLiveWaitCamData (RTTI vftable 0x9f4324)
// @lift 00751E20
// @this ecx
// @branches 19
// @indirect 3
// @calls 00404BA0, 00806010, 004601E0, 0061F6F0, 0061F7C0, 0061F5E0, 008C68A1
uint32_t clLiveWaitCamData__dtor_009F4324(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t esp_after_call33 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t esp_after_call34 = guest_undefined();
    uint32_t esp_after_call35 = guest_undefined();
    uint32_t r84;
    uint32_t esp_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r86;
    uint32_t esp_after_call37 = guest_undefined();
    uint32_t t87;
    uint32_t t89;
    uint32_t t92;
    uint32_t t93;
    uint32_t t95;
    uint32_t esp_after_call40 = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t t101;
    uint32_t t100;
    uint32_t esp_after_call41 = guest_undefined();
    uint32_t t106;
    uint32_t esp_after_call42 = guest_undefined();
    uint32_t g_exceptionList;
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    gmem<uint32_t>(esp_after_call33 + -12 - 0x68 + 0x60) = g_00A57ABC ^ esp_after_call33 + -12 - 0x68;
    g_exceptionList = esp_after_call33 + -16 + 0x78;
    gmem<uint32_t>(esp_after_call33 + -16 + 0x18) = g_00EC29D0;
    gmem<uint32_t>(esp_after_call33 + -16 + 0x34) = 15;
    gmem<uint32_t>(esp_after_call33 + -16 + 0x30) = 0;
    gmem<uint8_t>(esp_after_call33 + -16 + 0x20) = 0;
    do {
    } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
    sub_00404BA0(esp_after_call0 + -8 + 0x28, a0, eax_unk - (a0 + 1));
    gmem<uint32_t>(esp_after_call34 + -4 + 0x84) = 0;
    r84 = sub_00806010(esp_after_call34 + -4 + 0x40, self + 0x6C);
    gmem<uint8_t>(esp_after_call35 + 0x84) = 1;
    if (field<uint32_t>(r84, 0x14) >= 0x10) {
    }
    gmem<uint32_t>(esp_unk - 0x1C + 0x14) = 15;
    gmem<uint32_t>(esp_unk - 0x1C + 0x10) = 0;
    gmem<uint32_t>(esp_unk - 0x1C + 0x3C) = esp_unk - 0x1C;
    gmem<uint8_t>(esp_unk - 0x1C) = 0;
    do {
    } while ((uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
    sub_00404BA0(edi_unk, esi_unk, eax_unk - (esi_unk + 1));
    r86 = sub_004601E0(self + 0x70);
    gmem<uint8_t>(esp_after_call37 + 0x17) = (uint8_t)r86;
    if (gmem<uint32_t>(esp_after_call37 + 0x50) >= 0x10) {
        t87 = field<uint32_t>(esp_unk, 0x3c);
        --g_00EAF02C;
        free(t87, t87);
    }
    field<uint32_t>(esp_unk, 0x80) = 0xFFFFFFFF;
    field<uint32_t>(esp_unk, 0x50) = 15;
    field<uint32_t>(esp_unk, 0x4c) = 0;
    field<uint8_t>(esp_unk, 0x3c) = 0;
    if (field<uint32_t>(esp_unk, 0x34) >= 0x10) {
        t89 = field<uint32_t>(esp_unk, 0x20);
        --g_00EAF02C;
        free(t89);
    }
    if (field<uint8_t>(esp_unk, 0x17) != 0) {
        if (field<uint32_t>(self, 0x6c) == 0) goto L_00752091;
        field<uint32_t>(esp_unk, 0x20) = 0;
        field<uint32_t>(esp_unk, 0x24) = 0;
        field<uint32_t>(esp_unk, 0x28) = 0;
        field<uint32_t>(esp_unk, 0x80) = 2;
        do {
            t92 = ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF;
            gmem<uint8_t>(edx_unk + eax_unk * 1) = (uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF);
        } while ((uint8_t)t92 != 0);
        do {
        } while ((uint8_t)(ecx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != 0);
        t93 = eax_unk - (esp_unk + 0x3C + 1) + field<uint32_t>(self, 0x8) * 1 + 1;
        field<uint32_t>(self, 0x8) = eax_unk - (esp_unk + 0x3C + 1) + field<uint32_t>(self, 0x8) * 1 + 1;
        t95 = gmem<uint32_t>(t93 + esi_unk * 1);
        field<uint32_t>(self, 0x8) = t93 + 4;
        field<uint32_t>(self, 0x4) = t95;
        if ((int32_t)t95 > 0) {
            field<uint32_t>(self, 0x8) = 0;
        } else {
            sub_0061F6F0(esp_after_call0 + -4 + 0x24, eax_unk);
            gmem<uint32_t>(esp_after_call40 + 0x18) = 0;
            if (field<uint32_t>(self, 0x4) <= 0) goto L_0075206C;
            goto L_00751FF0;
            do {
                _fp0 = 0.0;
                _fp1 = g_00A17868;
                if ((int32_t)field<uint32_t>(self, 0x8) >= (int32_t)field<uint32_t>(self, 0x70)) {
                    _ft0 = _ft0 + 6 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = _fp0;
                    if (!__df__) {
                        if (_n) {
                            if (esp_unk + 0x3C - (field<uint32_t>(self, 0x6c) + field<uint32_t>(self, 0x8)) >= _cb && field<uint32_t>(self, 0x6c) + field<uint32_t>(self, 0x8) - (esp_unk + 0x3C) >= _cb) {
                                t100 = field<uint32_t>(self, 0x8) + 0x20;
                                t101 = field<uint32_t>(self, 0x6c) + field<uint32_t>(self, 0x8);
                                guest_memcpy(esp_unk + 0x3C, field<uint32_t>(self, 0x6c) + field<uint32_t>(self, 0x8), _cb);
                            }
                            __l_loop102:;
                            if (_n) {
                                gmem<uint32_t>(esp_unk + 0x3C + _cb) = gmem<uint32_t>(t101 + _cb);
                                goto __l_loop102;
                            }
                        }
                    }
                    __l_loop103:;
                    if (0) {
                        gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
                        goto __l_loop103;
                    }
                    field<uint32_t>(self, 0x8) = t100;
                } else {
                    _ft0 = _ft0 + 6 & 7;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    field<uint32_t>(esp_unk, 0x3c) = f2u(_fp1);
                    field<uint32_t>(esp_unk, 0x40) = f2u(_fp1);
                    field<uint32_t>(esp_unk, 0x44) = f2u(_fp1);
                    field<uint32_t>(esp_unk, 0x50) = f2u(_fp1);
                    field<uint32_t>(esp_unk, 0x54) = f2u(_fp1);
                    field<uint32_t>(esp_unk, 0x58) = f2u(_fp1);
                    field<uint32_t>(esp_unk, 0x48) = f2u(_fp1);
                    field<uint32_t>(esp_unk, 0x4c) = f2u(_fp1);
                }
                _ft0 = _ft0 + 1 & 7;
                _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                _fp0 = field<uint32_t>(esp_unk, 0x3c);
                _fp0 = _fp0 * _fp1;
                gmem<uint32_t>(esp_after_call0 + -4 + 0x40) = f2u(_fp0);
                _fp1 = _fp1 * gmem<uint32_t>(esp_after_call0 + -4 + 0x54);
                gmem<uint32_t>(esp_after_call0 + -4 + 0x54) = f2u(_fp1);
                sub_0061F7C0(esp_unk + 0x20);
                t106 = gmem<uint32_t>(esp_after_call41 + 0x18) + 1;
                ++gmem<uint32_t>(esp_after_call41 + 0x18);
            } while (t106 < field<uint32_t>(self, 0x4));
        }
        sub_0061F5E0(self + 12);
        if (gmem<uint32_t>(esp_after_call42 + 0x20) == 0) goto L_00752091;
        --g_00EAF02C;
        free(eax_unk);
    }
    g_exceptionList = field<uint32_t>(esp_unk, 0x78);
    return sub_008C68A1(gmem<uint32_t>(esp_after_call0 + 16 + 0x60) ^ esp_after_call0 + 16);
    L_00751FF0:;
    L_0075206C:;
    L_00752091:;
}
    }
}
