// ---------------------------------------------------------------------------
// SerialDevice.cpp - reconstructed glue sources, group "SerialDevice" (2 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/SerialDevice.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00853790 - SerialDevice__vtable_init_00853790
// symbol-map: class SerialDevice, confirmed, cdecl
// installs the SerialDevice vtable 0xa11730 (constructor/destructor)
// @lift 00853790
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_00853790(uint32_t self)
{
    gmem<uint32_t>(self) = 0xA11730;
    return guest_undefined();
}
// 0x008537A0 - SerialDevice__dtor_00A11730
// symbol-map: class SerialDevice, confirmed, thiscall, 4 args
// vtable slot 0 of SerialDevice (RTTI vftable 0xa11730)
// @lift 008537A0
// @this ecx
// @branches 1
// @indirect 1
uint32_t SerialDevice__dtor_00A11730(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA11730;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
