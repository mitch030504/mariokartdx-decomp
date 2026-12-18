// ---------------------------------------------------------------------------
// _Locimp.cpp - reconstructed glue sources, group "_Locimp" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/Locimp.h"
#include "mkdx/glue/runtime_error.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0074F700 - _Locimp__vtable_init_0074F700
// symbol-map: class _Locimp, confirmed, thiscall, 4 args
// installs the _Locimp vtable 0x94473c (constructor/destructor)
// @lift 0074F700
// @this ecx
// @branches 2
// @indirect 2
// @calls 008B30AF
uint32_t sub_0074F700(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0x94473C;
    v_m8 = 1;
    sub_008B30AF(self, self, g_00A57ABC ^ frame, in_edi, in_esi, self, g_exceptionList, 0x8F3A33, 0xFFFFFFFF, a3);
    if (field<uint32_t>(self, 0x18) != 0) {
        free(field<uint32_t>(self, 0x18));
    }
    field<uint32_t>(self, 0x18) = 0;
    gmem<uint32_t>(self) = 0x944734;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return self;
}
// 0x0074F800 - _Locimp__vtable_init_0074F800
// symbol-map: class _Locimp, confirmed, stdcall, 4 args
// installs the _Locimp vtable 0x94473c (constructor/destructor)
// @lift 0074F800
// @branches 1
// @indirect 0
// @calls 0074F790, 008B420E
uint32_t sub_0074F800(uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t16;
    uint32_t eax_unk = guest_undefined();
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)in_esi;
    (void)a2;
    g_exceptionList = frame - 12;
    field<uint32_t>(a0, 0x4) = 1;
    v_m8 = 0;
    gmem<uint32_t>(a0) = 0x94473C;
    field<uint32_t>(a0, 0x8) = 0;
    t16 = field<uint32_t>(in_edi, 0xc);
    field<uint32_t>(a0, 0xc) = field<uint32_t>(in_edi, 0xc);
    field<uint32_t>(a0, 0x10) = field<uint32_t>(in_edi, 0x10);
    field<uint8_t>(a0, 0x14) = (uint8_t)(t16 & 0xFFFFFF00 | field<uint8_t>(in_edi, 0x14) & 0xFF);
    if (field<uint32_t>(in_edi, 0x18) != 0) goto L_0074F857;
    L_0074F857:;
    field<uint32_t>(a0, 0x18) = 0;
    gmem<uint8_t>(a0 + 0x18 + 4) = 0;
    sub_0074F790(a0 + 0x18, eax_unk);
    v_m8 = 1;
    sub_008B420E(a0, in_edi);
    g_exceptionList = v_m10;
    return a0;
}
// 0x00772AC0 - _Locimp__vtable_init_00772AC0
// symbol-map: class _Locimp, confirmed, thiscall, 4 args
// installs the _Locimp vtable 0x94473c (constructor/destructor)
// @lift 00772AC0
// @this ecx
// @branches 0
// @indirect 0
// @calls 0074F790
uint32_t sub_00772AC0(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    field<uint8_t>(self, 0x14) = (uint8_t)(self & 0xFFFFFF00 | a0 & 0xFF);
    field<uint32_t>(self, 0x4) = 1;
    gmem<uint32_t>(self) = 0x94473C;
    field<uint32_t>(self, 0x8) = 0;
    field<uint32_t>(self, 0xc) = 0;
    field<uint32_t>(self, 0x10) = 0;
    field<uint32_t>(self, 0x18) = 0;
    gmem<uint8_t>(self + 0x18 + 4) = 0;
    sub_0074F790(self + 0x18, 0x9B0DE4, in_esi, a2);
    return self;
}
// 0x00772B00 - _Locimp__vtable_init_00772B00
// symbol-map: class _Locimp, confirmed, stdcall, 4 args
// installs the _Locimp vtable 0x94473c (constructor/destructor)
// @lift 00772B00
// @branches 7
// @indirect 0
// @calls 00830CA0, 0074F790, 008B31C5, 008B2F71, 008B4313, 008B2C90, 008B3FA0, 00429A60
uint32_t sub_00772B00(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r25;
    uint32_t esi_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    uint32_t v_m34;
    uint32_t v_m30;
    uint32_t v_m2C;
    uint32_t v_m28;
    uint32_t v_m24;
    uint32_t v_m20;
    uint32_t v_m1C;
    uint32_t v_m18;
    (void)a3;
    g_exceptionList = frame - 12;
    v_m14 = frame - 72;
    r25 = sub_00830CA0(0x20, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    if (r25 == 0) {
        field<uint32_t>(esi_unk, 0x4) = 1;
        gmem<uint32_t>(esi_unk) = 0x94473C;
        field<uint32_t>(esi_unk, 0x8) = 0;
        field<uint32_t>(esi_unk, 0xc) = 0;
        field<uint32_t>(esi_unk, 0x10) = 0;
        field<uint8_t>(esi_unk, 0x14) = 0;
        field<uint32_t>(esi_unk, 0x18) = 0;
        gmem<uint8_t>(esi_unk + 0x18 + 4) = 0;
        sub_0074F790(esi_unk + 0x18, 0x9B0DE4);
    }
    gmem<uint32_t>(a0) = esi_unk;
    v_m8 = 0;
    sub_008B31C5();
    sub_008B2F71(frame - 0x34, 0);
    v_m34 = 0;
    v_m30 = 0;
    v_m2C = 0;
    v_m28 = 0;
    v_m24 = 0;
    v_m20 = 0;
    v_m1C = 0;
    v_m18 = 0;
    v_m8 = 5;
    sub_008B4313(frame - 0x34, 0x3F, 0x9BA8C8);
    v_m8 = 6;
    if (0) goto L_00772BBF;
    L_00772BBF:;
    L_00772BC4:;
    if ((uint8_t)(edx_unk & 0xFFFFFF00 | gmem<uint8_t>(eax_unk) & 0xFF) != gmem<uint8_t>(ecx_unk)) {
        if ((uint8_t)edx_unk != 0) {
            if ((uint8_t)(edx_unk & 0xFFFFFF00 | field<uint8_t>(eax_unk, 0x1) & 0xFF) != field<uint8_t>(ecx_unk, 0x1)) goto L_00772BE4;
            if ((uint8_t)edx_unk != 0) goto L_00772BC4;
        }
    }
    if (eax_unk == 0) {
        sub_008B2C90(guest_undefined(), guest_undefined(), 0x99F680);
    }
    sub_008B3FA0(gmem<uint32_t>(a0), ebp_unk - 0x34, 0x3F, gmem<uint32_t>(a0), 0);
    field<uint8_t>(ebp_unk, 0xfffffffc) = 0;
    sub_00429A60(ebp_unk - 0x34);
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return a0;
    L_00772BE4:;
}
    }
}
