// ---------------------------------------------------------------------------
// get.cpp - B23-glue group "get" (128 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/get.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004096B0 branches=2 indirect=0 residual=0
uint32_t get_field_0x4468_004096B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    int64_t _p;

    ecx = At<uint32_t>((edx + 0x4468));
    if ((ecx & ecx) == 0) goto L_004096D2;
    if (eax > 3) goto L_004096D2;
    _p = ((int64_t)(int32_t)(eax) * 0x144);
    eax = (uint32_t)_p;
    eax = ((eax + (edx * 1)) + 0x3f54);
    At<uint32_t>((ecx + 0x1118c)) = eax;
    L_004096D2:
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00430B40 branches=1 indirect=0 residual=0 args=1
uint32_t get_field_0x4_00430B40(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    double fp0;
    double fp1;
    double fp2;
    double fp3;
    double fp4;
    uint32_t loc_m4;
    double fp5;
    uint32_t loc_m8;

    ecx = a0;
    ecx = At<uint32_t>(ecx);
    if ((ecx & ecx) == 0) goto L_00430B5A;
    ecx = At<uint32_t>((ecx + 4));
    ecx = At<uint32_t>(ecx);
    edx = (edx + (edx * 4));
    ecx = (ecx + (edx * 8));
    L_00430B5A:
    fp0 = At<float>(ecx);
    At<float>((StackFrameBase() + 8)) = fp0;
    fp1 = At<float>((ecx + 8));
    At<float>((StackFrameBase() + 0xfffffffc)) = fp1;
    fp2 = At<float>((ecx + 4));
    At<float>((StackFrameBase() + 0xfffffff8)) = fp2;
    fp3 = BitCastFloat(a0);
    At<float>(eax) = fp3;
    fp4 = BitCastFloat(loc_m4);
    At<float>((eax + 4)) = fp4;
    fp5 = BitCastFloat(loc_m8);
    At<float>((eax + 8)) = fp5;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 0046B5A0 branches=1 indirect=0 residual=0
uint32_t get_field_0x4_0046B5A0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    eax = ReadFsDword(0);
    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    eax = (StackFrameBase() + 0xfffffff4);
    WriteFsDword(0, eax);
    At<uint32_t>((StackFrameBase() + 0xfffffff0)) = StackPointer();
    esi = ecx;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = At<uint32_t>(esi);
    ecx = At<uint32_t>((eax + 4));
    if ((At<uint8_t>(((ecx + (esi * 1)) + 0x14)) & 2) == 0) goto L_0046B5E3;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    stl_runtime_004295A0(eax, edi, esi, ebx, ecx, eax, g_8F8C00, 0xffffffff);
    L_0046B5E3:
    ecx = loc_mC;
    WriteFsDword(0, ecx);
    ecx = Pop32();
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 004856A0 branches=0 indirect=1 residual=0
uint32_t get_field_0x90_004856A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edi;

    VCall(g_9431C0, ecx, ecx, 0x4856b0, eax, 0xffffffff, edi);
    return eax;
}
// @lift 004BD070 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x10_004BD070(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, esi, esi, ecx, StackFrameBase());
    return {};
}
// @lift 004BD090 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x14_004BD090(uint32_t)
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, esi, esi, ecx, StackFrameBase());
    return {};
}
// @lift 004BDB60 branches=0 indirect=1 residual=0 args=3
uint32_t get_field_0x24_004BDB60(uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t edx;

    VCall(eax, edx, edx, edx, StackFrameBase());
    return eax;
}
// @lift 004C41B0 branches=0 indirect=0 residual=0 args=2
uint32_t get_field_0x4_004C41B0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    double fp0;
    uint32_t loc_m1C;
    double fp1;
    uint32_t loc_m4;

    eax = g_A57ABC;
    eax = (eax ^ StackFrameBase());
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    fp0 = 0.0;
    eax = a0;
    ecx = At<uint32_t>((eax + 4));
    At<float>((StackFrameBase() + 0xffffffec)) = fp0;
    eax = At<uint32_t>(eax);
    At<float>((StackFrameBase() + 0xfffffff0)) = fp0;
    At<uint8_t>((StackFrameBase() + 0xffffffe4)) = 0;
    At<float>((StackFrameBase() + 0xfffffff4)) = fp0;
    edx = loc_m1C;
    fp1 = BitCastFloat(a1);
    At<float>((StackFrameBase() + 0xfffffff8)) = fp1;
    edx = (StackFrameBase() + 0xffffffe8);
    eax = (eax + (eax * 4));
    eax = (ecx + (eax * 4));
    At<uint32_t>((StackFrameBase() + 0xffffffe8)) = 1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    record14_lower_bound_float_004D4400(edx);
    ecx = loc_m4;
    ecx = (ecx ^ StackFrameBase());
    eax = eax;
    ecx = ecx;
    edx = edx;
    security_check_cookie();
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005E4960 branches=4 indirect=0 residual=0 args=1
uint32_t calls_only_clVfx__draw_all_instances_005E4960(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    ebx = a0;
    if (At<uint8_t>((edi + 0x3cc)) != 0) goto L_005E49B5;
    eax = At<uint32_t>((edi + 0x3c0));
    At<uint32_t>((edi + 0x39c)) = 0;
    esi = At<uint32_t>(eax);
    if (esi == eax) goto L_005E49AB;
    ebx = ebx;
    L_005E4990:
    ecx = At<uint32_t>((esi + 8));
    if (At<uint32_t>((ecx + 0x68)) != ebx) goto L_005E49A1;
    eax = (edi + 0x38);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    clVfx__draw_all_instances(eax, esi, ebx);
    L_005E49A1:
    esi = At<uint32_t>(esi);
    if (esi != At<uint32_t>((edi + 0x3c0))) goto L_005E4990;
    L_005E49AB:
    At<uint32_t>((edi + 0x39c)) = 0;
    L_005E49B5:
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E5780 branches=1 indirect=0 residual=0
uint32_t get_field_0x38_005E5780()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    if (At<uint8_t>((esi + 0x3c)) == 0) goto L_005E57A0;
    eax = g_EC2B5C;
    eax = eax;
    esi = esi;
    edi = edi;
    effect_param_fill_0x1FC(eax, edi, esi);
    edi = At<uint32_t>((esi + 0x38));
    eax = eax;
    esi = esi;
    edi = edi;
    calls_only_clVfx__draw_all_instances_005E4960(0);
    edi = Pop32();
    L_005E57A0:
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E57B0 branches=1 indirect=0 residual=0
uint32_t get_field_0x38_005E57B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    if (At<uint8_t>((esi + 0x3c)) == 0) goto L_005E57D0;
    eax = g_EC2B5C;
    eax = eax;
    esi = esi;
    edi = edi;
    effect_param_fill_0x1FC(eax, edi, esi);
    edi = At<uint32_t>((esi + 0x38));
    eax = eax;
    esi = esi;
    edi = edi;
    calls_only_clVfx__draw_all_instances_005E4960(4);
    edi = Pop32();
    L_005E57D0:
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E57E0 branches=1 indirect=0 residual=0
uint32_t get_field_0x38_005E57E0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    if (At<uint8_t>((esi + 0x3c)) == 0) goto L_005E5800;
    eax = g_EC2B5C;
    eax = eax;
    esi = esi;
    edi = edi;
    effect_param_fill_0x1FC(eax, edi, esi);
    edi = At<uint32_t>((esi + 0x38));
    eax = eax;
    esi = esi;
    edi = edi;
    calls_only_clVfx__draw_all_instances_005E4960(1);
    edi = Pop32();
    L_005E5800:
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E5810 branches=1 indirect=0 residual=0
uint32_t get_field_0x38_005E5810()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    if (At<uint8_t>((esi + 0x3c)) == 0) goto L_005E5830;
    eax = g_EC2B5C;
    eax = eax;
    esi = esi;
    edi = edi;
    effect_param_fill_0x1FC(eax, edi, esi);
    edi = At<uint32_t>((esi + 0x38));
    eax = eax;
    esi = esi;
    edi = edi;
    calls_only_clVfx__draw_all_instances_005E4960(2);
    edi = Pop32();
    L_005E5830:
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E5840 branches=1 indirect=0 residual=0
uint32_t get_field_0x38_005E5840()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    if (At<uint8_t>((esi + 0x3c)) == 0) goto L_005E5860;
    eax = g_EC2B5C;
    eax = eax;
    esi = esi;
    edi = edi;
    effect_param_fill_0x1FC(eax, edi, esi);
    edi = At<uint32_t>((esi + 0x38));
    eax = eax;
    esi = esi;
    edi = edi;
    calls_only_clVfx__draw_all_instances_005E4960(3);
    edi = Pop32();
    L_005E5860:
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E5870 branches=1 indirect=0 residual=0
uint32_t get_field_0x38_005E5870()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    if (At<uint8_t>((esi + 0x3c)) == 0) goto L_005E5890;
    eax = g_EC2B5C;
    eax = eax;
    esi = esi;
    edi = edi;
    effect_param_fill_0x1FC(eax, edi, esi);
    edi = At<uint32_t>((esi + 0x38));
    eax = eax;
    esi = esi;
    edi = edi;
    calls_only_clVfx__draw_all_instances_005E4960(5);
    edi = Pop32();
    L_005E5890:
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E58A0 branches=1 indirect=0 residual=0
uint32_t get_field_0x38_005E58A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    if (At<uint8_t>((esi + 0x3c)) == 0) goto L_005E58C0;
    eax = g_EC2B5C;
    eax = eax;
    esi = esi;
    edi = edi;
    effect_param_fill_0x1FC(eax, edi, esi);
    edi = At<uint32_t>((esi + 0x38));
    eax = eax;
    esi = esi;
    edi = edi;
    calls_only_clVfx__draw_all_instances_005E4960(6);
    edi = Pop32();
    L_005E58C0:
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E58D0 branches=1 indirect=0 residual=0
uint32_t get_field_0x38_005E58D0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    esi = ecx;
    if (At<uint8_t>((esi + 0x3c)) == 0) goto L_005E58F0;
    eax = g_EC2B5C;
    eax = eax;
    esi = esi;
    edi = edi;
    effect_param_fill_0x1FC(eax, edi, esi);
    edi = At<uint32_t>((esi + 0x38));
    eax = eax;
    esi = esi;
    edi = edi;
    calls_only_clVfx__draw_all_instances_005E4960(7);
    edi = Pop32();
    L_005E58F0:
    esi = Pop32();
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005E6E60 branches=0 indirect=0 residual=0 args=2
uint32_t get_field_0x10_005E6E60(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = a0;
    ecx = At<uint8_t>((eax + 0x2c));
    ebx = a1;
    eax = At<uint32_t>((ebx + 0x10));
    At<uint8_t>((StackFrameBase() + 0xc)) = (ecx & 0xFFu);
    edx = a1;
    ecx = At<uint32_t>(eax);
    edi = (ebx + 4);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Base__vtable_init_005E84F0(ecx, eax, edx, edi, esi, ebx);
    eax = a0;
    ecx = At<uint8_t>((eax + 0x2c));
    At<uint8_t>((StackFrameBase() + 8)) = (ecx & 0xFFu);
    edx = a0;
    eax = (ebx + 0x28);
    At<uint32_t>((StackFrameBase() + 0xc)) = eax;
    eax = At<uint32_t>(eax);
    ecx = At<uint32_t>(eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    Base__vtable_init_005E84F0(ecx, eax, edx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_list_clear_0042FAB0();
    edi = (edi + 0xc);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_list_clear_0042FAB0();
    edi = (ebx + 0x1c);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_list_clear_0042FAB0();
    edi = a1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_list_clear_0042FAB0();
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
// @lift 005F1720 branches=7 indirect=0 residual=7 args=2
uint32_t get_field_0x18_005F1720(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t _jt;

    ecx = At<uint32_t>((esi + 0x18));
    eax = 4;
    if (ecx > 5) goto L_005F1758;
    _jt = At<uint32_t>(((ecx * 4) + g_5F1774));
    if (_jt==g_5F1737) goto L_005F1737;
    if (_jt==g_5F173E) goto L_005F173E;
    if (_jt==g_5F1745) goto L_005F1745;
    if (_jt==g_5F174C) goto L_005F174C;
    if (_jt==g_5F1753) goto L_005F1753;
    if (_jt==g_5F1758) goto L_005F1758;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_005F1737:
    eax = 1;
    goto L_005F1758;
    L_005F173E:
    eax = 2;
    goto L_005F1758;
    L_005F1745:
    eax = 3;
    goto L_005F1758;
    L_005F174C:
    eax = 5;
    goto L_005F1758;
    L_005F1753:
    eax = 0xd;
    L_005F1758:
    ecx = a1;
    edi = a0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    draw_primitive_count_008A8340(eax, ecx, edi);
    edx = At<uint32_t>((esi + 0x1c));
    At<uint32_t>(g_EC2B20) = g_EC2B20 + edx;
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 005F9C70 branches=1 indirect=0 residual=0
uint32_t get_field_0x190_005F9C70()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = g_EC2A08;
    ecx = At<uint32_t>((eax + 0x190));
    eax = At<uint32_t>((ecx + 0x3c));
    At<uint32_t>((eax + 0x7a4)) = (At<uint32_t>((eax + 0x7a4)) + edx);
    ecx = 0x3e7;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ecx;
    if ((int32_t)At<uint32_t>((eax + 0x7a4)) <= (int32_t)ecx) goto L_005F9CA7;
    ecx = (StackFrameBase() + 0xfffffffc);
    ecx = At<uint32_t>(ecx);
    At<uint32_t>((eax + 0x7a4)) = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_005F9CA7:
    edx = At<uint32_t>((eax + 0x7a4));
    At<uint32_t>((eax + 0x7a4)) = edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005F9CC0 branches=1 indirect=0 residual=0
uint32_t get_field_0x190_005F9CC0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = g_EC2A08;
    ecx = At<uint32_t>((eax + 0x190));
    eax = At<uint32_t>((ecx + 0x3c));
    At<uint32_t>((eax + 0x7a8)) = (At<uint32_t>((eax + 0x7a8)) + edx);
    ecx = 0x3e7;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ecx;
    if ((int32_t)At<uint32_t>((eax + 0x7a8)) <= (int32_t)ecx) goto L_005F9CF7;
    ecx = (StackFrameBase() + 0xfffffffc);
    ecx = At<uint32_t>(ecx);
    At<uint32_t>((eax + 0x7a8)) = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_005F9CF7:
    edx = At<uint32_t>((eax + 0x7a8));
    At<uint32_t>((eax + 0x7a8)) = edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005FDEA0 branches=1 indirect=0 residual=0
uint32_t get_field_0x4_005FDEA0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((eax + 4));
    At<uint32_t>((eax + 0x38c)) = (At<uint32_t>((eax + 0x38c)) + 1);
    ecx = 0x5f5e0ff;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ecx;
    if ((int32_t)At<uint32_t>((eax + 0x38c)) <= (int32_t)ecx) goto L_005FDECC;
    ecx = (StackFrameBase() + 0xfffffffc);
    ecx = At<uint32_t>(ecx);
    At<uint32_t>((eax + 0x38c)) = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_005FDECC:
    edx = At<uint32_t>((eax + 0x38c));
    At<uint32_t>((eax + 0x38c)) = edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005FDF60 branches=1 indirect=0 residual=0
uint32_t get_field_0x4_005FDF60()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((eax + 4));
    At<uint32_t>((eax + 0x3b0)) = (At<uint32_t>((eax + 0x3b0)) + 1);
    ecx = 0x5f5e0ff;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ecx;
    if ((int32_t)At<uint32_t>((eax + 0x3b0)) <= (int32_t)ecx) goto L_005FDF8C;
    ecx = (StackFrameBase() + 0xfffffffc);
    ecx = At<uint32_t>(ecx);
    At<uint32_t>((eax + 0x3b0)) = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_005FDF8C:
    edx = At<uint32_t>((eax + 0x3b0));
    At<uint32_t>((eax + 0x3b0)) = edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 005FDFA0 branches=1 indirect=0 residual=0
uint32_t get_field_0x4_005FDFA0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = At<uint32_t>((eax + 4));
    At<uint32_t>((eax + 0x3b4)) = (At<uint32_t>((eax + 0x3b4)) + 1);
    ecx = 0x5f5e0ff;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ecx;
    if ((int32_t)At<uint32_t>((eax + 0x3b4)) <= (int32_t)ecx) goto L_005FDFCC;
    ecx = (StackFrameBase() + 0xfffffffc);
    ecx = At<uint32_t>(ecx);
    At<uint32_t>((eax + 0x3b4)) = ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_005FDFCC:
    edx = At<uint32_t>((eax + 0x3b4));
    At<uint32_t>((eax + 0x3b4)) = edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00600A80 branches=0 indirect=1 residual=0 args=4
uint32_t get_field_0x18_00600A80(uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, esi, edx, edx, edx, edx, edx, StackFrameBase());
    return eax;
}
// @lift 00605730 branches=0 indirect=1 residual=0 this=ecx
uint32_t get_field_0x10_00605730(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    VCall(edx, self, eax);
    return eax;
}
// @lift 0060DA10 branches=0 indirect=1 residual=0
uint32_t get_field_0x20_0060DA10()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx);
    return eax;
}
// @lift 00627380 branches=0 indirect=1 residual=0
uint32_t get_field_0x50_00627380()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x62739b, edi, esi, ebx);
    return eax;
}
// @lift 0064B6A0 branches=3 indirect=0 residual=1 args=1
uint32_t get_field_0x70_0064B6A0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    ecx = At<uint32_t>((eax + 0xcc));
    edx = At<uint32_t>(ecx);
    eax = At<uint32_t>((edx + 0x70));
    ecx = a0;
    edx = At<uint32_t>(((eax + (ecx * 4)) + 0x114));
    eax = (eax ^ eax);
    if ((edx & edx) == 0) goto L_0064B6D1;
    ecx = 1;
    L_0064B6C3:
    if (!ZeroFlag()) goto L_0064B6D1;
    eax = (eax + 1);
    ecx = (ecx + ecx);
    if ((int32_t)eax < (int32_t)0x20) goto L_0064B6C3;
    eax = (eax ^ eax);
    L_0064B6D1:
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 006727B0 branches=0 indirect=1 residual=0
uint32_t get_field_0x30_006727B0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(eax, ecx, edx);
    return eax;
}
// @lift 00674B30 branches=6 indirect=0 residual=2 args=3
uint32_t get_field_0x4_00674B30(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    eax = (eax ^ eax);
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    edi = g_EAEEA4;
    ebx = (ebx ^ ebx);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edi;
    eax = ((eax + (eax * 1)) + 1);
    At<uint32_t>((StackFrameBase() + 0x10)) = eax;
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_00674B9C;
    edi = (edi + 0x15c);
    goto L_00674B60;
    L_00674B60:
    esi = (esi | 0xffffffff);
    if ((int32_t)At<uint32_t>((edi + 0xfffffffc)) <= (int32_t)esi) goto L_00674B71;
    if ((int32_t)At<uint32_t>(edi) <= (int32_t)esi) goto L_00674B71;
    if ((!ZeroFlag()&&(SignFlag()==OverflowFlag()))) goto L_00674B79;
    L_00674B71:
    eax = (edi + 0xffffff8c);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    race_setting_record_init(esi, edi, ebx, ecx);
    L_00674B79:
    if (At<uint32_t>((edi + 0xffffffd4)) != esi) goto L_00674B8F;
    eax = a1;
    ecx = a0;
    esi = loc_m4;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    string_keyed_table_lookup_00674BB0(ebx, ecx, eax);
    L_00674B8F:
    ebx = (ebx + 1);
    edi = (edi + 0x9c);
    if ((int32_t)ebx < (int32_t)a2) goto L_00674B60;
    esi = Pop32();
    L_00674B9C:
    edi = Pop32();
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 00677900 branches=3 indirect=0 residual=1
uint32_t get_field_0x4_00677900()
{
    uint32_t eax;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;

    (void)fp1; // written only
    ft0 = fpu_top;
    fp0 = At<float>((eax + 0x1c));
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if (At<uint8_t>((eax + 4)) == 0) goto L_00677918;
    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = At<float>((eax + 0x20));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    if ((((eax >> 8) & 0xFFu) & 1) == 0) goto L_00677924;
    L_00677915:
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    L_00677918:
    ft0 = fpu_top;
    fp1 = st[(ft0 + 0) & 7];
    fp0 = At<float>((eax + 0x24));
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    fpu_top = (ft0 + 1) & 7;
    if (ParityFlag()) goto L_00677915;
    L_00677924:
    eax = 1;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0068CCF0 branches=0 indirect=1 residual=0
uint32_t get_field_0x108_0068CCF0()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx);
    return eax;
}
// @lift 00690C30 branches=1 indirect=0 residual=0
uint32_t get_field_0x78_00690C30()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    edi = eax;
    eax = At<uint32_t>(edi);
    esi = At<uint32_t>((eax + 0xc28));
    ecx = At<uint32_t>((esi + 0x78));
    edx = At<uint32_t>(ecx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    uses_crt_005E3940(edx, edi, esi);
    eax = (eax ^ eax);
    L_00690C50:
    ecx = At<uint32_t>((esi + 0x7c));
    At<uint32_t>((eax + (ecx * 1))) = 0;
    eax = (eax + 4);
    if ((int32_t)eax < (int32_t)0x58) goto L_00690C50;
    edi = At<uint32_t>(edi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    vfx_dtor_helper_006906F0();
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 006A1120 branches=0 indirect=1 residual=0
uint32_t get_field_0x38_006A1120()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx);
    return eax;
}
// @lift 006A1150 branches=0 indirect=1 residual=0
uint32_t get_field_0x38_vslot20_006A1150()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx);
    return eax;
}
// @lift 006A6520 branches=1 indirect=0 residual=0 this=ecx
uint32_t get_field_0x918_006A6520(uint32_t self)
{
    if (At<uint32_t>((self + 0x918)) != 6) goto L_006A6530;
    At<uint32_t>((self + 0x7c)) = 0x1a;
    L_006A6530:
    return {};
    return {};
    return {};
}
// @lift 006A6C90 branches=1 indirect=0 residual=0 this=ecx
uint32_t get_field_0x958_006A6C90(uint32_t self)
{
    uint32_t eax;

    eax = At<uint32_t>((self + 0x958));
    if (At<uint32_t>((eax + 0x8c)) != 0xb) goto L_006A6CA6;
    At<uint32_t>((self + 0x7c)) = 0x1a;
    L_006A6CA6:
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 006D2A10 branches=2 indirect=0 residual=0
uint32_t get_field_0x4_006D2A10()
{
    uint32_t eax;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double fp1;
    uint32_t loc_m4;
    double fp2;
    double st[8];

    eax = At<uint32_t>((eax + 4));
    if (At<uint32_t>(eax) == 0) goto L_006D2A4C;
    eax = At<uint32_t>(eax);
    eax = At<uint32_t>(eax);
    if ((eax & eax) == 0) goto L_006D2A3A;
    ft0 = fpu_top;
    fp0 = At<float>((eax + 0x148));
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    fp1 = BitCastFloat(loc_m4);
    At<float>((StackFrameBase() + 0xfffffffc)) = fp1;
    fp2 = BitCastFloat(loc_m4);
    st[(ft0 + 7) & 7] = fp2;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    return eax;
    L_006D2A3A:
    ft0 = fpu_top;
    fp0 = 0.0;
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    fp1 = BitCastFloat(loc_m4);
    At<float>((StackFrameBase() + 0xfffffffc)) = fp1;
    fp2 = BitCastFloat(loc_m4);
    st[(ft0 + 7) & 7] = fp2;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    return eax;
    L_006D2A4C:
    ft0 = fpu_top;
    fp0 = 0.0;
    At<float>((StackFrameBase() + 0xfffffffc)) = fp0;
    fp1 = BitCastFloat(loc_m4);
    st[(ft0 + 7) & 7] = fp1;
    fpu_top = (ft0 + 7) & 7;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 006FD950 branches=0 indirect=1 residual=0
uint32_t get_field_0x54_006FD950()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(ebx, ecx, edx, 0x6fd989, ecx, 0xffffffff, 0x6fd97a, eax, 0x6fd96a, edx, 0xffffffff, edi, esi, ebx);
    return eax;
}
// @lift 006FE1A0 branches=0 indirect=1 residual=0 args=2
uint32_t get_field_0x34_006FE1A0(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(g_9431C0, ecx, 1, 0x6fe1f8, 0x6fe1e6, esi, ebx, 0x6fe1d1, eax, 0x6fe1bd, edx, 0xffffffff, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 006FE4B0 branches=0 indirect=1 residual=0 args=2
uint32_t get_field_0x40_006FE4B0(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(g_9431C0, ecx, 1, 0x6fe509, 0x6fe4f7, esi, edx, ebx, 0x6fe4e1, eax, 0x6fe4cd, edx, 0xffffffff, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 007181C0 branches=1 indirect=0 residual=0 this=ecx args=1
uint32_t get_field_0x4_007181C0(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;

    if (eax > 3) goto L_007181DB;
    edx = At<uint32_t>((self + 4));
    self = a0;
    eax = ((edx + (eax * 4)) + 0x18);
    eax = (eax & ~0xFFu) | (At<uint8_t>((eax + (self * 1))) & 0xFFu);
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) & 1) & 0xFFu);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    L_007181DB:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    self = self;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00718630 branches=0 indirect=1 residual=0
uint32_t get_field_0x4_00718630()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, edi, esi, ebx);
    return {};
}
// @lift 0071C130 branches=5 indirect=0 residual=1
uint32_t get_field_0x3_0071C130()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edi;

    eax = g_EC29C8;
    if (At<uint8_t>((eax + 3)) == 0) goto L_0071C176;
    eax = eax;
    ecx = ecx;
    edi = edi;
    msg_shellexecuteex_error_0071C770(edi);
    eax = eax;
    ecx = ecx;
    edi = edi;
    msg_unable_to_allocate_memory__0071C180();
    if (!ZeroFlag()) goto L_0071C171;
    if (At<uint32_t>(g_sceneManager) == 0) goto L_0071C171;
    eax = At<uint32_t>(g_sequenceManager);
    if ((eax & eax) == 0) goto L_0071C171;
    if (At<uint32_t>((eax + 0x3c)) != 0) goto L_0071C171;
    ecx = g_AAAC3C;
    edi = At<uint32_t>(ecx);
    eax = eax;
    ecx = ecx;
    edi = edi;
    error_queue_emit(0x10);
    L_0071C171:
    eax = eax;
    ecx = ecx;
    edi = edi;
    msg_shellexecuteex_error_0071C770();
    L_0071C176:
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edi = edi;
    msg_wsasocket_d_failed_to_get__0071C3C0();
    return eax;
    return eax;
}
// @lift 0071CE70 branches=2 indirect=0 residual=0
uint32_t get_netmask_string_0071CE70()
{
    uint32_t eax;

    if (At<uint8_t>(g_netSyncFlag) == 0) goto L_0071CE82;
    if (At<uint32_t>(g_netSyncObject) != 0) goto L_0071CE85;
    L_0071CE82:
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    L_0071CE85:
    eax = g_EAEEE8;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0071CE90 branches=2 indirect=0 residual=0
uint32_t get_local_ipv4_string_0071CE90()
{
    uint32_t eax;

    if (At<uint8_t>(g_netSyncFlag) == 0) goto L_0071CEA2;
    if (At<uint32_t>(g_netSyncObject) != 0) goto L_0071CEA5;
    L_0071CEA2:
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    L_0071CEA5:
    eax = g_EAEEF8;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0071D040 branches=1 indirect=0 residual=0
uint32_t get_field_0x4_0071D040()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = At<uint32_t>(g_netSyncObject);
    if ((eax & eax) == 0) goto L_0071D07A;
    ecx = g_A7AF18;
    eax = At<uint32_t>((eax + 4));
    esi = (ecx + (ecx * 4));
    ecx = (ecx & ~0xFFu) | (1 & 0xFFu);
    edx = (edx + (edx * 4));
    ebx = (ebx & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    esi = Pop32();
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    ecx = (ecx ^ ecx);
    eax = (eax & ~0xFFu) | ((ZeroFlag()) ? 1 : 0 & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    L_0071D07A:
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 0071DC60 branches=0 indirect=1 residual=0
uint32_t get_field_0x4_0071DC60()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, edi, esi, ebx);
    return eax;
}
// @lift 00727D20 branches=0 indirect=1 residual=0
uint32_t get_field_0x8_00727D20()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x727d38, edi, esi, ecx);
    return {};
}
// @lift 00727D60 branches=0 indirect=1 residual=0
uint32_t get_field_0x8_00727D60()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, edi, esi);
    return {};
}
// @lift 00744BE0 branches=5 indirect=0 residual=0 this=ecx
uint32_t get_field_0x38_00744BE0(uint32_t self)
{
    uint32_t eax;

    eax = (eax ^ eax);
    self = (self + 0xf9c);
    L_00744BE8:
    if (At<uint32_t>((self + 0xffffffe4)) == 0) goto L_00744C14;
    if (At<uint32_t>(self) == 0) goto L_00744C0B;
    if (At<uint32_t>((self + 0x1c)) == 0) goto L_00744C0D;
    if (At<uint32_t>((self + 0x38)) == 0) goto L_00744C11;
    eax = (eax + 4);
    self = (self + 0x70);
    if ((int32_t)eax < (int32_t)0x40) goto L_00744BE8;
    eax = eax;
    self = self;
    return eax;
    L_00744C0B:
    eax = eax + 1;
    eax = eax;
    self = self;
    return eax;
    L_00744C0D:
    eax = eax + 2;
    eax = eax;
    self = self;
    return eax;
    L_00744C11:
    eax = eax + 3;
    L_00744C14:
    eax = eax;
    self = self;
    return eax;
    return eax;
    return eax;
}
// @lift 00744C20 branches=5 indirect=0 residual=0 this=ecx
uint32_t get_field_0x38_00744C20(uint32_t self)
{
    uint32_t eax;

    eax = (eax ^ eax);
    self = (self + 0x169c);
    L_00744C28:
    if (At<uint32_t>((self + 0xffffffe4)) == 0) goto L_00744C54;
    if (At<uint32_t>(self) == 0) goto L_00744C4B;
    if (At<uint32_t>((self + 0x1c)) == 0) goto L_00744C4D;
    if (At<uint32_t>((self + 0x38)) == 0) goto L_00744C51;
    eax = (eax + 4);
    self = (self + 0x70);
    if ((int32_t)eax < (int32_t)0x40) goto L_00744C28;
    eax = eax;
    self = self;
    return eax;
    L_00744C4B:
    eax = eax + 1;
    eax = eax;
    self = self;
    return eax;
    L_00744C4D:
    eax = eax + 2;
    eax = eax;
    self = self;
    return eax;
    L_00744C51:
    eax = eax + 3;
    L_00744C54:
    eax = eax;
    self = self;
    return eax;
    return eax;
    return eax;
}
// @lift 00749D20 branches=10 indirect=0 residual=8
uint32_t get_field_0x46_00749D20()
{
    uint32_t eax;
    uint32_t edi;
    uint32_t _jt;

    edi = eax;
    eax = At<uint32_t>(edi);
    if (eax > 6) goto L_00749D72;
    _jt = At<uint32_t>(((eax * 4) + g_749D74));
    if (_jt==g_749D31) goto L_00749D31;
    if (_jt==g_749D39) goto L_00749D39;
    if (_jt==g_749D41) goto L_00749D41;
    if (_jt==g_749D48) goto L_00749D48;
    if (_jt==g_749D50) goto L_00749D50;
    if (_jt==g_749D57) goto L_00749D57;
    if (_jt==g_749D6D) goto L_00749D6D;
    eax = eax;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_00749D31:
    eax = eax;
    edi = edi;
    clNBGPGNRaceSettingData__vtable_init_00749D90(edi, edi);
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    L_00749D39:
    eax = edi;
    edi = Pop32();
    eax = eax;
    edi = edi;
    race__member_0074A930();
    L_00749D41:
    eax = eax;
    edi = edi;
    clSequenceRace__helper_0074AC00();
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    L_00749D48:
    eax = eax;
    edi = edi;
    clDataDistributeContoller__member_0074AC60(edi);
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    L_00749D50:
    eax = eax;
    edi = edi;
    clSequenceRace__helper_0074AB00();
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    L_00749D57:
    eax = g_EBBB78;
    if ((eax & eax) == 0) goto L_00749D72;
    if (At<uint8_t>((eax + 0x46)) == 0) goto L_00749D72;
    eax = eax;
    edi = edi;
    set_field_0x8_0074AAA0();
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    L_00749D6D:
    eax = eax;
    edi = edi;
    clSequenceRace__helper_0074AB80();
    L_00749D72:
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0074E000 branches=1 indirect=0 residual=2
uint32_t get_field_0x8_0074E000()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    int64_t _p;

    (void)_p; // written only
    ecx = At<uint32_t>((eax + 8));
    ecx = ecx - At<uint32_t>(eax);
    eax = 0x2aaaaaab;
    _p = ((int64_t)(int32_t)eax * ecx);
    //? _r_eax=(uint32_t)_p;
    //? _r_edx=(uint32_t)((uint64_t)_p>>32);
    edx = ((uint32_t)((int32_t)3 >> 4));
    eax = edx;
    eax = (0x1f >> 4);
    eax = eax + edx;
    ecx = eax;
    ecx = (1 >> 4);
    edx = 0x5555555;
    edx = (edx - ecx);
    eax = (eax ^ eax);
    goto L_0074E02B;
    eax = (eax + ecx);
    L_0074E02B:
    if (eax >= esi) goto L_0074E031;
    eax = esi;
    L_0074E031:
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 007618A0 branches=6 indirect=0 residual=0
uint32_t get_field_0x108_007618A0()
{
    uint32_t eax;
    uint32_t esi;
    uint32_t edi;

    eax = g_EB8F88;
    if (eax == 0) goto L_007618B9;
    if (eax == 0) goto L_007618B9;
    if (eax == 0) goto L_007618B9;
    if (eax != 8) goto L_00761901;
    L_007618B9:
    edi = g_EAEE5C;
    esi = (esi ^ esi);
    L_007618C3:
    eax = At<uint32_t>((esi + g_EB92F8));
    if (eax == At<uint32_t>((edi + 0x108))) goto L_007618F4;
    eax = eax;
    esi = esi;
    edi = edi;
    clTankLocalStep5_Broke__member_0069F6E0(eax, edi, esi);
    eax = At<uint32_t>((esi + g_EB92F8));
    eax = 3;
    eax = eax;
    esi = esi;
    edi = edi;
    log_printf_va(g_9F5304, eax);
    L_007618F4:
    esi = (esi + 0x34);
    if (esi < 0xd0) goto L_007618C3;
    edi = Pop32();
    esi = Pop32();
    L_00761901:
    eax = eax;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 0076A2C0 branches=5 indirect=0 residual=0
uint32_t get_field_0x4_0076A2C0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    eax = At<uint32_t>(esi);
    if ((int32_t)(eax & eax) < 0) goto L_0076A306;
    ecx = g_EC2A34;
    if ((ecx & ecx) == 0) goto L_0076A300;
    eax = eax;
    ecx = ecx;
    nus3_sound_object_004B7D70();
    if (((eax & 0xFFu) & (eax & 0xFFu)) == 0) goto L_0076A300;
    eax = g_EC2A34;
    if ((eax & eax) == 0) goto L_0076A2ED;
    ecx = At<uint32_t>(esi);
    eax = At<uint32_t>(((eax + (ecx * 4)) + 0xc20));
    goto L_0076A2EF;
    L_0076A2ED:
    eax = (eax ^ eax);
    L_0076A2EF:
    if (eax != At<uint32_t>((esi + 4))) goto L_0076A300;
    eax = At<uint32_t>(esi);
    eax = eax;
    ecx = ecx;
    clCarActDamageSlip__state_check(0);
    L_0076A300:
    At<uint32_t>(esi) = 0xffffffff;
    L_0076A306:
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0076F9C0 branches=2 indirect=0 residual=1 args=2
uint32_t get_field_0x4_0076F9C0(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ecx;

    eax = a1;
    if (!ZeroFlag()) goto L_0076F9D0;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    L_0076F9D0:
    if (At<uint8_t>((eax + 4)) == 0) goto L_0076F9DC;
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    return eax;
    L_0076F9DC:
    ecx = a0;
    eax = eax;
    ecx = ecx;
    ui_screen_rect_init_007713C0();
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 0076FA00 branches=2 indirect=0 residual=1 args=3
uint32_t get_field_0x4_0076FA00(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;

    eax = a2;
    if (!ZeroFlag()) goto L_0076FA13;
    eax = 1;
    eax = eax;
    ecx = ecx;
    return eax;
    L_0076FA13:
    if (At<uint8_t>((eax + 4)) != 0) goto L_0076FA2A;
    eax = a0;
    ecx = a1;
    At<uint32_t>(g_EABAA8) = eax;
    At<uint32_t>(g_EABAA4) = ecx;
    L_0076FA2A:
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 00771630 branches=1 indirect=0 residual=0
uint32_t get_field_0x8_00771630()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = g_9F6250;
    edx = g_9F6258;
    ecx = g_9F6254;
    At<uint32_t>(g_A5C824) = eax;
    eax = g_9F625C;
    At<uint32_t>(g_A5C82C) = edx;
    edx = At<uint32_t>(g_taskManager);
    At<uint32_t>(g_A5C830) = eax;
    At<uint32_t>(g_EAF47C) = 0;
    At<uint32_t>(g_A5C828) = ecx;
    eax = (eax ^ eax);
    L_00771670:
    ecx = At<uint32_t>((eax + g_9F6260));
    esi = At<uint32_t>((edx + 8));
    eax = (eax + 4);
    ecx = (ecx + (ecx * 2));
    At<uint8_t>(((esi + (ecx * 4)) + 8)) = 0;
    if (eax < 0x34) goto L_00771670;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00793F70 branches=0 indirect=1 residual=0
uint32_t get_field_0x14_00793F70()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, eax, 0x623, 0x793faf, edx, 1, ecx);
    return eax;
}
// @lift 0079CE30 branches=3 indirect=0 residual=1 this=ecx args=1
uint32_t get_field_0x40_0079CE30(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = g_EB8FE0;
    edi = g_EB8F98;
    eax = (eax ^ eax);
    edx = (edx ^ edx);
    self = g_98F98C;
    ebx = ebx;
    L_0079CE50:
    if (!ZeroFlag()) goto L_0079CE59;
    if (At<uint32_t>(self) == esi) goto L_0079CE6B;
    L_0079CE59:
    self = (self + 0x24);
    edx = (edx + 1);
    if ((int32_t)self < (int32_t)g_98FAF4) goto L_0079CE50;
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_0079CE6B:
    eax = (edx + (edx * 8));
    eax = At<uint32_t>(((eax * 4) + g_98F994));
    edx = a0;
    self = (eax + (eax * 4));
    eax = At<uint32_t>((edx + 0xac));
    edx = At<uint32_t>((eax + 0x40));
    edi = Pop32();
    eax = (edx + (self * 4));
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 007AC670 branches=0 indirect=1 residual=0
uint32_t get_field_0x20_007AC670()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, edx);
    return {};
}
// @lift 007AE130 branches=6 indirect=0 residual=0
uint32_t get_field_0x44_007AE130()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(g_sequenceManager);
    if ((eax & eax) == 0) goto L_007AE150;
    eax = At<uint32_t>((eax + 0x3c));
    if (eax == 1) goto L_007AE15C;
    if (eax == 2) goto L_007AE15C;
    if (eax == 3) goto L_007AE15C;
    if (eax == 0x28) goto L_007AE15C;
    L_007AE150:
    eax = At<uint32_t>((ecx + 0x44));
    if ((eax & eax) == 0) goto L_007AE15C;
    eax = eax;
    clFrameRival__sync_animation();
    L_007AE15C:
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 007BC000 branches=3 indirect=0 residual=1 args=1
uint32_t get_field_0x78_007BC000(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    ebx = a0;
    edx = (edx + 3);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edx;
    if ((SignFlag()==OverflowFlag())) goto L_007BC055;
    eax = (edx + (edx * 4));
    eax = ((ecx + (eax * 4)) + 8);
    At<uint32_t>((StackFrameBase() + 8)) = eax;
    L_007BC020:
    edi = a0;
    eax = (eax ^ eax);
    esi = At<uint32_t>(edi);
    ecx = (ecx ^ ecx);
    edx = At<uint32_t>((edi + 0x78));
    if (At<uint32_t>(edx) == ebx) goto L_007BC058;
    ecx = (ecx + 1);
    edx = (edx + 8);
    edx = loc_m4;
    eax = (eax + 1);
    edi = (edi + 4);
    At<uint32_t>((StackFrameBase() + 8)) = (a0 + 0x14);
    edx = (edx + 1);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = edx;
    if ((int32_t)edx < (int32_t)6) goto L_007BC020;
    L_007BC055:
    eax = (eax | 0xffffffff);
    L_007BC058:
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
// @lift 007BEE70 branches=0 indirect=1 residual=0
uint32_t clSequenceContinue__helper_007BEE70()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, eax, 0x7befe3, eax, 0x7befc7, eax, 0x7befa6, eax, 0x7bef94, 0x7bef4b, eax, 0x7bef36, 0x7bef2f, eax, 0x7bef1c, eax, 0x7bef07, eax, 0x7beef5, 0x7beedf, eax, 3, 0x7beeb5, edx, esi);
    return eax;
}
// @lift 007BF010 branches=0 indirect=1 residual=0
uint32_t clSequenceContinue__helper_007BF010()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 0x7bf238, eax, 0x7bf22a, eax, 0x7bf215, eax, 0x7bf1f9, eax, 0x7bf1dc, eax, 0x7bf1c9, eax, 0x7bf168, 0x7bf101, eax, 0x7bf0cd, eax, 0, 0x7bf08d, ecx, 3, 0x7bf063, edx, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 008076F8 branches=0 indirect=0 residual=0 args=79
uint32_t get_field_0x14_008076F8(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a4, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a14, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t a78)
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    esi = a14;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    alias_of_screen_label_append_00849890(edx, ebx, 0, 0, 0, 0, 0);
    esi = a4;
    edi = (edi + 0x1a);
    ebx = ebx + 0x10;
    goto L_0080777A;
    L_0080777A:
    esi = At<uint32_t>((esi + 0x14));
    At<uint32_t>((StackPointer() + 0x24)) = esi;
    msg_exit_008075E0();
    ecx = a78;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    ecx = (ecx ^ StackPointer());
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    security_check_cookie();
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return {};
    return {};
    return {};
}
// @lift 008336F0 branches=0 indirect=0 residual=2
uint32_t get_field_0x4_008336F0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    int64_t _n;
    int32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    eax = g_A9F294;
    edx = g_A9F29C;
    ecx = eax;
    ecx = (0xb << 4);
    ecx = (ecx ^ eax);
    eax = g_A9F298;
    At<uint32_t>(g_A9F294) = eax;
    At<uint32_t>(g_A9F298) = edx;
    edx = g_A9F2A0;
    eax = edx;
    eax = ((uint32_t)((int32_t)0xb >> 4));
    eax = (eax ^ ecx);
    eax = ((uint32_t)((int32_t)8 >> 4));
    eax = (eax ^ edx);
    eax = (eax ^ ecx);
    At<uint32_t>(g_A9F2A0) = eax;
    eax = (eax & 0x7fffffff);
    At<uint32_t>(g_A9F29C) = edx;
    edx = (eax & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((esi + 4));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    eax = edx;
    eax = eax + At<uint32_t>(esi);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00838E30 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x8_00838E30(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x838e47, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00838E70 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x15C(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x838e87, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00838FB0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x184_00838FB0(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x838fc7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839080 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x1A4(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x839097, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839200 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x244_00839200(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x839217, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 008395C0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x28E(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x8395d7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839640 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x28F(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x839657, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839840 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x2C8(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x839857, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839880 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x2C9(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x839897, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 008398C0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x2CA(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x8398d7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 008399D0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x2F8(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x8399e7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839B50 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x300(uint32_t)
{
    VCall(g_943170, g_EABAAC, 0x839b67, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839C90 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x30C(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x839ca7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839D10 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x30D(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x839d27, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839E10 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x310_00839E10(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x839e27, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839E50 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x311_00839E50(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x839e67, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839F50 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x312_00839F50(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x839f67, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 00839FD0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x313_00839FD0(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x839fe7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A050 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x318_0083A050(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x83a067, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A0D0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x325_0083A0D0(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x83a0e7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A190 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x327_0083A190(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x83a1a7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A390 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x348_0083A390(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83a3a7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A410 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x34C(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83a427, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A550 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x352_0083A550(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x83a567, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A610 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x354_0083A610(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x83a627, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A690 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x355_0083A690(uint32_t)
{
    uint32_t ebx;

    VCall(g_943170, g_EABAAC, ebx, 0x83a6a7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A810 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x360_0083A810(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83a827, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A910 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x384_0083A910(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83a927, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083A9D0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x390_0083A9D0(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83a9e7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083AA10 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x394_0083AA10(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83aa27, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083AA50 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x39C(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83aa67, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083AAD0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x3A4(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83aae7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083AB10 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x3A8(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83ab27, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083AB50 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x3AC(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83ab67, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083ABD0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x3B8(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83abe7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083AC90 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x3D8(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83aca7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083ACD0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x3DC(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83ace7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083AD10 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x3F0(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83ad27, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083AD90 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x3EC(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83ada7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083ADD0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x3F4(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83ade7, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083AE10 branches=0 indirect=1 residual=0 args=1
uint32_t get_addr_0x3F8(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83ae27, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083AE50 branches=0 indirect=1 residual=0 args=1
uint32_t get_addr_0x4F8(uint32_t)
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, esi, 0x83ae67, g_EABAAC, StackFrameBase());
    return {};
}
// @lift 0083B1A0 branches=0 indirect=1 residual=0
uint32_t get_field_0x240_0083B1A0()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b1e8, g_EABAAC, 0x83b1d2, 0x83b1c5, g_EABAAC, 0x83b1af, 0x83b1a6, esi);
    return {};
}
// @lift 0083B430 branches=0 indirect=1 residual=0
uint32_t get_field_pair_0x34_0x40()
{
    uint32_t esi;

    VCall(g_943170, g_EABAAC, 0x83b44c, g_EABAAC, 0x83b436, esi);
    return {};
}
// @lift 008451E0 branches=0 indirect=1 residual=0
uint32_t get_field_0x8_008451E0()
{
    uint32_t ecx;
    uint32_t esi;

    VCall(g_943170, 0x845228, 0x84521a, g_EABAAC, 0x845203, g_EABAAC, 0x8451ed, esi, ecx, StackFrameBase());
    return {};
}
// @lift 008462B0 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x8_008462B0(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943170, ecx, eax, esi, 0x60, 0x8462ee, g_EABAAC, 0x8462d7, g_EABAAC, 0x8462c1, edi, esi, ebx, StackFrameBase());
    return eax;
}
// @lift 00850A20 branches=4 indirect=0 residual=2 args=3
uint32_t get_field_0x4_00850A20(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m4;

    edi = a0;
    ebx = (ebx ^ ebx);
    if (At<uint8_t>((edi + 0xf0)) != (ebx & 0xFFu)) goto L_00850A41;
    eax = (eax ^ eax);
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
    L_00850A41:
    esi = ecx;
    if ((CarryFlag()||ZeroFlag())) goto L_00850A7A;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = ebx;
    edi = edi + 8;
    L_00850A4E:
    eax = loc_m4;
    ecx = a1;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    stl_runtime_004B6740(edi, esi, ecx, eax, edi, esi, ebx);
    edx = At<uint32_t>(edi);
    eax = At<uint32_t>((edx + 4));
    ecx = a0;
    edx = At<uint32_t>(((eax + (ecx * 1)) + 0x14));
    edx = (2 >> 4);
    if (!ZeroFlag()) goto L_00850A86;
    esi = (esi + a1);
    ebx = (ebx + 1);
    if (ebx < a2) goto L_00850A4E;
    L_00850A7A:
    eax = a2;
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
    L_00850A86:
    edi = Pop32();
    esi = Pop32();
    eax = ebx;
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
// @lift 0086F6D0 branches=3 indirect=0 residual=1 this=ecx args=1
uint32_t get_field_0x4_0086F6D0(uint32_t self, uint32_t a0)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    eax = At<uint32_t>((self + 4));
    edx = eax;
    if ((ZeroFlag()||(SignFlag()!=OverflowFlag()))) goto L_0086F6FC;
    if ((int32_t)(edx & edx) < 0) goto L_0086F6FC;
    esi = a0;
    esi = At<uint32_t>(esi);
    self = At<uint32_t>(self);
    eax = (eax ^ eax);
    if (esi == 0) goto L_0086F6FF;
    eax = (eax + 1);
    self = (self + 4);
    L_0086F6FC:
    eax = (eax | 0xffffffff);
    L_0086F6FF:
    self = (self ^ self);
    eax = (eax & ~0xFFu) | ((!ZeroFlag()) ? 1 : 0 & 0xFFu);
    esi = Pop32();
    eax = eax;
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00873EA0 branches=1 indirect=0 residual=1
uint32_t get_field_0x70_00873EA0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    double fp0;
    double fp1;

    (void)fp1; // written only
    (void)fp0; // written only
    edx = At<uint32_t>(ecx);
    ecx = At<uint32_t>((edx + 0x70));
    eax = (eax + (eax * 2));
    fp0 = At<float>(((ecx + (eax * 4)) + 0x128));
    fp1 = 0.0;
    eax = (eax & ~0xFFFFu) | ((uint16_t)FpuStatusWord() & 0xFFFFu);
    if (ParityFlag()) goto L_00873EBD;
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    L_00873EBD:
    eax = (eax & ~0xFFu) | (1 & 0xFFu);
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00885C90 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x20_00885C90(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx, StackFrameBase());
    return eax;
}
// @lift 00886180 branches=0 indirect=1 residual=0 args=1
uint32_t get_field_0x4_00886180(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;

    VCall(eax, ecx, ecx, StackFrameBase());
    return eax;
}
// @lift 00897FB0 branches=3 indirect=0 residual=2 args=1
uint32_t get_field_0x28_00897FB0(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_mC;

    esi = eax;
    ebx = At<uint32_t>((esi + 0x28));
    edi = edi;
    L_00897FC0:
    edi = (StackFrameBase() + 0xfffffff4);
    eax = esi;
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    msg_alse_00896360(edi, esi, ebx);
    if (!ZeroFlag()) goto L_00897FD8;
    eax = (esi + 0x18);
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    bad_alloc__vtable_init_00898050(eax, ebx);
    L_00897FD8:
    eax = loc_mC;
    if (eax == a0) goto L_00897FE4;
    if (!ZeroFlag()) goto L_00897FC0;
    L_00897FE4:
    esi = esi + 0x18;
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    bad_alloc__vtable_init_00898050(esi, ebx);
    edi = Pop32();
    esi = Pop32();
    eax = (eax & ~0xFFu) | (((eax & 0xFFu) ^ (eax & 0xFFu)) & 0xFFu);
    ebx = Pop32();
    eax = eax;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008B2FF3 branches=0 indirect=1 residual=0 this=ecx
uint32_t get_field_0x4_008B2FF3(uint32_t self)
{
    uint32_t edx;

    VCall(At<uint32_t>(edx), self, 1, 0x8b2ffb);
    return {};
}
// @lift 008B6ADB branches=2 indirect=0 residual=0 args=1
uint32_t get_field_0x4_008B6ADB(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    edi = edi;
    esi = ecx;
    ecx = At<uint32_t>((esi + 4));
    if ((ecx & ecx) == 0) goto L_008B6AFC;
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    std_wstreambuf_sputc_0046B560(a0, esi);
    ecx = 0xffff;
    if ((ecx & 0xFFFFu) != (eax & 0xFFFFu)) goto L_008B6AFF;
    L_008B6AFC:
    At<uint8_t>(esi) = 1;
    L_008B6AFF:
    eax = esi;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008B7B3C branches=3 indirect=0 residual=4 args=1
uint32_t get_field_0x14_008B7B3C(uint32_t a0)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint64_t _n;
    uint32_t _d;
    uint32_t loc_m14;
    uint32_t loc_m4;

    (void)_d; // written only
    (void)_n; // written only
    eax = g_8F1FAF;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    crt_eh_prolog3_catch_008C6E8F(0xc);
    esi = ecx;
    At<uint32_t>((StackFrameBase() + 0xffffffe8)) = esi;
    edi = a0;
    edi = (edi | 7);
    if ((CarryFlag()||ZeroFlag())) goto L_008B7B60;
    edi = a0;
    goto L_008B7B89;
    L_008B7B60:
    edx = (edx ^ edx);
    eax = edi;
    ebx = Pop32();
    _n = ((uint64_t)edx<<32 | eax);
    _d = ebx;
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    ecx = At<uint32_t>((esi + 0x14));
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = ecx;
    At<uint32_t>((StackFrameBase() + 0xffffffec)) = (1 >> 4);
    edx = loc_m14;
    if ((CarryFlag()||ZeroFlag())) goto L_008B7B89;
    edi = 0x7ffffffe;
    eax = edi;
    eax = (eax - edx);
    if (ecx > eax) goto L_008B7B89;
    edi = (edx + (ecx * 1));
    L_008B7B89:
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = (loc_m4 & 0);
    eax = (edi + 1);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    bad_alloc__vtable_init_008B67D5(eax, 0, 3);
    ecx = Pop32();
    ecx = Pop32();
    At<uint32_t>((StackFrameBase() + 8)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    mid_entry_of_008B7BC0_008B7BC6(0, 0);
    return eax;
    return eax;
}
// @lift 008BB73B branches=0 indirect=0 residual=0 args=8
uint32_t get_field_0x4_008BB73B(uint32_t, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t, uint32_t a7)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    eax = eax;
    ecx = ecx;
    std_getfmt_008B8B29(eax, a1, a2, a3, a4, a5, esi, a7);
    ecx = At<uint32_t>(eax);
    At<uint32_t>((StackFrameBase() + 0xc)) = ecx;
    eax = At<uint32_t>((eax + 4));
    eax = eax;
    ecx = ecx;
    mid_entry_of_008BB6AF_008BB704(0, 0, 0, 0);
    return eax;
    return eax;
}
// @lift 008BBCBB branches=0 indirect=0 residual=0 args=8
uint32_t get_field_0x4_008BBCBB(uint32_t, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t, uint32_t a7)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    eax = eax;
    ecx = ecx;
    std_getfmt_008B8E33(eax, a1, a2, a3, a4, a5, esi, a7);
    ecx = At<uint32_t>(eax);
    At<uint32_t>((StackFrameBase() + 0xc)) = ecx;
    eax = At<uint32_t>((eax + 4));
    eax = eax;
    ecx = ecx;
    mid_entry_of_008BBC2F_008BBC84(0, 0, 0, 0);
    return eax;
    return eax;
}
// @lift 008D6020 branches=0 indirect=1 residual=0
uint32_t get_field_0x8_008D6020()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, ecx);
    return {};
}
// @lift 008EFFB0 branches=0 indirect=1 residual=0
uint32_t get_field_0x28_008EFFB0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(eax, ecx, ecx, eax, edx, ecx, eax);
    return eax;
}
}
