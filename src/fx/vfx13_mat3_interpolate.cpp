// vfx13_mat3_interpolate.cpp - B14-fx continuation 13, group `vfx`.
// 004BFAF0 mat3_interpolate: an x87-heavy 3-vector leaf. The prologue, the
// vector difference/normalize/scale and the final commit are decoded; the
// three-iteration x87 loop is reproduced operation by operation with the
// lift's own flag tests because the stack merges are not decidable.
#include "mkdx/fx/vfx13.h"
#include "mkdx/fx/guest/vfx.h"
namespace mkdx::fx {
namespace {

// The x87 status byte AH after fnstsw: C0 (0x01) = less, C2 (0x04) =
// unordered, C3 (0x40) = equal. The lift branches test combinations of these
// bits directly; the reconstruction keeps the same tests.
struct X87Flags {
    uint8_t ah;
    bool less() const { return (ah & 0x01) != 0; }
    bool unordered() const { return (ah & 0x04) != 0; }
    bool equal() const { return (ah & 0x40) != 0; }
};

inline X87Flags x87_flags(float a, float b)
{
    uint8_t ah = 0;
    if (a < b)
        ah |= 0x01;
    if (a != a || b != b)
        ah |= 0x04;
    if (a == b)
        ah |= 0x40;
    return {ah};
}

// PF after `test ah, mask`: true when the result byte has even parity.
inline bool even_parity(uint8_t v)
{
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}

} // namespace
// ---------------------------------------------------------------------------
// 004BFAF0 mat3_interpolate_004BFAF0   [reconstructed]
// EDI = a (float *), ECX = b (float *), [ebp+8] = out (float *),
// [ebp+0xC] / [ebp+0x10] = two integer offsets, [ebp+0x14] = t. Returns the
// byte in AL; the caller cleans 0x10 bytes of arguments.
//
// 1. if every a[0..3] is "zero or unordered" return false;
// 2. d = b - a; vec3_normalize(&d) (004BE280, ESI = &d);
// 3. d += normalized * t, component-wise;
// 4. a three-iteration x87 loop over the d components: each iteration compares
//    |d[k]| (see below) with the constant at 0xA17E28 and either swaps two
//    stack slots against a[k]/b[k] (less-or-equal path) or re-checks them
//    (greater path, which can return false);
// 5. the surviving slots scale the normalized vector, and if the final
//    comparison is not "less" the out vector is written as a[i] + d[i] and
//    true is returned, else false.
// The exact geometric intent of the rotation in step 4 is not established.
// @lift 004BFAF0
// @branches 17
// @indirect 0
bool mat3_interpolate_004BFAF0(float *out, int32_t offsetC, int32_t offset10,
                               float t, const float *a, const float *b)
{
    // 004BFAF3..004BFB36: proceed when some a[i] is "different and ordered"
    // against 0; unordered (NaN) counts like zero.
    bool any = false;
    for (int i = 0; i < 4; ++i) {
        X87Flags f = x87_flags(0.0f, a[i]);
        if (!f.equal() && !f.unordered()) {
            any = true;
            break;
        }
    }
    if (!any)
        return false;

    // 004BFB44: the two scratch slots (later rotated in the loop).
    float scratch_8 = *reinterpret_cast<const float *>(&g_A179B8); // 0xA179B8
    float scratch_4 = *reinterpret_cast<const float *>(&g_A1794C); // 0xA1794C
    float stack_1C = 0.0f;    // 004BFB59: the remaining x87 value

    // 004BFB5C: d = b - a.
    float d[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}; // [ebp-0x28..-0x20]

    // 004BFB8D: vec3_normalize(&d), ESI = &d.
    guest::vec3_normalize(d);

    // 004BFBA3: d += d * t.
    float n0 = d[0] * t; // [ebp-0x38]
    float n1 = d[1] * t; // [ebp-0x34]
    float n2 = d[2] * t; // [ebp-0x30]
    d[0] = d[0] + n0;    // [ebp-0x28]
    d[1] = d[1] + n1;    // [ebp-0x24]
    d[2] = d[2] + n2;    // [ebp-0x20]

    // 004BFBE6..004BFBF0: the loop's four slots (top first) are
    // 0.0, scratch_4, scratch_8, 1.0; dl starts at 1.
    uint8_t dl = 1;
    for (int k = 0; k < 3; ++k) {
        float f = d[k];  // [ebp-8]
        // 004BFBFA fcom st(1); 004BFC01 jp.
        X87Flags c0 = x87_flags(f, 0.0f);
        if (!even_parity(c0.ah & 0x05))
            f = -f; // 004BFC03 fchs
        scratch_8 = f; // 004BFC05 fstp [ebp-8]

        // 004BFBFC..004BFC19: fcomp with the constant, then jne on C3|C0.
        float limit = *reinterpret_cast<const float *>(&g_A17E28); // 0xA17E28
        X87Flags c1 = x87_flags(limit, scratch_8);
        if (c1.equal() || c1.less()) {
            // ---- 004BFC46: less-or-equal path ---------------------------
            float q = stack_1C / d[k];                  // fdivr st(4)
            float s0 = (b[k] - a[k]) * q;               // [ebp-4]
            float s1 = (b[k] - a[k]) * q;               // [ebp-8]

            // 004BFC72 fcom st(1); 004BFC79 jp.
            X87Flags c2 = x87_flags(s1, s0);
            if (!even_parity(c2.ah & 0x05)) {
                // 004BFB7D: exchange the two memory slots and the two x87
                // slots.
                float tmp = s0;
                s0 = s1;
                s1 = tmp;
            }
            // 004BFC8F fcom st(4); 004BFC98 jne on C3|C0.
            X87Flags c3 = x87_flags(s0, scratch_8);
            if (!(c3.equal() || c3.less())) {
                // 004BFC9A: rotate the slot into position 4.
                scratch_8 = s0;
            }
            // 004BFCAA fcom st(3); 004BFCB1 jp.
            X87Flags c4 = x87_flags(s0, stack_1C);
            if (!even_parity(c4.ah & 0x05)) {
                // 004BFCB3: rotate the slot into position 3.
                stack_1C = s0;
            }
            // 004BFCC3 fcom st(3); 004BFCCA je on C3|C0.
            X87Flags c5 = x87_flags(stack_1C, scratch_4);
            if (!(c5.equal() || c5.less())) {
                // 004BFCD0: test dl,dl
                if (dl != 0) {
                    // 004BFCD6 fcomp st(2); 004BFCDD jp.
                    X87Flags c6 = x87_flags(scratch_4, stack_1C);
                    if (!even_parity(c6.ah & 0x05)) {
                        // 004BFCE1 fcomp st(1); 004BFCE8 jp.
                        X87Flags c7 = x87_flags(n0, n1);
                        if (!even_parity(c7.ah & 0x05))
                            dl = 1; // 004BFCEA
                        else
                            dl = 0; // 004BFCF2
                    } else {
                        dl = 0;     // 004BFCF0
                    }
                } else {
                    dl = 0;         // 004BFCEE
                }
            }
        } else {
            // ---- 004BFC1B: greater path --------------------------------
            // 004BFC21 fcompp; 004BFC28 je on C3|C0 -> false.
            // ECX is still the byte index k*4: the compares read a[k] against
            // b + offsetC + k*4 and b + offset10 + k*4.
            const float *bC = reinterpret_cast<const float *>(
                reinterpret_cast<const uint8_t *>(b) + offsetC);
            const float *b10 = reinterpret_cast<const float *>(
                reinterpret_cast<const uint8_t *>(b) + offset10);
            X87Flags c8 = x87_flags(a[k], bC[k]);
            if (!(c8.equal() || c8.less()))
                return false;
            // 004BFC34 fcompp; 004BFC3B jnp on (ah & 5) -> false.
            X87Flags c9 = x87_flags(a[k], b10[k]);
            if (!even_parity(c9.ah & 0x05))
                return false;
        }
        // 004BFCF4: next k (ecx += 4) while ecx < 0xC.
    }

    // 004BFD04: the surviving slot scales the normalized vector.
    float scale = 1.0f;
    d[0] = d[0] * scale; // [ebp-0x18]
    d[1] = d[1] * scale; // [ebp-0x14]
    d[2] = d[2] * scale; // [ebp-0x10]

    // 004BFD1C..004BFD68: two rotated products compared with fcomp st(2).
    float p0 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2]; // [ebp-8] first
    float p1 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2]; // [ebp-8] second
    X87Flags c10 = x87_flags(p1, p0);
    // 004BFD6E test ah,1; 004BFD71 je -> false.
    if (!c10.less()) {
        // 004BFD77: out = a + d.
        out[0] = a[0] + d[0];
        out[1] = a[1] + d[1];
        out[2] = a[2] + d[2];
        return true;
    }
    return false;
}
}
