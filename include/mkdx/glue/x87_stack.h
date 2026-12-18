#ifndef MKDX_GLUE_X87_STACK_H
#define MKDX_GLUE_X87_STACK_H
// ---------------------------------------------------------------------------
// x87_stack.h - the guest x87 register file, modelled explicitly.
//
// The guest does its floating-point work on an eight-register stack of 80-bit
// extended values.  On i386 `long double` is that same 80-bit format, so the
// cells keep the guest's extended precision instead of rounding every
// intermediate to 53-bit double.
//
// The lifted bodies already track the top-of-stack index themselves (they read
// and write `c->fpu_top` around each stack access), so this model exposes the
// register file by absolute index (`cell`) and relative to a given top (`at`).
// The top index stays a variable of the reconstruction: this class does not
// hide it.
//
// Adapted from the x87 facsimile validated in the std batch
// (docs/validation/decomp/2026-12-17 pilot method; B04-std x87_facsimile.h).
// ---------------------------------------------------------------------------
#include <cstdint>

namespace mkdx {
namespace glue {

class X87Stack {
public:
    X87Stack()
    {
        for (int i = 0; i < 8; ++i)
            st_[i] = 0.0L;
    }

    // Absolute register cell (0..7), as `c->st[i]` in the lift.
    long double &cell(uint32_t i) { return st_[i & 7]; }
    long double cell(uint32_t i) const { return st_[i & 7]; }

    // Register i relative to a top index, as `c->st[(top + i) & 7]`.
    long double &at(uint32_t top, uint32_t i) { return st_[(top + i) & 7]; }

private:
    long double st_[8];
};

} // namespace glue
} // namespace mkdx

#endif // MKDX_GLUE_X87_STACK_H
