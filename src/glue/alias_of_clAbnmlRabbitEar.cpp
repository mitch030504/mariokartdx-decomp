// ---------------------------------------------------------------------------
// alias_of_clAbnmlRabbitEar.cpp - reconstructed glue sources, group "alias_of_clAbnmlRabbitEar" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/alias_of_clAbnmlRabbitEar.h"
#include "mkdx/glue/clAbnmlRabbitEar.h"
namespace mkdx {
    namespace glue {
// 0x008330B0 - alias_of_clAbnmlRabbitEar__update_008330B0
// symbol-map: confirmed, cdecl
// single-call wrapper around clAbnmlRabbitEar__update
// @lift 008330B0
// @this ecx
// @branches 0
// @indirect 0
// @calls 00833030
uint32_t alias_of_clAbnmlRabbitEar__update_008330B0(uint32_t self, uint32_t a3, uint32_t a0, uint32_t a1)
{
    double _fp0;
    double _fp1;
    uint32_t fpu_top = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0;
    uint32_t r2;
    uint32_t v_m8;
    _fp0 = a1;
    _fp0 = _fp0 - a0;
    a1 = _fp0;
    _fp1 = _fp0;
    v_m8 = _fp1;
    r2 = sub_00833030(self, self, a3);
    _ft0 = fpu_top;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = _fp0 + a0;
    a0 = _fp0;
    _fp1 = _fp0;
    return r2;
}
    }
}
