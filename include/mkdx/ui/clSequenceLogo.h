// ---------------------------------------------------------------------------
// clSequenceLogo.h - logo sequence helpers (group clSequenceLogo)
//
// The class itself is declared in clSequenceBase.h; this header only lists the
// free functions the three assigned bodies call.
// ---------------------------------------------------------------------------
#pragma once

#include "clSequenceBase.h"
#include "seh_model.h"

namespace mkdx {

void *fn_007E74F0(void *block);        // 0x007E74F0 - builds the +0x28 object
void *AllocGuestBlock(uint32_t size);  // 0x00830CA0 - guest operator new
void FreeMemory(void *block);          // [0x00943480] - operator delete
void *ComputeNextSelector();          // 0x007BDD30
void fn_0075F540(void *out, uint32_t a, uint32_t b);  // 0x0075F540 (EDX = out)
void fn_00849910(int a, int b, void *c, int d, const float *matrix);  // 0x00849910
void fn_008C68A1(uint32_t cookie);     // 0x008C68A1 - __security_check_cookie

} // namespace mkdx
