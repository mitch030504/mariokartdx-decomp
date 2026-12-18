// ---------------------------------------------------------------------------
// ModelAnim.cpp - model animation track evaluation.
//
// Target : MK_AGP3_FINAL.exe v1.18.16
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// Catalog group model_anim. The five bodies are address arithmetic plus x87
// key-frame interpolation. Every x87 operand order was checked against the PE
// opcode bytes (tools/pe.py); the ambiguous-looking forms here are all
// single-operand fimul/fidiv/fiadd/fidivr, which have no operand-order choice.
// ---------------------------------------------------------------------------
#include "mkdx/shape/ModelAnim.h"
namespace mkdx::shape {
const double g_unitBias = 1.0;
// x87 -> int helper (0x008F1A20), truncating conversion.
int32_t __ftol2(double value);
// ===========================================================================
// Track selection
// ===========================================================================
// @lift 008A3250
// @this eax   (this in EAX, frame number in EDX; returns in EAX)
// @class ModelAnim
// @branches 4
// @indirect 0
// @extra 0x40 (reached through a nested add)
int32_t ModelAnim::trackValue(int32_t frame)
{
    if (trackCount == 0) {
        int32_t n = frameIndex + frameOffset;
        if (n - frame < 0)
            n = frame;
        return keyIndexRatio(n);
    }
    if (trackCount == 1) {
        int32_t n = frameIndex + frameOffset;
        if (n - frame < 0)
            n = frame;
        // Only one stack argument is pushed here; keyLerp's second argument
        // slot ([ebp+0xC]) is stale stack contents at this call site.
        return keyLerp(n, 0);
    }
    return 0;
}
// @lift 008A3390
// @this ecx   (no stack arguments; returns in EAX)
// @class ModelAnim
// @branches 3
// @indirect 0
// @extra 0x38,0x3C,0x68,0x8C,0x90 (reached through nested helpers / x87)
int32_t ModelAnim::trackOffset()
{
    if (trackCount != 1)
        return 0;
    if (keyCount == 0)
        return 0;
    // The low byte of blendWeight is tested as a flag here.
    if (static_cast<uint8_t>(blendWeight) != 0)
        return -1;

    float lastLength =
        reinterpret_cast<ModelKey *>(keyBase)[keyCount - 1].frameCount;
    // fild frameIndex; fimul lastLength; fstp/fld float round-trip.
    float scaled = lastLength * static_cast<float>(frameIndex);
    int32_t offset = frameOffset + baseB + baseA + frameIndex;
    // fimul bias; fiadd offset; __ftol2.
    return __ftol2(static_cast<double>(scaled) * static_cast<double>(bias)) +
           offset;
}
// @lift 008A3400
// @this ecx   (no stack arguments; returns in EAX)
// @class ModelAnim
// @branches 2
// @indirect 0
// @extra 0x30,0x40,0x44,0x48,0x80,0x90,0x94,0x9C (nested adds / byte compares)
int32_t ModelAnim::trackSelect()
{
    if (elementCount != 0)
        return 0;
    if (static_cast<uint8_t>(keyCount) != 0)
        return -1;
    int32_t value = extraA + extraB;
    value *= blendWeight;
    value += bias;
    // NOTE: keyBase is a pointer-sized field used here as a plain integer
    // multiplier (`imul eax, dword ptr [ecx+0x98]`); the same field is the key
    // array base in keyIndexRatio/keyLerp. The lift does not explain why.
    value *= static_cast<int32_t>(keyBase);
    value += baseC + frameOffset + frameIndex + baseB;
    return value;
}
// ===========================================================================
// Key evaluation
// ===========================================================================
// @lift 008A3720
// @this eax   (this in EAX, value in ESI)
// @class ModelAnim
// @branches 3
// @indirect 0
// @extra 0x78,0x7C (nested add / byte compare)
int32_t ModelAnim::keyIndexRatio(int32_t value)
{
    int32_t base = elementOffset + elementBase;
    if (interpolateFlag == 0) {
        int32_t limit = elementCount * base;
        if (value >= limit)
            return elementStride * elementCount;
    }

    int32_t product = elementStride * value;
    float ratio = static_cast<float>(product) / static_cast<float>(base);
    int32_t truncated = __ftol2(ratio);
    // fcomp st(1): C0 is set only when trunc(ratio) < ratio.
    if (static_cast<double>(truncated) < static_cast<double>(ratio))
        ratio = static_cast<float>(static_cast<double>(ratio) + g_unitBias);
    return __ftol2(ratio);
}
// @lift 008A3790
// @this none  (this is [ebp+8]; bound is [ebp+0xC])
// @class ModelAnim
// @branches 5
// @indirect 0
// The frame argument slot is overwritten with the sum of the key frame
// counts after the loop, so the original argument is dead.
int32_t ModelAnim::keyLerp(int32_t frame, int32_t bound)
{
    if (keyCount == 0)
        return 0;

    ModelKey *keys = reinterpret_cast<ModelKey *>(keyBase);
    ModelKey *end = keys + keyCount;
    int32_t sum = 0;
    for (ModelKey *key = keys; key != end; ++key)
        sum += __ftol2(key->frameCount);          // fld dword [key+0xC]; __ftol2
    frame = sum;                                 // [ebp+8] is reused as the accumulator

    float f = static_cast<float>(static_cast<double>(frameIndex) *
                                 static_cast<double>((end - 1)->frameCount));
    if (static_cast<uint8_t>(blendWeight) == 0 &&
        static_cast<double>(elementCount) * static_cast<double>(f) <
            static_cast<double>(bound))
        return elementStride * frame;

    return __ftol2(static_cast<double>(bound) / static_cast<double>(f) +
                   g_unitBias) * sum + 1;
}
}
