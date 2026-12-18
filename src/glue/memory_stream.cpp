// ---------------------------------------------------------------------------
// memory_stream.cpp - reconstructed glue sources, group "memory_stream" (9 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/memory_stream.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x0089A230 - helper_memory_stream_0089A230
// symbol-map: class memory_stream, likely, cdecl
// helper in the memory_stream call-graph cluster
// @lift 0089A230
// @this ecx
// @branches 1
// @indirect 0
// @calls 0089A260
uint32_t helper_memory_stream_0089A230(uint32_t self, uint32_t d0, uint32_t in_esi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a6, uint32_t a3)
{
    uint32_t v_m8;
    (void)self;
    (void)a2;
    (void)a0;
    (void)a1;
    (void)a6;
    (void)a3;
    v_m8 = 0;
    if (field<uint32_t>(d0, 0x14) < 8) goto L_0089A245;
    L_0089A245:;
    sub_0089A260();
    return in_esi;
}
// 0x008B27C0 - memory_stream__dtor_00A17668
// symbol-map: class memory_stream, confirmed, thiscall, 4 args
// vtable slot 0 of memory_stream (RTTI vftable 0xa17668)
// @lift 008B27C0
// @this ecx
// @branches 2
// @indirect 2
uint32_t memory_stream__dtor_00A17668(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA17668;
    if (field<uint32_t>(self, 0x4) != 0) {
        --g_00EAF02C;
        free(self);
    }
    field<uint32_t>(self, 0x4) = 0;
    field<uint32_t>(self, 0x8) = 0;
    field<uint32_t>(self, 0xc) = 0;
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free();
    }
    return self;
}
// 0x008B2820 - memory_stream__vtable_init_008B2820
// symbol-map: class memory_stream, confirmed, thiscall
// installs the memory_stream vtable 0xa17668 (constructor/destructor)
// @lift 008B2820
// @this ecx
// @branches 1
// @indirect 1
uint32_t sub_008B2820(uint32_t self, uint32_t in_esi)
{
    (void)in_esi;
    gmem<uint32_t>(self) = 0xA17668;
    if (field<uint32_t>(self, 0x4) != 0) {
        --g_00EAF02C;
        free(self);
    }
    field<uint32_t>(self, 0x4) = 0;
    field<uint32_t>(self, 0x8) = 0;
    field<uint32_t>(self, 0xc) = 0;
    return guest_undefined();
}
// 0x008B2860 - memory_stream__vslot2_00A17668
// symbol-map: class memory_stream, confirmed, thiscall, 4 args
// vtable slot 2 of memory_stream (RTTI vftable 0xa17668)
// @lift 008B2860
// @this ecx
// @branches 1
// @indirect 3
uint32_t memory_stream__vslot2_00A17668(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    (void)in_esi;
    (void)a2;
    if (field<uint32_t>(a0, 0x14) < 0x10) goto L_008B2871;
    L_008B2871:;
    fopen_s(self);
    fwrite(a0);
    return fclose(a0);
}
// 0x008B28B0 - memory_stream__dtor_delete_00A17668
// symbol-map: class memory_stream, confirmed, thiscall, 4 args
// vtable slot 1 of memory_stream (RTTI vftable 0xa17668)
// @lift 008B28B0
// @this ecx
// @branches 1
// @indirect 2
// @calls 0089A230, 008C68A1
uint32_t memory_stream__dtor_delete_00A17668(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r16;
    uint32_t v_m1C = guest_undefined();
    uint32_t v_m30 = guest_undefined();
    uint32_t t18;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)a2;
    (void)a0;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    r16 = sub_0089A230(self, g_00A57ABC ^ frame, in_edi, in_esi);
    v_m8 = 0;
    invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 8), r16);
    if (v_m1C >= 0x10) {
        t18 = v_m30;
        --g_00EAF02C;
        free(t18, t18);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
}
// 0x008B2930 - memory_stream__vslot4_00A17668
// symbol-map: class memory_stream, confirmed, thiscall, 4 args
// vtable slot 4 of memory_stream (RTTI vftable 0xa17668)
// @lift 008B2930
// @this ecx
// @branches 3
// @indirect 6
// @calls 0042FA00
uint32_t memory_stream__vslot4_00A17668(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t r22;
    uint32_t eax_unk = guest_undefined();
    uint32_t r24;
    uint32_t r28;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    if (field<uint32_t>(a0, 0x14) < 0x10) goto L_008B2941;
    L_008B2941:;
    r22 = fopen_s(self);
    if (r22 != 0) {
        L_008B2958:;
        return eax_unk & 0xFFFFFF00;
    }
    if (a0 == 0) goto L_008B2958;
    fseek();
    r24 = ftell(a0);
    fseek();
    sub_0042FA00();
    fread(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), r24, 1, a0);
    r28 = fclose(a0);
    return r28 & 0xFFFFFF00 | 1;
}
// 0x008B29C0 - memory_stream__vslot3_00A17668
// symbol-map: class memory_stream, confirmed, thiscall, 4 args
// vtable slot 3 of memory_stream (RTTI vftable 0xa17668)
// @lift 008B29C0
// @this ecx
// @branches 1
// @indirect 2
// @calls 0089A230, 008C68A1
uint32_t memory_stream__vslot3_00A17668(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r16;
    uint32_t v_m1C = guest_undefined();
    uint32_t v_m30 = guest_undefined();
    uint32_t t18;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)a3;
    (void)a0;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    r16 = sub_0089A230(self, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    v_m8 = 0;
    invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 0x10), r16);
    if (v_m1C >= 0x10) {
        t18 = v_m30;
        --g_00EAF02C;
        free(t18, t18);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
}
// 0x008B2A50 - memory_stream__vslot6_00A17668
// symbol-map: class memory_stream, confirmed, thiscall, 4 args
// vtable slot 6 of memory_stream (RTTI vftable 0xa17668)
// @lift 008B2A50
// @this ecx
// @branches 3
// @indirect 6
// @calls 0042FA00
uint32_t memory_stream__vslot6_00A17668(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a4, uint32_t a0)
{
    uint32_t r25;
    uint32_t eax_unk = guest_undefined();
    uint32_t r27;
    uint32_t t32;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a4;
    if (field<uint32_t>(a0, 0x14) < 0x10) goto L_008B2A61;
    L_008B2A61:;
    r25 = fopen_s(self);
    if (r25 != 0) {
        L_008B2A78:;
        return eax_unk & 0xFFFFFF00;
    }
    if (a0 == 0) goto L_008B2A78;
    fseek();
    r27 = ftell(a0);
    fseek();
    sub_0042FA00();
    fread(field<uint32_t>(self, 0x4), field<uint32_t>(self, 0x4), r27, 1, a0);
    fclose(a0);
    t32 = field<uint32_t>(self, 0x4);
    gmem<uint8_t>(r27 + field<uint32_t>(self, 0x4) * 1) = 0;
    return t32 & 0xFFFFFF00 | 1;
}
// 0x008B2AF0 - memory_stream__vslot5_00A17668
// symbol-map: class memory_stream, confirmed, thiscall, 4 args
// vtable slot 5 of memory_stream (RTTI vftable 0xa17668)
// @lift 008B2AF0
// @this ecx
// @branches 1
// @indirect 2
// @calls 0089A230, 008C68A1
uint32_t memory_stream__vslot5_00A17668(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r16;
    uint32_t v_m1C = guest_undefined();
    uint32_t v_m30 = guest_undefined();
    uint32_t t18;
    uint32_t ebp_unk = guest_undefined();
    uint32_t v_m14;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)a3;
    (void)a0;
    v_m14 = g_00A57ABC ^ frame;
    g_exceptionList = frame - 12;
    r16 = sub_0089A230(self, g_00A57ABC ^ frame, in_edi, in_esi, in_ebx);
    v_m8 = 0;
    invoke(gmem<uint32_t>(gmem<uint32_t>(self) + 0x18), r16);
    if (v_m1C >= 0x10) {
        t18 = v_m30;
        --g_00EAF02C;
        free(t18, t18);
    }
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return sub_008C68A1(field<uint32_t>(ebp_unk, 0xfffffff0) ^ ebp_unk);
}
    }
}
