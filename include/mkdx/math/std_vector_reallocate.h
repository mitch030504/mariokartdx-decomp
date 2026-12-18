// ---------------------------------------------------------------------------
// std_vector_reallocate.h - 0x10-byte record copy loop (group
// std_vector_reallocate, 1 function)
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// 0x006A0980 - copies 0x10-byte records from src up to (not including) end
// into dst, skipping the store when dst is null.
void CopyRecords16(uint32_t *dst, const uint32_t *src, const uint32_t *end);

} // namespace mkdx
