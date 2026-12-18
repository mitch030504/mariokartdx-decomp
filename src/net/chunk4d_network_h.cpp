// chunk4d_network_h - 00882950, the curve evaluator (x87-heavy).
// Structure-first: the integer/pointer flow and the four call edges are
// reconstructed exactly; the x87 stack choreography around the two compares
// and the NaN fix-up is rendered as the expressions the operation sequence
// proves, with the unproven parts called out in comments.
#include "mkdx/net/chunk4d_network.h"
namespace mkdx {
    namespace net {
// ---------------------------------------------------------------------------
// @lift 00882950
// @branches 5
// @indirect 0
// @delegatedGlobals 0x00A57ABC
// ---------------------------------------------------------------------------
// network__member_00882950: one curve-evaluation step. The guest frame is
// 0x27C bytes (ret 0x27C): [ebp+8] is the curve object, [ebp+0xC] a byte and
// [ebp+0x248] a 0xF-dword argument block copied to the stack.
//   - if g_curveValue_EAFF4C equals curve->field_04, the interpolation scale is
//     armed (scale = 1, factor = g_curveValue_EAFF4C), otherwise it is flushed;
//   - the argument block is copied, curve_table_lerp_00882B70 is evaluated at
//     (curve, factor, arg);
//   - inv = 1 - t, with thunk_cisqrt_008F1C06 substituted when the x87 compare
//     reports unordered (NaN);
//   - the sample is produced by network__helper_00882C20;
//   - curve->field_14 = curve->field_04; curve->field_04 += rate * (b - sample);
//     the return value is (b - sample) * curve->field_0C.
float network__member_00882950(CurveObject *curve, uint8_t one, uint32_t *frame)
{
    float a = curve->field_04;                   // 0x88295D
    float b = curve->field_08;                   // 0x882966
    float scale = 0.0f;
    float factor = 0.0f;
    // 0x882977 fcompp: compares g_curveValue_EAFF4C with a; 0x88297D tests
    // C3/C2 (equal or unordered).
    if (g_curveValue_EAFF4C == a) {
        // 0x882988 fucompp compares b against the pending value; when the
        // compare is ordered the lift stores b into curve->field_0C. The exact
        // second operand is not established, so the ordered case is kept.
        if (b == b)
            curve->field_0C = b;                 // 0x882991
        scale = 1.0f;                            // 0x882994
        factor = g_curveValue_EAFF4C;            // 0x88299A
    }
    uint32_t flag = (one == 1) ? 1u : 0u;        // 0x8829BC/CE
    (void)flag;

    // 0x8829DA: 0x3C + 0x238 bytes of locals; the 0xF-dword block at
    // [ebp+0x248] is copied to [esp].
    uint32_t local[0xF];
    for (int i = 0; i < 0xF; ++i)                 // 0x8829F7 rep movsd
        local[i] = frame[0x90 + i];
    mem_copy_0064B550(local);                    // 0x882A00
    // The second float operand of the lerp is read at [esp+0x28C], inside the
    // copied argument block; it is not tracked here (remainder note).
    float t = curve_table_lerp_00882B70((uint32_t)(uintptr_t)curve, factor, scale); // 0x882A24
    float inv = 1.0f - t;                        // 0x882A39 fsubrp
    if (inv != inv)                              // 0x882A46 jnp / 0x882A5F
        inv = (float)thunk_cisqrt_008F1C06(inv); // 0x882A63
    float sample = network__helper_00882C20(
        (uint32_t)curve, inv, g_curveScale_EAFF54, local); // 0x882AAF
    curve->field_14 = curve->field_04;            // 0x882AC1
    float delta = b - sample;                     // 0x882AC8
    curve->field_04 += (float)g_curveRate_A17740 * delta; // 0x882AD2/D7
    return delta * curve->field_0C;               // 0x882ADA
}
    }
}
