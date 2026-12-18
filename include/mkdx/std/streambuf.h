#pragma once
#include "std_common.h"
namespace mkdx {
    namespace stdx {
struct basic_streambuf;   // MSVC std::basic_streambuf<char> (opaque so far)
// 0x004B68E0
void *basic_streambuf_init(void *source, void *result);
// 0x004BD836
void streambuf_put_loop(void *self, std::int64_t count, std::uint32_t &state);
// 0x004BD7A7 - shared epilogue the put loop tail-jumps to (body not in this
// batch; the lift models the tail jump as a direct call).
void streambuf_put_loop_epilogue();
    }
}
