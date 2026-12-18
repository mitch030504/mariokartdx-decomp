// ---------------------------------------------------------------------------
// seh_model.h - shared model of the MSVC SEH prologue used by many bodies
// ---------------------------------------------------------------------------
#pragma once

#include <cstdint>

namespace mkdx {

// The guest chains a frame through fs:[0] (handler literal per function) and
// stores the old chain at [ebp-0xC]. Only the chain's lifetime is modelled;
// the handler itself is guest code.
struct SehChain {
    explicit SehChain(uint32_t cookie) : saved(cookie) {}
    ~SehChain() {}
    uint32_t saved;
};

} // namespace mkdx
