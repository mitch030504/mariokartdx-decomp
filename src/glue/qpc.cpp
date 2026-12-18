// ---------------------------------------------------------------------------
// qpc.cpp - reconstructed glue sources, group "qpc" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/qpc.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00658DE0 - qpc_elapsed_seconds_00658DE0
// symbol-map: likely
// Returns the seconds elapsed on a QPC timeline, using a start stamp stored in the owner.
// @lift 00658DE0
// @branches 2
// @indirect 5
uint32_t qpc_elapsed_seconds_00658DE0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t esp_after_call15 = guest_undefined();
    uint32_t esp_after_call16 = guest_undefined();
    uint32_t esp_after_call17 = guest_undefined();
    uint32_t esp_after_call18 = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t esp_after_call19 = guest_undefined();
    uint32_t esp_after_call20 = guest_undefined();
    double _fp1;
    double _fp0;
    double _fp2;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x34) = 0;
    gmem<uint32_t>(esp_after_call15 + -16 + 0x38) = 0;
    QueryPerformanceCounter(esp_after_call15 + -12 + 0x30, in_edi, in_esi, in_ebx, a2);
    gmem<uint32_t>(esp_after_call16 + -4 + 0x24) = 0;
    gmem<uint32_t>(esp_after_call16 + -4 + 0x28) = 0;
    QueryPerformanceCounter(esp_after_call16 + 0x20, esp_after_call16 + 0x20);
    gmem<uint32_t>(esp_after_call17 + -4 + 0x14) = 0;
    gmem<uint32_t>(esp_after_call17 + -4 + 0x18) = 0;
    QueryPerformanceFrequency(esp_after_call17 + 0x10);
    if ((gmem<uint32_t>(esp_after_call18 + 0x10) | gmem<uint32_t>(esp_after_call18 + 0x14)) != 0) {
        _ft0 = fpu_top;
        _fp0 = 0.0;
    } else {
        _ft0 = fpu_top;
        _fp0 = field<uint64_t>(esp_unk, 0x10);
        _fp1 = field<uint64_t>(esp_unk, 0x20);
        _fp1 = _fp1 / _fp0;
        _fp2 = field<uint64_t>(a0, 0x3e8);
        _fp0 = _fp2 / _fp0;
        _fp0 = _fp1 - _fp0;
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    field<uint64_t>(esp_unk, 0x38) = _fp0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x2C) = 0;
    gmem<uint32_t>(esp_after_call0 + -4 + 0x30) = 0;
    QueryPerformanceCounter(esp_unk + 0x28);
    gmem<uint32_t>(esp_after_call19 + -4 + 0x1C) = 0;
    gmem<uint32_t>(esp_after_call19 + -4 + 0x20) = 0;
    QueryPerformanceFrequency(esp_after_call19 + 0x18);
    if ((gmem<uint32_t>(esp_after_call20 + 0x18) | gmem<uint32_t>(esp_after_call20 + 0x1C)) == 0) {
        _ft0 = _ft0 + 1 & 7;
        _fp0 = 0.0;
        _fp0 = field<uint64_t>(esp_unk, 0x38) - _fp0;
    return guest_undefined();
    }
    _ft0 = _ft0 + 1 & 7;
    _fp0 = field<uint64_t>(esp_unk, 0x18);
    _fp1 = gmem<uint64_t>(esp_after_call0 + 4 + 0x24);
    _fp1 = _fp1 / _fp0;
    _fp2 = gmem<uint64_t>(esp_after_call0 + 12 + 0x24);
    _fp0 = _fp2 / _fp0;
    _fp0 = _fp1 - _fp0;
    _fp0 = gmem<uint64_t>(esp_after_call0 + 12 + 0x2C) - _fp0;
    return guest_undefined();
}
// 0x0084BDF0 - qpc_elapsed_0084BDF0
// symbol-map: likely
// Performance-counter helper: reads QueryPerformanceCounter and QueryPerformanceFrequency into
//   the +0x8..+0x18 record.
// @lift 0084BDF0
// @branches 1
// @indirect 2
uint32_t qpc_elapsed_0084BDF0(uint32_t in_esi, uint32_t a1, uint32_t a0)
{
    uint32_t esp_after_call6 = guest_undefined();
    uint32_t esp_after_call7 = guest_undefined();
    uint32_t esp_after_call8 = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t _ft0;
    double _fp1;
    double _fp0;
    double _fp2;
    gmem<uint32_t>(esp_after_call6 + -8 + 0x14) = 0;
    gmem<uint32_t>(esp_after_call6 + -8 + 0x18) = 0;
    QueryPerformanceCounter(esp_after_call6 + -4 + 0x10, in_esi, a1);
    gmem<uint32_t>(esp_after_call7 + -4 + 12) = 0;
    gmem<uint32_t>(esp_after_call7 + -4 + 0x10) = 0;
    QueryPerformanceFrequency(esp_after_call7 + 8, esp_after_call7 + 8);
    if ((gmem<uint32_t>(esp_after_call8 + 8) | gmem<uint32_t>(esp_after_call8 + 12)) == 0) {
        _ft0 = fpu_top;
        _fp0 = 0.0;
    return guest_undefined();
    }
    _ft0 = fpu_top;
    _fp0 = field<uint64_t>(esp_unk, 0x8);
    _fp1 = field<uint64_t>(esp_unk, 0x10);
    _fp1 = _fp1 / _fp0;
    _fp2 = gmem<uint64_t>(a0);
    _fp0 = _fp2 / _fp0;
    _fp0 = _fp1 - _fp0;
    return a0;
}
// 0x0086FAE0 - qpc_frequency_0086FAE0
// symbol-map: confirmed
// Queries and caches the QueryPerformanceFrequency value.
// @lift 0086FAE0
// @branches 0
// @indirect 1
uint32_t qpc_frequency_0086FAE0(uint32_t a0)
{
    uint32_t arg0 = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m8;
    (void)a0;
    g_00EC50D8 = 0;
    g_00EC50DC = 0;
    g_00EC50E0 = 0;
    g_00EC50E4 = 0;
    g_00EC50E8 = 0;
    g_00EC50EC = 0;
    g_00EC50F0 = 0;
    g_00EC50F4 = 0;
    v_mC = 0;
    v_m8 = 0;
    g_00EC50D1 = 1;
    QueryPerformanceFrequency(arg0);
    g_00EC50D8 = 0;
    g_00EC50DC = 0;
    return 0xEC50D0;
}
// 0x0086FB50 - qpc_timestamp_0086FB50
// symbol-map: confirmed
// Reads QueryPerformanceCounter into a 64-bit timestamp.
// @lift 0086FB50
// @branches 1
// @indirect 1
uint32_t qpc_timestamp_0086FB50(uint32_t in_esi, uint32_t a1)
{
    uint32_t arg0 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    (void)a1;
    if ((field<uint32_t>(in_esi, 0x10) | field<uint32_t>(in_esi, 0x14)) == 0) {
        QueryPerformanceCounter(field<uint32_t>(in_esi, 0x10), arg0);
    }
    field<uint32_t>(in_esi, 0x24) = eax_unk;
    field<uint32_t>(in_esi, 0x1c) = eax_unk;
    field<uint32_t>(in_esi, 0x20) = ecx_unk;
    field<uint32_t>(in_esi, 0x18) = ecx_unk;
    field<uint32_t>(in_esi, 0x10) = 0;
    field<uint32_t>(in_esi, 0x14) = 0;
    field<uint8_t>(in_esi, 0x1) = 0;
    return 0;
}
// 0x0086FB90 - qpc_elapsed_seconds_0086FB90
// symbol-map: likely
// Converts a QueryPerformanceCounter delta into float and double seconds.
// @lift 0086FB90
// @branches 2
// @indirect 1
uint32_t qpc_elapsed_seconds_0086FB90(uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t t26;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t arg0 = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t30;
    uint32_t t29;
    uint32_t fpu_sw;
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t v_m18_unk = guest_undefined();
    uint32_t t31;
    uint32_t v_mC_unk = guest_undefined();
    uint32_t v_m18;
    uint32_t v_m14;
    uint32_t v_m10;
    uint32_t v_mC;
    double _fp1;
    double _fp0;
    double _fp2;
    double _fp3;
    (void)in_edi;
    (void)a5;
    if ((field<uint32_t>(in_esi, 0x10) | field<uint32_t>(in_esi, 0x14)) == 0) {
        t26 = field<uint32_t>(in_esi, 0x14);
        v_m18 = field<uint32_t>(in_esi, 0x10);
        v_m14 = t26;
    } else {
        QueryPerformanceCounter(frame - 0x14, arg0);
    }
    _ft0 = fpu_top;
    _fp0 = field<uint64_t>(in_esi, 0x8);
    t29 = edx_unk - field<uint32_t>(in_esi, 0x18);
    t30 = ecx_unk - field<uint32_t>(in_esi, 0x1c);
    v_m10 = edx_unk - field<uint32_t>(in_esi, 0x18);
    v_mC = t30;
    _fp1 = edx_unk - field<uint32_t>(in_esi, 0x18);
    field<uint32_t>(in_esi, 0x18) = edx_unk;
    field<uint32_t>(in_esi, 0x1c) = ecx_unk;
    _fp1 = _fp1 / _fp0;
    v_mC = _fp1;
    _fp2 = 0.0;
    fpu_sw = fcompare(_fp2, _fp1);
    if (((uint8_t)((t29 & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) {
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        v_mC = _fp0;
    } else {
        _ft0 = _ft0 + 6 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    }
    _ft0 = _ft0 + 1 & 7;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = v_m18_unk;
    _fp0 = _fp0 / _fp1;
    t31 = ecx_unk - field<uint32_t>(in_esi, 0x24);
    v_m18 = edx_unk - field<uint32_t>(in_esi, 0x20);
    v_m14 = t31;
    gmem<uint64_t>(a1) = _fp0;
    _fp2 = edx_unk - field<uint32_t>(in_esi, 0x20);
    _fp1 = _fp2 / _fp1;
    gmem<uint64_t>(a0) = _fp1;
    _fp3 = v_mC_unk;
    gmem<uint32_t>(a2) = f2u(_fp3);
    return a1;
}
    }
}
