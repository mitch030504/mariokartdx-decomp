// ---------------------------------------------------------------------------
// clCourseMirrorSelectAnimation.cpp - reconstructed runtime sources, group "clCourseMirrorSelectAnimation" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clCourseMirrorSelectAnimation.h"
namespace mkdx {
    namespace ui {
// 0x00787620 - clCourseMirrorSelectAnimation__dtor_delete_009F8348
// @lift 00787620
// @this ecx
// @branches 1
// @indirect 0
// @calls 00787650
uint32_t clCourseMirrorSelectAnimation__dtor_delete_009F8348(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    sub_00787650(self, guest_undefined(), guest_undefined(), self, in_esi, a2, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined());
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x00787650 - clCourseMirrorSelectAnimation__vtable_init_00787650
// @lift 00787650
// @this ecx
// @branches 0
// @indirect 0
// @calls 00606C50, 0060D900, 00402CD0
uint32_t sub_00787650(uint32_t self, uint32_t in_esi, uint32_t a1, uint32_t a0, uint32_t a4, uint32_t a2, uint32_t a3, uint32_t a7, uint32_t a5, uint32_t a6)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t r14;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)a4;
    (void)a2;
    (void)a3;
    (void)a7;
    (void)a5;
    (void)a6;
    g_exceptionList = frame - 12;
    a0 = 0x9F8348;
    v_m8 = 4;
    sub_00606C50(a0 + 0xB8, g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x912C7D, 0xFFFFFFFF, a1);
    v_m8 = 3;
    sub_00606C50(a0 + 0xB0);
    v_m8 = 2;
    sub_00606C50(a0 + 0xA8);
    v_m8 = 1;
    sub_00606C50(a0 + 0xA0);
    v_m8 = 0;
    sub_00606C50(a0 + 0x98);
    a0 = 0x9DAB14;
    v_m8 = 5;
    sub_0060D900(a0 + 0x84);
    v_m8 = 0xFFFFFFFF;
    r14 = sub_00402CD0(a0 + 12);
    g_exceptionList = v_m10;
    return r14;
}
// 0x00787AF0 - clCourseMirrorSelectAnimation__helper_00787AF0
// @lift 00787AF0
// @this ecx
// @branches 9
// @indirect 0
uint32_t sub_00787AF0(uint32_t in_eax, uint32_t self, uint32_t in_esi)
{
    uint32_t __zf__ = guest_undefined();
    uint32_t _ct;
    (void)in_esi;
    if (!__zf__) {
        if (self != 1) {
            if (self != 1) goto L_00787C26;
            if (field<uint32_t>(in_eax, 0x90) == 1) {
                _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
                invoke(_ct, 0x27CD6B7, 2);
                _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    return invoke(_ct, 0x7921E924, 0);
            }
            if (field<uint32_t>(in_eax, 0x90) != 0) goto L_00787C26;
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0x75E20447, 2);
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    return invoke(_ct, 0xE0C38F25, 0);
        }
        if (field<uint32_t>(in_eax, 0x90) == 1) {
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
            invoke(_ct, 0x7921E924, 3);
            _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    return invoke(_ct, 0x137A8400, 1);
        }
        if (field<uint32_t>(in_eax, 0x90) != 0) goto L_00787C26;
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0xE0C38F25, 3);
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    return invoke(_ct, 0x8A98E201, 1);
    }
    if (field<uint32_t>(in_eax, 0x90) == 1) {
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0x27CD6B7, 0);
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
    return invoke(_ct, 0x7921E924, 1);
    }
    if (field<uint32_t>(in_eax, 0x90) == 0) {
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0x75E20447, 0);
        _ct = field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14);
        invoke(_ct, 0xE0C38F25, 1);
    }
    return 0;
    L_00787C26:;
}
// 0x00788190 - clCourseMirrorSelectAnimation__vslot2_009F8348
// @lift 00788190
// @this ecx
// @branches 5
// @indirect 0
uint32_t clCourseMirrorSelectAnimation__vslot2_009F8348(uint32_t self, uint32_t in_esi)
{
    uint32_t _ct;
    uint32_t r16;
    uint32_t eax_unk = guest_undefined();
    uint32_t r17;
    uint32_t r18;
    uint32_t r19;
    uint32_t r20;
    _ct = field<uint32_t>(field<uint32_t>(self, 0xa0), 0x4);
    r16 = invoke(_ct, in_esi);
    if ((uint8_t)r16 != 0) goto L_007881A8;
    do {
        return eax_unk & 0xFFFFFF00;
        L_007881A8:;
        _ct = field<uint32_t>(field<uint32_t>(self, 0x98), 0x4);
        r17 = invoke(_ct);
        if ((uint8_t)r17 == 0) goto L_007881A4;
        _ct = field<uint32_t>(field<uint32_t>(self, 0xa8), 0x4);
        r18 = invoke(_ct);
        if ((uint8_t)r18 == 0) goto L_007881A4;
        _ct = field<uint32_t>(field<uint32_t>(self, 0xb0), 0x4);
        r19 = invoke(_ct);
        if ((uint8_t)r19 == 0) goto L_007881A4;
        _ct = field<uint32_t>(field<uint32_t>(self, 0xb8), 0x4);
        r20 = invoke(_ct);
    } while ((uint8_t)r20 == 0);
    return eax_unk & 0xFFFFFF00 | field<uint8_t>(self, 0x80) & 0xFF;
    L_007881A4:;
}
// 0x00788200 - clCourseMirrorSelectAnimation__dtor_009F8348
// @lift 00788200
// @this ecx
// @branches 40
// @indirect 0
// @calls 00787AF0, 004032B0, 007865E0
uint32_t clCourseMirrorSelectAnimation__dtor_009F8348(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t _ct;
    uint32_t r168;
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t phi1;
    uint32_t t171;
    uint32_t eax_unk = guest_undefined();
    uint32_t _jt;
    uint32_t phi4;
    uint32_t r173;
    uint32_t phi5;
    uint32_t phi6;
    uint32_t r175;
    uint32_t phi7;
    uint32_t r176;
    uint32_t _p = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t178;
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t r180;
    uint32_t v_m10_unk = guest_undefined();
    uint32_t t181;
    uint32_t t184;
    uint32_t r186;
    uint32_t t187;
    uint32_t v_m14_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t r189;
    uint32_t t191;
    uint32_t t192;
    uint32_t t193;
    uint32_t t194;
    uint32_t r195;
    uint32_t v_m30_unk = guest_undefined();
    uint32_t t196;
    uint32_t t199;
    uint32_t t200;
    uint32_t t201;
    uint32_t t202;
    uint32_t r203;
    uint32_t t204;
    uint32_t t206;
    uint32_t t208;
    uint32_t v_m8_unk = guest_undefined();
    uint32_t t207;
    uint32_t t209;
    uint32_t t210;
    uint32_t r212;
    uint32_t t213;
    uint32_t t215;
    uint32_t t217;
    uint32_t t216;
    uint32_t t218;
    uint32_t t219;
    uint32_t r221;
    uint32_t t222;
    uint32_t v_mC_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t227;
    uint32_t v_m18;
    uint32_t v_mC;
    uint32_t v_m8;
    uint32_t v_m1C;
    uint32_t v_m10;
    uint32_t v_m14;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m30;
    double _fp0;
    double _fp1;
    (void)in_ebx;
    (void)in_edi;
    (void)a3;
    _ct = gmem<uint32_t>(gmem<uint32_t>(self) + 0x8);
    r168 = invoke(_ct, in_esi);
    if ((uint8_t)r168 != 0) {
        if (field<uint8_t>(self, 0x94) != 0) {
            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
            sub_00787AF0(guest_undefined(), 0, guest_undefined());
            if (field<uint32_t>(self, 0x90) != 1) {
                phi1 = 0xA9FB7647;
            } else {
                if (field<uint32_t>(self, 0x90) != 0) goto L_00788257;
                phi1 = 0xD6E40E6;
            }
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, phi1, 1);
            L_00788257:;
            t171 = field<uint32_t>(g_00EAEE6C, 0x14);
            field<uint8_t>(field<uint32_t>(g_00EAEE6C, 0x14), 0xec2) = 1;
            field<uint8_t>(t171, 0xebd) = 1;
            if (field<uint8_t>(t171, 0x481) == 0) {
                field<uint8_t>(eax_unk, 0x481) = 0;
            } else {
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                field<uint32_t>(eax_unk, 0x47c) = _fp0;
                field<uint8_t>(eax_unk, 0x480) = 1;
            }
            field<uint8_t>(self, 0x94) = 0;
        }
        if (field<uint32_t>(self, 0x8c) - 1 > 4) goto L_007883A2;
        _jt = gmem<uint32_t>((field<uint32_t>(self, 0x8c) - 1) * 4 + 0x788744);
        if (_jt != 0x7882AD) {
            if (_jt == 0x7882F3) goto L_007882F3;
            if (_jt == 0x78832C) goto L_0078832C;
            if (_jt == 0x788367) goto L_00788367;
            if (_jt == 0x7883A2) goto L_007883A2;
    return invoke(_jt);
        }
        if (field<uint32_t>(self, 0x90) != 1) {
            phi4 = 0x137A8400;
        } else {
            if (field<uint32_t>(self, 0x90) != 0) goto L_007883A2;
            phi4 = 0x8A98E201;
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r173 = sub_004032B0(self + 12, phi4);
        if ((uint8_t)(r173 & 0xFFFFFF00 | (uint8_t)r173 == 0 & 0xFF) == 0) goto L_007883A0;
        field<uint32_t>(self, 0x8c) = 2;
        goto L_007883A0;
        L_007882F3:;
        if (field<uint32_t>(self, 0x90) != 1) {
            phi5 = 0x7921E924;
        } else {
            if (field<uint32_t>(self, 0x90) != 0) goto L_00788320;
            phi5 = 0xE0C38F25;
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
        invoke(_ct, phi5, 4);
        L_00788320:;
        field<uint32_t>(self, 0x8c) = 3;
        goto L_007883A2;
        L_0078832C:;
        if (field<uint32_t>(self, 0x90) != 1) {
            phi6 = 0x7921E924;
        } else {
            if (field<uint32_t>(self, 0x90) != 0) goto L_007883A2;
            phi6 = 0xE0C38F25;
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r175 = sub_004032B0(self + 12, phi6);
        if ((uint8_t)(r175 & 0xFFFFFF00 | (uint8_t)r175 == 0 & 0xFF) == 0) goto L_007883A0;
        field<uint32_t>(self, 0x8c) = 4;
        goto L_007883A0;
        L_00788367:;
        if (field<uint32_t>(self, 0x90) != 1) {
            phi7 = 0x7921E924;
        } else {
            if (field<uint32_t>(self, 0x90) != 0) goto L_007883A2;
            phi7 = 0xE0C38F25;
        }
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        r176 = sub_004032B0(self + 12, phi7);
        if ((uint8_t)(r176 & 0xFFFFFF00 | (uint8_t)r176 == 0 & 0xFF) != 0) {
            field<uint32_t>(self, 0x8c) = 6;
        }
        L_007883A2:;
        v_m18 = 0;
        v_mC = 0;
        v_m8 = 0;
        v_m1C = 0xEB8FF4;
        do {
            if (g_00A7AF18 != eax_unk) {
                if (eax_unk >= 0) {
                    if (eax_unk <= 3) goto L_007883D2;
                }
                L_007883D2:;
                if (gmem<uint32_t>(_p + g_00EC3730 * 1 + 0x838) == 0) goto L_007884CB;
                v_m10 = g_00EC3730 + (eax_unk + eax_unk * 4) * 4 + 0x6B0;
                if (g_00EC3730 + (eax_unk + eax_unk * 4) * 4 + 0x6B0 != 0) {
                    v_m14 = 2;
                    do {
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                        t178 = field<uint32_t>(field<uint32_t>(self, 0x14), 0x70);
                        v_m2C = _fp1;
                        v_m28 = _fp1;
                        v_m24 = _fp0;
                        v_m20 = _fp0;
                        if (t178 != 0) {
                            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                            _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                            r180 = invoke(_ct, ecx_unk);
                            t181 = field<uint32_t>(edi_unk, 0x1c) + (r180 + r180 * 4) * 4;
                            gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r180 + r180 * 4) * 4) = v_m10_unk;
                            field<uint32_t>(t181, 0x4) = _fp1;
                            field<uint32_t>(t181, 0x8) = _fp1;
                            field<uint32_t>(t181, 0xc) = _fp0;
                            field<uint32_t>(t181, 0x10) = _fp0;
                        }
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                        t184 = field<uint32_t>(field<uint32_t>(self, 0x14), 0x70);
                        v_m2C = _fp1;
                        v_m28 = _fp1;
                        v_m24 = _fp0;
                        v_m20 = _fp0;
                        if (t184 != 0) {
                            _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                            _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                            r186 = invoke(_ct, ecx_unk);
                            t187 = field<uint32_t>(edi_unk, 0x1c) + (r186 + r186 * 4) * 4;
                            gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r186 + r186 * 4) * 4) = v_m10_unk;
                            field<uint32_t>(t187, 0x4) = _fp1;
                            field<uint32_t>(t187, 0x8) = _fp1;
                            field<uint32_t>(t187, 0xc) = _fp0;
                            field<uint32_t>(t187, 0x10) = _fp0;
                        }
                        v_m14 = v_m14_unk - 1;
                    } while (v_m14_unk - 1 != 0);
                    goto L_007886A3;
                }
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                r189 = sub_007865E0(g_00EC3730, field<uint8_t>(edx_unk, 0x13));
                v_m14 = r189 + r189 * 4 + (r189 + r189 * 4) + (r189 + r189 * 4 + (r189 + r189 * 4));
                v_m10 = 2;
                goto L_007884FA;
                do {
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    L_007884FA:;
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    t191 = field<uint32_t>(self, 0xb0);
                    v_m2C = _fp0;
                    t192 = field<uint32_t>(self, 0x14);
                    v_m28 = _fp0;
                    t193 = field<uint32_t>(t191, 0x40);
                    t194 = field<uint32_t>(t192, 0x70);
                    v_m24 = _fp1;
                    v_m20 = _fp1;
                    v_m30 = t193 + edx_unk;
                    if (t194 != 0) {
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                        r195 = invoke(_ct, field<uint32_t>(ebx_unk, 0xa793d0));
                        t196 = field<uint32_t>(edi_unk, 0x1c) + (r195 + r195 * 4) * 4;
                        gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r195 + r195 * 4) * 4) = v_m30_unk;
                        field<uint32_t>(t196, 0x4) = _fp0;
                        field<uint32_t>(t196, 0x8) = _fp0;
                        field<uint32_t>(t196, 0xc) = _fp1;
                        field<uint32_t>(t196, 0x10) = _fp1;
                    }
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    t199 = field<uint32_t>(self, 0xb0);
                    t200 = field<uint32_t>(self, 0x14);
                    v_m2C = _fp1;
                    t201 = field<uint32_t>(t199, 0x40);
                    v_m28 = _fp1;
                    t202 = field<uint32_t>(t200, 0x70);
                    v_m24 = _fp0;
                    v_m20 = _fp0;
                    v_m30 = t201 + edx_unk;
                    if (t202 != 0) {
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                        r203 = invoke(_ct, field<uint32_t>(ebx_unk, 0xa794f0));
                        t204 = field<uint32_t>(edi_unk, 0x1c) + (r203 + r203 * 4) * 4;
                        gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r203 + r203 * 4) * 4) = v_m30_unk;
                        field<uint32_t>(t204, 0x4) = _fp1;
                        field<uint32_t>(t204, 0x8) = _fp1;
                        field<uint32_t>(t204, 0xc) = _fp0;
                        field<uint32_t>(t204, 0x10) = _fp0;
                    }
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    t206 = field<uint32_t>(self, 0xb8);
                    t207 = field<uint32_t>(self, 0x14);
                    v_m2C = _fp1;
                    t208 = field<uint32_t>(t206, 0x40);
                    v_m28 = _fp1;
                    t209 = t208 + v_m8_unk;
                    t210 = field<uint32_t>(t207, 0x70);
                    v_m24 = _fp0;
                    v_m20 = _fp0;
                    v_m30 = t209;
                    if (t210 != 0) {
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                        r212 = invoke(_ct, edx_unk);
                        t213 = field<uint32_t>(edi_unk, 0x1c) + (r212 + r212 * 4) * 4;
                        gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r212 + r212 * 4) * 4) = v_m30_unk;
                        field<uint32_t>(t213, 0x4) = _fp1;
                        field<uint32_t>(t213, 0x8) = _fp1;
                        field<uint32_t>(t213, 0xc) = _fp0;
                        field<uint32_t>(t213, 0x10) = _fp0;
                    }
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 + 1 & 7) * 4);
                    t215 = field<uint32_t>(self, 0xb8);
                    t216 = field<uint32_t>(self, 0x14);
                    v_m2C = _fp1;
                    t217 = field<uint32_t>(t215, 0x40);
                    v_m28 = _fp1;
                    t218 = t217 + v_m8_unk;
                    t219 = field<uint32_t>(t216, 0x70);
                    v_m24 = _fp0;
                    v_m20 = _fp0;
                    v_m30 = t218;
                    if (t219 != 0) {
                        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                        _ct = gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 0x24);
                        r221 = invoke(_ct, edx_unk);
                        t222 = field<uint32_t>(edi_unk, 0x1c) + (r221 + r221 * 4) * 4;
                        gmem<uint32_t>(field<uint32_t>(edi_unk, 0x1c) + (r221 + r221 * 4) * 4) = v_m30_unk;
                        field<uint32_t>(t222, 0x4) = _fp1;
                        field<uint32_t>(t222, 0x8) = _fp1;
                        field<uint32_t>(t222, 0xc) = _fp0;
                        field<uint32_t>(t222, 0x10) = _fp0;
                    }
                    v_m10 = v_m10_unk - 1;
                } while (v_m10_unk != 1);
                L_007886A3:;
                v_mC = v_mC_unk + 4;
            }
            v_m8 = v_m8_unk + 0x14;
            v_m18 = eax_unk + 1;
            v_m1C = edx_unk + 0x2C;
        } while ((int32_t)(edx_unk + 0x2C) < 0xEB90A4);
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        if (field<uint32_t>(self, 0x8c) == 0) goto L_0078873C;
        if (field<uint32_t>(self, 0x8c) != 1) {
            v_mC = 0;
            goto L_007886F0;
            L_007886F0:;
            goto L_00788700;
            L_00788700:;
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, field<uint32_t>(edi_unk, 0xa9c260), 0);
            _ct = field<uint32_t>(field<uint32_t>(self, 0x64), 0x14);
            invoke(_ct, field<uint32_t>(edi_unk, 0xa9c248), 0);
            if (ebx_unk - 1 != 0) goto L_00788700;
            t227 = field<uint32_t>(ebp_unk, 0xfffffff8) + 4;
            field<uint32_t>(ebp_unk, 0xfffffff8) += 4;
            if ((int32_t)t227 < 12) goto L_007886F0;
        }
    }
    return 0;
    L_007883A0:;
    L_007884CB:;
    L_0078873C:;
}
    }
}
