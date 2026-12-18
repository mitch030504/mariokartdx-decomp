// ---------------------------------------------------------------------------
// clGameDemoTask_C19.cpp - from the lift.
// ---------------------------------------------------------------------------
#include "mkdx/ui/clGameDemoTask_C19.h"
namespace mkdx {
// 0x004BE0A0 - member initialiser: zeroes the float block +0x0C..+0x44 and
// +0x5C..+0x64, sets the companion floats at +0x0C/+0x20/+0x34/+0x48/+0x4C..
// +0x58 to 1.0, clears the int/byte fields, then runs the +0x74 sub-object's
// initialiser (0x00831650) and clears the +0x21C..+0x23C block.
// @lift 004BE0A0
// @this esi
// @class clGameDemoTask_C19
// @branches 0
// @indirect 0
// @extra 0x74
void clGameDemoTask_C19::InitMembers()
{
    float one = 1.0f;                 // fld1
    float zero = 0.0f;                // fldz

    i04 = 0;                          // +0x04
    i08 = 0;                          // +0x08
    f0C = one;                        // +0x0C
    f10 = zero;                       // +0x10
    f14 = zero;                       // +0x14
    f18 = zero;                       // +0x18
    f1C = zero;                       // +0x1C
    f20 = one;                        // +0x20
    f24 = zero;                       // +0x24
    f28 = zero;                       // +0x28
    f2C = zero;                       // +0x2C
    f30 = zero;                       // +0x30
    f34 = one;                        // +0x34
    f38 = zero;                       // +0x38
    f3C = zero;                       // +0x3C
    f40 = zero;                       // +0x40
    f44 = zero;                       // +0x44
    f48 = one;                        // +0x48
    f4C = one;                        // +0x4C
    f50 = one;                        // +0x50
    f54 = one;                        // +0x54
    f58 = one;                        // +0x58
    f5C = zero;                       // +0x5C
    f60 = zero;                       // +0x60
    f64 = zero;                       // +0x64
    i68 = 0;                          // +0x68
    i6C = 0;                          // +0x6C
    b70 = 0;                          // +0x70

    sub74.InitDefaults();             // 0x00831650, this = &sub74 (EAX)

    b21C = 0;                         // +0x21C
    i220 = 0;                         // +0x220
    i224 = 0;                         // +0x224
    i228 = 0;                         // +0x228
    i22C = 0;                         // +0x22C
    i238 = 0;                         // +0x238
    b23C = 0;                         // +0x23C
}
// 0x00831650 - default initialiser for the 0x1A8-byte sub-object at +0x74:
// copies three constants, sets four 5-float rows to identity-ish defaults,
// computes one ratio from [0x00EC29C0] and clears the remaining float blocks.
// The stores use x87 fst (no pop), so the same value lands in several fields;
// the assignment order below is the lift's store order.
// @lift 00831650
// @this eax
// @class C19Sub74
// @branches 0
// @indirect 0
void C19Sub74::InitDefaults()
{
    float zero = 0.0f;                // fldz
    float one = 1.0f;                 // fld1

    f00 = g_a8cfe4;                   // +0x0
    f04 = g_a8cfe4;                   // +0x4
    f08 = g_a8cfe4;                   // +0x8
    f0C = zero;                       // +0xC
    f10 = zero;                       // +0x10
    f14 = zero;                       // +0x14
    f18 = zero;                       // +0x18
    f1C = zero;                       // +0x1C
    f20 = zero;                       // +0x20
    f24 = g_a17b3c;                   // +0x24

    b194 = 0;                         // +0x194
    // fild [ecx+4] / fidiv [ecx+8], ecx = [0x00EC29C0] (x87 extended precision)
    f28 = (float)((double)g_ec29c0->num / (double)g_ec29c0->den);  // +0x28
    f2C = g_98be38;                   // +0x2C
    f30 = g_a17b38;                   // +0x30

    f198 = zero;                      // +0x198
    f19C = zero;                      // +0x19C
    f1A0 = zero;                      // +0x1A0
    f1A4 = zero;                      // +0x1A4

    f6C = zero;                       // +0x6C
    f68 = zero;                       // +0x68
    f64 = zero;                       // +0x64
    f60 = zero;                       // +0x60
    f58 = zero;                       // +0x58
    f54 = zero;                       // +0x54
    f50 = zero;                       // +0x50
    f4C = zero;                       // +0x4C
    f44 = zero;                       // +0x44
    f40 = zero;                       // +0x40
    f3C = zero;                       // +0x3C
    f38 = zero;                       // +0x38
    f70 = one;                        // +0x70
    f5C = one;                        // +0x5C
    f48 = one;                        // +0x48
    f34 = one;                        // +0x34

    fAC = zero;                       // +0xAC
    fA8 = zero;                       // +0xA8
    fA4 = zero;                       // +0xA4
    fA0 = zero;                       // +0xA0
    f98 = zero;                       // +0x98
    f94 = zero;                       // +0x94
    f90 = zero;                       // +0x90
    f8C = zero;                       // +0x8C
    f84 = zero;                       // +0x84
    f80 = zero;                       // +0x80
    f7C = zero;                       // +0x7C
    f78 = zero;                       // +0x78
    fB0 = one;                        // +0xB0
    f9C = one;                        // +0x9C
    f88 = one;                        // +0x88
    f74 = one;                        // +0x74

    fEC = zero;                       // +0xEC
    fE8 = zero;                       // +0xE8
    fE4 = zero;                       // +0xE4
    fE0 = zero;                       // +0xE0
    fD8 = zero;                       // +0xD8
    fD4 = zero;                       // +0xD4
    fD0 = zero;                       // +0xD0
    fCC = zero;                       // +0xCC
    fC4 = zero;                       // +0xC4
    fC0 = zero;                       // +0xC0
    fBC = zero;                       // +0xBC
    fB8 = zero;                       // +0xB8
    fF0 = one;                        // +0xF0
    fDC = one;                        // +0xDC
    fC8 = one;                        // +0xC8
    fB4 = one;                        // +0xB4

    f12C = zero;                      // +0x12C
    f128 = zero;                      // +0x128
    f124 = zero;                      // +0x124
    f120 = zero;                      // +0x120
    f118 = zero;                      // +0x118
    f114 = zero;                      // +0x114
    f110 = zero;                      // +0x110
    f10C = zero;                      // +0x10C
    f104 = zero;                      // +0x104
    f100 = zero;                      // +0x100
    fFC = zero;                       // +0xFC
    fF8 = zero;                       // +0xF8
    f130 = one;                       // +0x130
    f11C = one;                       // +0x11C
    f108 = one;                       // +0x108
    fF4 = one;                        // +0xF4
}
}
