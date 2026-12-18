// ---------------------------------------------------------------------------
// math_rest2_a.cpp - B01-math continuation (cont-rest2), part A
//
// 0x004FE108: interior entry of 0x004FC610. The walk fills one 0x20-byte
// attribute record per loop index at [cursor + i*0x20 + 0xDC] (blend floats
// at +0xE4/+0xE8), using one of two context banks (bank 0 for i == 0, bank 2
// otherwise) and a small xorshift-style PRNG seeded from the frame words.
// After the loop a 0x160-byte transform record is closed at the cursor and
// the walk either returns into the enclosing loop (0x004FC66E) or leaves.
//
// The x87 carry: the lift keeps one float on the stack across iterations
// (fldz at the loop head, fst into the record at the tail). It is modelled
// as `carry`, initialised to 0.0f at the loop head; its exact provenance in
// the enclosing function is not established (interior entry).
// ---------------------------------------------------------------------------
#include "mkdx/math/math_rest2_a.h"
namespace mkdx {
namespace {

// PRNG step, transcribed from 0x004FF15B..0x004FF184:
//   t   = (seed[0] << 11) ^ seed[0]
//   seed[0] = seed[1]; seed[1] = seed[2]
//   r   = ((random >> 11) ^ t) >> 8 ^ t
//   seed[2] = random; random ^= r; seed[3] = random
uint32_t MixSeed(uint32_t seed[4], uint32_t random)
{
    uint32_t t = (seed[0] << 11) ^ seed[0];
    seed[0] = seed[1];
    seed[1] = seed[2];
    uint32_t r = (random >> 11) ^ t;
    r = (r >> 8) ^ t;
    seed[2] = random;
    random ^= r;
    seed[3] = random;
    return random;
}

template <typename T>
T *At(uint8_t *base, uint32_t off)
{
    return reinterpret_cast<T *>(base + off);
}

} // namespace
// ===========================================================================
// 0x004FE108 - per-record attribute walk
//
// Signature: the entry is mid-function. On entry edx points at the record
// written first (two floats), esi is the output cursor, ebx is the context
// and the stack frame of 0x004FC610 supplies the loop bound, the end pointer,
// the PRNG state and a gate byte.
// @lift 004FE108
// @this ebx
// @class EffectVertexContext
// @branches 20
// @indirect 1
// @noncall 0x004FC66E
// @extra 0x33C 0x374
// ===========================================================================
void EffectVertexWalk004FE108(EffectVertexContext *ctx, EffectVertexFrame *frame,
                              EffectVertexOut *out, float carryIn)
{
    // --- entry: the record at edx gets st0 and the frame scratch word ------
    out->field08 = carryIn;                       // fstp [edx + 0x8]
    out->field0C = frame->scratch54;               // fstp [edx + 0xC] <- [ebp-0x54]
    EffectMatrixSetup004DCA30(0.0f, 1.0f);         // push 1.0f; push 0.0f

    uint8_t *cursor = frame->cursor;               // esi = [ebp-0x6C]

    // --- L_004FF0C8: loop head -------------------------------------------
    float carry = 0.0f;                           // fldz
    uint32_t random = frame->seed[3];              // edx = [ebp+0x1C]

    // --- L_004FF0CD: per-record attribute fill ---------------------------
    for (int32_t i = 0; i < frame->count; ++i) {   // cmp [ebp-0x70]
        uint32_t mode = (i == 0) ? static_cast<uint32_t>(ctx->vertexMode)
                                : static_cast<uint32_t>(ctx->vertexMode2);
        if (mode > 4)                             // ja L_004FF2D0
            continue;

        switch (mode) {
        case 0: {                                 // L_004FF0FA
            float *blend = At<float>(cursor, (i << 5) + 0xE0); // (i+7)<<5
            int32_t *slot = At<int32_t>(cursor, (i << 5) + 0xDC);
            uint8_t gate = (i == 0) ? ctx->randomGate : ctx->randomGate2;
            int32_t limit = (i == 0) ? ctx->randomLimit : ctx->randomLimit2;
            int32_t count = (i == 0) ? ctx->vertexCount : ctx->vertexCount2;

            if (gate == 0) {                      // L_004FF1BC
                *slot = 0;
                *blend = static_cast<float>(count); // fild [ebp-0x60]
                break;
            }
            if (frame->gate)                      // cmp byte [ebp+0x20], 0
                random = MixSeed(frame->seed, random);
            *slot = (limit != 0)
                        ? static_cast<int32_t>(random % static_cast<uint32_t>(limit))
                        : 0;                      // div ecx
            *blend = static_cast<float>(count);
            break;
        }
        case 1:                                   // L_004FF1E4
            // st0 is duplicated into the two blend slots (fst, fst)
            At<float>(cursor, (i << 5) + 0xE4)[0] = carry;
            At<float>(cursor, (i << 5) + 0xE8)[0] = carry;
            break;
        case 2: {                                 // L_004FF1FC
            int32_t *slot = At<int32_t>(cursor, (i << 5) + 0xDC);
            uint8_t gate = (i == 0) ? ctx->randomGate : ctx->randomGate2;
            if (gate != 0) {
                EffectParamBlock *params = (i == 0) ? ctx->params : ctx->params2;
                int32_t limit = params->limit;     // [eax + 4]
                if (frame->gate)
                    random = MixSeed(frame->seed, random);
                *slot = (limit != 0)
                            ? static_cast<int32_t>(random % static_cast<uint32_t>(limit))
                            : 0;                  // div ecx
            } else {
                *slot = 0;                        // L_004FF285
            }
            // L_004FF28B: scale fetched by the record count
            int32_t count = (i == 0) ? ctx->vertexCount : ctx->vertexCount2;
            EffectParamBlock *params = (i == 0) ? ctx->params : ctx->params2;
            int32_t *fetched = EffectParamFetch004BEFC0(params);
            At<float>(cursor, (i << 5) + 0xE0)[0] =
                static_cast<float>(fetched[0] * count); // imul [ebp-0x54]
            break;
        }
        default:                                  // cases 3/4: loop tail
            break;
        }
    }

    // --- L_004FF2DA: close the 0x160-byte transform record ----------------
    float *record = reinterpret_cast<float *>(cursor);
    record[0x14C / 4] = carry;                     // fst [esi + 0x14C]
    cursor += 0x160;
    record = reinterpret_cast<float *>(cursor);
    record[-0x10 / 4] = carry;                     // fst [esi - 0x10]
    frame->cursor = cursor;                       // [ebp-0x6C] = esi
    record[-0x0C / 4] = carry;                     // fst [esi - 0xC]
    record[-0x08 / 4] = 1.0f;                      // fld1; fst [esi - 8]

    if (cursor != frame->end) {                    // cmp esi, [ebp+8]
        // Tail transfer into the enclosing routine, not a call:
        // jne 0x004FC66E (the loop continuation of 0x004FC610).
        return;
    }

    // Epilogue: cookie check (0x004FF301..0x004FF311).
    uint32_t cookie = frame->stackCookie ^ frame->framePointer;
    SecurityCheckCookie(cookie);                  // 0x008C68A1
}
}
