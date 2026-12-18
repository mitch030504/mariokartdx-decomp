// ---------------------------------------------------------------------------
// tree.cpp - reconstructed glue sources, group "tree" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/tree.h"
namespace mkdx {
    namespace glue {
// 0x00860B70 - tree_child_find_00860B70
// symbol-map: likely
// Searches a node's child array for a child whose id matches the key, descending recursively
//   when needed.
// @lift 00860B70
// @this ecx
// @branches 9
// @indirect 0
// @calls 00862210
uint32_t tree_child_find_00860B70(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t ebp_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t r9;
    uint32_t esi_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t10;
    uint32_t v_m8;
    (void)self;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    (void)a1;
    v_m8 = 0;
    if ((int32_t)field<uint32_t>(a0, 0x500) > 0) {
        a0 = 0;
        do {
            if (gmem<uint32_t>(field<uint32_t>(a0, 0x504) + field<uint32_t>(ebp_unk, 0x8) + 0x4C) == 0) goto L_00860BA5;
            if (ecx_unk == field<uint32_t>(ebp_unk, 0xc)) {
                L_00860BA5:;
                if (field<uint32_t>(eax_unk, 0x5c) == 0) goto L_00860BD6;
                if ((int32_t)field<uint32_t>(eax_unk, 0x58) <= 0) goto L_00860BD6;
                do {
                    r9 = sub_00862210(a0, edx_unk, field<uint32_t>(ebp_unk, 0xc));
                    if (r9 != 0) goto L_00860BEE;
                } while ((int32_t)(esi_unk + 1) < (int32_t)edi_unk);
            } else {
                if (eax_unk != 0) goto L_00860BEE;
            }
            t10 = field<uint32_t>(ebp_unk, 0xfffffffc);
            field<uint32_t>(ebp_unk, 0x8) += 0x2F0;
            field<uint32_t>(ebp_unk, 0xfffffffc) = t10 + 1;
        } while ((int32_t)(t10 + 1) < (int32_t)field<uint32_t>(a0, 0x500));
    }
    L_00860BEE:;
    return guest_undefined();
    L_00860BD6:;
}
// 0x00862210 - tree_child_find_recursive_00862210
// symbol-map: likely
// Recursive helper for 0x860B70: checks a node id then descends into its children.
// @lift 00862210
// @this ecx
// @branches 6
// @indirect 0
// @calls 00862210
uint32_t tree_child_find_recursive_00862210(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0, uint32_t a1)
{
    uint32_t t7;
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t r8;
    uint32_t ebx_unk = guest_undefined();
    uint32_t v_m8;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a3;
    t7 = field<uint32_t>(a0, 0x4c);
    v_m8 = self;
    if (t7 != 0) {
        if (eax_unk != a1) goto L_00862230;
        return a0;
    }
    if (field<uint32_t>(a0, 0x5c) != 0) {
        if ((int32_t)field<uint32_t>(a0, 0x58) <= 0) goto L_00862263;
        do {
            r8 = sub_00862210(field<uint32_t>(ebp_unk, 0xfffffffc), field<uint32_t>(a0, 0x5c) + edi_unk, field<uint32_t>(ebp_unk, 0xc));
            if (r8 != 0) goto L_00862265;
        } while ((int32_t)(ebx_unk + 1) < (int32_t)field<uint32_t>(a0, 0x58));
    }
    L_00862265:;
    return guest_undefined();
    L_00862230:;
    L_00862263:;
}
// 0x00863270 - tree_find_by_id_and_bits_00863270
// symbol-map: likely
// Walks the root tree at [this+0x3D0]+0x30 and returns the entry matching an id and a bitset.
// @lift 00863270
// @branches 10
// @indirect 0
// @calls 00860B70
uint32_t tree_find_by_id_and_bits_00863270(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a2, uint32_t a0)
{
    uint32_t eax_unk = guest_undefined();
    uint32_t v_mC_unk = guest_undefined();
    uint32_t r41;
    uint32_t c = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t v_m8_unk = guest_undefined();
    uint32_t t44;
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t r46;
    uint32_t t47;
    uint32_t edx_unk = guest_undefined();
    uint32_t v_m1C_unk = guest_undefined();
    uint32_t ecx_unk = guest_undefined();
    uint32_t v_m20_unk = guest_undefined();
    uint32_t v_m10_unk = guest_undefined();
    uint32_t t50;
    uint32_t v_m14_unk = guest_undefined();
    uint32_t t52;
    uint32_t t51;
    uint32_t v_m14;
    uint32_t v_mC;
    uint32_t v_m1C;
    uint32_t v_m10;
    uint32_t v_m8;
    uint32_t v_m18;
    uint32_t v_m20;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a2;
    if (field<uint32_t>(a0, 0x3d0) != 0) {
        if (field<uint32_t>(field<uint32_t>(a0, 0x3d0), 0x30) == 0) goto L_0086336A;
        if ((int32_t)field<uint32_t>(field<uint32_t>(field<uint32_t>(a0, 0x3d0), 0x30), 0x1c) <= 0) goto L_0086336A;
        v_m14 = 0;
        v_mC = 0;
        do {
            r41 = sub_00860B70(a0, gmem<uint32_t>(field<uint32_t>(eax_unk, 0x20) + v_mC_unk));
            v_m1C = gmem<uint32_t>(field<uint32_t>(eax_unk, 0x20) + v_mC_unk + 8);
            v_m10 = 0;
            if ((int32_t)field<uint32_t>(r41, 0x50) > 0) {
                v_m8 = 0;
                v_m18 = c << 1;
                goto L_008632E3;
                do {
                    L_008632E3:;
                    t44 = gmem<uint32_t>(field<uint32_t>(ebx_unk, 0x54) + v_m8_unk);
                    gmem<uint32_t>(field<uint32_t>(ebx_unk, 0x54) + v_m8_unk + 0x104) = ebx_unk;
                    if ((field<uint32_t>(t44, 0x44) & c << 1) == 0) goto L_00863335;
                    r46 = sub_00860B70(a0, field<uint32_t>(edi_unk, 0x4));
                    t47 = gmem<uint32_t>(esi_unk);
                    v_m20 = r46;
                    if (field<uint32_t>(t47, 0x40) <= 0) goto L_00863335;
                    L_00863315:;
                    if (gmem<uint32_t>(edx_unk) == v_m1C_unk) {
                        if (ecx_unk + 1 < gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 0x40)) goto L_00863315;
                    } else {
                        gmem<uint32_t>(field<uint32_t>(esi_unk, 0x108) + ecx_unk * 4) = v_m20_unk;
                    }
                    t50 = v_m10_unk;
                    v_m8 = v_m8_unk + 0x120;
                    v_m10 = t50 + 1;
                } while (t50 + 1 < field<uint32_t>(ebx_unk, 0x50));
            }
            t51 = field<uint32_t>(field<uint32_t>(a0, 0x3d0), 0x30);
            t52 = v_m14_unk;
            v_mC = v_mC_unk + 12;
            v_m14 = t52 + 1;
        } while ((int32_t)(t52 + 1) < (int32_t)field<uint32_t>(t51, 0x1c));
    }
    return guest_undefined();
    L_00863335:;
    L_0086336A:;
}
// 0x00891530 - tree_lower_bound_00891530
// symbol-map: likely
// Ordered-tree lower_bound keyed by the dword at node+0xC: walks left/right from [arg+4]->+4
//   and writes the bounding node pair to the output.
// @lift 00891530
// @branches 9
// @indirect 0
uint32_t tree_lower_bound_00891530(uint32_t in_eax, uint32_t a1)
{
    uint32_t ecx_unk = guest_undefined();
    uint32_t edx_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t ebx_unk = guest_undefined();
    uint32_t t4;
    if (field<uint8_t>(field<uint32_t>(field<uint32_t>(in_eax, 0x4), 0x4), 0x15) == 0) {
        do {
            if (field<uint32_t>(ecx_unk, 0xc) < gmem<uint32_t>(a1)) {
                if (field<uint8_t>(edx_unk, 0x15) != 0) {
                    if (gmem<uint32_t>(a1) >= esi_unk) goto L_00891568;
                }
            }
        } while (field<uint8_t>(ecx_unk, 0x15) == 0);
    }
    if (field<uint8_t>(edx_unk, 0x15) != 0) {
    }
    if (field<uint8_t>(ecx_unk, 0x15) == 0) {
        do {
            if (field<uint32_t>(ebp_unk, 0xc) < field<uint32_t>(ecx_unk, 0xc)) {
            }
        } while (field<uint8_t>(ecx_unk, 0x15) == 0);
    }
    t4 = field<uint32_t>(ebp_unk, 0x8);
    field<uint32_t>(ebp_unk, 0x8) = ebx_unk;
    field<uint32_t>(t4, 0x4) = edx_unk;
    return t4;
    L_00891568:;
}
    }
}
