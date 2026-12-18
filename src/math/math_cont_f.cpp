// ---------------------------------------------------------------------------
// math_cont_f.cpp - continuation of the math group, part F
//
// 0x00411820 mirrors a large camera/render state block into the global
// record at [0x00EAD0BC]. It is a pure copy with four NaN-guarded slots:
// a destination slot is (re)written and its "dirty" byte cleared only when
// the floating compare is unordered (the uninitialised sentinel is NaN).
// ---------------------------------------------------------------------------
#include <cstdint>
namespace mkdx {
// Copies one word from src[srcOff] to dst[dstOff].
static void CopyWord(uint32_t *dst, uint32_t dstOff,
                     const uint32_t *src, uint32_t srcOff)
{
    dst[dstOff / 4] = src[srcOff / 4];
}
// The fucomp-guarded slot: only an unordered compare (NaN on either side)
// takes the copy path in the lift, then clears the dirty byte at dst+flagOff.
static void CopyIfUnordered(uint32_t *dst, uint32_t dstOff, uint32_t value,
                            uint32_t flagOff)
{
    float current = *reinterpret_cast<float *>(dst + dstOff / 4);
    float v = *reinterpret_cast<float *>(&value);
    if (v != v || current != current) {     // fucomp / jnp
        dst[dstOff / 4] = value;
        *reinterpret_cast<uint8_t *>(dst + flagOff / 4) = 0;
    }
}
// @lift 00411820
// @this none   (ecx = source state block)
// @branches 4
// @indirect 0
void CameraStateMirror00411820(const uint32_t *src)
{
    uint32_t *dst = *reinterpret_cast<uint32_t **>(0x00EAD0BC);

    // +0x264..+0x290 -> +0x08..+0x34
    for (uint32_t i = 0; i < 12; ++i)
        CopyWord(dst, 0x08 + i * 4, src, 0x264 + i * 4);
    // +0x294..+0x29C -> +0x58..+0x60
    CopyWord(dst, 0x58, src, 0x294);
    CopyWord(dst, 0x5C, src, 0x298);
    CopyWord(dst, 0x60, src, 0x29C);
    CopyIfUnordered(dst, 0x50, src[0x2A0 / 4], 0x00);

    // +0x2A4..+0x2B0 -> +0x98..+0xA4
    for (uint32_t i = 0; i < 4; ++i)
        CopyWord(dst, 0x98 + i * 4, src, 0x2A4 + i * 4);
    // +0x2B4..+0x2C0 -> +0xA8..+0xB4
    for (uint32_t i = 0; i < 4; ++i)
        CopyWord(dst, 0xA8 + i * 4, src, 0x2B4 + i * 4);
    // +0x2C4..+0x2D0 -> +0xB8..+0xC4
    for (uint32_t i = 0; i < 4; ++i)
        CopyWord(dst, 0xB8 + i * 4, src, 0x2C4 + i * 4);
    // +0x2D4..+0x2DC -> +0xE8..+0xF0
    CopyWord(dst, 0xE8, src, 0x2D4);
    CopyWord(dst, 0xEC, src, 0x2D8);
    CopyWord(dst, 0xF0, src, 0x2DC);
    CopyIfUnordered(dst, 0xE0, src[0x2E0 / 4], 0x90);

    // +0x2E4..+0x310 -> +0x128..+0x154
    for (uint32_t i = 0; i < 12; ++i)
        CopyWord(dst, 0x128 + i * 4, src, 0x2E4 + i * 4);
    // +0x314..+0x31C -> +0x178..+0x180
    CopyWord(dst, 0x178, src, 0x314);
    CopyWord(dst, 0x17C, src, 0x318);
    CopyWord(dst, 0x180, src, 0x31C);
    CopyIfUnordered(dst, 0x170, src[0x320 / 4], 0x120);

    // +0x324..+0x350 -> +0x1B8..+0x1E4
    for (uint32_t i = 0; i < 12; ++i)
        CopyWord(dst, 0x1B8 + i * 4, src, 0x324 + i * 4);
    // +0x354..+0x35C -> +0x208..+0x210
    CopyWord(dst, 0x208, src, 0x354);
    CopyWord(dst, 0x20C, src, 0x358);
    CopyWord(dst, 0x210, src, 0x35C);
    CopyIfUnordered(dst, 0x200, src[0x360 / 4], 0x1B0);

    *reinterpret_cast<uint8_t *>(dst + 0x260 / 4) = 1; // +0x260
}
}
