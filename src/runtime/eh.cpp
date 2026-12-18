// ---------------------------------------------------------------------------
// eh.cpp - reconstructed runtime sources, group "eh" (8 functions)
//
// All eight bodies are the same SEH epilogue (an ICF-folded helper): restore
// the previous EXCEPTION_REGISTRATION_RECORD from [ebp-0xC] into fs:[0], then
// pop the registers the prologue saved (ecx, edi, esi, ebx) and leave. They
// differ only in address. `in_esi` is the caller's saved ESI, which the body
// copies to EAX before returning; `a1` is the model's name for the entry
// frame slot the guest reaches as [ebp-0xC] (a1 = ebp+8 in this model).
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/runtime/eh.h"
namespace mkdx {
    namespace runtime {
// 0x004294B9 - eh_restore_handler_004294B9
// @lift 004294B9
// @branches 0
// @indirect 0
uint32_t eh_restore_handler_004294B9(uint32_t in_esi, uint32_t a1)
{
    // [ebp-0xC] is the next EXCEPTION_REGISTRATION_RECORD of the enclosing
    // scope; writing it back to fs:[0] unlinks this frame's handler.
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return in_esi;                 // mov eax, esi
}
// 0x0046B51C - eh_restore_handler_0046B51C
// @lift 0046B51C
// @branches 0
// @indirect 0
uint32_t eh_restore_handler_0046B51C(uint32_t in_esi, uint32_t a1)
{
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return in_esi;                 // mov eax, esi
}
// 0x0047CB0A - eh_restore_handler_0047CB0A
// @lift 0047CB0A
// @branches 0
// @indirect 0
uint32_t eh_restore_handler_0047CB0A(uint32_t in_esi, uint32_t a1)
{
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return in_esi;                 // mov eax, esi
}
// 0x0047CC5C - eh_restore_handler_0047CC5C
// @lift 0047CC5C
// @branches 0
// @indirect 0
uint32_t eh_restore_handler_0047CC5C(uint32_t in_esi, uint32_t a1)
{
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return in_esi;                 // mov eax, esi
}
// 0x007127AD - eh_restore_handler_007127AD
// @lift 007127AD
// @branches 0
// @indirect 0
uint32_t eh_restore_handler_007127AD(uint32_t in_esi, uint32_t a1)
{
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return in_esi;                 // mov eax, esi
}
// 0x0071343D - eh_restore_handler_0071343D
// @lift 0071343D
// @branches 0
// @indirect 0
uint32_t eh_restore_handler_0071343D(uint32_t in_esi, uint32_t a1)
{
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return in_esi;                 // mov eax, esi
}
// 0x007C124C - eh_restore_handler_007C124C
// @lift 007C124C
// @branches 0
// @indirect 0
uint32_t eh_restore_handler_007C124C(uint32_t in_esi, uint32_t a1)
{
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return in_esi;                 // mov eax, esi
}
// 0x007C12EC - eh_restore_handler_007C12EC
// @lift 007C12EC
// @branches 0
// @indirect 0
uint32_t eh_restore_handler_007C12EC(uint32_t in_esi, uint32_t a1)
{
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    __writefsdword(0, g_exceptionList);
    return in_esi;                 // mov eax, esi
}
    }
}
