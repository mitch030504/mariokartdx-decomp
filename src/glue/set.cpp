// ---------------------------------------------------------------------------
// set.cpp - B23-glue group "set" (59 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/set.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00406020 branches=0 indirect=0 residual=0
uint32_t set_field_0x18_00406020()
{
    uint32_t eax;
    uint32_t ecx;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;

    fp0 = 0.0;
    ecx = (ecx & ~0xFFu) | (1 & 0xFFu);
    At<float>((eax + 0x24)) = fp0;
    fp1 = 1.0;
    At<float>((eax + 0x28)) = fp1;
    At<float>((eax + 0x30)) = fp1;
    At<float>((eax + 0x2c)) = fp0;
    fp2 = static_cast<float>(g_A17AA0);
    At<float>((eax + 4)) = fp2;
    At<uint8_t>(eax) = (ecx & 0xFFu);
    At<uint8_t>((eax + 0xc)) = (ecx & 0xFFu);
    At<uint8_t>((eax + 0x18)) = (ecx & 0xFFu);
    At<uint32_t>((eax + 0x1c)) = 4;
    At<float>((eax + 8)) = fp1;
    fp3 = static_cast<float>(g_946784);
    At<float>((eax + 0x10)) = fp3;
    At<float>((eax + 0x14)) = fp1;
    fp4 = static_cast<float>(g_992688);
    At<float>((eax + 0x20)) = fp4;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 004271A0 branches=0 indirect=0 residual=0 this=ecx
uint32_t set_field_0x200_004271A0(uint32_t self)
{
    At<uint32_t>((self + 0x200)) = 0;
    return {};
    return {};
    return {};
}
// @lift 004275A0 branches=0 indirect=0 residual=0 this=ecx
uint32_t set_field_0x428_004275A0(uint32_t self)
{
    At<uint32_t>((self + 0x428)) = 0;
    return {};
    return {};
    return {};
}
// @lift 004294D0 branches=1 indirect=0 residual=0
uint32_t set_field_0x4_004294D0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    edi = ecx;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_init_008B31C5(edi, esi, ecx);
    At<uint32_t>(edi) = eax;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    global_get_AAA5A0_008B307F();
    ecx = (StackFrameBase() + 0xfffffffc);
    esi = eax;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    table_AAA538_set(0);
    eax = At<uint32_t>((esi + 4));
    if (eax >= 0xffffffff) goto L_004294FC;
    eax = eax + 1;
    At<uint32_t>((esi + 4)) = eax;
    L_004294FC:
    ecx = (StackFrameBase() + 0xfffffffc);
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    table_AAA538_lookup();
    eax = edi;
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0046C190 branches=0 indirect=1 residual=0
uint32_t set_field_0x14_0046C190()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 1, esi);
    return {};
}
// @lift 0048A790 branches=0 indirect=1 residual=0
uint32_t set_field_0x8_0048A790()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943190, ecx, eax, esi, StackFrameBase());
    return eax;
}
// @lift 005F46B0 branches=1 indirect=0 residual=0
uint32_t set_field_0x264_005F46B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = g_EABAA8;
    At<uint32_t>((esi + 0x25c)) = eax;
    eax = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    SystemImpl__vtable_init_005F4940();
    ecx = esi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    set_field_0x264__helper_005F4A40(ecx);
    if (g_EC2B60 != 0) goto L_005F46E3;
    eax = eax;
    ecx = ecx;
    edx = edx;
    operator_new_wrapper_005F4B40();
    ecx = g_EC2B60;
    eax = eax;
    ecx = ecx;
    edx = edx;
    msg_effects_texture_005EA690(ecx);
    L_005F46E3:
    edx = g_EAD0B0;
    edx = edx + 0x7a4;
    At<uint32_t>((esi + 0x264)) = edx;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 006012C0 branches=1 indirect=0 residual=0 args=3
uint32_t set_field_0x4_006012C0(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = a2;
    if ((eax & eax) == 0) goto L_006012D5;
    ecx = a1;
    edx = a0;
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = edx;
    L_006012D5:
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00601330 branches=1 indirect=0 residual=0 args=3
uint32_t set_field_0x4_00601330(uint32_t, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;

    eax = a2;
    if ((eax & eax) == 0) goto L_00601343;
    ecx = a1;
    At<uint32_t>(eax) = ecx;
    At<uint8_t>((eax + 4)) = 1;
    L_00601343:
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00601AD0 branches=2 indirect=0 residual=1
uint32_t set_field_0x4_00601AD0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    esi = At<uint32_t>((edx + 4));
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    if (!ZeroFlag()) goto L_00601ADC;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    L_00601ADC:
    esi = Pop32();
    if (esi != 6) goto L_00601AEF;
    At<uint32_t>((edx + 4)) = ecx;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    At<uint8_t>(((ecx + (edx * 1)) + 0x117)) = 0;
    L_00601AEF:
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00605900 branches=0 indirect=1 residual=0 args=3
uint32_t set_field_0x14_00605900(uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, ecx, 0x6059d2, ecx, 0x6059bb, eax, 1, 1, edi, 0x605998, g_9B3404, 2, 0x605985, 0x60596f, g_9B07D8, 0x12, 0x60593e, edi, 0, 0x54, eax, edi, esi, ebx, eax, g_910AC8, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 00606870 branches=0 indirect=0 residual=0
uint32_t set_field_0x4_00606870()
{
    uint32_t eax;
    uint32_t esi;

    esi = eax;
    eax = (esi + 0x20);
    eax = eax;
    esi = esi;
    clImpl__helper_00606680(esi);
    At<uint32_t>(esi) = 0x59414c50;
    At<uint32_t>((esi + 4)) = 0x4f4d4544;
    eax = eax;
    esi = esi;
    ArcadeIo__member_006068A0();
    eax = esi;
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0060FB90 branches=1 indirect=0 residual=1 this=ecx
uint32_t set_field_0x20_0060FB90(uint32_t self)
{
    uint32_t eax;

    eax = At<uint32_t>((self + 0x20));
    if ((SignFlag()==OverflowFlag())) goto L_0060FB9F;
    eax = eax + 1;
    At<uint32_t>((self + 0x20)) = eax;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    L_0060FB9F:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00657B0D branches=1 indirect=0 residual=0 args=12
uint32_t set_field_0x4_00657B0D(uint32_t, uint32_t, uint32_t a2, uint32_t a3, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a11)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = 3;
    goto L_00657B1D;
    if ((eax & eax) == 0) goto L_00657B45;
    L_00657B1D:
    ecx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0x18));
    ebx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0x14));
    ecx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0xc));
    edx = At<uint32_t>(((StackPointer() + (eax * 8)) + 0x10));
    eax = ((StackPointer() + (eax * 8)) + 0x14);
    At<uint32_t>((eax + 0xfffffff8)) = ebx;
    ebx = At<uint32_t>((eax + 4));
    At<uint32_t>((eax + 0xfffffffc)) = ebx;
    At<uint32_t>(eax) = ecx;
    At<uint32_t>((eax + 4)) = edx;
    L_00657B45:
    esi = (esi + 4);
    At<uint32_t>((StackPointer() + 0x10)) = a2 - edi;
    alias_of___security_check_cookie_00657ACA();
    ecx = a11;
    eax = a3;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ecx = (ecx ^ StackPointer());
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    security_check_cookie();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 006697D0 branches=2 indirect=0 residual=0 args=1
uint32_t set_field_0x9_006697D0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    if (edx != 0x14) goto L_006697DD;
    ebx = (ebx ^ ebx);
    goto L_006697E6;
    L_006697DD:
    ecx = At<uint32_t>(esi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    alias_of_car_state_slot_array_get_00658F50(ecx);
    ebx = eax;
    L_006697E6:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    clCarAct__effect_begin(esi, edi);
    eax = At<uint32_t>(esi);
    ecx = (ecx & ~0xFFu) | (At<uint8_t>((eax + 0x348)) & 0xFFu);
    edx = a0;
    eax = eax + 0x6d8;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    clmakecarbase_effect__006696F0(esi, eax, ebx, 1);
    At<uint32_t>(((esi + (edi * 4)) + 8)) = eax;
    if ((eax & eax) == 0) goto L_0066981A;
    At<uint8_t>((eax + 9)) = 1;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    L_0066981A:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 0069C990 branches=1 indirect=0 residual=0 args=3
uint32_t set_field_0x38_0069C990(uint32_t, uint32_t a1, uint32_t a2)
{
    uint32_t eax;

    if ((int32_t)a1 <= (int32_t)0) goto L_0069C9A0;
    eax = a2;
    At<uint8_t>((eax + 0x38)) = 0;
    L_0069C9A0:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0069FA10 branches=4 indirect=0 residual=1
uint32_t set_field_0x2_0069FA10()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = (eax + 0xb9e);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x16;
    edi = 6;
    ebx = (ebx ^ ebx);
    ebx = ebx;
    L_0069FA30:
    esi = (esi ^ esi);
    L_0069FA32:
    At<uint32_t>((eax + 0xfffffffe)) = 1;
    At<uint32_t>((eax + 2)) = ebx;
    ecx = (ecx ^ ecx);
    edi = edi;
    edx = At<uint32_t>(((StackFrameBase() + (ecx * 4)) + 0xfffffffc));
    if (edx == 0) goto L_0069FA4D;
    if (esi == 0) goto L_0069FA55;
    L_0069FA4D:
    ecx = (ecx + 1);
    goto L_0069FA59;
    L_0069FA55:
    At<uint8_t>((eax + 0xffffffff)) = 1;
    L_0069FA59:
    esi = (esi + 1);
    eax = (eax + 8);
    if ((int32_t)esi < (int32_t)0x14) goto L_0069FA32;
    edi = edi - 1;
    if (!ZeroFlag()) goto L_0069FA30;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 006A6410 branches=3 indirect=0 residual=0
uint32_t set_field_0x973_006A6410()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    eax = g_EB8F88;
    edi = ecx;
    if ((eax & eax) == 0) goto L_006A6421;
    if (eax != 4) goto L_006A6445;
    L_006A6421:
    if (At<uint32_t>((edi + 0x6cc)) != 9) goto L_006A6445;
    esi = (edi + 0x578);
    At<uint8_t>((edi + 0x973)) = 1;
    eax = eax;
    esi = esi;
    edi = edi;
    hint_tips_helper_006B4D90(esi, edi);
    At<uint32_t>((edi + 0x7c)) = 0xc;
    esi = Pop32();
    L_006A6445:
    edi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 006A6CB0 branches=1 indirect=0 residual=0
uint32_t set_field_0x973_006A6CB0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    edi = ecx;
    eax = At<uint32_t>((edi + 0x95c));
    if (At<uint32_t>((eax + 0x8c)) != 0xf) goto L_006A6CDD;
    esi = (edi + 0x578);
    At<uint8_t>((edi + 0x973)) = 1;
    eax = eax;
    esi = esi;
    edi = edi;
    hint_tips_helper_006B4D90(esi, edi);
    At<uint32_t>((edi + 0x7c)) = 0xc;
    esi = Pop32();
    L_006A6CDD:
    edi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 006D6670 branches=2 indirect=0 residual=0
uint32_t set_field_0x100_006D6670()
{
    uint32_t eax;
    uint32_t esi;
    uint32_t edi;

    esi = At<uint32_t>((edi + 0x100));
    if ((esi & esi) == 0) goto L_006D6696;
    eax = esi;
    eax = eax;
    esi = esi;
    clVfx__is_alive(esi);
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_006D669A;
    eax = eax;
    esi = esi;
    clVfx__destroy_instance(esi);
    At<uint32_t>((edi + 0x100)) = 0;
    L_006D6696:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    L_006D669A:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    esi = Pop32();
    eax = eax;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 006DF5F0 branches=0 indirect=1 residual=0 args=1
uint32_t set_field_0x200_006DF5F0(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x6df640, esi, 0x6df617, 3, 1, 1, esi, StackFrameBase());
    return {};
}
// @lift 00719000 branches=0 indirect=0 residual=0
uint32_t set_field_0x4_00719000()
{
    uint32_t eax;
    uint32_t ecx;

    eax = ecx;
    At<uint32_t>((eax + 4)) = 0;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00719010 branches=0 indirect=0 residual=0
uint32_t set_field_0x8_00719010()
{
    uint32_t eax;
    uint32_t ecx;

    eax = ecx;
    At<uint32_t>((eax + 8)) = 0;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00738F00 branches=1 indirect=0 residual=0
uint32_t set_field_0x4_00738F00()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int64_t _p;

    At<uint32_t>((esi + 4)) = eax;
    ecx = 1;
    edx = (esi + 8);
    L_00738F10:
    edi = eax;
    edi = (0x1e >> 4);
    eax = (eax ^ edi);
    _p = ((int64_t)(int32_t)(eax) * 0x6c078965);
    eax = (uint32_t)_p;
    eax = (eax + ecx);
    At<uint32_t>(edx) = eax;
    ecx = (ecx + 1);
    edx = (edx + 4);
    if ((int32_t)ecx < (int32_t)0x270) goto L_00738F10;
    At<uint32_t>(esi) = 0x270;
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0074AAA0 branches=0 indirect=1 residual=0
uint32_t set_field_0x8_0074AAA0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x74aada, 0x74aacc, 0xa0, 0x74aab8, 1, 0x74aaa6, esi);
    return {};
}
// @lift 007655C0 branches=1 indirect=0 residual=0
uint32_t set_field_0x40_007655C0()
{
    uint32_t eax;

    eax = At<uint32_t>(g_netSyncObject);
    if ((eax & eax) == 0) goto L_007655D3;
    eax = At<uint32_t>((eax + 4));
    At<uint32_t>((eax + 0x40)) = 0;
    L_007655D3:
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0076A650 branches=0 indirect=0 residual=0
uint32_t set_field_0x138_0076A650()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = g_EC2A08;
    ecx = (ecx & ~0xFFu) | (((ecx & 0xFFu) ^ (ecx & 0xFFu)) & 0xFFu);
    edx = (edx ^ edx);
    At<uint32_t>((eax + 0x138)) = 0x1e0028;
    At<uint16_t>((eax + 0x136)) = (edx & 0xFFFFu);
    At<uint8_t>((eax + 0x13c)) = (ecx & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 007B87F0 branches=0 indirect=0 residual=0
uint32_t set_field_0x4_007B87F0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = ecx;
    At<uint32_t>(eax) = 0xffffffff;
    At<uint32_t>((eax + 4)) = 0;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00802D20 branches=2 indirect=0 residual=0
uint32_t set_field_0x50_00802D20()
{
    uint32_t eax;
    uint32_t edi;

    edi = eax;
    if (At<uint8_t>((edi + 0x5c)) != 1) goto L_00802D4A;
    eax = eax;
    edi = edi;
    update_check_predicate(edi, edi);
    if ((eax & 0xFFu) != 1) goto L_00802D4A;
    eax = eax;
    edi = edi;
    uses_crt_00802CC0();
    eax = (eax ^ eax);
    At<uint32_t>((edi + 0x4c)) = eax;
    At<uint32_t>((edi + 0x50)) = eax;
    At<uint16_t>((edi + 0x5c)) = 0x100;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    L_00802D4A:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00838F30 branches=0 indirect=1 residual=0 args=2
uint32_t set_field_0x180_00838F30(uint32_t, uint32_t)
{
    uint32_t ecx;

    VCall(g_943170, ecx, g_EABAAC, 0x838f47, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00838F70 branches=0 indirect=1 residual=0 args=2
uint32_t set_field_0x184_00838F70(uint32_t, uint32_t)
{
    uint32_t ecx;

    VCall(g_943170, ecx, g_EABAAC, 0x838f87, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839000 branches=0 indirect=1 residual=0 args=2
uint32_t set_field_0x18C(uint32_t, uint32_t)
{
    uint32_t ecx;

    VCall(g_943170, ecx, g_EABAAC, 0x839017, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839700 branches=0 indirect=1 residual=0 args=2
uint32_t set_field_0x2B0(uint32_t, uint32_t)
{
    VCall(g_943170, g_EABAAC, 0x839717, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839900 branches=0 indirect=1 residual=0 args=6
uint32_t set_field_block_0x2DC(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t ecx;

    VCall(g_943170, ecx, g_EABAAC, 0x839917, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839B90 branches=0 indirect=1 residual=0 args=1
uint32_t set_field_0x305_00839B90(uint32_t)
{
    VCall(g_943170, g_EABAAC, 0x839ba7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839ED0 branches=0 indirect=1 residual=0 args=2
uint32_t set_field_0x315_00839ED0(uint32_t, uint32_t)
{
    uint32_t ecx;

    VCall(g_943170, ecx, g_EABAAC, 0x839ee7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839F90 branches=0 indirect=1 residual=0 args=2
uint32_t set_field_0x313_00839F90(uint32_t, uint32_t)
{
    uint32_t ecx;

    VCall(g_943170, ecx, g_EABAAC, 0x839fa7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A090 branches=0 indirect=1 residual=0 args=2
uint32_t set_field_0x324_0083A090(uint32_t, uint32_t)
{
    uint32_t ecx;

    VCall(g_943170, ecx, g_EABAAC, 0x83a0a7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0084BD90 branches=0 indirect=1 residual=0
uint32_t set_field_0x4_0084BD90()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943190, ecx, eax, esi, StackFrameBase());
    return eax;
}
// @lift 0084BE50 branches=0 indirect=1 residual=0
uint32_t set_field_0x4_0084BE50()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943190, ecx, ecx, 0x84be6f, eax, esi, StackFrameBase());
    return eax;
}
// @lift 0084C260 branches=0 indirect=0 residual=0
uint32_t set_field_0x4_0084C260()
{
    uint32_t eax;
    uint32_t ecx;

    eax = ecx;
    At<uint32_t>(eax) = 0;
    At<uint32_t>((eax + 4)) = 0;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00868C60 branches=0 indirect=0 residual=0 args=3
uint32_t set_field_0x4_00868C60(uint32_t, uint32_t, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;

    ecx = a2;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    At<uint8_t>((ecx + 4)) = (eax & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0088B8F0 branches=0 indirect=0 residual=0 this=ecx
uint32_t set_field_0x4_0088B8F0(uint32_t self)
{
    At<uint32_t>(self) = 0;
    At<uint32_t>((self + 4)) = 0;
    return {};
    return {};
    return {};
}
// @lift 008928E0 branches=1 indirect=0 residual=1
uint32_t set_field_0x4_008928E0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = (eax + (eax * 2));
    eax = (eax + eax);
    eax = eax + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    global_hook_dispatch(eax, ecx);
    At<uint32_t>((esi + 4)) = eax;
    if (!ZeroFlag()) goto L_008928FC;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_008928FC:
    ecx = (esi + 8);
    eax = eax;
    ecx = ecx;
    edx = edx;
    memset(ecx, 0, 0x1000);
    edx = At<uint32_t>((esi + 4));
    At<uint32_t>(esi) = edx;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 0089D410 branches=3 indirect=0 residual=2 args=3
uint32_t set_field_0x4_0089D410(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    double st[8];
    int64_t _p;

    ft0 = fpu_top;
    eax = a1;
    fp0 = BitCastFloat(a2);
    fp1 = fp0;
    ebx = a0;
    At<uint32_t>((esi + 4)) = ebx;
    edi = At<uint32_t>(eax);
    At<uint32_t>((esi + 0x9c)) = edi;
    st[(ft0 + 6) & 7] = fp1;
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 6) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    ftol2(edi, ebx);
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    _p = ((int64_t)(int32_t)(eax) * edi);
    eax = (uint32_t)_p;
    At<uint32_t>((esi + 0xb0)) = eax;
    At<float>(StackPointer()) = fp0;
    fpu_top = (ft0 + 1) & 7;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    Model__helper_0089E320(esi, ebx, eax, ecx);
    edi = Pop32();
    ebx = Pop32();
    if (At<uint8_t>((esi + 0xc)) == 0) goto L_0089D453;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    L_0089D453:
    ecx = At<uint32_t>((esi + 4));
    ecx = At<uint32_t>((ecx + 0x4c));
    //? _r_ecx = flags_dec_m(c, _r_ecx, 4, 18u);
    if (!ZeroFlag()) goto L_0089D46C;
    if (eax == 0xffffffff) goto L_0089D46C;
    edx = a1;
    eax = At<uint32_t>(edx);
    At<uint32_t>((esi + 0xb0)) = eax;
    L_0089D46C:
    eax = (eax | 0xffffffff);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008A15E0 branches=0 indirect=1 residual=0 args=2
uint32_t Root__helper_008A15E0(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, 0x8a1712, ebx, 0x8a1701, 0x8a16e1, 0x8a16c1, esi, 0x8a16b3, esi, 0x8a1683, ebx, 0, 0x8a1650, ebx, 0, 0x8a160b, edx, 0, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008A17D0 branches=0 indirect=1 residual=0 args=2
uint32_t Root__helper_008A17D0(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, 0x8a1902, ebx, 0x8a18f1, 0x8a18d1, 0x8a18b1, esi, 0x8a18a3, esi, 0x8a1873, ebx, 0, 0x8a1840, ebx, 0, 0x8a17fb, edx, 0, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008A1A20 branches=0 indirect=1 residual=0 args=2
uint32_t Root__helper_008A1A20(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, 0x8a1b52, ebx, 0x8a1b41, 0x8a1b21, 0x8a1b01, esi, 0x8a1af3, esi, 0x8a1ac3, ebx, 0, 0x8a1a90, ebx, 0, 0x8a1a4b, edx, 0, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008A1C20 branches=0 indirect=1 residual=0 args=1
uint32_t set_field_0x4_008A1C20(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, edx, 0, esi, StackFrameBase());
    return eax;
}
// @lift 008A1C80 branches=0 indirect=1 residual=0 args=2
uint32_t Root__helper_008A1C80(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, 0x8a1dc1, ebx, 0x8a1dad, 0x8a1d87, 0x8a1d67, esi, 0x8a1d59, esi, 0x8a1d26, ebx, 0, 0x8a1cf0, ebx, 0, 0x8a1ca8, edx, 0, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008A1DE0 branches=0 indirect=1 residual=0 args=2
uint32_t Root__helper_008A1DE0(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, 0x8a1f12, ebx, 0x8a1f01, 0x8a1ee1, 0x8a1ec1, esi, 0x8a1eb3, esi, 0x8a1e83, ebx, 0, 0x8a1e50, ebx, 0, 0x8a1e0b, edx, 0, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008A2030 branches=0 indirect=1 residual=0 args=2
uint32_t Root__helper_008A2030(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, 0x8a2162, ebx, 0x8a2151, 0x8a2131, 0x8a2111, esi, 0x8a2103, esi, 0x8a20d3, ebx, 0, 0x8a20a0, ebx, 0, 0x8a205b, edx, 0, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008B27A0 branches=0 indirect=0 residual=0 this=xmm0
uint32_t set_field_0x18_008B27A0(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    XmmReg xmm0;
    XmmReg _s;

    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    eax = ecx;
    At<float>((eax + 4)) = xmm0.f32[0];
    At<uint32_t>((eax + 0x18)) = 0;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008B39FD branches=0 indirect=0 residual=0 args=3
uint32_t set_fields_0x20_0x24_008B39FD(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edi;

    edi = edi;
    ecx = a1;
    eax = a0;
    At<uint32_t>((eax + 0x20)) = ecx;
    ecx = a2;
    At<uint32_t>((eax + 0x24)) = ecx;
    eax = eax;
    ecx = ecx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008B3A13 branches=0 indirect=0 residual=0 args=3
uint32_t set_field_0x8_008B3A13(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edi;

    edi = edi;
    eax = a0;
    ecx = a1;
    At<uint32_t>((eax + 8)) = ecx;
    ecx = a2;
    At<uint32_t>(eax) = g_8B39FD;
    At<uint32_t>((eax + 0xc)) = ecx;
    eax = eax;
    ecx = ecx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008CD520 branches=0 indirect=1 residual=0
uint32_t set_field_0x4_008CD520()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(ecx, ecx, 0x8cd545, edi, 0, edx, 0x8cd532, eax, edi, esi, ebx, ecx);
    return eax;
}
// @lift 008D8440 branches=0 indirect=1 residual=0 this=xmm0
uint32_t set_field_0x4_008D8440(uint32_t)
{
    uint32_t eax;

    VCall(g_943190, 0x8d8467, eax);
    return eax;
}
// @lift 008E6D00 branches=0 indirect=0 residual=0 args=1
uint32_t set_field_0x268_008E6D00(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t returnAddress;

    eax = a0;
    ecx = returnAddress;
    At<uint32_t>((eax + 0x26c)) = ecx;
    At<uint32_t>((eax + 0x268)) = 0;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008ECB70 branches=0 indirect=0 residual=0 this=xmm0
uint32_t set_field_0x20_008ECB70(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    XmmReg xmm0;

    xmm0.u64[0] = static_cast<uint64_t>(g_948B64);
    xmm0.u64[1] = 0;
    ecx = g_948B84;
    At<double>(eax) = xmm0.f64[0];
    xmm0.u64[0] = static_cast<uint64_t>(g_948B6C);
    xmm0.u64[1] = 0;
    At<double>((eax + 8)) = xmm0.f64[0];
    xmm0.u64[0] = static_cast<uint64_t>(g_948B74);
    xmm0.u64[1] = 0;
    At<double>((eax + 0x10)) = xmm0.f64[0];
    xmm0.u64[0] = static_cast<uint64_t>(g_948B7C);
    xmm0.u64[1] = 0;
    At<double>((eax + 0x18)) = xmm0.f64[0];
    At<uint32_t>((eax + 0x20)) = ecx;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
}
