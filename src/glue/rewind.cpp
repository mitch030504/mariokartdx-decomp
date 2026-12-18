// ---------------------------------------------------------------------------
// rewind.cpp - reconstructed glue sources, group "rewind" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/rewind.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0079A310 - rewind_layer_debug_0079A310
// symbol-map: likely
// Rewind-layer debug/timing helper that logs the layer index.
// @lift 0079A310
// @branches 4
// @indirect 3
// @calls 00798B50, 00830E90
uint32_t rewind_layer_debug_0079A310(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t esp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call18 = guest_undefined();
    uint32_t esp_after_call19 = guest_undefined();
    uint32_t fpu_top = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t t24;
    double _fp1;
    double _fp0;
    double _fp2;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if ((int32_t)field<uint32_t>(a0, 0x304) > 0) {
        gmem<uint32_t>(esp_after_call0 + -4 + 0x3C) = 0;
        gmem<uint32_t>(esp_after_call0 + -4 + 0x40) = 0;
        QueryPerformanceCounter(esp_unk + 0x38);
        if ((int32_t)field<uint32_t>(a0, 0x304) > 0) {
            do {
                sub_00798B50();
            } while ((int32_t)(edi_unk - 1) > 0);
        }
        gmem<uint32_t>(esp_after_call0 + -4 + 0x34) = 0;
        gmem<uint32_t>(esp_after_call0 + -4 + 0x38) = 0;
        QueryPerformanceCounter(esp_unk + 0x30);
        gmem<uint32_t>(esp_after_call18 + -4 + 0x2C) = 0;
        gmem<uint32_t>(esp_after_call18 + -4 + 0x30) = 0;
        QueryPerformanceFrequency(esp_after_call18 + 0x28);
        if ((gmem<uint32_t>(esp_after_call19 + 0x28) | gmem<uint32_t>(esp_after_call19 + 0x2C)) != 0) {
            _ft0 = fpu_top;
            _fp0 = 0.0;
        } else {
            _ft0 = fpu_top;
            _fp0 = field<uint64_t>(esp_unk, 0x28);
            _fp1 = field<uint64_t>(esp_unk, 0x30);
            _fp1 = _fp1 / _fp0;
            _fp2 = field<uint64_t>(esp_unk, 0x38);
            _fp0 = _fp2 / _fp0;
            _fp0 = _fp1 - _fp0;
        }
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t24 = field<uint32_t>(a0, 0x304);
        gmem<uint64_t>(esp_unk - 8) = _fp0;
        sub_00830E90(0x9FA4D4, t24, 0);
        field<uint32_t>(a0, 0x304) = 0;
    }
    return guest_undefined();
}
    }
}
