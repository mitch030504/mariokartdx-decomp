#pragma once
// ---------------------------------------------------------------------------
// X87Stack - explicit model of the guest x87 register stack (B12-render).
//
// The guest does its floating-point work in the x87 unit: an eight-register
// stack of 80-bit extended values with a rotating top-of-stack, and condition
// codes that the code reads back through `fnstsw ax`.  On i386 `long double`
// IS the 80-bit x87 format, so arithmetic through this facsimile keeps the
// guest's extended intermediate precision instead of rounding every step to
// 53-bit `double`.
//
// Every method is named after the x86 instruction it stands for and follows
// the INTEL manual operand semantics (the PE disassembly is read in AT&T
// order, which reverses them):
//
//   fmul(i)   fmul st(i), st        st(i) = st(i) * st(0)
//   fdiv(i)   fdiv st(i), st        st(i) = st(i) / st(0)
//   fsub(i)   fsub st(i), st        st(i) = st(i) - st(0)
//   fsubr(i)  fsubr st(i), st       st(i) = st(0) - st(i)
//   fmulp(i)  fmulp st(i), st       st(i) = st(i) * st(0); pop
//   faddp(i)  faddp st(i), st       st(i) = st(i) + st(0); pop
//   fsubp(i)  fsubp st(i), st       st(i) = st(i) - st(0); pop
//   fsubrp(i) fsubrp st(i), st      st(i) = st(0) - st(i); pop
//   fdivp(i)  fdivp st(i), st       st(i) = st(i) / st(0); pop
//   fdivrp(i) fdivrp st(i), st      st(i) = st(0) / st(i); pop
//
// Memory-operand forms (faddMem etc.) are the `fadd dword [mem]` family:
// they always replace st(0) with st(0) <op> mem.
//
// `st(i)` is relative to the current top, as on the hardware.  The guest's
// x87 control word is assumed to be the CRT default (extended precision,
// round to nearest) - LIKELY, not proven by the bodies.
// ---------------------------------------------------------------------------
#include <cmath>
#include <cstdint>
namespace render {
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
    void fld(long double value) { top_ = (top_ + 7) & 7; st_[top_] = value; ++depth_; } // fld dword/qword [mem]
    void fldst(int i) { fld(st(i)); }                                        // fld st(i)
    void fldz() { fld(0.0L); }                                               // fldz
    void fld1() { fld(1.0L); }                                               // fld1
    void fild(std::int32_t value) { fld((long double)value); }               // fild dword [mem]

    void fst(int i) { st(i) = st(0); }                                       // fst st(i)
    // fstp st(i): copy st(0) to st(i) (unless i==0), then pop.
    void fstp(int i)
    {
        if (i != 0)
            st(i) = st(0);
        pop();
    }

    // fst dword [mem]: store st(0) rounded to float, keep it.
    float fst32() const { return static_cast<float>(st(0)); }
    // fstp dword [mem]: store rounded to float, then pop.
    float fstp32()
    {
        float v = static_cast<float>(st(0));
        pop();
        return v;
    }
    // fstp qword [mem]
    double fstp64()
    {
        double v = static_cast<double>(st(0));
        pop();
        return v;
    }
    // fst qword [mem]: store st(0) rounded to double, keep it.
    double fst64() const { return static_cast<double>(st(0)); }

    // --- arithmetic, register operand (no pop) -----------------------------
    void fmul(int i) { st(i) = st(i) * st(0); }
    // fmul st(0), st(i): the D8 C8+i form (destination st(0), unlike fmul(i)).
    void fmulSt0(int i) { st(0) = st(0) * st(i); }
    void fadd(int i) { st(i) = st(i) + st(0); }
    void fsub(int i) { st(i) = st(i) - st(0); }
    void fsubr(int i) { st(i) = st(0) - st(i); }
    // fsub st(0), st(i) / fsubr st(0), st(i): the D8 E0+i / D8 E8+i forms.
    void fsubSt0(int i) { st(0) = st(0) - st(i); }
    void fsubrSt0(int i) { st(0) = st(i) - st(0); }
    void fdiv(int i) { st(i) = st(i) / st(0); }
    void fdivr(int i) { st(i) = st(0) / st(i); }

    // --- arithmetic with a memory operand: st(0) = st(0) <op> mem ----------
    void fmulMem(long double v) { st(0) = st(0) * v; }
    void faddMem(long double v) { st(0) = st(0) + v; }
    void fsubMem(long double v) { st(0) = st(0) - v; }
    void fsubrMem(long double v) { st(0) = v - st(0); }
    void fdivMem(long double v) { st(0) = st(0) / v; }
    void fdivrMem(long double v) { st(0) = v / st(0); }

    // --- arithmetic, pop forms --------------------------------------------
    void fmulp(int i) { st(i) = st(i) * st(0); pop(); }
    void faddp(int i) { st(i) = st(i) + st(0); pop(); }
    void fsubp(int i) { st(i) = st(i) - st(0); pop(); }
    void fsubrp(int i) { st(i) = st(0) - st(i); pop(); }
    void fdivp(int i) { st(i) = st(i) / st(0); pop(); }
    void fdivrp(int i) { st(i) = st(0) / st(i); pop(); }

    void fchs() { st(0) = -st(0); }
    void fabs() { st(0) = std::fabs(st(0)); }
    void fsqrt() { st(0) = std::sqrt(st(0)); }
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
    void fcom(int i) { compare(st(0), st(i)); }              // fcom st(i)
    void fcomMem(long double v) { compare(st(0), v); }       // fcom dword/qword [mem]
    void fcompMem(long double v) { compare(st(0), v); pop(); } // fcomp dword/qword [mem]
    void fcomp(int i) { compare(st(0), st(i)); pop(); }      // fcomp st(i)
    void fucom(int i) { compare(st(0), st(i)); }             // fucom st(i)
    void fucomp(int i) { compare(st(0), st(i)); pop(); }     // fucomp st(i)
    void fcompp() { compare(st(0), st(1)); pop(); pop(); }   // fcompp
    void fucompp() { compare(st(0), st(1)); pop(); pop(); }  // fucompp

    // fnstsw ax: the status word the guest masks with `test ah, <bits>`.
    std::uint32_t fnstsw() const
    {
        return (c0_ ? 0x0100u : 0u) | (c2_ ? 0x0400u : 0u) | (c3_ ? 0x4000u : 0u);
    }

    int depth() const { return depth_; }

private:
    void pop()
    {
        top_ = (top_ + 1) & 7;
        if (depth_ > 0)
            --depth_;
    }

    long double st_[8];
    int top_ = 0;
    int depth_ = 0;
    bool c0_ = false;
    bool c2_ = false;
    bool c3_ = false;
};
}
