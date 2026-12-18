// ---------------------------------------------------------------------------
// error.cpp - reconstructed glue sources, group "error" (13 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/error.h"
#include "mkdx/glue/Coroutine.h"
namespace mkdx {
    namespace glue {
// 0x00604470 - message_queue_push
// symbol-map: class error, confirmed
// pushes a text/message-queue entry (not an error-code push)
// @lift 00604470
// @branches 0
// @indirect 0
uint32_t message_queue_push(uint32_t in_eax, uint32_t d0, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ++field<uint32_t>(in_eax, 0xa7c);
    gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0xa7c) + field<uint32_t>(in_eax, 0xa7c) * 4) * 4 + 0x84) = d0;
    gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0xa7c) + field<uint32_t>(in_eax, 0xa7c) * 4) * 4 + 0x88) = a0;
    gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0xa7c) + field<uint32_t>(in_eax, 0xa7c) * 4) * 4 + 0x7C) = a1;
    gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0xa7c) + field<uint32_t>(in_eax, 0xa7c) * 4) * 4 + 0x80) = a2;
    gmem<uint32_t>(in_eax + (field<uint32_t>(in_eax, 0xa7c) + field<uint32_t>(in_eax, 0xa7c) * 4 + 0x23) * 4) = a3;
    return in_eax;
}
// 0x00608A90 - error_selector_frame_update
// symbol-map: class error, confirmed
// per-frame update of the E03 error window (advance the display window)
// @lift 00608A90
// @branches 24
// @indirect 1
// @calls 004B8C30, 00609730, 0069E750, 006096E0, 005F6340, 005F6270, 004B7D70, 004B75D0, 0071D340, 006091F0
uint32_t error_selector_frame_update(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t r53;
    uint32_t r54;
    uint32_t ecx_clobber = guest_undefined();
    uint32_t t56;
    uint32_t _jt;
    uint32_t eax_unk = guest_undefined();
    uint32_t t61;
    uint32_t esi_unk = guest_undefined();
    uint32_t r63;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    a0 = g_00EAEEC0;
    if (field<uint8_t>(g_00EAEEC0, 0x78) == 0) {
        if (field<uint8_t>(field<uint32_t>(g_00EAEEC0, 0x90), 0x38) == 0) goto L_00608C2A;
        sub_004B8C30(field<uint32_t>(g_00EAEEC0, 0x90));
        if (field<uint8_t>(field<uint32_t>(g_00EAEEC0, 0xa0), 0x40) == 0) goto L_00608C2A;
        if (field<uint8_t>(g_00EAEEC0, 0x74) == 0) goto L_00608C2A;
        r53 = sub_00609730();
        if ((uint8_t)r53 == 0) goto L_00608C2A;
        if (g_00EAD0D0 == 1) {
            if (g_00EB924A != 1) goto L_00608B13;
            r54 = sub_0069E750();
            if ((uint8_t)r54 == 1) goto L_00608C2A;
        }
        sub_006096E0();
        if (field<uint8_t>(g_00EAEEC0, 0x78) != 0) {
            if (field<uint8_t>(g_00EAEEC0, 0x79) != 0) goto L_00608B9A;
        }
        t56 = ecx_clobber & 0xFFFFFF00 | field<uint8_t>(g_00EC2A08, 0x163) & 0xFF;
        field<uint8_t>(a0, 0x4) = (uint8_t)(ecx_clobber & 0xFFFFFF00 | field<uint8_t>(g_00EC2A08, 0x163) & 0xFF);
        sub_005F6340(t56, 1);
        sub_005F6270();
        if (g_00EC2488 == 0) {
            if (g_00EC2470 > 4) goto L_00608B75;
            _jt = gmem<uint32_t>(g_00EC2470 * 4 + 0x608C64);
            if (_jt != 0x608B62) {
                if (_jt == 0x608B75) goto L_00608B75;
    return invoke(_jt, a0);
            }
            t61 = field<uint32_t>(eax_unk, 0x190);
            field<uint32_t>(a0, 0x8) = field<uint32_t>(field<uint32_t>(eax_unk, 0x190), 0x48);
            field<uint32_t>(t61, 0x48) = 12;
        }
        field<uint32_t>(a0, 0xc) = 0xFFFFFFFF;
        field<uint32_t>(a0, 0x10) = 0;
        field<uint32_t>(g_00EAEEC0, 0x7c) = esi_unk;
        if (field<uint8_t>(g_00EAEEC0, 0x79) == 0) {
            field<uint8_t>(g_00EAEEC0, 0x7a) = 1;
        }
        if (field<uint32_t>(a0, 0xc) != 0xFFFFFFFF) {
            if (g_00EC2A34 == 0) goto L_00608BBB;
            r63 = sub_004B7D70(g_00EC2A34);
            if ((uint8_t)r63 != 0) goto L_00608C0B;
        }
        if (field<uint32_t>(a0, 0x14) < 5) {
            if (g_00EC2A34 == 0) {
                if (gmem<uint32_t>(field<uint32_t>(a0, 0x10) + field<uint32_t>(a0, 0x10) + (field<uint32_t>(a0, 0x10) + field<uint32_t>(a0, 0x10)) * 1 + 0x997B9C) == 0xFFFFFFFF) goto L_00608BE2;
                L_00608BE2:;
                sub_004B75D0(0, g_00EC2A34, gmem<uint32_t>(field<uint32_t>(a0, 0x10) + field<uint32_t>(a0, 0x10) + (field<uint32_t>(a0, 0x10) + field<uint32_t>(a0, 0x10)) + 0x997B90));
            }
            field<uint32_t>(a0, 0xc) = eax_unk;
            ++field<uint32_t>(a0, 0x10);
            if (field<uint32_t>(a0, 0x10) < 3) goto L_00608C0B;
            ++field<uint32_t>(a0, 0x14);
            field<uint32_t>(a0, 0x10) = 0;
        }
        if (field<uint8_t>(a0, 0x18) != 0) goto L_00608C4A;
        field<uint32_t>(a0, 0x1c) = g_00A7AF24;
        sub_0071D340(14);
        field<uint8_t>(a0, 0x18) = 1;
    } else {
        field<uint32_t>(a0, 0x14) = 0;
        field<uint32_t>(a0, 0xc) = 0xFFFFFFFF;
        field<uint32_t>(a0, 0x10) = 0;
        if (field<uint8_t>(a0, 0x18) == 0) goto L_00608C4A;
        sub_0071D340(field<uint32_t>(a0, 0x1c));
        field<uint8_t>(a0, 0x18) = 0;
    }
    _fp0 = 1.0;
    gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
    return sub_006091F0(guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), ecx_unk);
    L_00608B13:;
    L_00608B75:;
    L_00608B9A:;
    L_00608BBB:;
    L_00608C0B:;
    L_00608C2A:;
    L_00608C4A:;
}
// 0x00608C80 - error_selector_remove
// symbol-map: class error, confirmed
// removes an error id from the selector
// @lift 00608C80
// @branches 12
// @indirect 0
// @calls 00609730, 005F6220, 005F62C0, 004B7D70, 0076A540, 006096E0, 00609340
uint32_t error_selector_remove(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t42;
    uint32_t edx_unk = guest_undefined();
    uint32_t r43;
    uint32_t t48;
    uint32_t r49;
    uint32_t r51;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    L_00608C92:;
    if (gmem<uint32_t>(ecx_unk) != a0) {
        if ((int32_t)(eax_unk + 1) < 5) goto L_00608C92;
    return guest_undefined();
    }
    t42 = gmem<uint32_t>(in_eax);
    gmem<uint32_t>(gmem<uint32_t>(in_eax) + eax_unk * 4 + 0x3C) = 0x6F;
    if (eax_unk == field<uint32_t>(t42, 0x38)) {
        field<uint32_t>(edx_unk, 0x38) = ecx_unk - 1;
    }
    r43 = sub_00609730();
    if ((uint8_t)r43 == 0) {
        if (gmem<uint32_t>((a0 + a0 * 2) * 4 + 0x99846C) == 0) {
            if (g_00EC372C == 0) {
                if (field<uint32_t>(g_00EC372C, 0x8) != 4) goto L_00608CEB;
                field<uint8_t>(in_eax, 0x4) = 0;
            } else {
                if (field<uint8_t>(in_eax, 0x4) == 1) {
                    sub_005F6220();
                    sub_005F62C0(1);
                    field<uint8_t>(in_eax, 0x4) = 0;
                }
                field<uint32_t>(field<uint32_t>(eax_unk, 0x190), 0x48) = field<uint32_t>(in_eax, 0x8);
            }
            t48 = field<uint32_t>(in_eax, 0xc);
            field<uint32_t>(in_eax, 0x8) = 0;
            if (t48 != 0xFFFFFFFF) {
                if (g_00EC2A34 == 0) goto L_00608D3C;
                r49 = sub_004B7D70(g_00EC2A34);
                if ((uint8_t)r49 == 0) goto L_00608D3C;
                sub_0076A540(0);
            }
            field<uint32_t>(in_eax, 0xc) = 0xFFFFFFFF;
            field<uint32_t>(in_eax, 0x10) = 0;
        }
        if (field<uint8_t>(g_00EAEEC0, 0x79) != 1) goto L_00608D77;
        field<uint8_t>(g_00EAEEC0, 0x7b) = 1;
        return g_00EAEEC0;
    }
    r51 = sub_006096E0();
    field<uint32_t>(g_00EAEEC0, 0x7c) = r51;
    sub_00609340(g_00EAEEC0);
    L_00608D77:;
    return guest_undefined();
    L_00608CEB:;
    L_00608D3C:;
}
// 0x00608E00 - error_selector_should_display_00608E00
// symbol-map: likely
// Returns true when the error-selector singleton has a pending displayable error; checks +0x78,
//   [obj+0x90]+0x38, [obj+0xA0]+0x40 and +0x74, then hands the caller's object to 0x609730.
// @lift 00608E00
// @branches 4
// @indirect 0
// @calls 004B8C30, 00609730
uint32_t error_selector_should_display_00608E00(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a0;
    if (field<uint8_t>(g_00EAEEC0, 0x78) != 0) {
        if (field<uint8_t>(field<uint32_t>(g_00EAEEC0, 0x90), 0x38) == 0) goto L_00608E3E;
        sub_004B8C30(field<uint32_t>(g_00EAEEC0, 0x90));
        if (field<uint8_t>(field<uint32_t>(g_00EAEEC0, 0xa0), 0x40) == 0) goto L_00608E3E;
        if (field<uint8_t>(g_00EAEEC0, 0x74) != 0) goto L_00608E47;
    }
    return eax_unk & 0xFFFFFF00;
    L_00608E47:;
    return sub_00609730();
    L_00608E3E:;
}
// 0x00609050 - error_selector_show_first
// symbol-map: class error, confirmed
// first-show variant of the selector row update (same three fields)
// @lift 00609050
// @branches 1
// @indirect 5
uint32_t error_selector_show_first(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t c = guest_undefined();
    uint32_t r15;
    if (field<uint8_t>(in_edi, 0x79) == 0) {
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x637C53F8, gmem<uint32_t>((c << field<uint32_t>(in_edi, 0x7c)) + 0x9974A0), in_esi);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x5110E096, gmem<uint32_t>((c << field<uint32_t>(in_edi, 0x7c)) + 0x9974A4));
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x2DF2F51F, gmem<uint32_t>((c << field<uint32_t>(in_edi, 0x7c)) + 0x9974A8));
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x24EC03C3, 1);
        r15 = invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x1CF45CFA, 1);
        field<uint16_t>(in_edi, 0x79) = 1;
        return r15;
    }
    field<uint8_t>(in_edi, 0x7a) = 0;
    return guest_undefined();
}
// 0x006090F0 - error__helper_006090F0
// symbol-map: likely
// Error helper over fields +0x14/+0x58.
// @lift 006090F0
// @branches 1
// @indirect 2
uint32_t sub_006090F0(uint32_t in_esi, uint32_t in_edi)
{
    if (field<uint8_t>(in_edi, 0x79) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x24EC03C3, 2, in_esi);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x1CF45CFA, 2);
        field<uint8_t>(in_edi, 0x79) = 0;
    }
    field<uint8_t>(in_edi, 0x7b) = 0;
    return guest_undefined();
}
// 0x00609170 - error__helper_00609170
// symbol-map: likely
// Error helper: drives the HUD effect message and a map insert.
// @lift 00609170
// @this ecx
// @branches 2
// @indirect 0
// @calls 00886270, 008905C0, 00891070
uint32_t sub_00609170(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t22;
    uint32_t t23;
    uint32_t r24;
    uint32_t v_mC;
    (void)self;
    (void)a2;
    sub_00886270(field<uint32_t>(in_esi, 0x8), 0x15, in_edi);
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x8), 0xd4) != 0) {
        sub_008905C0(field<uint32_t>(field<uint32_t>(in_esi, 0x8), 0xd4), field<uint32_t>(field<uint32_t>(in_esi, 0x90), 0x2c), frame - 4, in_esi + 0x9C);
    }
    if (field<uint32_t>(field<uint32_t>(in_esi, 0x8), 0xd4) != 0) {
        t22 = field<uint32_t>(field<uint32_t>(in_esi, 0x8), 0xd4);
        t23 = field<uint32_t>(field<uint32_t>(in_esi, 0xa0), 0x2c);
        v_mC = 0xE0636731;
        r24 = sub_00891070(t22);
        gmem<uint32_t>(r24) = t23;
    }
    field<uint8_t>(in_esi, 0x80) = 1;
    return guest_undefined();
}
// 0x006091F0 - error__helper_006091F0
// symbol-map: likely, stdcall, 4 args
// helper used only by error methods (1/1 named callers)
// @lift 006091F0
// @this ecx
// @branches 18
// @indirect 1
// @calls 00609130, 004B8C30, 00609170, 00609050, 006090F0, 00402DE0, 00884F90
uint32_t sub_006091F0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    double _fp0;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t42;
    uint32_t ecx_unk = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (field<uint8_t>(in_eax, 0x7a) != 0) {
        if (field<uint8_t>(in_eax, 0x79) != 0) goto L_00609255;
        if (field<uint8_t>(in_eax, 0x78) == 0) {
            sub_00609130(self);
            if (field<uint8_t>(in_eax, 0x78) == 0) goto L_00609255;
        }
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x90), 0x38) == 0) goto L_00609255;
        sub_004B8C30();
        if (field<uint8_t>(field<uint32_t>(in_eax, 0xa0), 0x40) == 0) goto L_00609255;
        if (field<uint8_t>(in_eax, 0x74) == 0) goto L_00609255;
        if (field<uint8_t>(in_eax, 0x80) == 0) {
            sub_00609170(field<uint32_t>(in_eax, 0xa0), guest_undefined(), guest_undefined(), guest_undefined());
        }
        sub_00609050();
    }
    if (field<uint8_t>(in_eax, 0x7b) != 0) {
        if (field<uint8_t>(in_eax, 0x79) == 0) goto L_006092A2;
        if (field<uint8_t>(in_eax, 0x78) == 0) {
            sub_00609130();
            if (field<uint8_t>(in_eax, 0x78) == 0) goto L_006092A2;
        }
        if (field<uint8_t>(field<uint32_t>(in_eax, 0x90), 0x38) == 0) goto L_006092A2;
        sub_004B8C30();
        if (field<uint8_t>(field<uint32_t>(in_eax, 0xa0), 0x40) == 0) goto L_006092A2;
        if (field<uint8_t>(in_eax, 0x74) == 0) goto L_006092A2;
        sub_006090F0(guest_undefined(), guest_undefined());
    }
    field<uint8_t>(in_eax, 0x75) = 1;
    if (field<uint32_t>(in_eax, 0x8) != 0) {
        if (field<uint8_t>(in_eax, 0x74) == 0) {
            sub_00402DE0(in_eax);
        }
        if (field<uint32_t>(in_eax, 0x8) == 0) goto L_006092D7;
        _fp0 = a0;
        t42 = field<uint32_t>(in_eax, 0x8);
        gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
        sub_00884F90(t42, ecx_unk);
        invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x58), 0x8));
    }
    return guest_undefined();
    L_00609255:;
    L_006092A2:;
    L_006092D7:;
}
// 0x006092E0 - error_selector_update_006092E0
// symbol-map: likely
// Per-frame error-selector update: notifies the network object through vtable+0x2C, rechecks
//   the displayable flags and tail-calls 0x885AD0 on the selector's task pointer.
// @lift 006092E0
// @branches 6
// @indirect 1
// @calls 004B8C30, 00885AD0
uint32_t error_selector_update_006092E0(uint32_t in_esi, uint32_t in_edi)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    (void)in_esi;
    (void)in_edi;
    if (g_00EABAA8 != 0) {
        invoke(gmem<uint32_t>(gmem<uint32_t>(g_00EABAA8) + 0x2C), g_00EABAA8, field<uint32_t>(g_00EC29C4, 0x44));
    }
    if (field<uint8_t>(edi_unk, 0x78) != 0) {
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0x90), 0x38) == 0) goto L_00609338;
        sub_004B8C30(field<uint32_t>(edi_unk, 0x90), esi_unk);
        if (field<uint8_t>(field<uint32_t>(edi_unk, 0xa0), 0x40) == 0) goto L_00609338;
        if (field<uint8_t>(edi_unk, 0x74) == 0) goto L_00609338;
        if (field<uint32_t>(edi_unk, 0x8) == 0) goto L_00609338;
    return sub_00885AD0();
    }
    return guest_undefined();
    L_00609338:;
}
// 0x00609340 - error_selector_read_row
// symbol-map: class error, confirmed
// reads one selector row into the properties struct
// @lift 00609340
// @this ecx
// @branches 0
// @indirect 3
uint32_t error_selector_read_row(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t c = guest_undefined();
    (void)self;
    invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x637C53F8, gmem<uint32_t>((c << field<uint32_t>(in_edi, 0x7c)) + 0x9974A0), in_esi);
    invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x5110E096, gmem<uint32_t>((c << field<uint32_t>(in_edi, 0x7c)) + 0x9974A4));
    return invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x2DF2F51F, gmem<uint32_t>((c << field<uint32_t>(in_edi, 0x7c)) + 0x9974A8));
}
// 0x00609580 - fnptr_clijsonserializer_member_006_00609580
// symbol-map: likely, thiscall
// function pointer installed by clIJsonSerializer__member_00609510
// @lift 00609580
// @this ecx
// @branches 4
// @indirect 0
// @calls 006096E0, 006092E0
uint32_t fnptr_clijsonserializer_member_006_00609580(uint32_t self, uint32_t in_edi)
{
    uint32_t r7;
    if ((int32_t)field<uint32_t>(self, 0x38) >= 0) {
        if (field<uint32_t>(self, 0x54) == 0) goto L_006095B3;
        r7 = sub_006096E0(self, in_edi);
        if (r7 != 0x6F) {
            if (field<uint8_t>(g_00EC2A08, 0x1a1) == 1) goto L_006095B2;
            sub_006092E0();
        }
    }
    return guest_undefined();
    L_006095B2:;
    L_006095B3:;
}
// 0x006096E0 - error_selector_select_id
// symbol-map: class error, confirmed
// selects an error id for display
// @lift 006096E0
// @this ecx
// @branches 5
// @indirect 0
uint32_t error_selector_select_id(uint32_t self, uint32_t in_edi, uint32_t a0)
{
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    (void)self;
    (void)a0;
    goto L_006096F0;
    do {
        if (gmem<uint32_t>(esi_unk) != 0x6F) {
            if (gmem<uint32_t>(ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2) + (ecx_unk + ecx_unk * 2 + (ecx_unk + ecx_unk * 2)) + 0x998468) == 0) goto L_00609715;
            if (field<uint8_t>(in_edi, 0x58) != 1) goto L_00609720;
            if (field<uint8_t>(ecx_unk, 0x998472) != 0) goto L_00609720;
        }
    } while ((int32_t)(edx_unk + 1) < 5);
    return 0x6F;
    L_00609720:;
    return gmem<uint32_t>(in_edi + edx_unk * 4 + 0x3C);
    L_006096F0:;
    L_00609715:;
}
// 0x00609730 - error_selector_has_displayable
// symbol-map: class error, confirmed
// returns whether any queued error is displayable
// @lift 00609730
// @this ecx
// @branches 12
// @indirect 0
// @calls 0069E690, 0069E750
uint32_t error_selector_has_displayable(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r7;
    uint32_t r8;
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (field<uint8_t>(g_00EC2A08, 0x1a1) != 0) {
        if (g_00EAD0D0 != 1) goto L_006097C4;
        if (field<uint32_t>(g_00EC372C, 0x8) != 4) goto L_006097C4;
        r7 = sub_0069E690(g_00EC372C, 0);
        return r7 & 0xFFFFFF00;
    }
    if (g_00EAD0D0 == 1) {
        if (g_00EB924A != 1) goto L_00609787;
        r8 = sub_0069E750(self);
        if ((uint8_t)r8 != 1) goto L_00609787;
        L_00609781:;
        return eax_unk & 0xFFFFFF00 | 1;
    }
    do {
        if (ecx_unk <= 4) {
            if (gmem<uint32_t>(edx_unk) == 0x6F) goto L_006097BA;
            if (field<uint8_t>(esi_unk, 0x58) == 1) {
                if (gmem<uint8_t>((eax_unk + eax_unk * 2) * 4 + 0x998472) == 0) goto L_006097BA;
            }
            if (gmem<uint32_t>((eax_unk + eax_unk * 2) * 4 + 0x998468) == 1) goto L_00609781;
        }
    } while ((int32_t)(ecx_unk + 1) < 5);
    L_006097C4:;
    return eax_unk & 0xFFFFFF00;
    L_00609787:;
    L_006097BA:;
}
    }
}
