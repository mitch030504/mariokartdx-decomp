// ---------------------------------------------------------------------------
// TextureProducer.cpp - reconstructed glue sources, group "TextureProducer" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/TextureProducer.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0088CA50 - TextureProducer__vtable_init_0088CA50
// symbol-map: class TextureProducer, confirmed, cdecl
// installs the TextureProducer vtable 0xa1498c (constructor/destructor)
// @lift 0088CA50
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_0088CA50(uint32_t self)
{
    gmem<uint32_t>(self) = 0xA1498C;
    return guest_undefined();
}
// 0x0088CA60 - TextureProducer__vtable_init_0088CA60
// symbol-map: class TextureProducer, confirmed, thiscall, 4 args
// installs the TextureProducer vtable 0xa1498c (constructor/destructor)
// @lift 0088CA60
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_0088CA60(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA1498C;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    return self;
}
// 0x0088CCF0 - TextureProducer__vtable_init_0088CCF0
// symbol-map: class TextureProducer, confirmed, stdcall, 4 args
// installs the TextureProducer vtable 0xa1498c (constructor/destructor)
// @lift 0088CCF0
// @this ecx
// @branches 0
// @indirect 2
// @calls 008869C0, 0088D2B0, 0088D3A0
uint32_t sub_0088CCF0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t t12;
    uint32_t t15;
    uint32_t v_m10 = guest_undefined();
    uint32_t r16;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    uint32_t v_m14;
    g_exceptionList = frame - 12;
    v_m8 = 3;
    sub_008869C0(self, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, self, g_exceptionList, 0x8F643D, 0xFFFFFFFF, a3);
    v_m8 = 2;
    sub_0088D2B0();
    v_m14 = a0 + 0x10;
    v_m8 = 4;
    sub_0088D3A0(a0 + 0x10);
    t12 = field<uint32_t>(a0, 0x10);
    --g_00EAF02C;
    free(t12);
    v_m14 = a0 + 4;
    v_m8 = 5;
    sub_0088D3A0(a0 + 4);
    t15 = field<uint32_t>(a0, 0x4);
    --g_00EAF02C;
    r16 = free(t15);
    gmem<uint32_t>(a0) = 0xA1498C;
    g_exceptionList = v_m10;
    return r16;
}
// 0x0088FD90 - TextureProducer__vtable_init_0088FD90
// symbol-map: class TextureProducer, confirmed, cdecl
// installs the TextureProducer vtable 0xa1498c (constructor/destructor)
// @lift 0088FD90
// @branches 0
// @indirect 0
uint32_t sub_0088FD90(uint32_t in_eax)
{
    gmem<uint32_t>(in_eax) = 0xA1498C;
    return in_eax;
}
    }
}
