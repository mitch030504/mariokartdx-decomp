// ---------------------------------------------------------------------------
// clEndingTextRoll.cpp - reconstructed glue sources, group "clEndingTextRoll" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/clEndingTextRoll.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x007C3CD0 - clEndingTextRoll__helper_007C3CD0
// symbol-map: class clEndingTextRoll, likely, stdcall, 4 args
// helper used only by clEndingTextRoll methods (1/1 named callers)
// @lift 007C3CD0
// @this ecx
// @branches 2
// @indirect 3
// @calls 007C41F0, 00606C50, 004B86A0, 004B9DF0, 008494D0, 0042FAB0
uint32_t sub_007C3CD0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t40;
    uint32_t t43;
    uint32_t t47;
    uint32_t ebp_unk = guest_undefined();
    uint32_t r48;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    g_exceptionList = frame - 12;
    v_m8 = 4;
    sub_007C41F0(g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, g_exceptionList, 0x8F6A7A, 0xFFFFFFFF, a3);
    v_m8 = 3;
    sub_00606C50(a0 + 0x8C);
    v_m8 = 2;
    if (field<uint32_t>(a0, 0x7c) != 0) {
        sub_004B86A0(field<uint32_t>(a0, 0x7c));
        t40 = field<uint32_t>(a0, 0x7c);
        --g_00EAF02C;
        free(t40);
        field<uint32_t>(a0, 0x7c) = 0;
    }
    if (field<uint32_t>(a0, 0x78) != 0) {
        sub_004B9DF0();
        t43 = field<uint32_t>(a0, 0x78);
        --g_00EAF02C;
        free(t43);
        field<uint32_t>(a0, 0x78) = 0;
    }
    sub_008494D0();
    sub_0042FAB0();
    t47 = field<uint32_t>(a0, 0x8);
    --g_00EAF02C;
    r48 = free(t47);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r48;
}
// 0x007C4250 - clEndingTextRoll__vtable_init_007C4250
// symbol-map: class clEndingTextRoll, confirmed, cdecl
// installs the clEndingTextRoll vtable 0xa03d08 (constructor/destructor)
// @lift 007C4250
// @this ecx
// @branches 1
// @indirect 0
// @calls 00830CA0, 007C3BA0
uint32_t sub_007C4250(uint32_t self, uint32_t in_esi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r7;
    uint32_t eax_unk = guest_undefined();
    uint32_t r8;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    gmem<uint32_t>(in_esi) = 0xA03D08;
    r7 = sub_00830CA0(self, 0x94, g_00A57ABC ^ frame, self, g_exceptionList, 0x8F8A3B, 0xFFFFFFFF, a2);
    v_m14 = r7;
    v_m8 = 0;
    if (r7 != 0) {
        r8 = sub_007C3BA0(eax_unk);
        field<uint32_t>(in_esi, 0x4) = r8;
        g_exceptionList = v_m10;
        return in_esi;
    }
    field<uint32_t>(in_esi, 0x4) = 0;
    g_exceptionList = v_m10;
    return in_esi;
}
// 0x007C42D0 - clEndingTextRoll__vtable_init_007C42D0
// symbol-map: class clEndingTextRoll, confirmed, thiscall, 4 args
// installs the clEndingTextRoll vtable 0xa03d08 (constructor/destructor)
// @lift 007C42D0
// @this ecx
// @branches 2
// @indirect 2
// @calls 007C3CD0
uint32_t sub_007C42D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t t10;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA03D08;
    if (field<uint32_t>(self, 0x4) != 0) {
        sub_007C3CD0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(self, 0x4));
        t10 = field<uint32_t>(self, 0x4);
        --g_00EAF02C;
        free(t10);
        field<uint32_t>(self, 0x4) = 0;
    }
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
    }
}
