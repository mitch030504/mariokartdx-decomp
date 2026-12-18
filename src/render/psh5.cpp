// ---------------------------------------------------------------------------
// psh5.cpp - psh group (continuation pass cont-backend5-res): 0x005EE6A0.
// ---------------------------------------------------------------------------
#include "mkdx/render/psh5.h"
namespace psh {
// ---------------------------------------------------------------------------
// 0x005EE6A0 - project one quad
// ---------------------------------------------------------------------------
// 0x005EE6A0 - a 19-instruction x87 chain over the four source floats
// (EAX), the factor ([esp+0xC]) and the EDX source. The only memory writes
// are:
//   +0x1E0..+0x1EC = the four dwords of the EDX source (exact copies);
//   +0x1F0 = the chain value v;  +0x1F4 = v * -1.0 (0xA17868);
//   +0x1F8 = 0.0;  +0x1FC = 0.0.
// Original ABI: source in EAX, destination in ECX, factor at [esp+0xC]
// (ret 8).
// Note: the x87 register permutations (fsubrp/fsubp/fdivp, st(i) indices)
// are not established: the lift's own stack model references registers that
// the logical stack no longer holds, so the exact expression for v is not
// recovered here. The sequence, in instruction order, is:
//   w = [eax+0xC] - [eax+0x8]; h = [eax+0x4] - [eax+0x0];
//   1 - factor; (1 - factor) * 1; w * (1 - factor);
//   w + [eax+0xC]; [eax+0x4] - w * (1 - factor); (1 - factor) * [eax+0x4];
//   (w + [eax+0xC]) - [eax+0x4]; + [eax+0x4] - w * (1 - factor);
//   + w; (1 - factor) * [eax+0x4]; ... (the remaining permutations mix the
//   two partial sums with the factor).
// @lift 005EE6A0
// @this eax the source quad (QuadSource)
// @class QuadSource
// @extra 0x0   (offset 0 has no displacement in the lift)
// @branches 0
// @indirect 0
void ProjectQuad(QuadSource *source, QuadDestination *dest, u32 quadWord0,
                 u32 quadWord1, u32 quadWord2, u32 quadWord3, f32 factor)
{
    // [esp+0x8] is reused as the f32 scratch after the destination pointer
    // was read from it.
    f32 w = source->field0C - source->field08;    // +0x0C, +0x08
    f32 h = source->field04 - source->field00;    // +0x04, +0x00
    (void)h;

    // The x87 chain leaves one value v on the stack; the operand order of the
    // fsubrp/fsubp/fdivp steps is not established (see the note above).
    f32 v = w * (1.0f - factor);                  // LIKELY: first partial product
    v = (source->field04 - w * (1.0f - factor)) + w; // LIKELY: second partial sum

    dest->field1E0 = quadWord0;                   // +0x1E0
    dest->field1E4 = quadWord1;                   // +0x1E4
    dest->field1E8 = quadWord2;                   // +0x1E8
    dest->field1EC = quadWord3;                   // +0x1EC
    dest->field1F0 = v;                          // +0x1F0
    dest->field1F4 = v * static_cast<f32>(g_doubleNegOne); // +0x1F4
    dest->field1F8 = 0.0f;                        // +0x1F8
    dest->field1FC = 0.0f;                        // +0x1FC
}
}
