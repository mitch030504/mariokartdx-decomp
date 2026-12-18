// ---------------------------------------------------------------------------
// clTankLocalStep.cpp - reconstructed glue sources, group "clTankLocalStep" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clTankLocalStep.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x006384A0 - clTankLocalStep__vtable_init_006384A0
// symbol-map: class clTankLocalStep, confirmed, cdecl
// installs the clTankLocalStep vtable 0x9bdbb4 (constructor/destructor)
// @lift 006384A0
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_006384A0(uint32_t self)
{
    gmem<uint32_t>(self) = 0x9BDBB4;
    return guest_undefined();
}
// 0x006384B0 - clTankLocalStep__vtable_init_006384B0
// symbol-map: class clTankLocalStep, confirmed, thiscall, 4 args
// installs the clTankLocalStep vtable 0x9bdbb4 (constructor/destructor)
// @lift 006384B0
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_006384B0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0x9BDBB4;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0063B1A0 - clTankLocalStep__helper_0063B1A0
// symbol-map: likely
// Tank-step helper over fields +0x74/+0x110.
// @lift 0063B1A0
// @this ecx
// @branches 0
// @indirect 2
uint32_t sub_0063B1A0(uint32_t self, uint32_t in_esi, uint32_t a3, uint32_t a0)
{
    double _fp0;
    uint32_t esp_after_call3 = guest_undefined();
    uint32_t t5 = guest_undefined();
    uint32_t r4;
    (void)in_esi;
    r4 = invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 0x74), a3);
    _fp0 = g_00991618;
    gmem<uint32_t>(esp_after_call3 + -4) = f2u(_fp0);
    return invoke(t5, a0, ((uint8_t)r4 != 0 & 0xFF) + ((uint8_t)r4 != 0 & 0xFF) * 1 + 1, ((uint8_t)r4 != 0 & 0xFF) + ((uint8_t)r4 != 0 & 0xFF) * 1 + 1);
}
    }
}
