// ---------------------------------------------------------------------------
// PlaceHolder.cpp - reconstructed glue sources, group "PlaceHolder" (1 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/PlaceHolder.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x00853730 - PlaceHolder__vtable_init_00853730
// symbol-map: class PlaceHolder, confirmed, stdcall, 4 args
// installs the PlaceHolder vtable 0xa114b0 (constructor/destructor)
// @lift 00853730
// @branches 2
// @indirect 2
// @calls 008533E0
uint32_t sub_00853730(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    (void)in_esi;
    (void)a3;
    WaitForSingleObject(arg0, arg1);
    ReleaseMutex(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0x4), arg0);
    if ((uint8_t)(in_ebx & 0xFFFFFF00 | field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0x8) == 0 & 0xFF) == 0) {
        return eax_unk & 0xFFFFFF00;
    }
    if (in_edi + 12 != 0) {
        field<uint32_t>(in_edi, 0xc) = 0xA114B0;
        gmem<uint32_t>(in_edi + 12 + 4) = a0;
    }
    field<uint32_t>(in_edi, 0x8) = in_edi + 12;
    return sub_008533E0(in_edi);
}
    }
}
