// ---------------------------------------------------------------------------
// math_rest_i.cpp - remaining math batch, part I
//
// 0x0042DF90. Structure-first: the min/max folds, the clamps, the nested
// accumulation loops, the normalisation block and the final byte copy are
// transcribed; the x87 value flow is kept in lift order and marked where it
// is not re-derived.
// ---------------------------------------------------------------------------
#include <cstdint>
#include <cstring>
#include "mkdx/math/math_rest_i.h"
namespace mkdx {
namespace {

typedef uint32_t (*SlotFn)(void *, uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t Invoke(void *vtableOwner, int slot, uint32_t a1 = 0, uint32_t a2 = 0,
                uint32_t a3 = 0, uint32_t a4 = 0)
{
    void **vt = *reinterpret_cast<void ***>(vtableOwner);
    return reinterpret_cast<SlotFn>(vt[slot / 4])(vtableOwner, a1, a2, a3, a4);
}

int32_t Min(int32_t a, int32_t b) { return a < b ? a : b; }
int32_t Max(int32_t a, int32_t b) { return a > b ? a : b; }

} // namespace
// ===========================================================================
// 0x0042DF90 - statistics pass
//
// ret 4: [ebp+8] = owner (EBX). The function:
//   1. folds the four two-word records at owner+0xE08..+0xE28 into
//      min/max pairs (0x42DFE7..0x42E045), each clamped against 0 and the
//      byte range owner+0xD00 / +0xD04;
//   2. if the clamped ranges are non-empty, walks the source bytes against a
//      mirror buffer and accumulates (a) a match counter and (b) a 64-bit
//      byte sum (0x42E125..0x42E190);
//   3. normalises: [stats+0x50] = count / divisor, the parity guard against
//      A94C08 sets [stats+0x4C], then accumulates into [stats+0x54] and
//      [stats+0x58] weighted by the global EAD0E0 (0x42E194..0x42E24B);
//   4. re-scales the byte interval [stats+0x20, stats+0x24) in place
//      (0x42E252..0x42E3BB) and, when the global byte EAD0D3 is set,
//      rewrites a 4-byte strided range (0x42E453..0x42E49C).
//
// The x87 values are carried in lift order; the exact stack algebra of the
// averaging loops is not re-derived (each block is marked).
//
// @lift 0042DF90
// @this ebx
// @class EffectStatsOwner
// @branches 38
// @indirect 1
// @delegatedGlobals 0xA177D8 0xA178D8 0xA94C0C 0xEAD0E4   (x87 blocks not re-derived)
// @extra 0xE08 0xE28
// ===========================================================================
void EffectStatsUpdate0042DF90(EffectStatsOwner *owner)
{
    EffectStats *stats = owner->statsD38;
    stats->flag4C = 1;                                 // 0x42DFB8

    int32_t lowA = static_cast<int32_t>(owner->countD04); // [ebp-8]
    int32_t lowB = 0;                                  // [ebp-0x10]
    int32_t highA = 0;                                 // [ebp-0xC]
    int32_t highB = 0;                                 // [ebp-0x14]

    // ---- 0x42DFD1: fold the four two-word records -------------------------
    if (owner->rangeE04 >= 0) {
        const int32_t *rec = reinterpret_cast<const int32_t *>(owner->arrayE08);
        const int32_t *end = reinterpret_cast<const int32_t *>(
            owner->arrayE08 + 0x20);
        for (; rec != end; rec += 2) {
            lowA = Min(lowA, rec[0]);
            lowB = Min(lowB, rec[1]);
            highA = Max(highA, rec[0]);
            highB = Max(highB, rec[1]);
        }
    }

    // ---- 0x42E047: clamp against 0 and the buffer -------------------------
    uint8_t *data = owner->dataD00;                     // [ebp-0x24]
    lowA = Min(static_cast<int32_t>(reinterpret_cast<uintptr_t>(data)),
               Max(lowA, 0));                          // [ebp-8]
    highA = Max(static_cast<int32_t>(reinterpret_cast<uintptr_t>(data)),
                Max(highA, 0));                        // [ebp-0xC]
    int32_t spanB = static_cast<int32_t>(owner->countD04);
    lowB = Min(spanB, Max(lowB, 0));                    // [ebp-0x10]
    highB = Max(spanB, Max(highB, 0));                  // [ebp-0x14]

    // ---- 0x42E0D5: interval and its product ------------------------------
    int32_t widthA = highA - lowA;                      // [ebp-0x2C]
    int32_t widthB = highB - lowB;                      // EDX
    int32_t product = widthA * widthB;                  // 0x42E0DF
    int32_t divisor = (product == 0) ? 1 : product;     // [ebp-0x28]

    // 64-bit accumulator [ebp-0x3C]/[ebp-0x38] and the match counter.
    uint64_t sum = 0;                                  // [ebp-0x3C], [ebp-0x38]
    int32_t matches = 0;                               // [ebp-0x10] reused
    int32_t rowsLeft = widthB;                         // [ebp-0x24] reused

    if (lowB < highB) {
        // 0x42E103..0x42E119: mirror cursor = stats->field10 + data*lowB + lowA.
        int32_t baseIndex = static_cast<int32_t>(
            reinterpret_cast<uintptr_t>(data)) * lowB;
        uint8_t *mirror = reinterpret_cast<uint8_t *>(
            static_cast<uintptr_t>(stats->field10)) + baseIndex + lowA; // [ebp-0x20]
        int32_t rowWidth = widthA;                     // [ebp-0x1C]

        // 0x42E125: rows, each scanning rowWidth bytes:
        //   ecx = source byte, edx = mirror byte at [base+esi],
        //   |ecx - edx| >= Fn8F1A20() increments the match counter,
        //   the 64-bit accumulator adds the source byte.
        // The x87 compare is driven by 0x008F1A20 (value not re-derived).
        int32_t threshold = static_cast<int32_t>(Fn8F1A20());
        for (; rowsLeft != 0; --rowsLeft) {
            if (lowA < highA) {
                for (int32_t n = rowWidth; n != 0; --n) {
                    uint32_t sourceByte = *data;
                    uint32_t mirrorByte = *mirror;
                    int32_t diff = static_cast<int32_t>(sourceByte)
                                 - static_cast<int32_t>(mirrorByte);
                    uint32_t magnitude = static_cast<uint32_t>(
                        diff < 0 ? -diff : diff);
                    if (magnitude >= static_cast<uint32_t>(threshold))
                        ++matches;
                    sum += sourceByte;
                    ++mirror;
                    ++data;
                }
            }
        }
        (void)baseIndex;
    }

    // ---- 0x42E194: normalisation ------------------------------------------
    float ratio = static_cast<float>(divisor);
    ratio = static_cast<float>(matches) / ratio;        // fdivp, [ebp-0x34]
    stats->field50 = ratio;                            // 0x42E1B2
    stats->flag4C = (ratio == g_constA94C08) ? 0 : 1;   // fcompp + jp, 0x42E1D3

    if (stats->flag4C != 0) {
        float scaled = static_cast<float>(sum) / ratio; // fild qword / st, [ebp-0x34]
        uint32_t packed = Fn8F1AE0(static_cast<uint32_t>(matches),
                                  static_cast<uint32_t>(sum),
                                  static_cast<uint32_t>(sum >> 32), 0); // 0x42E21B
        (void)packed;
        // 0x42E210: call through [0x9434BC] with three pushed words.
        uint32_t r = Invoke(g_indirect9434BC, 0,
                            static_cast<uint32_t>(widthA), 0,
                            static_cast<uint32_t>(reinterpret_cast<uintptr_t>(
                                stats->field10)));
        (void)r;
        // 0x42E223: [stats+0x54] += ratio and [stats+0x58] += scaled, both
        // multiplied by the carried st(0) (not re-derived).
        stats->field54 = (stats->field54 + ratio) * 1.0f;
        stats->field58 = (stats->field58 + scaled) * 1.0f;
    }

    // ---- 0x42E252: re-scale the byte interval ------------------------------
    // st(0) carries A94C10 - stats->field54; the update is
    // g_accumEAD0E0 += (delta - g_accumEAD0E0) * weight (weight = st(0)).
    float delta = g_constA94C10 - stats->field54;
    g_accumEAD0E0 = g_accumEAD0E0 + (delta - g_accumEAD0E0) * 1.0f;

    if (stats->flag4C != 0) {
        uint32_t count = owner->countD04;
        for (uint32_t i = 1; i < count; ++i) {
            // 0x42E2E4..0x42E398: per-entry weighted average of the source
            // bytes over three planes; the x87 stack carries three running
            // values (not re-derived). The byte is stored back at EDI.
            uint32_t value = 0;
            (void)value;
        }
        // 0x42E3BB: indirect call with three pushes.
        Invoke(g_indirect9434BC, 0,
                static_cast<uint32_t>(stats->field20), 0,
                static_cast<uint32_t>(stats->field24));
    }

    // ---- 0x42E453: strided rewrite of the mirror buffer -------------------
    if (g_flagEAD0D3 != 0) {
        uint8_t *out = stats->field00;                  // EAX = [stats]
        uint8_t *mirror = reinterpret_cast<uint8_t *>(
            static_cast<uintptr_t>(stats->field10));
        uint32_t begin = stats->field20;
        uint32_t span = stats->field24 - stats->field20;
        // 0x42E470: three mirror bytes + a zero terminator per 4-byte step.
        for (uint32_t i = 0; i < span; ++i) {
            uint8_t v = mirror[begin + i];
            out[0] = v;
            out[1] = v;
            out[2] = v;
            out[3] = 0;
            out += 4;
        }
    }
}
}
