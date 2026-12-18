// ---------------------------------------------------------------------------
// seh.cpp - reconstructed runtime sources, group "seh" (5 functions)
//
// The same SEH epilogue as the "eh" group: restore the previous
// EXCEPTION_REGISTRATION_RECORD from [ebp-0xC] into fs:[0], pop the saved
// registers (ecx, edi, esi, ebx) and leave. 00404672 is the only one with
// `ret 0x14` (it pops 5 argument dwords); the others are plain `ret`.
// `a1` is the model's name for the entry frame slot the guest reaches as
// [ebp-0xC] (a1 = ebp+8 in this model); `in_esi` is the caller's saved ESI.
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/runtime/seh.h"
namespace mkdx {
    namespace runtime {
// 0x00404672 - seh_unwind_00404672
// @lift 00404672
// @branches 0
// @indirect 0
uint32_t seh_unwind_00404672(uint32_t a0)
{
    g_exceptionList = field<uint32_t>(a0, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return 0;                      // no value is produced; `ret 0x14`
}
// 0x0083574C - seh_unwind
// @lift 0083574C
// @branches 0
// @indirect 0
uint32_t seh_unwind(uint32_t a0)
{
    g_exceptionList = field<uint32_t>(a0, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return 0;
}
// 0x0083589A - seh_unwind_b
// @lift 0083589A
// @branches 0
// @indirect 0
uint32_t seh_unwind_b(uint32_t in_esi, uint32_t a1)
{
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return in_esi;                 // mov eax, esi
}
// 0x008A8F55 - seh_unwind_d
// @lift 008A8F55
// @this ecx
// @branches 0
// @indirect 0
uint32_t seh_unwind_d(uint32_t self, uint32_t in_esi, uint32_t a1)
{
    (void)self;                    // ECX is not read before the pops
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return in_esi;                 // mov eax, esi
}
// 0x008A9778 - seh_unwind_c
// @lift 008A9778
// @branches 0
// @indirect 0
uint32_t seh_unwind_c(uint32_t in_esi, uint32_t a1)
{
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return in_esi;                 // mov eax, esi
}
    }
}
