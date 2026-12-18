// ---------------------------------------------------------------------------
// anim.cpp - reconstructed glue sources, group "anim" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/anim.h"
namespace mkdx {
    namespace glue {
// 0x00786D80 - anim_tick_to_frame_00786D80
// symbol-map: likely
// Converts the tick counter at this+0x84 into a frame index (60 ticks per frame) and syncs
//   this+0x78/+0x7C/+0x80.
// @lift 00786D80
// @branches 0
// @indirect 4
// @calls 008F1A20
uint32_t anim_tick_to_frame_00786D80(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t t8;
    uint32_t r9;
    uint32_t t10;
    uint32_t _ft0;
    double _fp0;
    _ft0 = fpu_top;
    _fp0 = field<uint32_t>(in_eax, 0x84);
    _fp0 = _fp0 / g_00A17738;
    t8 = field<uint32_t>(in_eax, 0x78);
    field<uint32_t>(in_eax, 0x7c) = field<uint32_t>(in_eax, 0x78);
    r9 = sub_008F1A20(in_edi, in_esi);
    t10 = field<uint32_t>(in_eax, 0x58);
    field<uint32_t>(in_eax, 0x80) = t8 - r9;
    invoke(field<uint32_t>(t10, 0x14), 0x523D5B85, t8 - r9);
    invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x58), 0x14), 0x91A9CDCC, 0);
    invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x58), 0x14), 0x7181E5D5, 0);
    return invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x58), 0x14), 0x4069FF48, 0);
}
// 0x00786DF0 - anim_timer_reset_00786DF0
// symbol-map: likely
// Resets the animation timer to zero, clears the frame snapshot and notifies the four
//   listeners.
// @lift 00786DF0
// @branches 2
// @indirect 6
uint32_t anim_timer_reset_00786DF0(uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    double _fp0;
    uint32_t t19;
    uint32_t t20;
    (void)in_esi;
    (void)a2;
    if (field<uint8_t>(in_edi, 0x8a) == 0) {
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0xDE519B6);
        field<uint8_t>(in_edi, 0x8b) = 1;
    } else {
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x7EAE8651);
    }
    if (a0 != 0) {
        _fp0 = 0.0;
        t19 = field<uint32_t>(in_edi, 0x78);
        t20 = field<uint32_t>(in_edi, 0x58);
        field<uint32_t>(in_edi, 0x84) = f2u(_fp0);
        field<uint32_t>(in_edi, 0x80) = t19;
        field<uint32_t>(in_edi, 0x7c) = t19;
        invoke(field<uint32_t>(t20, 0x14), 0x523D5B85, t19);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x91A9CDCC, 0);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x7181E5D5, 0);
        invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x58), 0x14), 0x4069FF48, 0);
        field<uint16_t>(in_edi, 0x88) = 0;
    }
    field<uint8_t>(in_edi, 0x8a) = 1;
    return guest_undefined();
}
// 0x00786F30 - anim_tick_advance_00786F30
// symbol-map: likely
// Advances the tick counter at this+0x84 by N*60 ticks (60 per frame), clamping at zero and
//   recording the requested frames at +0x8B.
// @lift 00786F30
// @branches 1
// @indirect 0
// @calls 008F1A20
uint32_t anim_tick_advance_00786F30(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t a5, uint32_t a0, uint32_t a1)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t fpu_sw;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t r3;
    double _fp0;
    double _fp1;
    double _fp2;
    double _fp3;
    int64_t _p = guest_undefined();
    (void)a5;
    _ft0 = fpu_top;
    _fp0 = a0;
    _fp1 = g_00A17738;
    _fp0 = _fp0 * _fp1;
    _fp0 = field<uint32_t>(in_esi, 0x84) - _fp0;
    a1 = _fp0;
    _fp2 = _fp0;
    field<uint32_t>(in_esi, 0x84) = f2u(_fp2);
    _fp3 = 0.0;
    fpu_sw = fcompare(_fp3, _fp2);
    if (((uint8_t)((in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) == 0) {
        _ft0 = _ft0 + 5 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp1 = _fp0;
        field<uint8_t>(in_esi, 0x8b) = (uint8_t)(in_ebx & 0xFFFFFF00 | a1 & 0xFF);
        _fp2 = _fp1;
        field<uint32_t>(in_esi, 0x84) = f2u(_fp2);
        return in_eax & 0xFFFF0000 | fpu_sw & 0xFFFF;
    }
    _ft0 = _ft0 + 5 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    r3 = sub_008F1A20();
    _ft0 = _ft0 + 1 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    a1 = (c >> ((int32_t)c >> (_p >> 0x20) + r3)) + ((int32_t)c >> (_p >> 0x20) + r3);
    field<uint8_t>(in_esi, 0x8b) = (uint8_t)(in_ebx & 0xFFFFFF00 | a1 & 0xFF);
    _fp0 = _fp0 * ((c >> ((int32_t)c >> (_p >> 0x20) + r3)) + ((int32_t)c >> (_p >> 0x20) + r3));
    field<uint32_t>(in_esi, 0x84) = f2u(_fp0);
    return (c >> ((int32_t)c >> (_p >> 0x20) + r3)) + ((int32_t)c >> (_p >> 0x20) + r3);
}
// 0x007B5690 - notify_state_begin
// symbol-map: class anim, confirmed, cdecl, 0 args
// latch 0->1 on [eax+0x8C] and send (0x57FE36BD, 1) to the listener's vtable slot 5
//   ([obj+0x64]->[vtbl+0x14]); no-op when already set
// @lift 007B5690
// @branches 1
// @indirect 1
uint32_t notify_state_begin(uint32_t in_eax)
{
    if (field<uint8_t>(in_eax, 0x8c) == 0) {
        field<uint8_t>(in_eax, 0x8c) = 1;
        invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0x57FE36BD, 1);
    }
    return guest_undefined();
}
// 0x007B56C0 - notify_state_end
// symbol-map: class anim, confirmed, cdecl, 0 args
// latch 1->0 on [eax+0x8C] and send (0x57FE36BD, 2) to the listener's vtable slot 5; inverse of
//   0x7B5690
// @lift 007B56C0
// @branches 1
// @indirect 1
uint32_t notify_state_end(uint32_t in_eax)
{
    if (field<uint8_t>(in_eax, 0x8c) != 0) {
        field<uint8_t>(in_eax, 0x8c) = 0;
        invoke(field<uint32_t>(field<uint32_t>(in_eax, 0x64), 0x14), 0x57FE36BD, 2);
    }
    return guest_undefined();
}
// 0x007E2600 - table_dispatch_007E2600
// symbol-map: likely, thiscall
// address appears in a run of function pointers (indirect dispatch table)
// @lift 007E2600
// @this ecx
// @branches 2
// @indirect 1
// @calls 00794080, 007B5690, 007B56C0
uint32_t table_dispatch_007E2600(uint32_t self, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t r19;
    uint32_t t23;
    double _fp0;
    r19 = sub_00794080(self, in_edi, in_esi);
    if ((uint8_t)r19 == 0) {
        if (field<uint8_t>(field<uint32_t>(self, 0xc8), 0x98c70c) == 0) {
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(self, 0x38), 0x580), 0x14), 0x16EF4ED9, 3);
            sub_007B5690();
        } else {
            sub_007B56C0();
        }
        _fp0 = 0.0;
        t23 = field<uint32_t>(self, 0xc0);
        field<uint32_t>(field<uint32_t>(self, 0xc0), 0x4) = f2u(_fp0);
        field<uint8_t>(t23, 0x8) = 1;
        field<uint32_t>(self, 0xc4) = 2;
    }
    return guest_undefined();
}
    }
}
