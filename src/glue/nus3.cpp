// ---------------------------------------------------------------------------
// nus3.cpp - B23-glue group "nus3" (28 functions)
//
// Reconstructed from the lifted bodies of MK_AGP3_FINAL.exe v1.18.16.
// Each function carries its @lift VA; MAPPING.tsv is the VA table and
// SELFCHECK.md the cross-check of the mechanical facts.
// ---------------------------------------------------------------------------
#include "mkdx/glue/nus3.h"
#include "mkdx/glue/externals.h"
#include "mkdx/glue/globals.h"
#include "mkdx/glue/glue_common.h"
namespace mkdx::glue {
// @lift 004B66C0 branches=0 indirect=1 residual=0 args=2
uint32_t CHandle__helper_004B66C0(uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, esi, edx, ebx, ecx, 0x4b6702, 0x4b66ec, esi, eax, ebx, edi, 0x4b66dc, ebx, ecx, StackFrameBase());
    return eax;
}
// @lift 004B7C40 branches=5 indirect=0 residual=2 args=3
uint32_t nus3_sound_play_volume_004B7C40(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    edx = g_EC3744;
    if (!ZeroFlag()) goto L_004B7C54;
    eax = (eax ^ eax);
    goto L_004B7C66;
    L_004B7C54:
    eax = (eax | 0xffffffff);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clGameDemoTask_C02__helper_004B6A20(edi, esi, ecx);
    eax = edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    nus3_parse_entry(0, eax);
    L_004B7C66:
    edi = a0;
    edi = (edi + 0x678);
    if (static_cast<uint8_t>(g_EAF506) != 0) goto L_004B7CA4;
    if (static_cast<uint8_t>(g_EAF505) == 0) goto L_004B7CA4;
    edx = a1;
    ecx = (StackFrameBase() + 8);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clGameDemoTask_C02__helper_008EE030(eax, edx, ecx);
    if (!ZeroFlag()) goto L_004B7CA4;
    if ((edi & edi) == 0) goto L_004B7CA4;
    esi = a0;
    eax = edi;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    clCarSoundManager__update();
    L_004B7CA4:
    fp0 = BitCastFloat(a2);
    esi = edi;
    At<float>(StackPointer()) = fp0;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    nus3_sound_command_volu_008F0CD0(ecx, 0);
    eax = edi;
    edi = Pop32();
    esi = Pop32();
    ecx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008CDD60 branches=0 indirect=1 residual=0
uint32_t nus3_voice_start_008CDD60()
{
    uint32_t ecx;
    uint32_t edx;

    VCall(edx, ecx, ecx, 0);
    return {};
}
// @lift 008CDE00 branches=3 indirect=0 residual=0 this=xmm0 args=5
uint32_t nus3_nsvo_init_008CDE00(uint32_t, uint32_t a0, uint32_t, uint32_t, uint32_t, uint32_t a4)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    int64_t _p;
    XmmReg _s;
    int ft0;
    uint32_t fpu_top;
    double fp0;
    double st[8];

    edi = eax;
    eax = a4;
    esi = ecx;
    ecx = ((eax * 8) + 0xa);
    _p = ((int64_t)(int32_t)(ecx) * At<uint32_t>((edi + 0x20)));
    ecx = (uint32_t)_p;
    edx = (StackFrameBase() + 0x10);
    ebx = (ebx ^ ebx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    memset(esi, ebx, edx, edi, esi, ebx);
    xmm0.f32[0] = static_cast<float>(g_94679C);
    At<uint32_t>(esi) = 0x4f56534e;
    At<uint32_t>((esi + 4)) = StackFrameBase();
    At<uint32_t>((esi + 0x10)) = edi;
    eax = At<uint32_t>((edi + 0x50));
    At<uint32_t>((esi + 0x14)) = eax;
    ecx = At<uint32_t>((edi + 0x54));
    At<uint32_t>((esi + 0x18)) = ecx;
    At<uint8_t>((esi + 0x21)) = 1;
    At<float>((esi + 0x24)) = xmm0.f32[0];
    if (At<uint8_t>((esi + 0x1d)) != (ebx & 0xFFu)) goto L_008CDE76;
    if (At<uint32_t>((esi + 0xb0)) != ebx) goto L_008CDE6E;
    At<float>((esi + 0x28)) = xmm0.f32[0];
    goto L_008CDE76;
    L_008CDE6E:
    _s = xmm1;
    xmm1.u64[0] ^= _s.u64[0];
    xmm1.u64[1] ^= _s.u64[1];
    At<float>((esi + 0x28)) = xmm1.f32[0];
    L_008CDE76:
    ft0 = fpu_top;
    edx = At<uint32_t>((esi + 0x10));
    eax = At<uint32_t>((edx + 0x24));
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    fp0 = At<uint32_t>((StackPointer() + 0x14));
    At<float>((esi + 0x2c)) = xmm0.f32[0];
    st[(ft0 + 7) & 7] = fp0;
    fpu_top = (ft0 + 7) & 7;
    if ((int32_t)(eax & eax) >= 0) goto L_008CDE93;
    ft0 = fpu_top;
    fp0 = st[(ft0 + 0) & 7];
    fp0 = (fp0 + static_cast<float>(g_A17688));
    st[(ft0 + 0) & 7] = fp0;
    L_008CDE93:
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    ftol2();
    xmm0.f32[0] = static_cast<float>(g_A1771C);
    At<uint32_t>((esi + 0x4c)) = eax;
    At<uint32_t>((esi + 0x54)) = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    worker_reachable_008CDBB0(xmm0.u32[0]);
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    worker_reachable_008CDB10(xmm0.u32[0]);
    eax = a0;
    ecx = At<uint32_t>((esi + 0x10));
    xmm0.f32[0] = static_cast<float>(g_94679C);
    At<uint32_t>((esi + 0x38)) = eax;
    At<uint32_t>((esi + 0x48)) = ebx;
    At<uint32_t>((esi + 0x44)) = ebx;
    At<uint32_t>((esi + 0xb8)) = ebx;
    At<uint32_t>((esi + 0xbc)) = ebx;
    At<uint32_t>((esi + 0xa8)) = ebx;
    At<uint32_t>((esi + 0xac)) = ebx;
    At<uint32_t>((esi + 0xb4)) = ebx;
    At<uint32_t>((esi + 0xb0)) = ebx;
    eax = (eax ^ eax);
    goto L_008CDF00;
    L_008CDF00:
    At<float>(((esi + (eax * 4)) + 0xc0)) = xmm0.f32[0];
    edx = At<uint32_t>((esi + 0x10));
    eax = (eax + 1);
    eax = At<uint32_t>((esi + 0x10));
    edx = At<uint32_t>((esi + 0x38));
    ecx = At<uint32_t>((eax + 0x20));
    edi = At<uint32_t>((esi + 0x10));
    edx = (edx + 1);
    _p = ((int64_t)(int32_t)(edx) * At<uint32_t>((eax + 0x20)));
    edx = (uint32_t)_p;
    eax = (eax ^ eax);
    ecx = ((esi + (ecx * 4)) + 0xc0);
    edx = ((esi + (edx * 4)) + 0xc0);
    edi = At<uint32_t>((esi + 0x38));
    edi = (edi + 1);
    _p = ((int64_t)(int32_t)(edi) * eax);
    edi = (uint32_t)_p;
    At<float>((edx + (edi * 4))) = xmm0.f32[0];
    edi = At<uint32_t>((esi + 0x38));
    edi = (edi + 1);
    _p = ((int64_t)(int32_t)(edi) * eax);
    edi = (uint32_t)_p;
    At<float>((ecx + (edi * 4))) = xmm0.f32[0];
    edi = At<uint32_t>((esi + 0x10));
    eax = (eax + 1);
    At<float>((esi + 0x68)) = xmm0.f32[0];
    At<float>((esi + 0x6c)) = xmm0.f32[0];
    At<float>((esi + 0x70)) = xmm0.f32[0];
    At<float>((esi + 0x74)) = xmm0.f32[0];
    edi = Pop32();
    At<float>((esi + 0x88)) = xmm0.f32[0];
    At<float>((esi + 0x8c)) = xmm0.f32[0];
    At<float>((esi + 0x90)) = xmm0.f32[0];
    At<float>((esi + 0x94)) = xmm0.f32[0];
    esi = Pop32();
    eax = (eax ^ eax);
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
// @lift 008CEB20 branches=0 indirect=1 residual=0 this=xmm0
uint32_t nus3_nsfx_init_008CEB20(uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, esi, edx, 0, ecx, StackFrameBase(), 0, 0x8ceb61, esi, 0, ecx, 0x8ceb43, edx, 0, ecx, StackFrameBase(), 0, eax, esi, StackFrameBase(), ebx, ecx);
    return eax;
}
// @lift 008CEE00 branches=3 indirect=0 residual=1 this=xmm0 args=3
uint32_t nus3_nsbu_init_008CEE00(uint32_t, uint32_t a0, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    XmmReg xmm1;
    int64_t _p;
    uint32_t returnAddress;
    XmmReg _s;

    ebx = a0;
    _p = ((int64_t)(int32_t)(StackFrameBase()) * edi);
    eax = (StackFrameBase() + 0x10);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    memset(esi, 0, eax, ebx);
    ecx = returnAddress;
    xmm1.f32[0] = static_cast<float>(g_94679C);
    At<uint32_t>((esi + 4)) = StackFrameBase();
    At<uint32_t>(esi) = 0x5542534e;
    At<uint32_t>((esi + 0x10)) = ecx;
    edx = edi;
    _p = ((int64_t)(int32_t)(edx) * ebx);
    edx = (uint32_t)_p;
    ecx = (ebx + 1);
    _p = ((int64_t)(int32_t)(ecx) * edi);
    ecx = (uint32_t)_p;
    eax = ((esi + (edx * 4)) + 0x40);
    edx = ((esi + (ecx * 4)) + 0x40);
    ecx = (ecx ^ ecx);
    At<uint32_t>((esi + 0x14)) = ebx;
    At<uint32_t>((esi + 0x18)) = edi;
    At<float>((esi + 0x2c)) = xmm1.f32[0];
    At<float>((esi + 0x24)) = xmm1.f32[0];
    At<float>((esi + 0x1c)) = xmm1.f32[0];
    ebx = Pop32();
    if ((edi & edi) == 0) goto L_008CEE82;
    _s = xmm0;
    xmm0.u64[0] ^= _s.u64[0];
    xmm0.u64[1] ^= _s.u64[1];
    edx = (edx - eax);
    At<float>((edx + (eax * 1))) = xmm0.f32[0];
    At<float>(eax) = xmm0.f32[0];
    ecx = (ecx + 1);
    eax = (eax + 4);
    L_008CEE82:
    edx = At<uint32_t>((esi + 0x14));
    edx = (edx + 2);
    _p = ((int64_t)(int32_t)(edx) * At<uint32_t>((esi + 0x18)));
    edx = (uint32_t)_p;
    eax = (eax ^ eax);
    ecx = ((esi + (edx * 4)) + 0x40);
    if ((CarryFlag()||ZeroFlag())) goto L_008CEEA2;
    L_008CEE97:
    At<float>((ecx + (eax * 4))) = xmm1.f32[0];
    eax = (eax + 1);
    if (eax < At<uint32_t>((esi + 0x18))) goto L_008CEE97;
    L_008CEEA2:
    At<uint8_t>((esi + 0x32)) = 0;
    At<uint32_t>((esi + 0x34)) = 0;
    eax = (eax ^ eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    return eax;
    return eax;
    return eax;
}
// @lift 008D6750 branches=0 indirect=1 residual=0
uint32_t audio_event_queue_push_008D6750()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(g_9431C0, ecx, edx, 0x8d6774, ecx, 0x8d675f, eax, 0xffffffff, esi);
    return eax;
}
// @lift 008D6890 branches=3 indirect=0 residual=0
uint32_t nus3_nsvo_copy_params_008D6890()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    if ((eax & eax) == 0) goto L_008D68DB;
    if ((ecx & ecx) == 0) goto L_008D68DB;
    if (At<uint32_t>(eax) == 0x4f56534e) goto L_008D68AE;
    eax = 0x8000001a;
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D68AE:
    eax = At<uint32_t>((eax + 0x10));
    edx = At<uint32_t>((eax + 0x18));
    esi = At<uint32_t>((eax + 0x1c));
    edi = At<uint32_t>((eax + 0x20));
    ebx = At<uint32_t>((eax + 0x24));
    eax = At<uint32_t>((eax + 0x2c));
    At<uint32_t>((ecx + 0x14)) = eax;
    At<uint32_t>(ecx) = edx;
    At<uint32_t>((ecx + 4)) = esi;
    At<uint32_t>((ecx + 8)) = edi;
    At<uint32_t>((ecx + 0xc)) = ebx;
    At<uint32_t>((ecx + 0x10)) = StackFrameBase();
    eax = (eax ^ eax);
    edi = Pop32();
    esi = Pop32();
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    L_008D68DB:
    edi = Pop32();
    esi = Pop32();
    eax = 0x80000015;
    ebx = Pop32();
    eax = eax;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008D8570 branches=3 indirect=0 residual=2 args=4
uint32_t nus3_ring_buffer_append_008D8570(uint32_t, uint32_t, uint32_t, uint32_t a3)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint64_t _n;
    uint32_t _d;

    (void)_d; // written only
    (void)_n; // written only
    eax = At<uint32_t>((esi + 0xc));
    ecx = At<uint32_t>((esi + 0x10));
    edi = (edx + 3);
    edi = (2 >> 4);
    edi = (edi + edi);
    edi = (edi + edi);
    ebx = ((eax + (edi * 1)) + 8);
    ebx = (edi + 8);
    if (ebx >= ecx) goto L_008D85AC;
    ecx = At<uint32_t>((esi + 4));
    At<uint32_t>((eax + (ecx * 1))) = 0x64716e62;
    At<uint32_t>((esi + 0xc)) = 0;
    if (ebx < At<uint32_t>((esi + 0x10))) goto L_008D85C4;
    L_008D85AC:
    edi = Pop32();
    eax = 0x80000004;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    eax = ((eax + (edi * 1)) + 8);
    if (eax < ecx) goto L_008D85C4;
    edi = Pop32();
    eax = 0x80000004;
    ebx = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    L_008D85C4:
    eax = At<uint32_t>((esi + 4));
    eax = (eax + At<uint32_t>((esi + 0xc)));
    ecx = a3;
    At<uint32_t>(eax) = 0x70716e62;
    At<uint32_t>((eax + 4)) = edx;
    eax = eax + 8;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    thunk_memcpy_008C6E50(eax, ecx, edx, edi, ebx);
    edx = At<uint32_t>((esi + 0xc));
    eax = ((edx + (edi * 1)) + 8);
    edx = (edx ^ edx);
    _n = ((uint64_t)edx<<32 | eax);
    _d = At<uint32_t>((esi + 8));
    //? _r_eax=(uint32_t)(_n/_d);
    //? _r_edx=(uint32_t)(_n%_d);
    edi = Pop32();
    eax = (eax ^ eax);
    ebx = Pop32();
    At<uint32_t>((esi + 0xc)) = edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008DDF10 branches=10 indirect=0 residual=9
uint32_t table_dispatch_008DDF10()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    uint32_t _jt;

    edi = ecx;
    esi = (edi + 4);
    if (At<uint8_t>((edi + 0x1b)) == 0) goto L_008DDF3B;
    ecx = At<uint32_t>((edi + 0x10));
    edx = At<uint32_t>((edi + 0xc));
    ecx = At<uint32_t>((edi + 8));
    eax = (edi + 0x1c);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    nus3_sound_command_vlkt_008D76B0(edx, ecx, edi, esi);
    goto L_008DDF4D;
    L_008DDF3B:
    eax = At<uint32_t>((edi + 0xc));
    edx = At<uint32_t>((edi + 0x10));
    eax = At<uint32_t>((edi + 8));
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    nus3_sound_command_vlkt_008D7740(eax);
    L_008DDF4D:
    if (!ZeroFlag()) goto L_008DDF63;
    eax = At<uint32_t>(esi);
    ecx = (edi + 0x1c);
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    nus3_nsvo_copy_params_008D6890();
    eax = (eax ^ eax);
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DDF63:
    eax = (eax + 0x7ffffffb);
    if (eax > 0x1b) goto L_008DDFBD;
    ecx = At<uint8_t>((eax + g_8DDFE4));
    _jt = At<uint32_t>(((ecx * 4) + g_8DDFC8));
    if (_jt==g_8DDF7B) goto L_008DDF7B;
    if (_jt==g_8DDF86) goto L_008DDF86;
    if (_jt==g_8DDF91) goto L_008DDF91;
    if (_jt==g_8DDF9C) goto L_008DDF9C;
    if (_jt==g_8DDFA7) goto L_008DDFA7;
    if (_jt==g_8DDFB2) goto L_008DDFB2;
    if (_jt==g_8DDFBD) goto L_008DDFBD;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    //? dispatch_jmp(c, _jt);
    return eax;
    L_008DDF7B:
    eax = 0x80000015;
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DDF86:
    eax = 0x8000001d;
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DDF91:
    eax = 0x80000016;
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DDF9C:
    eax = 0x80000004;
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DDFA7:
    eax = 0x8000001e;
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DDFB2:
    eax = 0x8000001f;
    edi = Pop32();
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    edi = edi;
    return eax;
    L_008DDFBD:
    edi = Pop32();
    eax = 0x8000000f;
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
// @lift 008E1B40 branches=0 indirect=0 residual=0
uint32_t nus3_sound_object_ctor_008E1B40()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = (ecx ^ ecx);
    At<uint32_t>(eax) = g_A15D04;
    At<uint32_t>((eax + 4)) = ecx;
    At<uint32_t>((eax + 8)) = ecx;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint32_t>((eax + 0x10)) = ecx;
    At<uint32_t>((eax + 0x14)) = ecx;
    At<uint32_t>((eax + 0x18)) = ecx;
    At<uint32_t>((eax + 0x24)) = ecx;
    At<uint32_t>((eax + 0x28)) = ecx;
    At<uint32_t>((eax + 0x2c)) = ecx;
    At<uint16_t>((eax + 0x30)) = (ecx & 0xFFFFu);
    At<uint32_t>((eax + 0x34)) = ecx;
    At<uint32_t>((eax + 0x38)) = ecx;
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008E2D10 branches=0 indirect=1 residual=0 this=xmm0 args=21
uint32_t nus3_dton_record_parse_008E2D10(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t edi;

    VCall(g_943470, ecx, eax, edx, ecx, edi, StackFrameBase(), ebx);
    return eax;
}
// @lift 008E3410 branches=7 indirect=0 residual=3 args=2
uint32_t nus3_dton_record_apply_008E3410(uint32_t a0, uint32_t a1)
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    XmmReg xmm0;
    uint32_t sp_14;
    uint32_t sp_10;

    ecx = a1;
    edi = a0;
    eax = At<uint32_t>((edi + 0x3c));
    edx = At<uint32_t>(((eax + (ecx * 8)) + 0xc));
    ecx = (StackPointer() + 0x14);
    eax = ((edx + (eax * 1)) + 8);
    esi = (esi ^ esi);
    At<uint32_t>((StackPointer() + 0x18)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    nus3_dton_record_parse_008E2D10(xmm0.u32[0], edi, ecx, edi, esi, ebx, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    edx = sp_14;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    ebx = eax;
    if (!ZeroFlag()) goto L_008E345F;
    L_008E3451:
    eax = 0x80000004;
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
    L_008E345F:
    eax = sp_10;
    edx = At<uint32_t>(eax);
    eax = At<uint32_t>((edi + 0x18));
    esi = At<uint32_t>((eax + (edx * 4)));
    eax = sp_10;
    ecx = 0x34;
    edi = ebx;
    RepMovs<uint32_t>(edi, esi, ecx);
    //? else { while (_r_ecx) { wr32(_r_edi, rd32(_r_esi)); _r_esi += (c->df ? -4 : 4); _r_edi += (c->df ...
    edi = a0;
    esi = ebx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    nus3_dton_record_parse_008E2D10(xmm0.u32[0], edi, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    ecx = a1;
    edx = sp_14;
    At<uint32_t>((ebx + 4)) = ecx;
    At<uint32_t>((ebx + 8)) = edx;
    At<uint32_t>((ebx + 0x54)) = 0x80000000;
    if (At<uint8_t>((edi + 0x58)) != 0) goto L_008E34B2;
    if (At<uint32_t>((ebx + 0xc)) != 0) goto L_008E34B2;
    eax = At<uint32_t>((ebx + 0x10));
    ecx = At<uint32_t>((eax + 4));
    eax = At<uint32_t>(eax);
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    clNBGPGNAppInfo__member_008D8660();
    L_008E34B2:
    eax = At<uint32_t>((edi + 0x44));
    if ((eax & eax) == 0) goto L_008E3524;
    if ((CarryFlag()||ZeroFlag())) goto L_008E3524;
    ecx = At<uint32_t>((ebx + 0xc0));
    eax = ((ecx + (eax * 1)) + 8);
    At<uint32_t>((StackPointer() + 0x14)) = eax;
    if (At<uint8_t>((edi + 0x58)) == 0) goto L_008E351E;
    edx = At<uint32_t>((ebx + 0xc4));
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    global_hook_dispatch(edx);
    esi = eax;
    if ((esi & esi) == 0) goto L_008E3451;
    eax = At<uint32_t>((ebx + 0xc4));
    ecx = sp_14;
    eax = eax;
    ecx = ecx;
    edx = edx;
    ebx = ebx;
    esi = esi;
    edi = edi;
    thunk_memcpy_008C6E50(esi, ecx, eax);
    eax = a1;
    At<uint32_t>((ebx + 0xcc)) = esi;
    edx = At<uint32_t>((edi + 0x20));
    At<uint32_t>((edx + (eax * 4))) = ebx;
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
    L_008E351E:
    At<uint32_t>((ebx + 0xcc)) = eax;
    L_008E3524:
    edx = At<uint32_t>((edi + 0x20));
    eax = a1;
    edi = Pop32();
    At<uint32_t>((edx + (eax * 4))) = ebx;
    esi = Pop32();
    eax = (eax ^ eax);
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
// @lift 008E76C0 branches=0 indirect=0 residual=0
uint32_t nus3_stream_loader_ctor_008E76C0()
{
    uint32_t eax;
    uint32_t edi;

    edi = eax;
    eax = eax;
    edi = edi;
    msg_null_008E0930(edi);
    eax = (edi + 0x1a0);
    At<uint32_t>(edi) = g_A15800;
    eax = eax;
    edi = edi;
    audio__helper_008DAA20();
    At<uint32_t>(eax) = g_A15FF8;
    eax = (eax ^ eax);
    At<uint32_t>((edi + 0x240)) = eax;
    At<uint32_t>((edi + 0x244)) = eax;
    At<uint32_t>((edi + 0x248)) = eax;
    At<uint32_t>((edi + 0x24c)) = eax;
    At<uint32_t>((edi + 0x254)) = eax;
    At<uint32_t>((edi + 0x258)) = eax;
    At<uint32_t>((edi + 0x25c)) = eax;
    At<uint32_t>((edi + 0x260)) = eax;
    At<uint32_t>((edi + 0x268)) = eax;
    At<uint32_t>((edi + 0x26c)) = eax;
    At<uint32_t>((edi + 0x270)) = eax;
    At<uint32_t>((edi + 0x274)) = eax;
    At<uint32_t>((edi + 0x278)) = eax;
    At<uint32_t>((edi + 0x280)) = eax;
    At<uint32_t>((edi + 0x284)) = eax;
    At<uint16_t>((edi + 0x288)) = (eax & 0xFFFFu);
    At<uint8_t>((edi + 0x28a)) = (eax & 0xFFu);
    At<uint32_t>((edi + 0x28c)) = eax;
    At<uint32_t>((edi + 0x360)) = eax;
    At<uint32_t>((edi + 0x250)) = 0x20000;
    At<uint32_t>((edi + 0x264)) = 0xffffffff;
    eax = edi;
    edi = Pop32();
    eax = eax;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008EC100 branches=2 indirect=0 residual=1
uint32_t nus3_sound_object_init_008EC100()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;
    double fp0;

    At<uint32_t>((esi + 0x30)) = eax;
    ecx = At<uint32_t>(eax);
    At<uint32_t>((esi + 4)) = ecx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((esi + 0x24)) = eax;
    At<uint32_t>((esi + 8)) = edx;
    eax = At<uint32_t>((eax + 0xc));
    eax = (eax + eax);
    eax = (eax + eax);
    eax = eax + eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    global_hook_dispatch(eax, edi);
    ecx = At<uint32_t>((esi + 0x30));
    At<uint32_t>((esi + 0x70)) = eax;
    edx = At<uint32_t>((ecx + 0xc));
    edx = (edx + edx);
    edx = (edx + edx);
    edx = edx + edx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    memset(eax, 0, edx);
    eax = At<uint32_t>((esi + 0x30));
    ecx = At<uint32_t>((eax + 0x14));
    ecx = (ecx + ecx);
    ecx = (ecx + ecx);
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    global_hook_dispatch(ecx);
    edx = At<uint32_t>((esi + 0x30));
    At<uint32_t>((esi + 0x74)) = eax;
    ecx = At<uint32_t>((edx + 0x14));
    ecx = (ecx + ecx);
    ecx = ecx + ecx;
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    memset(eax, 0, ecx);
    edx = At<uint32_t>((esi + 0x30));
    eax = (eax ^ eax);
    if ((CarryFlag()||ZeroFlag())) goto L_008EC19D;
    ecx = (ecx ^ ecx);
    goto L_008EC180;
    L_008EC180:
    edx = At<uint32_t>((esi + 0x30));
    edx = At<uint32_t>((edx + 0x10));
    fp0 = At<float>(((edx + (ecx * 1)) + 0x10));
    edi = At<uint32_t>((esi + 0x70));
    At<float>(((edi + (eax * 8)) + 4)) = fp0;
    edx = At<uint32_t>((esi + 0x30));
    eax = (eax + 1);
    ecx = (ecx + 0x14);
    if (eax < At<uint32_t>((edx + 0xc))) goto L_008EC180;
    L_008EC19D:
    eax = (eax ^ eax);
    At<uint8_t>((esi + 0x37)) = 1;
    edi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008EC520 branches=4 indirect=0 residual=2 this=ecx
uint32_t nus3_sound_object_attach_008EC520(uint32_t self)
{
    uint32_t eax;
    uint32_t edx;
    uint32_t edi;

    At<uint32_t>((self + 0x30)) = eax;
    edx = At<uint32_t>(eax);
    At<uint32_t>((self + 4)) = edx;
    edx = At<uint32_t>((eax + 4));
    At<uint32_t>((self + 8)) = edx;
    edx = (edx ^ edx);
    At<uint32_t>((self + 0x24)) = eax;
    if ((CarryFlag()||ZeroFlag())) goto L_008EC557;
    eax = At<uint32_t>((eax + 0x10));
    L_008EC540:
    if (!ZeroFlag()) goto L_008EC54B;
    if (At<uint32_t>((eax + 4)) >= 8) goto L_008EC55B;
    L_008EC54B:
    edi = At<uint32_t>((self + 0x30));
    edx = (edx + 1);
    eax = (eax + 8);
    if (edx < At<uint32_t>((edi + 0xc))) goto L_008EC540;
    L_008EC557:
    eax = (eax ^ eax);
    edi = Pop32();
    eax = eax;
    edx = edx;
    edi = edi;
    return eax;
    L_008EC55B:
    eax = 0x80000016;
    edi = Pop32();
    eax = eax;
    edx = edx;
    edi = edi;
    return eax;
    return eax;
    return eax;
}
// @lift 008ED920 branches=2 indirect=0 residual=2
uint32_t nus3_handle_alloc_008ED920()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    global_hook_dispatch(0xc0);
    if (!ZeroFlag()) goto L_008ED93C;
    At<uint32_t>(g_EAFAB0) = eax;
    eax = 0x80000004;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008ED93C:
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    msg_null_008E8B30(esi);
    esi = eax;
    if (!ZeroFlag()) goto L_008ED94F;
    eax = 0x80000004;
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    L_008ED94F:
    eax = g_A58E74;
    At<uint32_t>((esi + 0x30)) = eax;
    ecx = g_A58E74;
    At<uint32_t>((esi + 4)) = ecx;
    edx = g_A58E78;
    At<uint32_t>((esi + 8)) = edx;
    At<uint32_t>((esi + 0x24)) = eax;
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    audio_registry_insert_008ECD90(2);
    At<uint32_t>(g_EAFAB0) = esi;
    eax = (eax ^ eax);
    esi = Pop32();
    eax = eax;
    ecx = ecx;
    edx = edx;
    esi = esi;
    return eax;
    return eax;
    return eax;
}
// @lift 008EDCA0 branches=0 indirect=1 residual=0
uint32_t nus3_resolve_named_bus_008EDCA0()
{
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(edx, ecx, 0x14, 0x8edcfa, esi, 0x8edcf4, 0, 0x8edce4, 0x8edcd5, 0x8edcb5, 0x90, edi, esi, StackFrameBase(), ebx);
    return {};
}
// @lift 008EEF10 branches=0 indirect=1 residual=0
uint32_t nus3_sound_engine_init_008EEF10()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;
    uint32_t edi;

    VCall(esi, ecx, g_A58EE8, g_EAFABC, 0x8ef168, g_A58F24, 0x8ef159, g_EAFAB4, 0x8ef14a, 0x8ef145, g_A58E50, 0x8ef0ba, edi, edx, 0x8ef099, 0x8ef08d, 0x30, 0x8ef074, 0x8ef068, 0x30, 0x8ef05b, 0x8ef046, 0x2b4, 0x8ef03c, 0x8ef034, 0x8ef01f, 0x8ef00a, 0x110, 0x8eeff7, 0x8eefdd, 0x20020, 0x8eef85, ecx, 0x8eef62, edx, edx, edx, 0x8eef4e, ecx, ecx, ecx, 0x8eef3a, eax, eax, eax, edi, esi, ebx);
    return eax;
}
// @lift 008EF360 branches=0 indirect=0 residual=0
uint32_t msg_null_008EF360()
{
    uint32_t eax;
    uint32_t ecx;

    ecx = (ecx ^ ecx);
    At<uint32_t>(eax) = g_A14CF0;
    At<uint32_t>((eax + 4)) = g_948D50;
    At<uint32_t>((eax + 8)) = 0xffffffff;
    At<uint32_t>((eax + 0xc)) = ecx;
    At<uint32_t>((eax + 0x10)) = ecx;
    At<uint32_t>((eax + 0x14)) = ecx;
    At<uint32_t>((eax + 0x18)) = ecx;
    At<uint32_t>((eax + 0x20)) = ecx;
    At<uint32_t>((eax + 0x1c)) = ecx;
    At<uint32_t>((eax + 0x28)) = ecx;
    At<uint32_t>((eax + 0x24)) = ecx;
    At<uint8_t>((eax + 0x2c)) = (ecx & 0xFFu);
    ecx = ecx;
    return eax;
    return eax;
    return eax;
}
// @lift 008EFE60 branches=0 indirect=1 residual=0
uint32_t nus3_nsdi_init_008EFE60()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
    uint32_t esi;

    VCall(eax, ecx, eax, ecx, StackFrameBase(), edx, 0, edx, edx, edx, edx, edx, edx, edx, 0x8efe7c, esi, 0, eax, StackFrameBase(), ebx);
    return eax;
}
// @lift 008F0B00 branches=0 indirect=1 residual=0
uint32_t nus3_request_validate_008F0B00()
{
    uint32_t eax;

    VCall(eax, 0);
    return eax;
}
// @lift 008F0E60 branches=0 indirect=1 residual=0
uint32_t nus3_sound_command_send_b()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edi;

    VCall(eax, ecx, 0x14, edi, 0x8f0e96);
    return eax;
}
// @lift 008F1230 branches=0 indirect=1 residual=0
uint32_t nus3_sound_command_cncl_008F1230()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edi;

    VCall(eax, ecx, 0x10, edi, 0x8f1266);
    return eax;
}
// @lift 008F12A0 branches=0 indirect=1 residual=0
uint32_t nus3_sound_command_aprv_008F12A0()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edi;

    VCall(eax, ecx, 0x10, edi, 0x8f12d6);
    return eax;
}
// @lift 008F1310 branches=0 indirect=1 residual=0
uint32_t nus3_sound_command_kyof_008F1310()
{
    uint32_t eax;
    uint32_t ecx;
    uint32_t edi;

    VCall(eax, ecx, 0x14, edi, 0x8f1346);
    return eax;
}
// @lift 008F1390 branches=0 indirect=1 residual=0
uint32_t nus3_sound_command_aply_008F1390()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x8f144a, 0x18, 0x8f141c, ecx, ecx, 0x8f13f0, 0xe, 0x8f13d2, edi, esi, StackFrameBase(), ebx);
    return eax;
}
// @lift 008F1470 branches=0 indirect=1 residual=0
uint32_t nus3_sound_command_aply_008F1470()
{
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t esi;
    uint32_t edi;

    VCall(eax, ecx, 0x8f152a, 0x18, 0x8f14fc, ecx, ecx, 0x8f14d0, 0xe, 0x8f14b2, edi, esi, StackFrameBase(), ebx);
    return eax;
}
}
