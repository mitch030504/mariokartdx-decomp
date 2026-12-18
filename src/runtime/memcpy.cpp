// ---------------------------------------------------------------------------
// memcpy.cpp - reconstructed runtime sources, group "memcpy" (5 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/runtime/memcpy.h"
namespace mkdx {
    namespace runtime {
// 0x005E7B08 - addr_taken_005E7B08
// @lift 005E7B08
// @branches 7
// @indirect 0
// @calls 008C6E44, 005E9260, 005E84C0
uint32_t addr_taken_005E7B08(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t _ct = guest_undefined();
    uint32_t t62;
    uint32_t c = guest_undefined();
    uint32_t t66;
    uint32_t t71;
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t75;
    uint32_t r77;
    uint32_t t78;
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t65 = guest_undefined();
    uint32_t t67 = guest_undefined();
    uint32_t t68 = guest_undefined();
    uint32_t t72 = guest_undefined();
    uint32_t t73 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t t74 = guest_undefined();
    uint32_t t76 = guest_undefined();
    uint32_t t79 = guest_undefined();
    uint32_t t80 = guest_undefined();
    t62 = field<uint32_t>(a0, 0xffffffe8);
    --g_00EAF02C;
    invoke(_ct, t62);
    sub_008C6E44(0, 0);
    if ((int32_t)c >> in_ebx - field<uint32_t>(a0, 0x8) < in_edi) {
        t66 = field<uint32_t>(a0, 0x8);
        field<uint32_t>(a0, 0xffffffe8) = field<uint32_t>(a0, 0xc);
        field<uint32_t>(a0, 0xc) = in_edi * 4;
        sub_005E9260(t66, t66, field<uint32_t>(a0, 0x8));
        field<uint32_t>(a0, 0xfffffffc) = 2;
        sub_005E84C0(field<uint32_t>(in_esi, 0x4), field<uint32_t>(in_esi, 0x4), field<uint32_t>(a0, 0x8));
        t71 = field<uint32_t>(a0, 0xc);
        field<uint32_t>(in_esi, 0x4) += field<uint32_t>(a0, 0xc);
        if (field<uint32_t>(a0, 0x8) == field<uint32_t>(in_esi, 0x4) - t71) goto L_005E7C12;
        do {
            eax_unk = field<uint32_t>(a0, 0xffffffe8);
        } while (eax_unk + 4 != esi_unk);
        g_exceptionList = field<uint32_t>(a0, 0xfffffff4);
    return 0;
    }
    t75 = field<uint32_t>(a0, 0x8);
    field<uint32_t>(a0, 0xffffffe8) = field<uint32_t>(a0, 0xc);
    field<uint32_t>(a0, 0xc) = in_edi * 4;
    r77 = sub_005E9260(t75, in_ebx - in_edi * 4, t75);
    t78 = field<uint32_t>(a0, 0x8);
    field<uint32_t>(in_esi, 0x4) = r77;
    if (t78 != in_ebx - in_edi * 4) {
        do {
            gmem<uint32_t>(in_ebx - (in_ebx - in_edi * 4) + (eax_unk - 4) * 1) = field<uint32_t>(eax_unk, 0xfffffffc);
        } while (field<uint32_t>(a0, 0x8) != eax_unk - 4);
    }
    if (ecx_unk != field<uint32_t>(a0, 0xc) + ecx_unk * 1) {
        do {
            eax_unk = field<uint32_t>(a0, 0xffffffe8);
        } while (eax_unk + 4 != field<uint32_t>(a0, 0x8) + edx_unk);
    }
    g_exceptionList = field<uint32_t>(a0, 0xfffffff4);
    return 0;
    L_005E7C12:;
}
// 0x005E7B1B - addr_taken_005E7B1B
// @lift 005E7B1B
// @branches 7
// @indirect 0
// @calls 008C6E44, 005E9260, 005E84C0
uint32_t addr_taken_005E7B1B(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t c = guest_undefined();
    uint32_t t58;
    uint32_t t63;
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t67;
    uint32_t r69;
    uint32_t t70;
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t57 = guest_undefined();
    uint32_t t59 = guest_undefined();
    uint32_t t60 = guest_undefined();
    uint32_t t64 = guest_undefined();
    uint32_t t65 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t t66 = guest_undefined();
    uint32_t t68 = guest_undefined();
    uint32_t t71 = guest_undefined();
    uint32_t t72 = guest_undefined();
    sub_008C6E44(0, 0);
    if ((int32_t)c >> in_ebx - field<uint32_t>(a1, 0x8) < in_edi) {
        t58 = field<uint32_t>(a1, 0x8);
        field<uint32_t>(a1, 0xffffffe8) = field<uint32_t>(a1, 0xc);
        field<uint32_t>(a1, 0xc) = in_edi * 4;
        sub_005E9260(t58, t58, field<uint32_t>(a1, 0x8));
        field<uint32_t>(a1, 0xfffffffc) = 2;
        sub_005E84C0(field<uint32_t>(in_esi, 0x4), field<uint32_t>(in_esi, 0x4), field<uint32_t>(a1, 0x8));
        t63 = field<uint32_t>(a1, 0xc);
        field<uint32_t>(in_esi, 0x4) += field<uint32_t>(a1, 0xc);
        if (field<uint32_t>(a1, 0x8) == field<uint32_t>(in_esi, 0x4) - t63) goto L_005E7C12;
        do {
            eax_unk = field<uint32_t>(a1, 0xffffffe8);
        } while (eax_unk + 4 != esi_unk);
        g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    return 0;
    }
    t67 = field<uint32_t>(a1, 0x8);
    field<uint32_t>(a1, 0xffffffe8) = field<uint32_t>(a1, 0xc);
    field<uint32_t>(a1, 0xc) = in_edi * 4;
    r69 = sub_005E9260(t67, in_ebx - in_edi * 4, t67);
    t70 = field<uint32_t>(a1, 0x8);
    field<uint32_t>(in_esi, 0x4) = r69;
    if (t70 != in_ebx - in_edi * 4) {
        do {
            gmem<uint32_t>(in_ebx - (in_ebx - in_edi * 4) + (eax_unk - 4) * 1) = field<uint32_t>(eax_unk, 0xfffffffc);
        } while (field<uint32_t>(a1, 0x8) != eax_unk - 4);
    }
    if (ecx_unk != field<uint32_t>(a1, 0xc) + ecx_unk * 1) {
        do {
            eax_unk = field<uint32_t>(a1, 0xffffffe8);
        } while (eax_unk + 4 != field<uint32_t>(a1, 0x8) + edx_unk);
    }
    g_exceptionList = field<uint32_t>(a1, 0xfffffff4);
    return 0;
    L_005E7C12:;
}
// 0x005E7B24 - mid_entry_of_005E7B1B_005E7B24
// @lift 005E7B24
// @branches 7
// @indirect 0
// @calls 005E9260, 005E84C0
uint32_t mid_entry_of_005E7B1B_005E7B24(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a0)
{
    uint32_t c = guest_undefined();
    uint32_t t54;
    uint32_t t59;
    uint32_t eax_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t63;
    uint32_t r65;
    uint32_t t66;
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t53 = guest_undefined();
    uint32_t t55 = guest_undefined();
    uint32_t t56 = guest_undefined();
    uint32_t t60 = guest_undefined();
    uint32_t t61 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t t62 = guest_undefined();
    uint32_t t64 = guest_undefined();
    uint32_t t67 = guest_undefined();
    uint32_t t68 = guest_undefined();
    if ((int32_t)c >> in_ebx - field<uint32_t>(a0, 0x8) < in_edi) {
        t54 = field<uint32_t>(a0, 0x8);
        field<uint32_t>(a0, 0xffffffe8) = field<uint32_t>(a0, 0xc);
        field<uint32_t>(a0, 0xc) = in_edi * 4;
        sub_005E9260(t54, t54, field<uint32_t>(a0, 0x8));
        field<uint32_t>(a0, 0xfffffffc) = 2;
        sub_005E84C0(field<uint32_t>(in_esi, 0x4), field<uint32_t>(in_esi, 0x4), field<uint32_t>(a0, 0x8));
        t59 = field<uint32_t>(a0, 0xc);
        field<uint32_t>(in_esi, 0x4) += field<uint32_t>(a0, 0xc);
        if (field<uint32_t>(a0, 0x8) == field<uint32_t>(in_esi, 0x4) - t59) goto L_005E7C12;
        do {
            eax_unk = field<uint32_t>(a0, 0xffffffe8);
        } while (eax_unk + 4 != esi_unk);
        g_exceptionList = field<uint32_t>(a0, 0xfffffff4);
    return 0;
    }
    t63 = field<uint32_t>(a0, 0x8);
    field<uint32_t>(a0, 0xffffffe8) = field<uint32_t>(a0, 0xc);
    field<uint32_t>(a0, 0xc) = in_edi * 4;
    r65 = sub_005E9260(t63, in_ebx - in_edi * 4, t63);
    t66 = field<uint32_t>(a0, 0x8);
    field<uint32_t>(in_esi, 0x4) = r65;
    if (t66 != in_ebx - in_edi * 4) {
        do {
            gmem<uint32_t>(in_ebx - (in_ebx - in_edi * 4) + (eax_unk - 4) * 1) = field<uint32_t>(eax_unk, 0xfffffffc);
        } while (field<uint32_t>(a0, 0x8) != eax_unk - 4);
    }
    if (ecx_unk != field<uint32_t>(a0, 0xc) + ecx_unk * 1) {
        do {
            eax_unk = field<uint32_t>(a0, 0xffffffe8);
        } while (eax_unk + 4 != field<uint32_t>(a0, 0x8) + edx_unk);
    }
    g_exceptionList = field<uint32_t>(a0, 0xfffffff4);
    return 0;
    L_005E7C12:;
}
// 0x005E84C0 - memcpy_dwords_forward_005E84C0
// @lift 005E84C0
// @this ecx
// @branches 3
// @indirect 0
//
// Register ABI: EAX = dword count, EDX = source, [ebp+8] = destination.
// The source does not advance: the same dword is stored at every non-null
// destination slot (the lift is explicit about this; preserved as-is).
uint32_t memcpy_dwords_forward_005E84C0(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t a0, uint32_t a1)
{
    (void)self;
    (void)a1;
    uint32_t count = in_eax;        // EAX
    uint32_t src = d0;             // EDX
    uint32_t dst = a0;             // [ebp+8]
    if (count == 0)
        return count;
    do {
        if (dst != 0)
            gmem<uint32_t>(dst) = gmem<uint32_t>(src);
        dst += 4;
    } while (--count != 0);
    return count;                  // EAX is zero at the exit
}
// 0x005E9260 - memcpy_dword_range_005E9260
// @lift 005E9260
// @this ecx
// @branches 3
// @indirect 0
//
// Register ABI: EAX = destination cursor, EDX = source end, [ebp+8] = source.
// Copies dwords while source != end; a null destination slot is skipped but
// both cursors still advance.
uint32_t memcpy_dword_range_005E9260(uint32_t in_eax, uint32_t self, uint32_t d0, uint32_t a0, uint32_t a1)
{
    (void)self;
    (void)a1;
    uint32_t dst = in_eax;         // EAX
    uint32_t src = a0;             // [ebp+8]
    uint32_t end = d0;             // EDX
    if (src == end)
        return dst;
    do {
        if (dst != 0)
            gmem<uint32_t>(dst) = gmem<uint32_t>(src);
        src += 4;
        dst += 4;
    } while (src != end);
    return dst;
}
    }
}
