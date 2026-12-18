#pragma once
// ---------------------------------------------------------------------------
// std_batch9.h - std shapes of the cont-msg8 continuation (B04-std).
// Target: MK_AGP3_FINAL.exe v1.18.16.
// ---------------------------------------------------------------------------
#include <cstdint>
#include "std_common.h"
#pragma pack(push, 1)
namespace mkdx {
    namespace stdx {
// ---------------------------------------------------------------------------
// Functions.
// ---------------------------------------------------------------------------
// 008358B0: rotate of a range of 0x10-byte elements (sar 4 gives the element
// counts).  first/middle/last are [ebp+8]/[ebp+0xC]/[ebp+0x10]; the middle slot
// is reused for the gcd.  The swap moves 0xC of the 0x10 bytes.
void rotate_16(char *first, char *middle, char *last);
    }
}
#pragma pack(pop)
