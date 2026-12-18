// ---------------------------------------------------------------------------
// std_batch12.cpp - continuation B04-std (cont-msg11), std group.
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include "mkdx/std/std_batch12.h"
namespace mkdx {
    namespace stdx {
namespace {
// The guest divides byte spans by 0x14 with the 0x66666667 magic multiply.
inline std::size_t element_count(const unsigned char *first,
                                 const unsigned char *last)
{
    return static_cast<std::size_t>(last - first) / 0x14;
}
} // namespace
// @lift 0047B910
// @this esi   (this arrives in eax and is moved to esi; source at [ebp+8])
// @class Vector20
// @extra 0x00   (offset 0 is written [esi] in the lift, not [esi + 0x0])
// @branches 7
// @indirect 1
Vector20 *Vector20::assign(const Vector20 &source)
{
    if (this == &source)
        return this;                                     // nothing to do
    std::size_t n = element_count(source._Begin0, source._End4);
    if (n == 0) {
        if (_Begin0 != _End4)
            copy_elements20_raw(_Begin0, _End4, _End4);  // 0x0047C710, empty source range
        _End4 = _Begin0;
        return this;
    }
    std::size_t m = element_count(_Begin0, _End4);
    if (m >= n) {                                        // enough elements already
        copy_elements20_raw(_Begin0, source._Begin0, source._End4);  // 0x0047C710
        _End4 = _Begin0 + n * 0x14;
        return this;
    }
    std::size_t capacity = element_count(_Begin0, _Cap8);
    if (n <= capacity) {                                 // fits without growing
        unsigned char *mid = source._Begin0 + m * 0x14;
        copy_elements20_raw(_Begin0, source._Begin0, mid);           // 0x0047C710
        _End4 = static_cast<unsigned char *>(
            copy_elements20(_End4, mid, source._End4));              // 0x0047CB20
        return this;
    }
    if (_Begin0 != 0) {
        --g_liveBlockCount;                              // 0x00EAF02C
        g_opDelete(_Begin0);                             // 0x00943480
    }
    if (_Base_allocate(n)) {                             // 0x0047BFB0
        _End4 = static_cast<unsigned char *>(
            copy_elements20(_Begin0, source._Begin0, source._End4)); // 0x0047CB20
    }
    return this;
}
    }
}
