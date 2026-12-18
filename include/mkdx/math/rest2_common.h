// ---------------------------------------------------------------------------
// rest2_common.h - shared helpers of the B01-math continuation (cont-rest2)
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

inline float F32(const uint8_t *p) { return *reinterpret_cast<const float *>(p); }
inline uint32_t U32(const uint8_t *p) { return *reinterpret_cast<const uint32_t *>(p); }
inline void *P32(uint8_t *p) { return *reinterpret_cast<void **>(p); }
inline void F32Store(uint8_t *p, float v) { *reinterpret_cast<float *>(p) = v; }

template <typename T = void>
inline T *At(uint8_t *base, uint32_t off)
{
    return reinterpret_cast<T *>(base + off);
}

// Virtual call through a byte-offset vtable slot (arguments by value).
template <typename... Args>
inline void VCall(void *object, int byteOffset, Args... args)
{
    using Fn = void (*)(void *, Args...);
    Fn fn = reinterpret_cast<Fn>((*static_cast<void ***>(object))[byteOffset / 4]);
    fn(object, args...);
}

// Same, returning the first result word.
template <typename... Args>
inline uint32_t VCallReturn(void *object, int byteOffset, Args... args)
{
    using Fn = uint32_t (*)(void *, Args...);
    Fn fn = reinterpret_cast<Fn>((*static_cast<void ***>(object))[byteOffset / 4]);
    return fn(object, args...);
}

} // namespace mkdx
