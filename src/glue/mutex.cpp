// ---------------------------------------------------------------------------
// mutex.cpp - reconstructed glue sources, group "mutex" (18 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/mutex.h"
#include "mkdx/glue/scoped.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x007180D0 - mutex_transaction_007180D0
// symbol-map: likely
// runs a callback under the object mutex at [obj+4]+0x10 with a +0x150 fast-path compare
// @lift 007180D0
// @this ecx
// @branches 1
// @indirect 2
// @calls 006F9D30
uint32_t mutex_transaction_007180D0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    WaitForSingleObject(arg0, arg1);
    ReleaseMutex(field<uint32_t>(field<uint32_t>(a0, 0x4), 0x10), arg0);
    if (field<uint32_t>(field<uint32_t>(a0, 0x4), 0x28) == 0xFFFFFFFF) {
        return a1 & 0xFFFFFF00 | field<uint32_t>(field<uint32_t>(a0, 0x4), 0x150) == a1 & 0xFF;
    }
    return sub_006F9D30(field<uint32_t>(field<uint32_t>(a0, 0x4), 0x28));
}
// 0x007189C0 - mutex__vtable_init_007189C0
// symbol-map: class mutex, confirmed, stdcall, 4 args
// installs the mutex vtable 0xa111e8 (constructor/destructor)
// @lift 007189C0
// @branches 6
// @indirect 10
// @calls 008C69E3
uint32_t sub_007189C0(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t t56;
    uint32_t t59;
    uint32_t t62;
    uint32_t t67;
    uint32_t v_m10 = guest_undefined();
    uint32_t r68;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    g_exceptionList = frame - 12;
    v_m8 = 4;
    WaitForSingleObject(arg0, arg1);
    field<uint8_t>(a0, 0x28) = 1;
    ReleaseMutex(field<uint32_t>(a0, 0x24), arg0);
    if (field<uint8_t>(a0, 0x18) == 0) {
        if (field<uint8_t>(a0, 0x19) == 0) goto L_00718A23;
        WaitForSingleObject(arg0, arg1);
        field<uint8_t>(a0, 0x18) = 1;
    }
    if (field<uint32_t>(a0, 0x12160) != 0) {
        if ((int32_t)field<uint32_t>(a0, 0x12160) >= 0) {
            closesocket(arg0);
        }
        t56 = field<uint32_t>(a0, 0x12160);
        --g_00EAF02C;
        gmem<uint32_t>(t56) = 0xFFFFFFFF;
        free();
    }
    sub_008C69E3(a0 + 0xA110, 0x2014, 4, 0x718C10);
    t59 = field<uint32_t>(a0, 0xa10c);
    field<uint32_t>(a0, 0xa108) = 0xA111E8;
    CloseHandle(t59, field<uint32_t>(a0, 0xa10c));
    if (field<uint32_t>(a0, 0x80fc) != 0) {
        if ((int32_t)field<uint32_t>(a0, 0x80fc) >= 0) {
            closesocket(field<uint32_t>(a0, 0x80fc));
        }
        t62 = field<uint32_t>(a0, 0x80fc);
        --g_00EAF02C;
        gmem<uint32_t>(t62) = 0xFFFFFFFF;
        free(t62);
    }
    v_m8 = 1;
    sub_008C69E3(a0 + 0x9C, 0x2018, 4, 0x718BB0);
    field<uint32_t>(a0, 0x2c) = 0xA111E8;
    CloseHandle(field<uint32_t>(a0, 0x30));
    t67 = field<uint32_t>(a0, 0x24);
    field<uint32_t>(a0, 0x20) = 0xA111E8;
    r68 = CloseHandle(t67, field<uint32_t>(a0, 0x24));
    g_exceptionList = v_m10;
    return r68;
    L_00718A23:;
}
// 0x00718B00 - mutex__member_00718B00
// symbol-map: class mutex, likely, stdcall, 4 args
// member of mutex inferred from its field signature (no role recovered)
// @lift 00718B00
// @branches 6
// @indirect 3
// @calls 0046C070, 006F8390
uint32_t mutex__member_00718B00(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t28;
    uint32_t r29;
    uint32_t edi_unk = guest_undefined();
    uint32_t r30;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a0;
    WaitForSingleObject(arg0, arg1);
    v_m8 = 4;
    goto L_00718B30;
    do {
        if (field<uint8_t>(ebx_unk, 0xffffdff0) != 0) {
            t28 = gmem<uint32_t>(ebx_unk);
            field<uint32_t>(ebp_unk, 0xfffffff8) = gmem<uint32_t>(ebx_unk);
            if (t28 <= 0) goto L_00718B82;
            if ((int32_t)field<uint32_t>(ebx_unk, 0xffffdff8) >= 0) {
                r29 = sub_0046C070();
                if ((uint8_t)r29 == 0) goto L_00718B72;
                r30 = sub_006F8390(field<uint32_t>(ebp_unk, 0xfffffff8), edi_unk, ebx_unk - 0x2000, field<uint32_t>(ebp_unk, 0xfffffff8));
                if ((int32_t)r30 >= 0) goto L_00718B72;
                _errno();
            }
            gmem<uint32_t>(ebx_unk) = 0;
            field<uint32_t>(ebx_unk, 0xffffdffc) = 0x168;
        }
        --field<uint32_t>(ebp_unk, 0xfffffffc);
    } while (field<uint32_t>(ebp_unk, 0xfffffffc) - 1 != 0);
    return ReleaseMutex(field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0xa10c));
    L_00718B30:;
    L_00718B72:;
    L_00718B82:;
}
// 0x00719020 - mutex__member_00719020
// symbol-map: class mutex, likely, thiscall
// member of mutex inferred from its field signature (no role recovered)
// @lift 00719020
// @this ecx
// @branches 10
// @indirect 17
// @calls 00719420, 00718B00, 00719280
uint32_t mutex__member_00719020(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3)
{
    uint32_t esp_after_call60 = guest_undefined();
    uint32_t esp_after_call61 = guest_undefined();
    uint32_t esp_after_call62 = guest_undefined();
    uint32_t esp_after_call67 = guest_undefined();
    uint32_t esp_after_call68 = guest_undefined();
    uint32_t esp_after_call69 = guest_undefined();
    uint32_t t108;
    uint32_t esp_after_call70 = guest_undefined();
    uint32_t esp_after_call71 = guest_undefined();
    uint32_t esp_after_call72 = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t114;
    uint32_t esp_unk = guest_undefined();
    uint32_t t115;
    uint32_t ecx_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t117;
    uint32_t t118;
    uint32_t t120;
    uint32_t t124;
    uint32_t esp_after_call78 = guest_undefined();
    uint32_t esp_after_call79 = guest_undefined();
    uint32_t esp_after_call80 = guest_undefined();
    uint32_t r128;
    uint32_t g_exceptionList;
    g_exceptionList = esp_after_call60 + -16 + 0x28;
    Sleep(self, 1, g_00A57ABC ^ esp_after_call60 + -12, in_edi, in_esi, in_ebx, g_exceptionList, 0x8F5160, 0xFFFFFFFF, a3);
    gmem<uint32_t>(esp_after_call61 + -8 + 0x18) = self + 0x20;
    WaitForSingleObject(field<uint32_t>(self, 0x24), 0xFFFFFFFF);
    gmem<uint32_t>(esp_after_call62 + 0x30) = 0;
    if (field<uint8_t>(self, 0x28) == 0) {
        do {
            sub_00719420(self);
            sub_00718B00(self);
            sub_00719280(self);
            ReleaseMutex(gmem<uint32_t>(self + 0x20 + 4), gmem<uint32_t>(self + 0x20 + 4));
            Sleep(1);
            gmem<uint32_t>(esp_after_call67 + -8 + 0x18) = self + 0x20;
            WaitForSingleObject(field<uint32_t>(self, 0x24), 0xFFFFFFFF);
            gmem<uint32_t>(esp_after_call68 + 0x30) = 0;
        } while (field<uint8_t>(self, 0x28) == 0);
    }
    ReleaseMutex(gmem<uint32_t>(self + 0x20 + 4));
    t108 = field<uint32_t>(self, 0x24);
    gmem<uint32_t>(esp_after_call69 + -8 + 0x28) = self + 0x20;
    WaitForSingleObject(t108, field<uint32_t>(self, 0x24), 0xFFFFFFFF);
    gmem<uint32_t>(esp_after_call70 + 0x30) = 1;
    gmem<uint32_t>(esp_after_call70 + -8 + 0x24) = self + 0x2C;
    WaitForSingleObject(gmem<uint32_t>(self + 0x2C + 4), 0xFFFFFFFF);
    gmem<uint32_t>(esp_after_call71 + 0x18) = self + 0xA108;
    WaitForSingleObject(gmem<uint32_t>(self + 0xA108 + 4), 0xFFFFFFFF);
    gmem<uint8_t>(esp_after_call72 + 0x30) = 3;
    gmem<uint32_t>(esp_after_call72 + 0x10) = 0;
    goto L_00719120;
    do {
        if (field<uint8_t>(ebx_unk, 0xfffffffc) != 0) {
            if (gmem<uint32_t>(ebx_unk) == 3) {
                invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(self)) + 12), eax_unk);
            }
            t114 = field<uint32_t>(ebx_unk, 0x4);
            gmem<uint32_t>(ebx_unk) = 1;
            t115 = gmem<uint32_t>(t114);
            field<uint32_t>(esp_unk, 0x14) = t114;
            if ((int32_t)t115 >= 0) {
                closesocket(ecx_unk);
            }
            gmem<uint32_t>(eax_unk) = 0xFFFFFFFF;
        }
        if (gmem<uint8_t>(edi_unk) != 0) {
            t117 = field<uint32_t>(edi_unk, 0x4);
            gmem<uint8_t>(edi_unk) = 0;
            t118 = gmem<uint32_t>(t117);
            field<uint32_t>(esp_unk, 0x14) = t117;
            if ((int32_t)t118 >= 0) {
                closesocket(ecx_unk);
            }
            gmem<uint32_t>(eax_unk) = 0xFFFFFFFF;
        }
        t120 = field<uint32_t>(esp_unk, 0x10) + 1;
        ++field<uint32_t>(esp_unk, 0x10);
    } while (t120 < 4);
    if ((int32_t)field<uint32_t>(self, 0x12160) >= 0) {
        closesocket(field<uint32_t>(self, 0x12160));
    }
    field<uint32_t>(self, 0x12160) = 0xFFFFFFFF;
    if ((int32_t)field<uint32_t>(self, 0x80fc) >= 0) {
        closesocket(field<uint32_t>(self, 0x80fc));
    }
    t124 = field<uint32_t>(esp_unk, 0x18);
    field<uint32_t>(self, 0x80fc) = 0xFFFFFFFF;
    ReleaseMutex(t124, field<uint32_t>(t124, 0x4));
    ReleaseMutex(gmem<uint32_t>(gmem<uint32_t>(esp_after_call78 + 0x1C) + 4), gmem<uint32_t>(gmem<uint32_t>(esp_after_call78 + 0x1C) + 4));
    r128 = ReleaseMutex(gmem<uint32_t>(gmem<uint32_t>(esp_after_call79 + 0x20) + 4));
    g_exceptionList = gmem<uint32_t>(esp_after_call80 + 0x28);
    return r128;
    L_00719120:;
}
// 0x00805CE0 - mutex_handle_release_00805CE0
// symbol-map: confirmed
// Waits on the object mutex, closes its handle and clears the state bytes.
// @lift 00805CE0
// @branches 0
// @indirect 2
uint32_t mutex_handle_release_00805CE0(uint32_t in_esi)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t r6;
    field<uint8_t>(in_esi, 0x8) = 0;
    field<uint8_t>(in_esi, 0xa) = 0;
    WaitForSingleObject(arg0, arg1);
    r6 = CloseHandle(field<uint32_t>(in_esi, 0x4), arg0);
    field<uint32_t>(in_esi, 0x4) = 0;
    return r6;
}
// 0x00849FB0 - mutex_init_00849FB0
// symbol-map: likely
// Constructs a mutex/exception block (bad_alloc + mutex vtable init) at +0x10..+0x35.
// @lift 00849FB0
// @branches 0
// @indirect 0
// @calls 0084B5E0, 0084BCC0
uint32_t mutex_init_00849FB0(uint32_t in_esi, uint32_t a1, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r7;
    uint32_t t11;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    field<uint32_t>(a0, 0x8) = 0;
    r7 = sub_0084B5E0(g_00A57ABC ^ frame, in_esi, g_exceptionList, 0x8F682A, 0xFFFFFFFF, a1);
    field<uint32_t>(a0, 0x4) = r7;
    gmem<uint32_t>(r7) = r7;
    field<uint32_t>(field<uint32_t>(a0, 0x4), 0x4) = field<uint32_t>(a0, 0x4);
    field<uint32_t>(field<uint32_t>(a0, 0x4), 0x8) = field<uint32_t>(a0, 0x4);
    field<uint8_t>(field<uint32_t>(a0, 0x4), 0x34) = 1;
    t11 = field<uint32_t>(a0, 0x4);
    field<uint8_t>(field<uint32_t>(a0, 0x4), 0x35) = 1;
    v_m8 = 0;
    field<uint32_t>(a0, 0x10) = 0;
    sub_0084BCC0(guest_undefined(), t11, guest_undefined(), guest_undefined(), guest_undefined());
    g_exceptionList = v_m10;
    return a0;
}
// 0x0084A1C0 - mutex__helper_0084A1C0
// symbol-map: likely, cdecl
// helper used only by mutex methods (1/1 named callers)
// @lift 0084A1C0
// @this ecx
// @branches 3
// @indirect 4
// @calls 0084A760
uint32_t sub_0084A1C0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0, uint32_t a1, uint32_t a7, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a12, uint32_t a8)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r24;
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)a2;
    (void)a0;
    (void)a1;
    (void)a7;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a12;
    (void)a8;
    g_exceptionList = frame - 12;
    v_m14 = in_edi + 0x14;
    WaitForSingleObject(arg0, arg1);
    v_m8 = 0;
    if (field<uint32_t>(in_edi, 0x8) != 0) {
        do {
            invoke(field<uint32_t>(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0x28), 0x4));
            if (field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0x28) != 0) {
                invoke(field<uint32_t>(field<uint32_t>(in_edi, 0x4), 0x28), 1);
            }
            sub_0084A760(field<uint32_t>(in_edi, 0x4), in_edi, ebp_unk - 0x14, field<uint32_t>(in_edi, 0x4));
        } while (field<uint32_t>(in_edi, 0x8) != 0);
    }
    r24 = ReleaseMutex(gmem<uint32_t>(in_edi + 0x14 + 4));
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r24;
}
// 0x0084A630 - mutex__vtable_init_0084A630
// symbol-map: class mutex, confirmed, stdcall, 4 args
// installs the mutex vtable 0xa111e8 (constructor/destructor)
// @lift 0084A630
// @this ecx
// @branches 0
// @indirect 3
// @calls 0084A1C0, 0084AAE0
uint32_t sub_0084A630(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m8;
    g_exceptionList = frame - 12;
    v_m8 = 1;
    sub_0084A1C0(self, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), g_00A57ABC ^ frame, in_edi, in_esi, in_ebx, self, g_exceptionList, 0x8F7D4D, 0xFFFFFFFF, a3);
    field<uint32_t>(a0, 0x14) = 0xA111E8;
    CloseHandle(field<uint32_t>(a0, 0x18));
    v_m8 = 2;
    sub_0084AAE0(field<uint32_t>(a0, 0x4), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(a0, 0x4), field<uint32_t>(a0, 0x4));
    free(field<uint32_t>(a0, 0x4), field<uint32_t>(a0, 0x4));
    g_00EAF02C -= 2;
    free(a0);
    g_exceptionList = v_m10;
    return a0;
}
// 0x0084AAE0 - mutex__helper_0084AAE0
// symbol-map: likely, stdcall, 8 args
// helper used only by mutex methods (1/1 named callers)
// @lift 0084AAE0
// @this ecx
// @branches 11
// @indirect 0
// @calls 0084AC80, 0084A760
uint32_t sub_0084AAE0(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a5, uint32_t a0, uint32_t a1)
{
    uint32_t t30;
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t edx_unk = guest_undefined();
    uint32_t a0_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    (void)self;
    (void)a5;
    if (a0 == field<uint32_t>(in_esi, 0x4)) {
        if (a1 != field<uint32_t>(in_esi, 0x4)) goto L_0084AB27;
        sub_0084AC80(in_esi, guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x4));
        field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x4) = field<uint32_t>(in_esi, 0x4);
        field<uint32_t>(in_esi, 0x4) = field<uint32_t>(in_esi, 0x4);
        field<uint32_t>(field<uint32_t>(in_esi, 0x4), 0x8) = field<uint32_t>(in_esi, 0x4);
        t30 = field<uint32_t>(in_esi, 0x4);
        field<uint32_t>(in_esi, 0x8) = 0;
        gmem<uint32_t>(in_edi) = gmem<uint32_t>(t30);
        return in_edi;
    }
    if (a0 != a1) {
        goto L_0084AB30;
        do {
            if (field<uint8_t>(ecx_unk, 0x35) != 0) goto L_0084AB7E;
            if (field<uint8_t>(field<uint32_t>(ecx_unk, 0x8), 0x35) != 0) {
                if (gmem<uint8_t>(gmem<uint32_t>(eax_unk) + 0x35) == 0) {
                    goto L_0084AB50;
                    do {
                    } while (gmem<uint8_t>(gmem<uint32_t>(eax_unk) + 0x35) == 0);
                }
                a0 = ecx_unk;
            } else {
                if (field<uint8_t>(field<uint32_t>(ecx_unk, 0x4), 0x35) == 0) {
                    do {
                        if (ecx_unk != field<uint32_t>(eax_unk, 0x8)) goto L_0084AB7B;
                        a0 = eax_unk;
                    } while (field<uint8_t>(field<uint32_t>(eax_unk, 0x4), 0x35) == 0);
                }
                a0 = eax_unk;
            }
            sub_0084A760(in_esi, frame - 4, edx_unk);
        } while (a0_unk != a1);
    }
    gmem<uint32_t>(edi_unk) = ecx_unk;
    return edi_unk;
    L_0084AB27:;
    L_0084AB30:;
    L_0084AB50:;
    L_0084AB7B:;
    L_0084AB7E:;
}
// 0x0084AC30 - mutex__helper_0084AC30
// symbol-map: likely
// Mutex helper: initializes the +0x35 state; called from the task lock and map exception paths.
// @lift 0084AC30
// @this ecx
// @branches 7
// @indirect 0
uint32_t sub_0084AC30(uint32_t in_eax, uint32_t self)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    (void)self;
    if (gmem<uint8_t>(gmem<uint32_t>(in_eax) + 0x35) == 0) {
        if (gmem<uint8_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 8) + 0x35) == 0) {
            if (gmem<uint8_t>(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 8)) + 0x35) == 0) {
                do {
                } while (gmem<uint8_t>(gmem<uint32_t>(ecx_unk) + 0x35) == 0);
            }
            gmem<uint32_t>(in_eax) = edx_unk;
            return in_eax;
        }
        if (gmem<uint8_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 4) + 0x35) == 0) {
            do {
                if (gmem<uint32_t>(in_eax) != field<uint32_t>(ecx_unk, 0x8)) goto L_0084AC78;
                gmem<uint32_t>(in_eax) = ecx_unk;
            } while (field<uint8_t>(field<uint32_t>(ecx_unk, 0x4), 0x35) == 0);
        }
        gmem<uint32_t>(in_eax) = ecx_unk;
    }
    return in_eax;
    L_0084AC78:;
}
// 0x0084AC80 - mutex__helper_0084AC80
// symbol-map: likely
// Recursive mutex wait helper (calls itself); used by 0084AAE0.
// @lift 0084AC80
// @this ecx
// @branches 3
// @indirect 2
// @calls 0084AC80
uint32_t sub_0084AC80(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t ebp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t t15;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    v_m8 = self;
    if (field<uint8_t>(a0, 0x35) == 0) {
        goto L_0084ACA0;
        do {
            sub_0084AC80(field<uint32_t>(ebp_unk, 0xfffffffc), guest_undefined(), guest_undefined(), guest_undefined(), guest_undefined(), field<uint32_t>(edi_unk, 0x8));
            if (field<uint32_t>(esi_unk, 0x20) >= 0x10) {
                t15 = field<uint32_t>(esi_unk, 0xc);
                --g_00EAF02C;
                free(t15, t15);
            }
            --g_00EAF02C;
            field<uint32_t>(esi_unk, 0x20) = 15;
            field<uint32_t>(esi_unk, 0x1c) = 0;
            field<uint8_t>(esi_unk, 0xc) = 0;
            free(esi_unk);
        } while (field<uint8_t>(edi_unk, 0x35) == 0);
    }
    return guest_undefined();
    L_0084ACA0:;
}
// 0x0084BCC0 - mutex__vtable_init_0084BCC0
// symbol-map: class mutex, confirmed, cdecl
// installs the mutex vtable 0xa111e8 (constructor/destructor)
// @lift 0084BCC0
// @this ecx
// @branches 1
// @indirect 3
// @calls 008B2E9C, 008C6E44
uint32_t sub_0084BCC0(uint32_t in_eax, uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t arg2 = guest_undefined();
    uint32_t r16;
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t r18;
    uint32_t r17;
    uint32_t esi_unk = guest_undefined();
    uint32_t v_m8;
    uint32_t v_m1C;
    uint32_t v_m10;
    uint32_t v_mC;
    (void)self;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    gmem<uint32_t>(in_eax) = 0xA111E8;
    field<uint32_t>(in_eax, 0x4) = 0;
    r16 = CreateMutexW(arg0, arg1, arg2);
    field<uint32_t>(in_eax, 0x4) = r16;
    if (r16 == 0) {
        r17 = sub_008B2E9C();
        r18 = GetLastError();
        v_m8 = 0xA111D0;
        imp__0exception_std_QAE_ABQBD_Z_5767(frame - 0x18, frame - 4);
        v_m1C = 0x944814;
        v_m10 = r18;
        v_mC = r17;
        sub_008C6E44(frame - 0x18, frame - 0x18, 0xA32764);
    }
    return esi_unk;
}
// 0x0084BD30 - mutex__vtable_init_0084BD30
// symbol-map: class mutex, confirmed, thiscall, 4 args
// installs the mutex vtable 0xa111e8 (constructor/destructor)
// @lift 0084BD30
// @this ecx
// @branches 1
// @indirect 2
uint32_t sub_0084BD30(uint32_t self, uint32_t in_esi, uint32_t a2, uint32_t a0)
{
    uint32_t arg0 = guest_undefined();
    (void)in_esi;
    (void)a2;
    gmem<uint32_t>(self) = 0xA111E8;
    CloseHandle(self, arg0);
    if ((a0 & 1) != 0) {
        --g_00EAF02C;
        free();
    }
    return self;
}
// 0x0084BD70 - mutex__vtable_init_0084BD70
// symbol-map: class mutex, confirmed, thiscall
// installs the mutex vtable 0xa111e8 (constructor/destructor)
// @lift 0084BD70
// @this ecx
// @branches 0
// @indirect 1
uint32_t sub_0084BD70(uint32_t self)
{
    uint32_t arg0 = guest_undefined();
    gmem<uint32_t>(self) = 0xA111E8;
    return CloseHandle(self, arg0);
}
// 0x00852DC0 - mutex__vtable_init_00852DC0
// symbol-map: class mutex, confirmed, thiscall
// installs the mutex vtable 0xa111e8 (constructor/destructor)
// @lift 00852DC0
// @this ecx
// @branches 2
// @indirect 3
// @calls 00850560
uint32_t sub_00852DC0(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t arg0 = guest_undefined();
    uint32_t t25;
    uint32_t t27;
    uint32_t v_m10 = guest_undefined();
    uint32_t g_exceptionList;
    uint32_t v_m14;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    g_exceptionList = frame - 12;
    v_m14 = self;
    v_m8 = 1;
    field<uint32_t>(self, 0x140) = 0xA111E8;
    CloseHandle(self, arg0);
    sub_00850560(self + 0x40);
    if (field<uint32_t>(self, 0x30) >= 0x10) {
        t25 = field<uint32_t>(self, 0x1c);
        --g_00EAF02C;
        free(t25, t25);
    }
    field<uint32_t>(self, 0x30) = 15;
    field<uint32_t>(self, 0x2c) = 0;
    field<uint8_t>(self, 0x1c) = 0;
    if (field<uint32_t>(self, 0x14) >= 0x10) {
        t27 = gmem<uint32_t>(self);
        --g_00EAF02C;
        free(t27);
    }
    field<uint32_t>(self, 0x14) = 15;
    field<uint32_t>(self, 0x10) = 0;
    gmem<uint8_t>(self) = 0;
    g_exceptionList = v_m10;
    return guest_undefined();
}
// 0x00852E70 - mutex__vtable_init_00852E70
// symbol-map: class mutex, confirmed, thiscall, 4 args
// installs the mutex vtable 0xa111e8 (constructor/destructor)
// @lift 00852E70
// @this ecx
// @branches 4
// @indirect 4
// @calls 008534D0
uint32_t sub_00852E70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t r25;
    uint32_t g_exceptionList;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    g_exceptionList = frame - 12;
    v_m8 = 0;
    do {
        WaitForSingleObject(arg0, arg1);
        ReleaseMutex(gmem<uint32_t>(gmem<uint32_t>(a0 + edi_unk * 4) + 0x268C), arg0);
    } while (edi_unk + 1 < 0x14);
    g_00EAF504 = 1;
    do {
        sub_008534D0();
    } while (edi_unk + 1 < 0x14);
    do {
        if (gmem<uint32_t>(a0 + esi_unk * 4) != 0) {
            invoke(gmem<uint32_t>(gmem<uint32_t>(ecx_unk)), 1);
        }
    } while (esi_unk + 1 < 0x14);
    field<uint32_t>(a0, 0x50) = 0xA111E8;
    r25 = CloseHandle(field<uint32_t>(a0, 0x54));
    g_exceptionList = field<uint32_t>(ebp_unk, 0xfffffff4);
    return r25;
}
// 0x008B2E9C - mutex__helper_008B2E9C
// symbol-map: likely, cdecl
// helper used only by mutex methods (1/1 named callers)
// @lift 008B2E9C
// @branches 0
// @indirect 0
uint32_t sub_008B2E9C()
{
    return 0xA57160;
}
// 0x00942D30 - mutex__vtable_init_00942D30
// symbol-map: class mutex, confirmed, cdecl
// installs the mutex vtable 0xa111e8 (constructor/destructor)
// @lift 00942D30
// @branches 0
// @indirect 1
uint32_t sub_00942D30()
{
    uint32_t arg0 = guest_undefined();
    g_00EC2210 = 0xA111E8;
    return CloseHandle(arg0);
}
    }
}
