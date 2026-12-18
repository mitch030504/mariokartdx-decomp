// ---------------------------------------------------------------------------
// model.h - the guest model used by the reconstructed glue sources
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : see docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The reconstruction is a source model, not a drop-in replacement: the guest
// is a flat 32-bit address space, register-passed arguments are flattened into
// explicit parameters (thiscall `this` is the first parameter) and the x87 /
// SSE state is kept at the ABI boundary.
// ---------------------------------------------------------------------------
#pragma once

#include <cstddef>
#include <cstdint>

#include "mkdx/glue/constants.h"
#include "mkdx/glue/x87_stack.h"

namespace mkdx {
namespace glue {

// 128-bit SSE register file entry.
struct XMM {
    union {
        uint8_t u8[16];
        uint16_t u16[8];
        uint32_t u32[4];
        uint64_t u64[2];
        float f32[4];
        double f64[2];
    };
    XMM() {}
    XMM(uint32_t v) : u32{v, 0, 0, 0} {}
    operator uint32_t() const { return u32[0]; }
};

// Flat guest memory: the whole image plus stack is one 32-bit address space.
template <class T>
inline T &gmem(uint32_t addr)
{
    return *reinterpret_cast<T *>(static_cast<uintptr_t>(addr));
}

// Field access at a byte offset from a guest object pointer.
template <class T>
inline T &field(uint32_t base, uint32_t off)
{
    return *reinterpret_cast<T *>(static_cast<uintptr_t>(base + off));
}

// Call a guest function pointer with the arguments of the given call site.
template <class... A>
inline uint32_t invoke(uint32_t target, A... args)
{
    return reinterpret_cast<uint32_t (*)(A...)>(
        static_cast<uintptr_t>(target))(args...);
}

// Windows TEB field fs:[0]: head of the SEH exception chain.
extern uint32_t g_exceptionList;

// Value the lifter could not resolve to a source expression. Declared
// explicitly instead of inventing one.
extern uint32_t guest_undefined();

extern uint32_t __readfsdword(uint32_t offset);
extern uint32_t __writefsdword(uint32_t offset, uint32_t value);

// x87 / SSE state helpers kept at the ABI boundary.
extern uint32_t fpu_get_cw();
extern void fpu_set_cw(uint32_t cw);
extern uint32_t op_rcr(uint32_t value, uint32_t count);
extern uint32_t op_shld(uint32_t cpu, uint32_t value, uint32_t high,
                        uint32_t count, uint32_t width);
extern uint32_t op_rol(uint32_t cpu, uint32_t value, uint32_t count,
                      uint32_t width);
// Bit pattern of a float value held in a register (x87/SSE model).
inline uint32_t f2u(double value)
{
    union { float f; uint32_t u; } bits;
    bits.f = static_cast<float>(value);
    return bits.u;
}
// A 32-bit guest cell read as a float.
inline double u2f(uint32_t bits)
{
    union { float f; uint32_t u; } value;
    value.u = bits;
    return value.f;
}
extern uint32_t atomic_xadd32(uint32_t addr, uint32_t value);
extern uint32_t atomic_xchg32(uint32_t addr, uint32_t value);
extern XMM sse_val_ss(uint32_t value);
extern uint32_t sse_cvtt_i32(uint32_t value);
extern uint32_t sse_compare(uint32_t a, uint32_t b);
extern uint32_t fcompare(double a, double b);
extern uint32_t eflags_pack();
extern uint32_t parity8(uint32_t value);
extern void guest_memcpy(uint32_t dst, uint32_t src, uint32_t count);

// rep movsd: copy ECX dwords from [ESI] to [EDI] one at a time, exactly in the
// hardware's order, so overlapping ranges behave like the guest. ESI/EDI step
// by +-4 according to the direction flag, ECX is consumed. Returns final ESI;
// EDI moved by the same delta.
inline uint32_t guest_rep_movsd(uint32_t esi, uint32_t edi, uint32_t ecx, uint32_t df)
{
    if (df) {
        while (ecx) {
            esi -= 4; edi -= 4;
            gmem<uint32_t>(edi) = gmem<uint32_t>(esi);
            --ecx;
        }
    } else {
        while (ecx) {
            gmem<uint32_t>(edi) = gmem<uint32_t>(esi);
            esi += 4; edi += 4;
            --ecx;
        }
    }
    return esi;
}

} // namespace glue
} // namespace mkdx
