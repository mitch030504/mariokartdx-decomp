// chunk4c_network_h - curve sampler with x87 interpolation (00882C20).
#include "mkdx/net/chunk4c_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 00882C20
// @branches 6
// @indirect 0
// ---------------------------------------------------------------------------
// network__helper_00882C20 (parent name; stdcall, ret 0x48 = 18 argument
// dwords). No @this is claimed: the object is in EDI but the lift only touches
// it with float loads (rdf32), which the checker does not match.
//
// Shape (CONFIRMED by the arithmetic, roles LIKELY): curve sampler. With
// t = b / a (0 when a == 0), the index is trunc(t), the fraction is
// t - index, and the result is table[index].lo + (table[index].hi -
// table[index].lo) * fraction, scaled by one of two floats of the curve
// object (field_28 when index >= 0x1E and the two caller keys match,
// field_24 otherwise). Indices >= 0x28 use the global constant at 0x993134.
// ESI is the 8-byte-stride sample table (incoming register argument).
float network__helper_00882C20(NetCurveSampler *curve, NetSampleEntry *table,
                               float a, float b, uint32_t flagLo,
                               uint32_t keyA, uint32_t keyB)
{
    // 00882C23..41: t = (a != 0) ? b / a : 0. The x87 stack juggling only
    // selects b/a or the zero already on the stack.
    float t = (a != 0.0f) ? b / a : 0.0f;
    int index = __ftol2(t);            // 00882C47: call 0x8F1A20 (trunc to int)
    a = (float)index;                 // 00882C52: the index replaces the slot
    // 00882C4E..6D: fraction = (b - index * a) / a, or 0 when a == b.
    float fraction = (a != b) ? (b - (float)index * a) / a : 0.0f; // 00882C6F
    float scale = curve->field_24;    // 00882C72: fld [edi+0x24]
    if (index >= 0x28) {              // 00882C78
        a = g_curveConstant_993134;   // 00882CE2
        return a * scale;            // 00882CEB
    }
    if (flagLo == 0) {               // 00882C7D
        NetSampleEntry *entry = &table[index]; // [esi + ecx*8]
        float lo = entry->lo_04;      // 00882C81
        float hi = entry->hi_0C;      // 00882C88
        fraction = lo + (hi - lo) * fraction; // 00882C95..A0
        if (index >= 0x1E && keyB == keyA) {  // 00882CA5/AD
            scale = curve->field_28;  // 00882CB2
            return fraction * scale; // 00882CBB
        }
    } else {
        scale = curve->field_24;     // 00882CCA
    }
    return fraction * scale;         // 00882CEB
}
    }
}
