// ---------------------------------------------------------------------------
// Stripe.cpp - reconstructed runtime sources, group "Stripe" (6 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/runtime/Stripe.h"
#include "mkdx/runtime/StripeElement.h"
namespace mkdx {
    namespace runtime {
// 0x0089DC30 - Stripe__vslot7_00A16804
// @lift 0089DC30
// @branches 3
// @indirect 0
uint32_t Stripe__vslot7_00A16804(uint32_t a0)
{
    if (field<uint32_t>(a0, 0x5c) == 0) {
        if (field<uint32_t>(a0, 0x60) != 1) goto L_0089DC51;
        if (field<uint32_t>(a0, 0x64) != 1) goto L_0089DC51;
        return a0 & 0xFFFFFF00 | 1;
    }
    return a0 & 0xFFFFFF00;
    L_0089DC51:;
}
// 0x0089DC60 - Stripe__vslot8_00A16804
// @lift 0089DC60
// @branches 3
// @indirect 0
uint32_t Stripe__vslot8_00A16804(uint32_t a0)
{
    if (field<uint32_t>(a0, 0x5c) == 1) {
        if (field<uint32_t>(a0, 0x60) != 2) goto L_0089DC81;
        if (field<uint32_t>(a0, 0x64) != 2) goto L_0089DC81;
        return a0 & 0xFFFFFF00 | 1;
    }
    return a0 & 0xFFFFFF00;
    L_0089DC81:;
}
// 0x0089DC90 - Stripe__vslot9_00A16804
// @lift 0089DC90
// @branches 0
// @indirect 0
// @calls 0089A410
uint32_t Stripe__vslot9_00A16804(uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1)
{
    uint32_t r2 = guest_undefined();
    (void)a0;
    return sub_0089A410(field<uint32_t>(a1, 0x64), field<uint32_t>(a1, 0x60), in_edi, a2);
}
// 0x0089DCC0 - Stripe__vslot6_00A16804
// @lift 0089DCC0
// @this ecx
// @branches 0
// @indirect 0
// @calls 0089F2D0
uint32_t Stripe__vslot6_00A16804(uint32_t self, uint32_t in_edi)
{
    uint32_t r2 = guest_undefined();
    return sub_0089F2D0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), in_edi);
}
// 0x0089DCD0 - get_field_0089DCD0
// @lift 0089DCD0
// @this ecx
// @branches 0
// @indirect 0
uint32_t get_field_0089DCD0(uint32_t self)
{
    return field<uint32_t>(self, 0x44);
}
// 0x0089DCE0 - table_dispatch_0089DCE0
// @lift 0089DCE0
// @branches 2
// @indirect 0
uint32_t table_dispatch_0089DCE0(uint32_t a0, uint32_t a1, uint32_t a2)
{
    uint32_t edx_unk = guest_undefined();
    uint32_t _p;
    if (a2 < 3) goto L_0089DCF6;
    L_0089DCF6:;
    _p = field<uint32_t>(a1, 0xc) * edx_unk;
    if ((int32_t)(_p + field<uint32_t>(a0, 0x114)) <= (int32_t)field<uint32_t>(a0, 0x110)) {
        return field<uint32_t>(a0, 0x10c) + field<uint32_t>(a0, 0x114);
    }
    return 0;
}
    }
}
