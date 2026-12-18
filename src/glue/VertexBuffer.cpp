// ---------------------------------------------------------------------------
// VertexBuffer.cpp - reconstructed glue sources, group "VertexBuffer" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/VertexBuffer.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008A8890 - VertexBuffer__vtable_init_008A8890
// symbol-map: class VertexBuffer, confirmed, thiscall
// installs the VertexBuffer vtable 0xa169dc (constructor/destructor)
// @lift 008A8890
// @this ecx
// @branches 0
// @indirect 0
uint32_t sub_008A8890(uint32_t self)
{
    field<uint32_t>(self, 0x4) = 0;
    gmem<uint32_t>(self) = 0xA169DC;
    field<uint32_t>(self, 0x8) = 0;
    field<uint32_t>(self, 0xc) = 0;
    return self;
}
// 0x008A88B0 - VertexBuffer__vtable_init_008A88B0
// symbol-map: class VertexBuffer, confirmed, thiscall, 4 args
// installs the VertexBuffer vtable 0xa169dc (constructor/destructor)
// @lift 008A88B0
// @this ecx
// @branches 2
// @indirect 2
uint32_t sub_008A88B0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    int64_t _p;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0xA169DC;
    v_m8 = 0;
    if (field<uint32_t>(self, 0x4) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(self, 0x4), 0x8), field<uint32_t>(self, 0x4));
        _p = field<uint32_t>(self, 0xc) * field<uint32_t>(self, 0x8);
        field<uint32_t>(self, 0x4) = 0;
        g_00EC38A8 -= _p;
        field<uint32_t>(self, 0x8) = 0;
        field<uint32_t>(self, 0xc) = 0;
    }
    gmem<uint32_t>(self) = 0xA169E4;
    if ((field<uint8_t>(ebp_unk, 0x8) & 1) != 0) {
        --g_00EAF02C;
        free(self);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return self;
}
// 0x008A8940 - VertexBuffer__vtable_init_008A8940
// symbol-map: class VertexBuffer, confirmed, thiscall
// installs the VertexBuffer vtable 0xa169dc (constructor/destructor)
// @lift 008A8940
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_008A8940(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    int64_t _p;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    g_exceptionList = frame - 12;
    v_m14 = self;
    gmem<uint32_t>(self) = 0xA169DC;
    v_m8 = 0;
    if (field<uint32_t>(self, 0x4) != 0) {
        invoke(field<uint32_t>(field<uint32_t>(self, 0x4), 0x8), field<uint32_t>(self, 0x4));
        _p = field<uint32_t>(self, 0xc) * field<uint32_t>(self, 0x8);
        field<uint32_t>(self, 0x4) = 0;
        g_00EC38A8 -= _p;
        field<uint32_t>(self, 0x8) = 0;
        field<uint32_t>(self, 0xc) = 0;
    }
    gmem<uint32_t>(self) = 0xA169E4;
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return guest_undefined();
}
    }
}
