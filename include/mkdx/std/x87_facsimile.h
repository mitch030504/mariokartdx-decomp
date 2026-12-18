#pragma once
// ---------------------------------------------------------------------------
// x87_facsimile.h - explicit model of the guest x87 register stack (B04-std).
//
// The guest does its floating-point work in the x87 unit: an eight-register
// stack of 80-bit extended values with a rotating top-of-stack, and condition
// codes that the code reads back through `fnstsw ax`.  On i386 `long double`
// IS the 80-bit x87 format, so arithmetic through this facsimile keeps the
// guest's extended intermediate precision instead of rounding every step to
// 53-bit `double`.
//
// Only the operations the reconstructed bodies use are modelled, each named
// after the x86 instruction it stands for.  `st(i)` is relative to the current
// top, as on the hardware.  The guest's x87 control word is assumed to be the
// CRT default (extended precision, round to nearest) - LIKELY, not proven by
// the bodies.
// ---------------------------------------------------------------------------
#include <cmath>
#include <cstdint>
namespace mkdx {
    namespace stdx {
// Parity flag exactly as `test` sets it and `jp`/`jnp` read it:
// true = even number of 1 bits in the low byte.
inline bool even_parity(std::uint32_t value)
{
    value &= 0xFF;
    value ^= value >> 4;
    value ^= value >> 2;
    value ^= value >> 1;
    return (value & 1) == 0;
}
class X87Stack {
public:
    X87Stack()
    {
        for (int i = 0; i < 8; ++i)
            st_[i] = 0.0L;
    }

    // st(i): the i-th register from the top.
    long double &st(int i) { return st_[(top_ + i) & 7]; }
    long double st(int i) const { return st_[(top_ + i) & 7]; }

    // --- loads / stores ----------------------------------------------------
    void fld(long double value) { top_ = (top_ + 7) & 7; st_[top_] = value; } // fld mem/const
    void fldst(int i) { fld(st(i)); }                                        // fld st(i)
    void fldz() { fld(0.0L); }                                               // fldz
    // fstp st(i): copy st(0) to st(i) (unless i==0), then pop.
    void fstp(int i)
    {
        if (i != 0)
            st(i) = st(0);
        pop();
    }
    // fstp qword [mem]: store st(0) rounded to double, then pop.
    void fstpMem(double *out)
    {
        *out = static_cast<double>(st(0));
        pop();
    }

    // --- arithmetic (no pop, as in `fmul st(i), st` / `fdiv st(i), st`) -----
    void fmul(int i) { st(i) = st(i) * st(0); }
    void fdiv(int i) { st(i) = st(i) / st(0); }
    void fchs() { st(0) = -st(0); }
    void fxch(int i)
    {
        long double t = st(0);
        st(0) = st(i);
        st(i) = t;
    }

    // --- compares ----------------------------------------------------------
    // Sets C3 (equal), C0 (less) and C2 (unordered) as fcom/fucom do.
    void compare(long double a, long double b)
    {
        if (std::isnan(a) || std::isnan(b)) {
            c3_ = c2_ = c0_ = true;
        } else if (a < b) {
            c0_ = true;
            c2_ = c3_ = false;
        } else if (a == b) {
            c3_ = true;
            c0_ = c2_ = false;
        } else {
            c0_ = c2_ = c3_ = false;
        }
    }
    void fcom(int i) { compare(st(0), st(i)); }             // fcom st(i)
    void fcomp(int i) { compare(st(0), st(i)); pop(); }     // fcomp st(i)
    void fucompp() { compare(st(0), st(1)); pop(); pop(); } // fucompp

    // fnstsw ax: the status word the guest masks with `test ah, <bits>`.
    std::uint32_t fnstsw() const
    {
        return (c0_ ? 0x0100u : 0u) | (c2_ ? 0x0400u : 0u) | (c3_ ? 0x4000u : 0u);
    }

private:
    void pop() { top_ = (top_ + 1) & 7; }

    long double st_[8];
    int top_;
    bool c0_ = false;
    bool c2_ = false;
    bool c3_ = false;
};
    }
}
// CARRIED OVER from cont-io8/include/mkdx/std/x87_facsimile.h (only this note
// added), so cont-io9 compiles standalone; delete the copy when the fragments
// are merged into one tree.
