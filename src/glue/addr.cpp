// ---------------------------------------------------------------------------
// addr.cpp - B23-glue group "addr" (73 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/addr.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 00430050 branches=0 indirect=1 residual=0
uint32_t addr_taken_00430050()
{
    uint32_t edx;

    VCall(edx, 0);
    return {};
}
// @lift 00433C90 branches=0 indirect=0 residual=0 args=1
uint32_t addr_taken_00433C90(uint32_t a0)
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;
    uint32_t sp_4;

    ft0 = fpu_top;
    fp0 = BitCastFloat(a0);
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    thunk_ciacos_008F1BD6();
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    At<float>((StackPointer() + 4)) = fp0;
    fp1 = BitCastFloat(sp_4);
    st[(ft0 + 0) & 7] = fp1;
    return {};
    return {};
    return {};
}
// @lift 0046B367 branches=1 indirect=0 residual=0 this=ecx args=1
uint32_t addr_taken_0046B367(uint32_t self, uint32_t a0)
{
    uint32_t eax;

    eax = a0;
    self = At<uint32_t>(eax);
    self = At<uint32_t>((self + 4));
    self = (self + eax);
    eax = At<uint32_t>((self + 0xc));
    eax = (eax | 4);
    if (At<uint32_t>((self + 0x38)) != 0) goto L_0046B380;
    eax = (eax | 4);
    L_0046B380:
    eax = eax;
    self = self;
    failure__vtable_init_0042A240(eax, 1);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 1;
    eax = g_46B395;
    eax = eax;
    self = self;
    return eax;
    return eax;
    return eax;
}
// @lift 0046B460 branches=0 indirect=1 residual=0
uint32_t std_string_reset_0046B460()
{
    uint32_t eax;
    uint32_t ecx;

    VCall(g_943480, ecx, eax);
    return eax;
}
// @lift 0046B4FD branches=2 indirect=0 residual=0 args=2
uint32_t addr_taken_0046B4FD(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m14;
    uint32_t loc_mC;

    esi = loc_m14;
    edi = a1;
    if (esi == edi) goto L_0046B513;
    L_0046B507:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_reset_0046B460();
    esi = (esi + 0x1c);
    if (esi != edi) goto L_0046B507;
    L_0046B513:
    ebx = (ebx ^ ebx);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    throw_exception_thunk(ebx, ebx);
    eax = esi;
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
// @lift 0046B5F5 branches=0 indirect=0 residual=0
uint32_t addr_taken_0046B5F5()
{
    uint32_t eax;

    eax = g_46B5E3;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0047C9F7 branches=0 indirect=0 residual=0 args=1
uint32_t addr_taken_0047C9F7(uint32_t a0)
{
    uint32_t esi;

    esi = a0;
    esi = esi;
    std_vector_wstring_destroy_00469670();
    esi = esi;
    throw_exception_thunk(0, 0);
    return {};
}
// @lift 0047CC3D branches=2 indirect=0 residual=0 args=3
uint32_t addr_taken_0047CC3D(uint32_t, uint32_t, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m14;
    uint32_t loc_mC;

    esi = loc_m14;
    edi = a2;
    if (esi == edi) goto L_0047CC53;
    L_0047CC47:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_string_reset_0046B460();
    esi = (esi + 0x1c);
    if (esi != edi) goto L_0047CC47;
    L_0047CC53:
    ebx = (ebx ^ ebx);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    throw_exception_thunk(ebx, ebx);
    eax = esi;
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
// @lift 004B8A59 branches=0 indirect=0 residual=0
uint32_t addr_taken_004B8A59()
{
    uint32_t eax;

    eax = g_4B8A5F;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 004B8BFF branches=0 indirect=0 residual=0
uint32_t addr_taken_004B8BFF()
{
    uint32_t eax;

    eax = g_4B8C05;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 004BA2BA branches=0 indirect=0 residual=0
uint32_t addr_taken_004BA2BA()
{
    uint32_t eax;

    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0;
    eax = g_4BA2C7;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 004BB0F2 branches=1 indirect=0 residual=0 args=1
uint32_t addr_taken_004BB0F2(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = a0;
    edx = At<uint32_t>(eax);
    ecx = At<uint32_t>((edx + 4));
    ecx = (ecx + eax);
    eax = At<uint32_t>((ecx + 0xc));
    eax = (eax | 4);
    if (At<uint32_t>((ecx + 0x38)) != 0) goto L_004BB10B;
    eax = (eax | 4);
    L_004BB10B:
    eax = eax;
    ecx = ecx;
    edx = edx;
    failure__vtable_init_0042A240(eax, 1);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 1;
    eax = g_4BB120;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 004BD572 branches=1 indirect=0 residual=0 this=ecx args=1
uint32_t addr_taken_004BD572(uint32_t self, uint32_t a0)
{
    uint32_t eax;

    eax = a0;
    self = At<uint32_t>(eax);
    self = At<uint32_t>((self + 4));
    self = (self + eax);
    eax = At<uint32_t>((self + 0xc));
    eax = (eax | 4);
    if (At<uint32_t>((self + 0x38)) != 0) goto L_004BD58B;
    eax = (eax | 4);
    L_004BD58B:
    eax = eax;
    self = self;
    failure__vtable_init_0042A240(eax, 1);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 1;
    eax = g_4BD5A0;
    eax = eax;
    self = self;
    return eax;
    return eax;
    return eax;
}
// @lift 004BD89C branches=1 indirect=0 residual=0 this=ecx args=1
uint32_t addr_taken_004BD89C(uint32_t self, uint32_t a0)
{
    uint32_t eax;

    eax = a0;
    self = At<uint32_t>(eax);
    self = At<uint32_t>((self + 4));
    self = (self + eax);
    eax = At<uint32_t>((self + 0xc));
    eax = (eax | 4);
    if (At<uint32_t>((self + 0x38)) != 0) goto L_004BD8B5;
    eax = (eax | 4);
    L_004BD8B5:
    eax = eax;
    self = self;
    failure__vtable_init_0042A240(eax, 1);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 1;
    eax = g_4BD8CA;
    eax = eax;
    self = self;
    return eax;
    return eax;
    return eax;
}
// @lift 005E8477 branches=2 indirect=0 residual=0 args=3
uint32_t addr_taken_005E8477(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m14;
    uint32_t loc_mC;

    ebx = loc_m14;
    if (ebx == a2) goto L_005E8498;
    esi = a0;
    L_005E8482:
    eax = a1;
    eax = At<uint32_t>((eax + 4));
    edi = (StackFrameBase() + 8);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    std_list_erase_005E7640(eax);
    ebx = At<uint32_t>(ebx);
    if (ebx != a2) goto L_005E8482;
    L_005E8498:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    throw_exception_thunk(0, 0);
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
// @lift 006009E2 branches=1 indirect=0 residual=0 args=1
uint32_t addr_taken_006009E2(uint32_t a0)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    eax = a0;
    edx = At<uint32_t>(eax);
    ecx = At<uint32_t>((edx + 4));
    ecx = (ecx + eax);
    eax = At<uint32_t>((ecx + 0xc));
    eax = (eax | 4);
    if (At<uint32_t>((ecx + 0x38)) != 0) goto L_006009FB;
    eax = (eax | 4);
    L_006009FB:
    eax = eax;
    ecx = ecx;
    edx = edx;
    failure__vtable_init_0042A240(eax, 1);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 1;
    eax = g_600A10;
    eax = eax;
    ecx = ecx;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00605534 branches=1 indirect=0 residual=0 this=ecx args=1
uint32_t addr_taken_00605534(uint32_t self, uint32_t a0)
{
    uint32_t eax;

    eax = a0;
    self = At<uint32_t>(eax);
    self = At<uint32_t>((self + 4));
    self = (self + eax);
    eax = At<uint32_t>((self + 0xc));
    eax = (eax | 4);
    if (At<uint32_t>((self + 0x38)) != 0) goto L_0060554D;
    eax = (eax | 4);
    L_0060554D:
    eax = eax;
    self = self;
    failure__vtable_init_0042A240(eax, 1);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 1;
    eax = g_605562;
    eax = eax;
    self = self;
    return eax;
    return eax;
    return eax;
}
// @lift 0061A650 branches=0 indirect=0 residual=0
uint32_t addr_taken_0061A650()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006A0942 branches=2 indirect=0 residual=0 args=2
uint32_t addr_taken_006A0942(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m14;
    uint32_t loc_mC;

    esi = loc_m14;
    edi = a1;
    if (esi == edi) goto L_006A095F;
    L_006A0950:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    string_double_dtor();
    esi = (esi + 0xa8);
    if (esi != edi) goto L_006A0950;
    L_006A095F:
    ebx = (ebx ^ ebx);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    throw_exception_thunk(ebx, ebx);
    eax = esi;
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
// @lift 006AA537 branches=0 indirect=1 residual=0 args=2
uint32_t addr_taken_006AA537(uint32_t, uint32_t)
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, 0, 0, 0x6aa547, 1);
    return {};
}
// @lift 006ABFA0 branches=0 indirect=0 residual=0
uint32_t addr_taken_006ABFA0()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 006E01E0 branches=0 indirect=0 residual=0
uint32_t addr_taken_006E01E0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;

    eax = 0xd7;
    eax = eax;
    ecx = ecx;
    esi = esi;
    clItemBananaGld__effect_spawn();
    ecx = (esi + 0x148);
    eax = eax;
    ecx = ecx;
    esi = esi;
    CHandle__vtable_init_0076A420(0x3b8, 0xffffffff);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 006F0050 branches=0 indirect=0 residual=0
uint32_t addr_taken_006F0050()
{
    uint32_t eax;
    uint32_t ecx;

    eax = At<uint32_t>(ecx);
    return eax;
}
// @lift 0071278E branches=2 indirect=0 residual=0 args=2
uint32_t addr_taken_0071278E(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m14;
    uint32_t loc_mC;

    esi = loc_m14;
    edi = a1;
    if (esi == edi) goto L_007127A4;
    L_00712798:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clHttpReq_EventInfo__release_007122C0();
    esi = (esi + 0x58);
    if (esi != edi) goto L_00712798;
    L_007127A4:
    ebx = (ebx ^ ebx);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    throw_exception_thunk(ebx, ebx);
    eax = esi;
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
// @lift 0071341E branches=2 indirect=0 residual=0 args=2
uint32_t addr_taken_0071341E(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m14;
    uint32_t loc_mC;

    esi = loc_m14;
    edi = a1;
    if (esi == edi) goto L_00713434;
    L_00713428:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clHttpReq_EventTAInfo__release_00712EF0();
    esi = (esi + 0x50);
    if (esi != edi) goto L_00713428;
    L_00713434:
    ebx = (ebx ^ ebx);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    throw_exception_thunk(ebx, ebx);
    eax = esi;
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
// @lift 0076F836 branches=0 indirect=0 residual=0
uint32_t addr_taken_0076F836()
{
    uint32_t eax;

    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x11;
    eax = g_76F843;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0076F8EC branches=0 indirect=0 residual=0
uint32_t addr_taken_0076F8EC()
{
    uint32_t eax;

    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 0x11;
    eax = g_76F843;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00772C2A branches=0 indirect=1 residual=0 args=1
uint32_t addr_taken_00772C2A(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;

    VCall(eax, ecx, ebx, ebx, 0x772c44, 1, 0x772c34);
    return eax;
}
// @lift 007743C0 branches=0 indirect=1 residual=0
uint32_t addr_taken_007743C0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, eax, 1, 0x774465, ecx, 1, 0x77443f, eax, 1, 0x77442e, eax, 0, 1, 0x774414, eax, edi, 0x774404, ecx, 7, 1, edi, esi, ebx, ecx, StackFrameBase());
    return eax;
}
// @lift 0077B850 branches=0 indirect=1 residual=0
uint32_t addr_taken_0077B850()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 1, 0x77b8f5, eax, 0x77b8db, eax, 1, 0x77b8c8, eax, 1, 0x77b8a6, eax, 1, 0x77b88f, eax, 0x77b87a, eax, 0x77b865, eax, edi, esi);
    return eax;
}
// @lift 00782C70 branches=0 indirect=1 residual=0
uint32_t addr_taken_00782C70()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, eax, 0x782c9c, eax, 1, 0x782c85, eax, edi, esi);
    return eax;
}
// @lift 007C0DCB branches=0 indirect=0 residual=0 args=1
uint32_t addr_taken_007C0DCB(uint32_t a0)
{
    uint32_t esi;

    esi = a0;
    esi = esi;
    clHttpReq_EventTAInfo__vector_dtor_00713070();
    esi = esi;
    throw_exception_thunk(0, 0);
    return {};
}
// @lift 007C122D branches=2 indirect=0 residual=0 args=3
uint32_t addr_taken_007C122D(uint32_t, uint32_t, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m14;
    uint32_t loc_mC;

    esi = loc_m14;
    edi = a2;
    if (esi == edi) goto L_007C1243;
    L_007C1237:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clHttpReq_EventInfo__release_007122C0();
    esi = (esi + 0x58);
    if (esi != edi) goto L_007C1237;
    L_007C1243:
    ebx = (ebx ^ ebx);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    throw_exception_thunk(ebx, ebx);
    eax = esi;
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
// @lift 007C12CD branches=2 indirect=0 residual=0 args=3
uint32_t addr_taken_007C12CD(uint32_t, uint32_t, uint32_t a2)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m14;
    uint32_t loc_mC;

    esi = loc_m14;
    edi = a2;
    if (esi == edi) goto L_007C12E3;
    L_007C12D7:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clHttpReq_EventTAInfo__release_00712EF0();
    esi = (esi + 0x50);
    if (esi != edi) goto L_007C12D7;
    L_007C12E3:
    ebx = (ebx ^ ebx);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    throw_exception_thunk(ebx, ebx);
    eax = esi;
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
// @lift 007C3FA0 branches=0 indirect=1 residual=0
uint32_t addr_taken_007C3FA0()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, g_99C778, 0x7c40f9, esi, edx, ecx, 0x7c40d7, 0x7c40ba, eax, edx, ecx, ecx, ecx, edx, 0x7c408a, 0x4cc, 0x7c3fd6, eax, edi, esi, ebx, eax, g_917FFB, 0xffffffff, StackFrameBase());
    return eax;
}
// @lift 007D6410 branches=0 indirect=1 residual=0
uint32_t addr_taken_007D6410()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, esi);
    return {};
}
// @lift 007E1CF0 branches=0 indirect=1 residual=0
uint32_t addr_taken_007E1CF0()
{
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x320, 0x7e1d2c, 0x7e1d17, edx, 1, 0x7e1cfa, esi);
    return {};
}
// @lift 007E2530 branches=0 indirect=1 residual=0
uint32_t addr_taken_007E2530()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(edx, ecx, 0x7e25b3, ecx, 7, eax, 6, edx, 5, 4, eax, 3, edx, 2, 1, eax, 0, 0x7e254f, esi, ecx, StackFrameBase());
    return eax;
}
// @lift 0080CD40 branches=1 indirect=0 residual=0 this=ecx
uint32_t addr_taken_0080CD40(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;

    if (At<uint8_t>((self + 0x90)) != 1) goto L_0080CD62;
    eax = At<uint32_t>((self + 0x10));
    At<uint32_t>(((self + (eax * 4)) + 0x78)) += 1;
    edx = At<uint32_t>((self + 0x74));
    eax = ((self + (eax * 4)) + 0x78);
    At<uint32_t>(((self + (edx * 4)) + 0xb4)) = 0;
    L_0080CD62:
    eax = eax;
    edx = edx;
    return eax;
    return eax;
    return eax;
}
// @lift 00834AE9 branches=1 indirect=0 residual=0 this=ecx args=1
uint32_t addr_taken_00834AE9(uint32_t self, uint32_t a0)
{
    uint32_t eax;

    eax = a0;
    self = At<uint32_t>(eax);
    self = At<uint32_t>((self + 4));
    self = (self + eax);
    eax = At<uint32_t>((self + 0xc));
    eax = (eax | 4);
    if (At<uint32_t>((self + 0x38)) != 0) goto L_00834B02;
    eax = (eax | 4);
    L_00834B02:
    eax = eax;
    self = self;
    failure__vtable_init_0042A240(eax, 1);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 1;
    eax = g_834B17;
    eax = eax;
    self = self;
    return eax;
    return eax;
    return eax;
}
// @lift 008351AB branches=1 indirect=0 residual=0 this=ecx args=1
uint32_t addr_taken_008351AB(uint32_t self, uint32_t a0)
{
    uint32_t eax;

    eax = a0;
    self = At<uint32_t>(eax);
    self = At<uint32_t>((self + 4));
    self = (self + eax);
    eax = At<uint32_t>((self + 0xc));
    eax = (eax | 4);
    if (At<uint32_t>((self + 0x38)) != 0) goto L_008351C4;
    eax = (eax | 4);
    L_008351C4:
    eax = eax;
    self = self;
    failure__vtable_init_0042A240(eax, 1);
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = 1;
    eax = g_8351D9;
    eax = eax;
    self = self;
    return eax;
    return eax;
    return eax;
}
// @lift 00870E10 branches=0 indirect=0 residual=0
uint32_t addr_taken_00870E10()
{
    uint32_t eax;

    eax = 0x80004001;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008710D0 branches=4 indirect=0 residual=1 args=6
uint32_t addr_taken_008710D0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    eax = a5;
    if ((eax & eax) == 0) goto L_0087113A;
    edx = a0;
    esi = a4;
    edi = a2;
    edi = edi + 2;
    At<uint32_t>((StackFrameBase() + 0x1c)) = edi;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) = eax;
    L_008710F0:
    ecx = (ecx ^ ecx);
    if ((esi & esi) == 0) goto L_00871126;
    eax = edi;
    goto L_00871100;
    L_00871100:
    edi = At<uint8_t>((eax + 0xfffffffe));
    ebx = At<uint8_t>((eax + 0xffffffff));
    edi = (edi | 0xffffff00);
    edi = (8 << 4);
    edi = (edi | ebx);
    ebx = At<uint8_t>(eax);
    edi = (8 << 4);
    edi = (edi | ebx);
    At<uint32_t>((edx + (ecx * 4))) = edi;
    ecx = (ecx + 1);
    eax = (eax + 3);
    if (ecx < esi) goto L_00871100;
    L_00871126:
    edi = a5;
    edi = (edi + a3);
    edx = edx + a1;
    At<uint32_t>((StackFrameBase() + 0xfffffffc)) -= 1;
    At<uint32_t>((StackFrameBase() + 0x1c)) = edi;
    if (!ZeroFlag()) goto L_008710F0;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    L_0087113A:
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
// @lift 00871140 branches=0 indirect=1 residual=0 args=6
uint32_t addr_taken_00871140(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;

    VCall(g_943208, ecx, eax, edx, ecx, eax, edx, eax, StackFrameBase());
    return eax;
}
// @lift 00891DBB branches=0 indirect=0 residual=0
uint32_t addr_taken_00891DBB()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t loc_m14;
    uint32_t loc_m18;

    eax = loc_m14;
    ecx = loc_m18;
    eax = eax;
    ecx = ecx;
    std_map_node_dtor_00697950(eax);
    eax = eax;
    ecx = ecx;
    throw_exception_thunk(0, 0);
    return eax;
}
// @lift 00891E4D branches=2 indirect=0 residual=0 args=2
uint32_t addr_taken_00891E4D(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m14;
    uint32_t loc_mC;

    esi = loc_m14;
    edi = a1;
    if (esi == edi) goto L_00891E65;
    L_00891E57:
    ecx = esi;
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    stl_map_erase_00890480();
    esi = (esi + 0x18);
    if (esi != edi) goto L_00891E57;
    L_00891E65:
    ebx = (ebx ^ ebx);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    throw_exception_thunk(ebx, ebx);
    eax = esi;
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
// @lift 008949CE branches=0 indirect=0 residual=0
uint32_t addr_taken_008949CE()
{
    uint32_t ecx;
    uint32_t loc_m14;
    uint32_t loc_m18;

    ecx = loc_m14;
    ecx = loc_m18;
    ecx = ecx;
    DefaultValueAllocator__vtable_init_00894560(ecx);
    ecx = ecx;
    throw_exception_thunk(0, 0);
    return {};
}
// @lift 008A8F32 branches=2 indirect=0 residual=0 args=2
uint32_t addr_taken_008A8F32(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m14;
    uint32_t loc_mC;

    esi = loc_m14;
    edi = a1;
    if (esi == edi) goto L_008A8F4C;
    L_008A8F40:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    string_double_dtor();
    esi = (esi + 0x3c);
    if (esi != edi) goto L_008A8F40;
    L_008A8F4C:
    ebx = (ebx ^ ebx);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    throw_exception_thunk(ebx, ebx);
    eax = esi;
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
// @lift 008A9753 branches=2 indirect=0 residual=0 args=2
uint32_t addr_taken_008A9753(uint32_t, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;
    uint32_t loc_m14;
    uint32_t loc_mC;

    esi = loc_m14;
    edi = a1;
    if (esi == edi) goto L_008A976F;
    ecx = ecx;
    L_008A9760:
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    string_double_dtor();
    esi = (esi + 0x144);
    if (esi != edi) goto L_008A9760;
    L_008A976F:
    ebx = (ebx ^ ebx);
    eax = eax;
    ecx = ecx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    throw_exception_thunk(ebx, ebx);
    eax = esi;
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
// @lift 008B6AC9 branches=0 indirect=0 residual=0
uint32_t addr_taken_008B6AC9()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t loc_m1C;

    ecx = loc_m1C;
    ecx = ecx;
    ebx = ebx;
    helper_numpunct_008B6018();
    ebx = (ebx ^ ebx);
    ecx = ecx;
    ebx = ebx;
    throw_exception_thunk(ebx, ebx);
    return {};
}
// @lift 008B6E5B branches=0 indirect=0 residual=0
uint32_t addr_taken_008B6E5B()
{
    uint32_t ecx;
    uint32_t loc_m14;

    ecx = loc_m14;
    ecx = ecx;
    helper__Mpunct_008B603A();
    ecx = ecx;
    throw_exception_thunk(0, 0);
    return {};
}
// @lift 008B7918 branches=0 indirect=0 residual=0
uint32_t addr_taken_008B7918()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t loc_m14;

    ecx = loc_m14;
    ecx = ecx;
    ebx = ebx;
    helper_time_get_008B6064();
    ebx = (ebx ^ ebx);
    ecx = ecx;
    ebx = ebx;
    throw_exception_thunk(ebx, ebx);
    return {};
}
// @lift 008B7C14 branches=0 indirect=0 residual=0
uint32_t addr_taken_008B7C14()
{
    uint32_t ecx;
    uint32_t esi;
    uint32_t loc_m18;

    ecx = loc_m18;
    esi = (esi ^ esi);
    ecx = ecx;
    esi = esi;
    money_get__tidy_008B6CC8(1, esi);
    ecx = ecx;
    esi = esi;
    throw_exception_thunk(esi, esi);
    return {};
}
// @lift 008CC220 branches=0 indirect=0 residual=0
uint32_t addr_taken_008CC220()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CC820 branches=0 indirect=0 residual=0
uint32_t addr_taken_008CC820()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CCEF0 branches=0 indirect=0 residual=0
uint32_t addr_taken_008CCEF0()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008CE0F1 branches=0 indirect=0 residual=0
uint32_t addr_taken_008CE0F1()
{
    uint32_t eax;

    eax = 1;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D0EC0 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D0EC0()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D16B0 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D16B0()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D1BC0 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D1BC0()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2060 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D2060()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2700 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D2700()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D2A40 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D2A40()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3310 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D3310()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D3C90 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D3C90()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4090 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D4090()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D47E0 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D47E0()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D4A30 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D4A30()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D5290 branches=0 indirect=0 residual=0
uint32_t addr_taken_008D5290()
{
    uint32_t eax;
    uint32_t returnAddress;

    eax = returnAddress;
    At<uint32_t>(eax) = 0;
    eax = (eax ^ eax);
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 008D609E branches=0 indirect=0 residual=0
uint32_t addr_taken_008D609E()
{
    uint32_t eax;

    eax = 1;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00919DE0 branches=0 indirect=0 residual=0
uint32_t addr_taken_00919DE0()
{
    uint32_t eax;

    eax = g_EC5100;
    eax = (eax & 0xfffffffe);
    At<uint32_t>(g_EC5100) = eax;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 00919E40 branches=0 indirect=0 residual=0
uint32_t addr_taken_00919E40()
{
    uint32_t eax;

    eax = g_EC3864;
    eax = (eax & 0xfffffffe);
    At<uint32_t>(g_EC3864) = eax;
    eax = eax;
    return eax;
    return eax;
    return eax;
}
// @lift 0093835A branches=0 indirect=0 residual=0
uint32_t addr_taken_0093835A()
{
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];
    double fp1;
    double fp5;
    double fp2;
    double fp3;
    double fp4;

    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp1 = st[(ft0 + 2) & 7];
    fp5 = st[(ft0 + 1) & 7];
    At<float>(g_EBF390) = fp0;
    fp2 = fp1;
    fp3 = static_cast<double>(g_A17AC8);
    fp2 = (fp2 - fp3);
    At<float>(g_EBF394) = fp2;
    fp4 = fp1;
    fp4 = (fp4 + fp1);
    At<float>(g_EBF398) = fp4;
    fp3 = (fp3 + fp1);
    At<float>(g_EBF39C) = fp3;
    fp5 = (fp5 + fp1);
    At<float>(g_EBF3A0) = fp5;
    fp1 = (fp1 + static_cast<double>(g_A18810));
    At<float>(g_EBF3A4) = fp1;
    fpu_top = (ft0 + 3) & 7;
    return {};
    return {};
    return {};
}
}
