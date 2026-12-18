// ---------------------------------------------------------------------------
// glue_common.h - helpers shared by the B23-glue reconstructions
//
// Target : MK_AGP3_FINAL.exe v1.18.16 (Namco System ES3, Win32 x86)
// Method : docs/validation/decomp/2026-12-17/pilot/METHOD.md
//
// The reconstruction does not model the guest address space. It preserves
// the exact offset, width and order of every memory access and every call;
// `At<T>`/`Global<T>` are the leaves where a guest address becomes a C++
// reference. Field offsets stay explicit (`At<uint32_t>(self, 0x14)`) when
// no corpus member name exists for the object.
// ---------------------------------------------------------------------------
#pragma once
#include <cmath>
#include <cstdint>
namespace mkdx::glue {
// Win32 imports also declared (typed) in mkdx/audio/audio.h; the glue call
// sites use the flattened guest ABI, so these variadic overloads win lookup.
uint32_t CloseHandle(...);
uint32_t ReadFile(...);
uint32_t GetFileSize(...);
uint32_t CreateFileA(...);
// Guest memory access at `base + offset`.
template <typename T>
inline T &At(uint32_t base, uint32_t offset)
{
    return *reinterpret_cast<T *>(static_cast<uintptr_t>(base) + offset);
}
// Guest memory access at an absolute address.
template <typename T>
inline T &At(uint32_t address)
{
    return *reinterpret_cast<T *>(static_cast<uintptr_t>(address));
}
// Access to one of the process globals declared in globals.h. The symbol is
// a byte so every width can be expressed; the caller chooses the width.
template <typename T>
inline T &Global(uint8_t &symbol)
{
    return *reinterpret_cast<T *>(&symbol);
}
// Read/write helpers for widths wider than the declared global type.
inline uint32_t ReadGlobal32(uint32_t &symbol)
{
    return symbol;
}
// Virtual dispatch: the guest calls through a vtable slot. The original
// passes the object in ECX for thiscall methods, so `self` is the first
// argument here as well.
template <typename... Args>
inline void VCall(uint32_t target, uint32_t self, Args... args)
{
    reinterpret_cast<void (*)(uint32_t, Args...)>(
        static_cast<uintptr_t>(target))(self, args...);
}
template <typename R, typename... Args>
inline R VCallR(uint32_t target, uint32_t self, Args... args)
{
    return reinterpret_cast<R (*)(uint32_t, Args...)>(
        static_cast<uintptr_t>(target))(self, args...);
}
// Explicit-width unaligned load/store used when the lift accesses memory
// that is not a plain field of a register-held object.
template <typename T>
inline T Load(uint32_t address)
{
    return At<T>(address);
}
template <typename T>
inline void Store(uint32_t address, T value)
{
    At<T>(address) = value;
}
// Narrow accesses to a 32-bit global (little-endian guest layout).
inline uint8_t GlobalByte(uint32_t &symbol)
{
    return static_cast<uint8_t>(symbol);
}
inline void SetGlobalByte(uint32_t &symbol, uint8_t value)
{
    symbol = (symbol & ~0xFFu) | value;
}
inline uint16_t GlobalHalf(uint32_t &symbol)
{
    return static_cast<uint16_t>(symbol);
}
inline void SetGlobalHalf(uint32_t &symbol, uint16_t value)
{
    symbol = (symbol & ~0xFFFFu) | value;
}
// SSE register file: the lift operates on the sub-registers by name.
struct XmmReg {
    float f32[4];
    double f64[2];
    uint32_t u32[4];
    int32_t i32[4];
    uint64_t u64[2];
};
// Guest stack model. The frame base and stack pointer are only needed where
// the lift keeps an address computation that is not a plain [ebp+N] access.
uint32_t &StackFrameBase();
// Guest flag state, for conditions the translator could not tie to one
// comparison (kept instead of inventing the comparison).
bool ZeroFlag();
bool CarryFlag();
bool SignFlag();
bool OverflowFlag();
bool ParityFlag();
inline float BitCastFloat(uint32_t bits)
{
    float value;
    __builtin_memcpy(&value, &bits, sizeof(value));
    return value;
}
inline double BitCastDouble(uint64_t bits)
{
    double value;
    __builtin_memcpy(&value, &bits, sizeof(value));
    return value;
}
uint32_t &StackPointer();
uint32_t Pop32();
uint32_t AtomicAdd(uint32_t &target, uint32_t value);
uint32_t AtomicExchange(uint32_t &target, uint32_t value);
uint16_t FpuControlWord();
void SetFpuControlWord(uint16_t word);
bool DirectionFlag();
bool AuxFlag();
uint16_t FpuStatusWord();
uint32_t ReadFsDword(uint32_t offset);
template <typename T>
inline T RotateLeft(T value, uint32_t count)
{
    const uint32_t bits = sizeof(T) * 8;
    count %= bits;
    return static_cast<T>((value << count) | (value >> ((bits - count) % bits)));
}
template <typename T>
inline T RotateRight(T value, uint32_t count)
{
    const uint32_t bits = sizeof(T) * 8;
    count %= bits;
    return static_cast<T>((value >> count) | (value << ((bits - count) % bits)));
}
template <typename T>
inline T RotateLeftThroughCarry(T value, uint32_t count)
{
    return RotateLeft(value, count); // carry bit not modelled
}
template <typename T>
inline T RotateRightThroughCarry(T value, uint32_t count)
{
    return RotateRight(value, count); // carry bit not modelled
}
void WriteFsDword(uint32_t offset, uint32_t value);
// Bulk-copy / bulk-fill idioms (rep movs, rep stos). The forward direction
// is modelled; the original honours the direction flag.
template <typename T>
inline void RepMovs(uint32_t &dst, uint32_t &src, uint32_t &count)
{
    const uint32_t bytes = count * sizeof(T);
    for (uint32_t i = 0; i < bytes; ++i)
        At<uint8_t>(dst + i) = At<uint8_t>(src + i);
    dst += bytes;
    src += bytes;
    count = 0;
}
template <typename T>
inline void RepStos(uint32_t &dst, uint32_t value, uint32_t &count)
{
    for (uint32_t i = 0; i < count; ++i)
        At<T>(dst, i * sizeof(T)) = static_cast<T>(value);
    dst += count * sizeof(T);
    count = 0;
}
}
