// vfx14_curve_track_sample.cpp - B14-fx continuation 14, group `vfx`.
// 005E6120: curve-track sampler. For every emission it takes a uniform
// random 32-bit value from the owner's xorshift128 state, scales it to [0,1),
// multiplies by the track duration, binary-searches the track's float time
// table and copies the matching 3-word channel record to the output.
//
// The x87 chain was decoded from the PE opcodes (tools/x87exact.py), because
// the lift elides `fxch` and mislabels the non-pop `fmul st(i)` form. Exact
// stack: st(1) = 1/3 and st(0) = 2^-32 are pushed once at 0x5E6146/0x5E614D
// and stay across BOTH loops (each iteration restores depth 2), and the final
// 0x5E627D/0x5E6280 `fstp st(1)`/`fstp st(0)` discards them.
#include "mkdx/fx/vfx14.h"
namespace mkdx::fx {
// ---------------------------------------------------------------------------
// 005E6120 vfx_curve_track_sample_005E6120   [reconstructed]
// ABI: EAX = destination vertex pointer (live-in, moved to EDI),
// [ebp+8] = owner, [ebp+0xC] = track, [ebp+0x10] = unused (overwritten with 0).
//
// lo = owner->count_1C (row count, also the per-row emission cap);
// for each row, while owner->count_10 > cursor and emitted < lo:
//   index = trunc((double)track->field_00 * 1/3);
//   sample = (double)(uint32_t)rng_w3 * 2^-32 * track->duration_18;
//   binary search over track->times_1C with count = index (see the exact
//   predicate below), then index = min(index - 1, masked last index);
//   copy 3 words from track->table_04 + 6*index, zero the 4th, out += 8.
// @lift 005E6120
// @this ebx   (owner is also in [ebp+8]; EBX carries it at this call site)
// @class VfxCurveSampleOwner
// @branches 10
// @indirect 0
// @delegatedGlobals 0xA17D60 0xA17A78 0xA17688
void vfx_curve_track_sample_005E6120(VfxCurveVertex *out, VfxCurveSampleOwner *owner,
                                     VfxCurveTrack *src, void *unused)
{
    (void)unused;                                   // [ebp+0x10] := 0 at 005E6138
    int32_t cursor = 0;                             // [ebp+0x10]
    int32_t row = 0;                                // [ebp-8]
    const int32_t row_count = owner->count_1C;       // [ebp-0x14]
    if (row_count <= 0)
        return;                                     // 005E6140 jle

    for (;;) {
        int32_t emitted = 0;                        // [ebp-4]
        while (owner->count_10 > cursor && emitted < row_count) {
            ++cursor;                               // 005E616E
            // 005E6171 fmul st(2) (no pop), 005E6173 __ftol2 (pops st0).
            const int32_t index =
                KEEP_ftol2(static_cast<double>(src->field_00) * kOneThird);
            const float duration = src->duration_18; // 005E6178

            uint32_t r = owner->rng.w3;             // 005E61B7
            if (owner->rng.flag_10) {                // 005E6189..005E61AE xorshift128
                const uint32_t t = owner->rng.w0 ^ (owner->rng.w0 << 11);
                owner->rng.w0 = owner->rng.w1;
                owner->rng.w1 = owner->rng.w2;
                owner->rng.w2 = owner->rng.w3;
                owner->rng.w3 =
                    owner->rng.w3 ^ (owner->rng.w3 >> 19) ^ t ^ (t >> 8);
                r = owner->rng.w3;
            }
            // 005E61BA..005E61D9: (unsigned)r * 2^-32 * duration, as float.
            // The +2^32 add is only issued for a negative r (005E61BF jns).
            const double unit = static_cast<double>(r) * kTwoPowNeg32;
            const float sample = static_cast<float>(unit *
                                                    static_cast<double>(duration));

            float *base = src->times_1C;            // 005E61C7
            int32_t count = index;
            if (index > 0) {                        // 005E61DE jle
                const float probe = sample;         // 005E61E0 fld
                while (count > 0) {
                    const int32_t mid = count / 2;   // 005E61EA sar
                    // 005E61EF fcomp st(1) + 005E61F6 test ah,5/jp: the
                    // left branch is taken when neither less nor greater -
                    // equal or unordered (NaN sets both comparisons false).
                    if (!(base[mid] < probe) && !(base[mid] > probe)) {
                        count = mid;
                    } else {
                        base += mid + 1;
                        count -= mid + 1;
                    }
                }
            }
            const int32_t last = static_cast<int32_t>(base - src->times_1C) - 1;
            // 005E6224 sets cl from the sign of `last`, dec -> -1/0 mask.
            const int32_t mask = (last < 0) ? -1 : 0;
            const int32_t seed = index - 1;          // 005E6210
            const int32_t selected = mask & last;    // 005E6228
            const int32_t which = (selected - seed >= 0) ? seed : selected;

            const uint16_t *rec = reinterpret_cast<const uint16_t *>(src->table_04) + 3 * which;
            out->w0 = rec[0];                       // 005E623B
            out->w1 = rec[1];                       // 005E6241
            out->w2 = rec[2];                       // 005E6249
            out->w3 = 0;                            // 005E6257
            ++out;
            ++emitted;                              // 005E625E
        }
        if (++row >= owner->count_1C)                // 005E6274 jl back
            break;
    }
}
}
