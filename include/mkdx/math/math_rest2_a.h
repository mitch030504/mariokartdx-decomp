// ---------------------------------------------------------------------------
// math_rest2_a.h - B01-math continuation (cont-rest2), part A
//
// 0x004FE108 is an interior entry of the large renderer routine at
// 0x004FC610 (notes/symbol_map.tsv:65, "catalog over-split"): the lift starts
// mid-frame, so its "[ebp-...]" locals belong to the enclosing function's
// frame and are modelled here as EffectVertexFrame.
//
// The owner class of the context register (ebx) has no RTTI in the lift; the
// name EffectVertexContext is descriptive and LIKELY.
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// Parameter block reached through lea from the context. Only +0x04 is read
// by 0x004FE108; the rest of the block is not established.
struct EffectParamBlock {
    int32_t limit;          // +0x04
};

// Context (ebx). Two parallel banks: "0" fields are used when the loop index
// is 0, "2" fields otherwise.
class EffectVertexContext {
public:
    int32_t vertexMode;         // +0x320  jump-table selector, bank 0
    int32_t vertexCount;        // +0x324  record count, bank 0
    uint8_t randomGate;         // +0x32C  gate byte, bank 0
    int32_t randomLimit;        // +0x330  modulo limit, bank 0
    EffectParamBlock *params;   // +0x33C  reached through lea only
    int32_t vertexMode2;        // +0x358  jump-table selector, bank 2
    int32_t vertexCount2;       // +0x35C  record count, bank 2
    uint8_t randomGate2;        // +0x364  gate byte, bank 2
    int32_t randomLimit2;       // +0x368  modulo limit, bank 2
    EffectParamBlock *params2;  // +0x374  reached through lea only
};

// The enclosing frame's words that 0x004FE108 reads (stack offsets in the
// comments are the lift's [ebp+...] / [ebp-...] accesses).
struct EffectVertexFrame {
    int32_t count;          // [ebp-0x70]  loop bound
    uint8_t *cursor;        // [ebp-0x6C]  output cursor, advanced by 0x160
    uint8_t *end;           // [ebp+0x8]   cursor stop
    uint32_t seed[4];       // [ebp+0x10 .. 0x1C]  PRNG state words
    uint8_t gate;           // [ebp+0x20]  enables the PRNG mix
    float scratch54;        // [ebp-0x54]  frame scratch, read on entry
    uint32_t stackCookie;   // [ebp-0x4]   /GS cookie
    uint32_t framePointer;  // ebp
};

// The record at edx on entry: two floats written from st0 and [ebp-0x54].
struct EffectVertexOut {
    float field08;          // +0x08
    float field0C;          // +0x0C
};

// 0x004FE108 - one pass of the per-record attribute walk.
void EffectVertexWalk004FE108(EffectVertexContext *ctx, EffectVertexFrame *frame,
                              EffectVertexOut *out, float carryIn);

// Guest helpers that 0x004FE108 calls (stubs: not reconstructed here).
void EffectMatrixSetup004DCA30(float x, float y);   // 0x004DCA30
int32_t *EffectParamFetch004BEFC0(EffectParamBlock *p); // 0x004BEFC0
void SecurityCheckCookie(uint32_t cookie);          // 0x008C68A1

} // namespace mkdx
