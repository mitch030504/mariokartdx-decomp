// ---------------------------------------------------------------------------
// serial.cpp - reconstructed glue sources, group "serial" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/serial.h"
#include "mkdx/crt_compat.h"
namespace mkdx {
    namespace glue {
// 0x008AFE60 - serial_queue_write_008AFE60
// symbol-map: likely
// queues a block into the serial ring buffer under its critical section
// @lift 008AFE60
// @branches 19
// @indirect 2
uint32_t serial_queue_write_008AFE60(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a2)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t __df__ = guest_undefined();
    uint32_t _n = guest_undefined();
    uint32_t _cb = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t170;
    uint32_t ebp_unk = guest_undefined();
    uint32_t t174;
    uint32_t t177;
    uint32_t t179;
    uint32_t eax_unk = guest_undefined();
    uint32_t t188;
    uint32_t t191;
    uint32_t t193;
    uint32_t t202;
    uint32_t t207;
    uint32_t t209;
    uint32_t ebx_unk = guest_undefined();
    uint32_t t212;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    if (field<uint32_t>(a0, 0x98) == 0) {
        WaitForSingleObject(arg0, arg1);
        if (field<uint32_t>(a0, 0xa0) != 0) {
            if (field<uint32_t>(a0, 0xa0) == 1) goto L_008AFE98;
            if (field<uint32_t>(a0, 0xa0) != 2) goto L_008AFEBC;
        }
        if (!__df__) {
            if (_n) {
                if (a0 + 0x4B - a0 >= _cb && a0 - (a0 + 0x4B) >= _cb) {
                    t170 = field<uint32_t>(a0, 0xa0);
                    guest_memcpy(a0 + 0x4B, a0, _cb);
                }
                __l_loop171:;
                if (_n) {
                    gmem<uint32_t>(a0 + 0x4B + _cb) = gmem<uint32_t>(a0 + _cb);
                    goto __l_loop171;
                }
            }
        }
        __l_loop172:;
        if (0) {
            gmem<uint32_t>(edi_unk) = gmem<uint32_t>(esi_unk);
            goto __l_loop172;
        }
        gmem<uint16_t>(edi_unk) = gmem<uint16_t>(esi_unk);
        gmem<uint8_t>(edi_unk + (__df__ ? -2 : 2)) = gmem<uint8_t>(esi_unk + (__df__ ? -2 : 2));
        field<uint32_t>(a0, 0x9c) = t170;
        field<uint32_t>(a0, 0xa0) = 0xFFFFFFFF;
        L_008AFEBC:;
        ReleaseMutex(g_00EAFB10, arg0);
    }
    if (field<uint32_t>(a0, 0x9c) != 0) {
        if (field<uint32_t>(a0, 0x9c) != 1) {
            if (field<uint32_t>(a0, 0x9c) - 1 != 1) goto L_008B0124;
            if (field<uint32_t>(a0, 0x98) != 0) {
                if (field<uint32_t>(a0, 0x98) != 1) goto L_008B00C2;
                t174 = field<uint32_t>(ebp_unk, 0xc);
                gmem<uint8_t>(field<uint32_t>(ebp_unk, 0xc) + a2 * 1) = 0x7D;
                gmem<uint32_t>(a2 + t174 * 1 + 1) = field<uint32_t>(a0, 0x69);
                gmem<uint32_t>(a2 + t174 * 1 + 5) = field<uint32_t>(a0, 0x6d);
                t177 = field<uint32_t>(a0, 0x71);
                gmem<uint32_t>(a2 + t174 * 1 + 9) = field<uint32_t>(a0, 0x71);
                gmem<uint16_t>(a2 + t174 * 1 + 13) = (uint16_t)(t177 & 0xFFFF0000 | field<uint16_t>(a0, 0x75) & 0xFFFF);
                gmem<uint8_t>(t174 + (a2 + 15) * 1) = 0x7F;
                field<uint32_t>(a0, 0x98) = 0;
                return a2 + 15 + 1;
            }
            t179 = field<uint32_t>(ebp_unk, 0xc);
            gmem<uint8_t>(field<uint32_t>(ebp_unk, 0xc) + a2 * 1) = 0x7E;
            gmem<uint32_t>(a2 + t179 * 1 + 1) = field<uint32_t>(a0, 0x4b);
            gmem<uint32_t>(a2 + t179 * 1 + 5) = field<uint32_t>(a0, 0x4f);
            gmem<uint32_t>(a2 + t179 * 1 + 9) = field<uint32_t>(a0, 0x53);
            gmem<uint16_t>(a2 + t179 * 1 + 13) = (uint16_t)field<uint16_t>(a0, 0x57);
            gmem<uint8_t>(a2 + 15 + t179 * 1) = 0x78;
            L_008AFF65:;
            gmem<uint32_t>(eax_unk + (a2 + 15 + 1)) = field<uint32_t>(a0, 0x5a);
            gmem<uint32_t>(eax_unk + (a2 + 15 + 1) + 4) = field<uint32_t>(a0, 0x5e);
            gmem<uint32_t>(eax_unk + (a2 + 15 + 1) + 8) = field<uint32_t>(a0, 0x62);
            gmem<uint16_t>(eax_unk + (a2 + 15 + 1) + 12) = (uint16_t)field<uint16_t>(a0, 0x66);
            field<uint32_t>(a0, 0x98) = 1;
            return a2 + 15 + 1 + 14;
        }
        if (field<uint32_t>(a0, 0x98) != 0) {
            if (field<uint32_t>(a0, 0x98) != 1) {
                if (field<uint32_t>(a0, 0x98) - 1 != 1) goto L_008B00C2;
                t188 = field<uint32_t>(ebp_unk, 0xc);
                gmem<uint8_t>(field<uint32_t>(ebp_unk, 0xc) + a2 * 1) = 0x7E;
                gmem<uint32_t>(a2 + t188 * 1 + 1) = field<uint32_t>(a0, 0x87);
                gmem<uint32_t>(a2 + t188 * 1 + 5) = field<uint32_t>(a0, 0x8b);
                t191 = field<uint32_t>(a0, 0x8f);
                gmem<uint32_t>(a2 + t188 * 1 + 9) = field<uint32_t>(a0, 0x8f);
                gmem<uint16_t>(a2 + t188 * 1 + 13) = (uint16_t)(t191 & 0xFFFF0000 | field<uint16_t>(a0, 0x93) & 0xFFFF);
                gmem<uint8_t>(t188 + (a2 + 15) * 1) = 0x7F;
                field<uint32_t>(a0, 0x98) = 0;
                return a2 + 15 + 1;
            }
            t193 = field<uint32_t>(ebp_unk, 0xc);
            gmem<uint8_t>(field<uint32_t>(ebp_unk, 0xc) + a2 * 1) = 0x7A;
            gmem<uint32_t>(a2 + t193 * 1 + 1) = field<uint32_t>(a0, 0x69);
            gmem<uint32_t>(a2 + t193 * 1 + 5) = field<uint32_t>(a0, 0x6d);
            gmem<uint32_t>(a2 + t193 * 1 + 9) = field<uint32_t>(a0, 0x71);
            gmem<uint16_t>(a2 + t193 * 1 + 13) = (uint16_t)field<uint16_t>(a0, 0x75);
            gmem<uint8_t>(a2 + t193 * 1 + 15) = 0x7C;
            gmem<uint32_t>(t193 + (a2 + 15 + 1)) = field<uint32_t>(a0, 0x78);
            gmem<uint32_t>(t193 + (a2 + 15 + 1) + 4) = field<uint32_t>(a0, 0x7c);
            gmem<uint32_t>(t193 + (a2 + 15 + 1) + 8) = field<uint32_t>(a0, 0x80);
            gmem<uint16_t>(t193 + (a2 + 15 + 1) + 12) = (uint16_t)field<uint16_t>(a0, 0x84);
            field<uint32_t>(a0, 0x98) = 2;
            return a2 + 15 + 1 + 14;
        }
        t202 = field<uint32_t>(ebp_unk, 0xc);
        gmem<uint8_t>(field<uint32_t>(ebp_unk, 0xc) + a2 * 1) = 0x7B;
        gmem<uint32_t>(a2 + t202 * 1 + 1) = field<uint32_t>(a0, 0x4b);
        gmem<uint32_t>(a2 + t202 * 1 + 5) = field<uint32_t>(a0, 0x4f);
        gmem<uint32_t>(a2 + t202 * 1 + 9) = field<uint32_t>(a0, 0x53);
        gmem<uint16_t>(a2 + t202 * 1 + 13) = (uint16_t)field<uint16_t>(a0, 0x57);
        gmem<uint8_t>(a2 + 15 + t202 * 1) = 0x7D;
        goto L_008AFF65;
    }
    if (field<uint32_t>(a0, 0x9c) != 0) {
        if (field<uint32_t>(a0, 0x9c) == 0) {
            t207 = field<uint32_t>(ebp_unk, 0xc);
            gmem<uint8_t>(field<uint32_t>(ebp_unk, 0xc) + a2 * 1) = 0x7A;
            gmem<uint32_t>(a2 + t207 * 1 + 1) = field<uint32_t>(a0, 0x69);
            t209 = field<uint32_t>(a0, 0x6d);
            gmem<uint32_t>(a2 + t207 * 1 + 5) = field<uint32_t>(a0, 0x6d);
            gmem<uint32_t>(a2 + t207 * 1 + 9) = field<uint32_t>(a0, 0x71);
            gmem<uint16_t>(a2 + t207 * 1 + 13) = (uint16_t)(t209 & 0xFFFF0000 | field<uint16_t>(a0, 0x75) & 0xFFFF);
            gmem<uint8_t>(t207 + a2 * 1 + 15) = 0x7F;
        }
        field<uint32_t>(a0, 0x98) = 0;
        return ebx_unk;
    }
    t212 = field<uint32_t>(ebp_unk, 0xc);
    gmem<uint8_t>(field<uint32_t>(ebp_unk, 0xc) + a2 * 1) = 0x78;
    gmem<uint32_t>(a2 + t212 * 1 + 1) = field<uint32_t>(a0, 0x4b);
    gmem<uint32_t>(a2 + t212 * 1 + 5) = field<uint32_t>(a0, 0x4f);
    gmem<uint32_t>(a2 + t212 * 1 + 9) = field<uint32_t>(a0, 0x53);
    gmem<uint16_t>(a2 + t212 * 1 + 13) = (uint16_t)field<uint16_t>(a0, 0x57);
    gmem<uint8_t>(a2 + t212 * 1 + 15) = 0x79;
    gmem<uint32_t>(t212 + (a2 + 0x10)) = field<uint32_t>(a0, 0x5a);
    gmem<uint32_t>(t212 + (a2 + 0x10) + 4) = field<uint32_t>(a0, 0x5e);
    gmem<uint32_t>(t212 + (a2 + 0x10) + 8) = field<uint32_t>(a0, 0x62);
    gmem<uint16_t>(t212 + (a2 + 0x10) + 12) = (uint16_t)field<uint16_t>(a0, 0x66);
    field<uint32_t>(a0, 0x98) = 1;
    L_008B0124:;
    return ebx_unk;
    L_008AFE98:;
    L_008B00C2:;
}
// 0x008B0240 - serial_queue_flush_008B0240
// symbol-map: likely
// drains the serial ring buffer for the current node under its critical section
// @lift 008B0240
// @branches 3
// @indirect 2
// @calls 008B0130
uint32_t serial_queue_flush_008B0240(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi)
{
    int64_t _p = guest_undefined();
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    (void)in_eax;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    if (g_00EC5C00 != 0) {
        if (_p + 0xEC6C94 != 0) {
            WaitForSingleObject(arg0, arg1);
            gmem<uint32_t>(_p + 0xEC6C94 + 0xA0) = 0;
            do {
                sub_008B0130(esi_unk);
            } while (_p + 0xEC6C94 != 0);
            ReleaseMutex(g_00EAFB10, g_00EAFB10);
        }
    }
    return guest_undefined();
}
// 0x008B0390 - serial_ring_push_byte_008B0390
// symbol-map: likely
// writes one byte into the 0x100-byte serial ring at +0x100 and advances the write index
// @lift 008B0390
// @branches 4
// @indirect 3
uint32_t serial_ring_push_byte_008B0390(uint32_t in_ebx, uint32_t in_esi, uint32_t a3, uint32_t a0)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t t28;
    (void)a3;
    WaitForSingleObject(arg0, arg1);
    gmem<uint8_t>(field<uint16_t>(in_esi, 0x102) + in_esi * 1) = (uint8_t)(in_ebx & 0xFFFFFF00 | a0 & 0xFF);
    if ((int32_t)field<uint16_t>(in_esi, 0x100) < 0x100) {
        if ((int32_t)((uint16_t)(eax_unk & 0xFFFF0000 | (uint16_t)eax_unk + 1 & 0xFFFF) & 0x800000FF) >= 0) goto L_008B03DA;
        L_008B03DA:;
        ++field<uint16_t>(in_esi, 0x100);
        field<uint16_t>(in_esi, 0x102) = (uint16_t)ecx_unk;
    return ReleaseMutex(field<uint32_t>(in_esi, 0x108), arg0);
    }
    if ((int32_t)((uint16_t)(eax_unk & 0xFFFF0000 | (uint16_t)eax_unk + 1 & 0xFFFF) & 0x800000FF) >= 0) goto L_008B040D;
    L_008B040D:;
    field<uint16_t>(in_esi, 0x102) = (uint16_t)ecx_unk;
    if ((int32_t)((uint16_t)((edx_unk & 0xFFFF0000 | field<uint16_t>(in_esi, 0x104) & 0xFFFF) & 0xFFFF0000 | (uint16_t)(edx_unk & 0xFFFF0000 | field<uint16_t>(in_esi, 0x104) & 0xFFFF) + 1 & 0xFFFF) & 0x800000FF) >= 0) goto L_008B042E;
    L_008B042E:;
    t28 = field<uint32_t>(in_esi, 0x108);
    field<uint16_t>(in_esi, 0x104) = (uint16_t)eax_unk;
    return ReleaseMutex(t28, arg0);
}
// 0x008B04D0 - serial_ring_pop_bytes_008B04D0
// symbol-map: likely
// removes bytes from the 0x100-byte serial ring at +0x100 and advances the read index
// @lift 008B04D0
// @branches 2
// @indirect 2
uint32_t serial_ring_pop_bytes_008B04D0(uint32_t in_eax, uint32_t in_esi, uint32_t in_edi)
{
    uint32_t arg0 = guest_undefined();
    uint32_t arg1 = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t t14;
    (void)in_edi;
    WaitForSingleObject(arg0, arg1);
    if (in_eax <= (uint16_t)field<uint16_t>(in_esi, 0x100)) goto L_008B04F2;
    L_008B04F2:;
    if ((int32_t)(field<uint16_t>(in_esi, 0x104) + edi_unk & 0x800000FF) >= 0) goto L_008B050B;
    L_008B050B:;
    t14 = field<uint16_t>(in_esi, 0x100) - edi_unk;
    field<uint16_t>(in_esi, 0x104) = (uint16_t)ecx_unk;
    field<uint16_t>(in_esi, 0x100) = (uint16_t)t14;
    ReleaseMutex(arg0);
    return edi_unk;
}
    }
}
