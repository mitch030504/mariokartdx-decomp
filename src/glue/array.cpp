// ---------------------------------------------------------------------------
// array.cpp - B23-glue group "array" (8 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/array.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00410C70 branches=3 indirect=0 residual=1
uint32_t array_element_set_vec3_0x38_00410C70()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = g_EAD0BC;
    if ((int32_t)(ecx & ecx) < 0) goto L_00410CB0;
    esi = At<uint32_t>((eax + 0x38c));
    esi = esi - At<uint32_t>((eax + 0x388));
    esi = ((uint32_t)((int32_t)2 >> 4));
    esi = Pop32();
    if ((SignFlag()==OverflowFlag())) goto L_00410CB0;
    eax = At<uint32_t>((eax + 0x388));
    eax = (eax + (ecx * 4));
    if (At<uint32_t>((eax + (ecx * 4))) == 0) goto L_00410CB0;
    ecx = At<uint32_t>(edx);
    eax = At<uint32_t>(eax);
    At<uint32_t>((eax + 0x38)) = ecx;
    ecx = At<uint32_t>((edx + 4));
    At<uint32_t>((eax + 0x3c)) = ecx;
    edx = At<uint32_t>((edx + 8));
    At<uint32_t>((eax + 0x40)) = edx;
    L_00410CB0:
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 004D0BF0 branches=0 indirect=1 residual=0
uint32_t array_element_dtor_and_release_004D0BF0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(edx, ecx, eax, 0, 0x4d0c3d, 0, ebx, edi);
    return eax;
}
// @lift 005FD8D0 branches=2 indirect=0 residual=2 this=ecx
uint32_t array_zero_init_20x28_005FD8D0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    self = (eax + 0x48);
    esi = 0x13;
    edx = (edx ^ edx);
    goto L_005FD8E0;
    L_005FD8E0:
    At<uint32_t>(self) = edx;
    At<uint32_t>((self + 4)) = edx;
    At<uint32_t>((self + 8)) = edx;
    At<uint32_t>((self + 0xc)) = edx;
    At<uint32_t>((self + 0x10)) = edx;
    At<uint32_t>((self + 0x14)) = edx;
    At<uint32_t>((self + 0x18)) = edx;
    At<uint32_t>((self + 0x1c)) = edx;
    At<uint8_t>((self + 0x20)) = (edx & 0xFFu);
    self = (self + 0x28);
    //? _r_esi = flags_dec_m(c, _r_esi, 4, 4u);
    if (!SignFlag()) goto L_005FD8E0;
    self = (eax + 0xbf8);
    esi = 0x13;
    goto L_005FD910;
    L_005FD910:
    At<uint32_t>(self) = edx;
    At<uint32_t>((self + 4)) = edx;
    At<uint32_t>((self + 8)) = edx;
    At<uint32_t>((self + 0xc)) = edx;
    At<uint32_t>((self + 0x10)) = edx;
    At<uint32_t>((self + 0x14)) = edx;
    At<uint32_t>((self + 0x18)) = edx;
    At<uint32_t>((self + 0x1c)) = edx;
    At<uint8_t>((self + 0x20)) = (edx & 0xFFu);
    self = self + 0x28;
    esi = esi - 1;
    if ((int32_t)esi >= 0) goto L_005FD910;
    esi = Pop32();
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005FD940 branches=2 indirect=0 residual=2 this=ecx
uint32_t array_zero_init_20x28_005FD940(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    self = (eax + 0x48);
    esi = 0x13;
    edx = (edx ^ edx);
    goto L_005FD950;
    L_005FD950:
    At<uint32_t>(self) = edx;
    At<uint32_t>((self + 4)) = edx;
    At<uint32_t>((self + 8)) = edx;
    At<uint32_t>((self + 0xc)) = edx;
    At<uint32_t>((self + 0x10)) = edx;
    At<uint32_t>((self + 0x14)) = edx;
    At<uint32_t>((self + 0x18)) = edx;
    At<uint32_t>((self + 0x1c)) = edx;
    At<uint8_t>((self + 0x20)) = (edx & 0xFFu);
    self = (self + 0x28);
    //? _r_esi = flags_dec_m(c, _r_esi, 4, 4u);
    if (!SignFlag()) goto L_005FD950;
    self = (eax + 0x808);
    esi = 0x13;
    goto L_005FD980;
    L_005FD980:
    At<uint32_t>(self) = edx;
    At<uint32_t>((self + 4)) = edx;
    At<uint32_t>((self + 8)) = edx;
    At<uint32_t>((self + 0xc)) = edx;
    At<uint32_t>((self + 0x10)) = edx;
    At<uint32_t>((self + 0x14)) = edx;
    At<uint32_t>((self + 0x18)) = edx;
    At<uint32_t>((self + 0x1c)) = edx;
    At<uint8_t>((self + 0x20)) = (edx & 0xFFu);
    self = self + 0x28;
    esi = esi - 1;
    if ((int32_t)esi >= 0) goto L_005FD980;
    esi = Pop32();
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005FD9B0 branches=2 indirect=0 residual=2 this=ecx
uint32_t array_zero_init_20x28_005FD9B0(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    self = (eax + 0x48);
    esi = 0x13;
    edx = (edx ^ edx);
    goto L_005FD9C0;
    L_005FD9C0:
    At<uint32_t>(self) = edx;
    At<uint32_t>((self + 4)) = edx;
    At<uint32_t>((self + 8)) = edx;
    At<uint32_t>((self + 0xc)) = edx;
    At<uint32_t>((self + 0x10)) = edx;
    At<uint32_t>((self + 0x14)) = edx;
    At<uint32_t>((self + 0x18)) = edx;
    At<uint32_t>((self + 0x1c)) = edx;
    At<uint8_t>((self + 0x20)) = (edx & 0xFFu);
    self = (self + 0x28);
    //? _r_esi = flags_dec_m(c, _r_esi, 4, 4u);
    if (!SignFlag()) goto L_005FD9C0;
    self = (eax + 0x8a0);
    esi = 0x13;
    goto L_005FD9F0;
    L_005FD9F0:
    At<uint32_t>(self) = edx;
    At<uint32_t>((self + 4)) = edx;
    At<uint32_t>((self + 8)) = edx;
    At<uint32_t>((self + 0xc)) = edx;
    At<uint32_t>((self + 0x10)) = edx;
    At<uint32_t>((self + 0x14)) = edx;
    At<uint32_t>((self + 0x18)) = edx;
    At<uint32_t>((self + 0x1c)) = edx;
    At<uint8_t>((self + 0x20)) = (edx & 0xFFu);
    self = self + 0x28;
    esi = esi - 1;
    if ((int32_t)esi >= 0) goto L_005FD9F0;
    esi = Pop32();
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 005FDA20 branches=2 indirect=0 residual=2 this=ecx
uint32_t array_zero_init_20x28_005FDA20(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t esi;

    self = (eax + 0x48);
    esi = 0x13;
    edx = (edx ^ edx);
    goto L_005FDA30;
    L_005FDA30:
    At<uint32_t>(self) = edx;
    At<uint32_t>((self + 4)) = edx;
    At<uint32_t>((self + 8)) = edx;
    At<uint32_t>((self + 0xc)) = edx;
    At<uint32_t>((self + 0x10)) = edx;
    At<uint32_t>((self + 0x14)) = edx;
    At<uint32_t>((self + 0x18)) = edx;
    At<uint32_t>((self + 0x1c)) = edx;
    At<uint8_t>((self + 0x20)) = (edx & 0xFFu);
    self = (self + 0x28);
    //? _r_esi = flags_dec_m(c, _r_esi, 4, 4u);
    if (!SignFlag()) goto L_005FDA30;
    self = (eax + 0xb10);
    esi = 0x13;
    goto L_005FDA60;
    L_005FDA60:
    At<uint32_t>(self) = edx;
    At<uint32_t>((self + 4)) = edx;
    At<uint32_t>((self + 8)) = edx;
    At<uint32_t>((self + 0xc)) = edx;
    At<uint32_t>((self + 0x10)) = edx;
    At<uint32_t>((self + 0x14)) = edx;
    At<uint32_t>((self + 0x18)) = edx;
    At<uint32_t>((self + 0x1c)) = edx;
    At<uint8_t>((self + 0x20)) = (edx & 0xFFu);
    self = self + 0x28;
    esi = esi - 1;
    if ((int32_t)esi >= 0) goto L_005FDA60;
    esi = Pop32();
    self = self;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 00681CA0 branches=0 indirect=1 residual=0 args=2
uint32_t array_11_copy_00681CA0(uint32_t, uint32_t)
{
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(g_943480, ecx, esi, 0x681cec, esi, 0x681cc0, ecx, edi, esi, StackFrameBase());
    return {};
}
// @lift 00872930 branches=0 indirect=1 residual=0 args=1
uint32_t array_destroy_00872930(uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, eax, 8, 4, g_625D90, 0x872983, eax, 0x872974, 3, eax, esi, eax, g_8F352B, 0xffffffff, StackFrameBase());
    return eax;
}
}
