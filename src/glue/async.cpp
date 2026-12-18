// ---------------------------------------------------------------------------
// async.cpp - reconstructed glue sources, group "async" (3 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/async.h"
#include "mkdx/crt_compat.h"
#include "mkdx/audio/audio.h"
namespace mkdx {
    namespace glue {
// 0x008D9980 - async_file_worker_thread_008D9980
// symbol-map: likely
// worker thread for the async file queue at [0xEAFB20]: waits on the queue event, then services
//   requests with SetFilePointer/ReadFile/CloseHandle
// @lift 008D9980
// @branches 31
// @indirect 13
// @calls 008D9F10
uint32_t async_file_worker_thread_008D9980(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2)
{
    uint32_t esp_after_call42 = guest_undefined();
    uint32_t frame = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(__builtin_frame_address(0)));
    uint32_t ebp_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t _jt;
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r99;
    uint32_t eax_unk = guest_undefined();
    uint32_t r103;
    uint32_t c = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t111;
    uint32_t t110;
    uint32_t esp_unk = guest_undefined();
    uint32_t r119;
    uint32_t t122;
    gmem<uint32_t>(esp_after_call42 + -24 + 0x20) = g_00EAFB20;
    gmem<uint32_t>(esp_after_call42 + -24 + 0x24) = g_00EAFB20 + 0x1C;
    WaitForSingleObject(field<uint32_t>(g_00EAFB20, 0x1c), 0xFFFFFFFF, in_edi, in_esi, frame, in_ebx, a2);
    if (field<uint8_t>(g_00EAFB20, 0x30) == 0) {
        goto L_008D99C0;
        do {
            if (field<uint32_t>(ebp_unk, 0xc) != field<uint32_t>(ebp_unk, 0x10)) {
                do {
                    if (g_00EAFB1C == 0) {
                        if (ecx_unk > 3) goto L_008D9BBE;
                        _jt = gmem<uint32_t>(ecx_unk * 4 + 0x8D9C0C);
                        if (_jt != 0x8D99FF) {
                            if (_jt == 0x8D9A1C) goto L_008D9A1C;
                            if (_jt == 0x8D9A3E) goto L_008D9A3E;
                            if (_jt == 0x8D9A73) goto L_008D9A73;
                            if (_jt == 0x8D9ABC) goto L_008D9ABC;
                            if (_jt == 0x8D9AD1) goto L_008D9AD1;
                            if (_jt == 0x8D9B0C) goto L_008D9B0C;
                            if (_jt == 0x8D9B57) goto L_008D9B57;
    return invoke(_jt);
                        }
                        r99 = invoke(gmem<uint32_t>(edx_unk), field<uint32_t>(esi_unk, 0x10));
                        if (r99 != 0) {
                            field<uint32_t>(esi_unk, 0x18) = eax_unk;
                            goto L_008D9BBC;
                            L_008D9A1C:;
                            invoke(field<uint32_t>(edx_unk, 0x4), field<uint32_t>(esi_unk, 0x10));
                            goto L_008D9BBE;
                            L_008D9A3E:;
                            invoke(field<uint32_t>(edx_unk, 0xc), field<uint32_t>(esi_unk, 0x14), field<uint32_t>(esi_unk, 0x18), field<uint32_t>(esi_unk, 0x10));
                            if (field<uint32_t>(esi_unk, 0x20) != 0) {
                                gmem<uint32_t>(ecx_unk) = eax_unk;
                                field<uint32_t>(ecx_unk, 0x4) = 0;
                            }
                            goto L_008D9BBE;
                            L_008D9A73:;
                            r103 = invoke(field<uint32_t>(edx_unk, 0x8), field<uint32_t>(esi_unk, 0x10), field<uint32_t>(esi_unk, 0x18));
                            if ((uint8_t)r103 == 0) goto L_008D9AA2;
                            if (field<uint32_t>(esi_unk, 0x24) == 0) goto L_008D9BBC;
                            gmem<uint32_t>(eax_unk) = field<uint32_t>(esi_unk, 0x18);
                            field<uint32_t>(eax_unk, 0x4) = field<uint32_t>(esi_unk, 0x1c);
                            goto L_008D9BBC;
                        }
                    } else {
                        if (ecx_unk > 3) goto L_008D9BBE;
                        _jt = gmem<uint32_t>(ecx_unk * 4 + 0x8D9C1C);
                        if (_jt == 0x8D9ABC) goto L_008D9ABC;
                        if (_jt == 0x8D9AD1) goto L_008D9AD1;
                        if (_jt == 0x8D9B0C) {
                            if (_jt == 0x8D9B57) goto L_008D9B57;
    return invoke(_jt);
                            L_008D9ABC:;
                            sub_008D9F10(field<uint32_t>(esi_unk, 0x10), field<uint32_t>(esi_unk, 0x10), field<uint32_t>(esi_unk, 0x18));
                            goto L_008D9BBE;
                            L_008D9AD1:;
                            if (gmem<uint32_t>(field<uint32_t>(g_00EAFB14, 0x8) + (c << field<uint32_t>(esi_unk, 0x10)) * 1 + 4) == 0) {
                                goto L_008D9BBE;
                            }
                            CloseHandle(gmem<uint32_t>(field<uint32_t>(g_00EAFB14, 0x8) + edi_unk * 1));
                            gmem<uint32_t>(field<uint32_t>(g_00EAFB14, 0x8) + edi_unk * 1 + 4) = 0;
                        } else {
                            if (field<uint32_t>(esi_unk, 0x1c) > 0) {
                                goto L_008D9BBE;
                            }
                            t110 = (c << field<uint32_t>(esi_unk, 0x10)) + field<uint32_t>(g_00EAFB14, 0x8);
                            t111 = field<uint32_t>(esi_unk, 0x14);
                            gmem<uint32_t>(esp_after_call0 + -12 + 0x20) = 0;
                            ReadFile(t111, gmem<uint32_t>(t110), t111, ecx_unk, esp_after_call0 + -4 + 0x18, 0);
                            if (edi_unk == 0) goto L_008D9BBC;
                            gmem<uint32_t>(edi_unk) = field<uint32_t>(esp_unk, 0x14);
                            field<uint32_t>(edi_unk, 0x4) = 0;
                            goto L_008D9BBC;
                            L_008D9B57:;
                            field<uint32_t>(esp_unk, 0x10) = field<uint32_t>(esi_unk, 0x1c);
                            if (field<uint32_t>(esi_unk, 0x20) == 0) {
                                if (ecx_unk - 1 != 0) {
                                    if (ecx_unk - 1 != 0) goto L_008D9BA1;
                                    goto L_008D9B9B;
                                }
                            }
                            L_008D9B9B:;
                            SetFilePointer();
                            L_008D9BA1:;
                            if (ebp_unk != 0) {
                                r119 = SetFilePointer(gmem<uint32_t>(edi_unk), 0, 0, 1);
                                gmem<uint32_t>(ebp_unk) = r119;
                                field<uint32_t>(ebp_unk, 0x4) = 0;
                            }
                        }
                    }
                    if (field<uint32_t>(esi_unk, 0x8) != 0) {
                        invoke(field<uint32_t>(esi_unk, 0x8), eax_unk, field<uint32_t>(esi_unk, 0xc));
                    }
                    field<uint32_t>(esi_unk, 0x4) = 0;
                    t122 = ecx_unk - ecx_unk & field<uint32_t>(ebp_unk, 0x10) + 1;
                    field<uint32_t>(ebp_unk, 0x10) = ecx_unk - ecx_unk & field<uint32_t>(ebp_unk, 0x10) + 1;
                } while (field<uint32_t>(ebp_unk, 0xc) != t122);
            }
            WaitForSingleObject(gmem<uint32_t>(esi_unk), 0xFFFFFFFF);
        } while (field<uint8_t>(ebp_unk, 0x30) == 0);
    }
    return 0;
    L_008D99C0:;
    L_008D9AA2:;
    L_008D9B0C:;
    L_008D9BBC:;
    L_008D9BBE:;
}
// 0x008D9E30 - async_file_slot_alloc_008D9E30
// symbol-map: confirmed
// allocates a free slot in the async-file table at 0xEAFB14, reclaiming entries whose handle is
//   closed
// @lift 008D9E30
// @branches 7
// @indirect 3
uint32_t async_file_slot_alloc_008D9E30(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t ebx_unk = guest_undefined();
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t v_mC;
    uint32_t v_m4;
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a0;
    v_mC = g_00EAFB14;
    v_m4 = g_00EAFB14 + 4;
    if (field<uint32_t>(g_00EAFB14, 0x4) > 0) {
        v_m8 = g_00EAFB14 + 8;
        goto L_008D9E60;
        do {
            if (gmem<uint32_t>(field<uint32_t>(g_00EAFB14, 0x8) + ebx_unk * 1 + 4) == 0) {
                if (g_00EAFB14 + 12 != 0) {
                    WaitForSingleObject(field<uint32_t>(g_00EAFB14, 0xc), arg0, arg1);
                }
                if (gmem<uint32_t>(field<uint32_t>(g_00EAFB14, 0x8) + ebx_unk * 1 + 4) == 0) goto L_008D9EAC;
                if (g_00EAFB14 + 12 == 0) goto L_008D9E95;
                ReleaseMutex(arg0);
            }
        } while (ebp_unk + 1 < field<uint32_t>(g_00EAFB14, 0x4));
    }
    return eax_unk | 0xFFFFFFFF;
    L_008D9EAC:;
    gmem<uint32_t>(field<uint32_t>(g_00EAFB14, 0x8) + ebx_unk * 1 + 4) = 1;
    if (g_00EAFB14 + 12 != 0) {
        ReleaseMutex(field<uint32_t>(g_00EAFB14, 0xc), arg0);
    }
    return ebp_unk;
    L_008D9E60:;
    L_008D9E95:;
}
// 0x008D9F10 - async_file_open_008D9F10
// symbol-map: confirmed
// opens a file for the async loader: allocates a slot, CreateFileA with read/overlapped flags,
//   gets the file size and stores handle/size in the slot
// @lift 008D9F10
// @this ecx
// @branches 2
// @indirect 2
// @calls 008D9E30
uint32_t async_file_open_008D9F10(uint32_t self, uint32_t in_esi, uint32_t in_edi, uint32_t a0, uint32_t a1)
{
    uint32_t r19;
    uint32_t esp_unk = guest_undefined();
    uint32_t r20;
    uint32_t edi_unk = guest_undefined();
    uint32_t c = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t t22;
    uint32_t t23;
    uint32_t r24;
    (void)self;
    (void)a0;
    (void)a1;
    r19 = sub_008D9E30(in_edi);
    if ((int32_t)r19 < 0) {
        return 0x80000005;
    }
    r20 = CreateFileA(field<uint32_t>(esp_unk, 0x8), 0x80000000, 1, 0, 3, 0x80, 0);
    if (r20 == 0xFFFFFFFF) {
        gmem<uint32_t>(field<uint32_t>(g_00EAFB14, 0x8) + (edi_unk + edi_unk) * 8 + 4) = 0;
        return 0x80000003;
    }
    t22 = field<uint32_t>(esp_unk, 0xc);
    t23 = (c << edi_unk) + field<uint32_t>(g_00EAFB14, 0x8);
    gmem<uint32_t>((c << edi_unk) + field<uint32_t>(g_00EAFB14, 0x8)) = eax_unk;
    gmem<uint32_t>(t22) = edi_unk;
    r24 = GetFileSize(g_00EAFB14, gmem<uint32_t>(t23), 0, in_esi);
    field<uint32_t>(t23, 0x8) = r24;
    field<uint32_t>(t23, 0xc) = 0;
    return 0;
}
    }
}
