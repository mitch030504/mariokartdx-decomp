// ---------------------------------------------------------------------------
// threshold.cpp - reconstructed glue sources, group "threshold" (4 functions)
//
// Each function starts with the guest VA it was reconstructed from
// (`// @lift VA`); the lift itself is preserved under lift/<VA>.c.
// MAPPING.tsv is the VA -> symbol table, SELFCHECK.md the cross-check.
// ---------------------------------------------------------------------------
#include "mkdx/glue/threshold.h"
namespace mkdx {
    namespace glue {
// 0x00739660 - threshold_slot_release_00739660
// symbol-map: likely
// Releases a threshold-table slot: clears its bit in the bitmap at this+0x14 and drains up to
//   five pending entries.
// @lift 00739660
// @branches 6
// @indirect 4
// @calls 005E3880, 004BA750, 007399E0
uint32_t threshold_slot_release_00739660(uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1, uint32_t a0)
{
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t44;
    uint32_t r45;
    uint32_t t46 = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t esp_after_call25 = guest_undefined();
    uint32_t t50 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t t55;
    uint32_t v_m8;
    double _fp0;
    uint64_t _n = guest_undefined();
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    (void)a0;
    v_m8 = 5;
    do {
        if (gmem<uint32_t>(edi_unk) != 0) {
            sub_005E3880(field<uint32_t>(esi_unk, 0xc0));
            if (field<uint32_t>(esi_unk, 0x8) != 0) {
                field<uint8_t>(eax_unk, 0x18) = 0;
            }
            _fp0 = 0.0;
            field<uint32_t>(esi_unk, 0xc4) = 0;
            t44 = gmem<uint32_t>(edi_unk);
            field<uint32_t>(ebp_unk, 0xfffffff8) = f2u(_fp0);
            if (field<uint32_t>(t44, 0x8) != 0) {
                if (field<uint32_t>(eax_unk, 0x8) == 0) goto L_007396EB;
                r45 = invoke(gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 12));
                if ((uint8_t)r45 == 0) goto L_007396EB;
                _fp0 = 0.0;
                field<uint32_t>(ebp_unk, 0xffffffec) = f2u(_fp0);
                field<uint32_t>(ebp_unk, 0xfffffff0) = f2u(_fp0);
                invoke(t46);
                _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                field<uint32_t>(ebp_unk, 0xfffffff4) = f2u(_fp0);
                sub_004BA750(ebp_unk - 0x14);
                _fp0 = field<uint32_t>(ebp_unk, 0xffffffec);
                gmem<uint32_t>(esp_after_call25 + -4) = f2u(_fp0);
                invoke(t50, ecx_clobber);
            }
            invoke(gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(edi_unk)) + 8));
        }
        --field<uint32_t>(ebp_unk, 0xfffffffc);
    } while (field<uint32_t>(ebp_unk, 0xfffffffc) - 1 != 0);
    sub_007399E0(field<uint32_t>(ebp_unk, 0x8));
    _d = field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x20);
    t55 = field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x1c) + _n / _d * 4;
    gmem<uint32_t>(field<uint32_t>(field<uint32_t>(ebp_unk, 0x8), 0x1c) + _n / _d * 4) |= c << 1;
    return t55;
    L_007396EB:;
}
// 0x00739740 - threshold_slot_claim_00739740
// symbol-map: likely
// Claims a threshold-table slot: sets its bit in the bitmap and refreshes the cached value
//   through the shared FPU leaf.
// @lift 00739740
// @branches 10
// @indirect 5
// @calls 007399E0, 005E3880, 004BA750
uint32_t threshold_slot_claim_00739740(uint32_t in_eax, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a1)
{
    uint64_t _n = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t esi_unk = guest_undefined();
    uint32_t eax_unk = guest_undefined();
    uint32_t ebp_unk = guest_undefined();
    uint32_t t65;
    uint32_t r66;
    uint32_t t67 = guest_undefined();
    uint32_t cpu_st = guest_undefined();
    uint32_t _ft0 = guest_undefined();
    uint32_t esp_after_call29 = guest_undefined();
    uint32_t t71 = guest_undefined();
    uint32_t ecx_clobber = guest_undefined();
    uint32_t r74;
    uint32_t esp_after_call0 = guest_undefined();
    uint32_t t75 = guest_undefined();
    uint32_t v_m8;
    double _fp0;
    (void)in_ebx;
    (void)in_esi;
    (void)in_edi;
    (void)a1;
    _d = gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0x18);
    gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0x14) + _n / _d * 4) |= c << 1;
    _d = gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0x18);
    if ((gmem<uint32_t>(gmem<uint32_t>(gmem<uint32_t>(in_eax) + 0x14) + _n / _d * 4) & c << 1) != 0) {
        sub_007399E0(_n % _d);
        v_m8 = 5;
        do {
            if (gmem<uint32_t>(edi_unk) != 0) {
                sub_005E3880(field<uint32_t>(esi_unk, 0xc0));
                if (field<uint32_t>(esi_unk, 0x8) != 0) {
                    field<uint8_t>(eax_unk, 0x18) = 0;
                }
                _fp0 = 0.0;
                field<uint32_t>(esi_unk, 0xc4) = 0;
                t65 = gmem<uint32_t>(edi_unk);
                field<uint32_t>(ebp_unk, 0xfffffff8) = f2u(_fp0);
                if (field<uint32_t>(t65, 0x8) != 0) {
                    if (field<uint32_t>(eax_unk, 0x8) == 0) goto L_00739817;
                    r66 = invoke(gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 12));
                    if ((uint8_t)r66 == 0) goto L_00739817;
                    _fp0 = 0.0;
                    field<uint32_t>(ebp_unk, 0xffffffec) = f2u(_fp0);
                    field<uint32_t>(ebp_unk, 0xfffffff0) = f2u(_fp0);
                    invoke(t67);
                    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
                    field<uint32_t>(ebp_unk, 0xfffffff4) = f2u(_fp0);
                    sub_004BA750(ebp_unk - 0x14);
                    _fp0 = field<uint32_t>(ebp_unk, 0xffffffec);
                    gmem<uint32_t>(esp_after_call29 + -4) = f2u(_fp0);
                    invoke(t71, ecx_clobber);
                }
                if (gmem<uint32_t>(gmem<uint32_t>(edi_unk) + 8) == 0) goto L_00739843;
                if (field<uint32_t>(eax_unk, 0x8) == 0) goto L_00739843;
                r74 = invoke(gmem<uint32_t>(gmem<uint32_t>(esi_unk) + 12));
                if ((uint8_t)r74 == 0) goto L_00739843;
                _fp0 = 1.0;
                gmem<uint32_t>(esp_after_call0 + -4) = f2u(_fp0);
                invoke(t75, ecx_clobber);
            }
            --field<uint32_t>(ebp_unk, 0xfffffffc);
        } while (field<uint32_t>(ebp_unk, 0xfffffffc) - 1 != 0);
    }
    return guest_undefined();
    L_00739817:;
    L_00739843:;
}
// 0x007399E0 - fpu_leaf_007399E0
// symbol-map: likely
// x87-only helper with no call sites; operates entirely on the FPU stack
// @lift 007399E0
// @this ecx
// @branches 1
// @indirect 0
uint32_t fpu_leaf_007399E0(uint32_t in_eax, uint32_t self)
{
    double _fp0;
    uint64_t _n = guest_undefined();
    uint32_t _d;
    uint32_t c = guest_undefined();
    (void)self;
    _fp0 = 0.0;
    field<uint32_t>(in_eax, 0xc) = f2u(_fp0);
    gmem<uint32_t>(in_eax) = field<uint32_t>(in_eax, 0x4);
    field<uint32_t>(in_eax, 0x4) = 0;
    field<uint32_t>(in_eax, 0x8) = 0;
    _d = field<uint32_t>(in_eax, 0x18);
    gmem<uint32_t>(field<uint32_t>(in_eax, 0x14) + _n / _d * 4) &= ~(c << 1);
    _d = field<uint32_t>(in_eax, 0x18);
    if ((gmem<uint32_t>(field<uint32_t>(in_eax, 0x14) + _n / _d * 4) & c << 1) != 0) {
        _d = field<uint32_t>(in_eax, 0x18);
        gmem<uint32_t>(field<uint32_t>(in_eax, 0x14) + _n / _d * 4) &= ~(c << 1);
        return _n / _d;
    }
    _d = field<uint32_t>(in_eax, 0x18);
    gmem<uint32_t>(field<uint32_t>(in_eax, 0x14) + _n / _d * 4) |= c << 1;
    return _n / _d;
}
// 0x00739A60 - threshold_slot_select_00739A60
// symbol-map: likely
// Selects a bucket for a float key from the 25-entry sorted (threshold, bucket id) table and
//   marks it in the slot bitmap.
// @lift 00739A60
// @this ecx
// @branches 6
// @indirect 0
// @calls 007399E0
uint32_t threshold_slot_select_00739A60(uint32_t self, uint32_t in_ebx, uint32_t in_esi, uint32_t in_edi, uint32_t a3, uint32_t a0)
{
    uint32_t fpu_top = guest_undefined();
    uint32_t t29;
    uint32_t _d;
    uint32_t c = guest_undefined();
    uint32_t _ft0;
    uint32_t cpu_st = guest_undefined();
    uint32_t fpu_sw;
    uint32_t eax_unk = guest_undefined();
    uint32_t edi_unk = guest_undefined();
    uint32_t t35;
    uint32_t v_m8;
    uint64_t _n = guest_undefined();
    double _fp0;
    double _fp1;
    (void)self;
    (void)in_ebx;
    (void)in_edi;
    (void)a3;
    _ft0 = fpu_top;
    _fp0 = a0;
    gmem<uint32_t>(in_esi) = field<uint32_t>(in_esi, 0x4);
    _d = field<uint32_t>(in_esi, 0x18);
    t29 = field<uint32_t>(in_esi, 0x14);
    v_m8 = 1;
    if ((gmem<uint32_t>(t29 + _n / _d * 4) & c << 1) != 0) {
        _ft0 = _ft0 + 7 & 7;
        _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        _fp0 = field<uint32_t>(in_esi, 0xc);
        fpu_sw = fcompare(_fp0, _fp1);
        if (((uint8_t)((_n / _d & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41) != 0) goto L_00739B29;
        sub_007399E0(_n % _d);
        _ft0 = _ft0 + 1 & 7;
        _fp0 = a0;
    }
    _ft0 = _ft0 + 7 & 7;
    _fp1 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    _fp0 = gmem<uint32_t>(field<uint32_t>(in_esi, 0x8) * 8 + 0x9F0498);
    fpu_sw = fcompare(_fp0, _fp1);
    if (!parity8((uint8_t)((eax_unk & 0xFFFF0000 | fpu_sw & 0xFFFF) >> 8) & 0x41)) {
        field<uint32_t>(in_esi, 0x4) = gmem<uint32_t>(field<uint32_t>(in_esi, 0x8) * 8 + 0x9F049C);
        _d = field<uint32_t>(in_esi, 0x18);
        if ((gmem<uint32_t>(field<uint32_t>(in_esi, 0x14) + _n / _d * 4) & c << 1) != 0) goto L_00739B00;
        field<uint32_t>(in_esi, 0x8) = edi_unk + 1;
        if (edi_unk + 1 < 0x19) goto L_00739B00;
        _d = field<uint32_t>(in_esi, 0x18);
        gmem<uint32_t>(field<uint32_t>(in_esi, 0x14) + _n / _d * 4) |= c << 1;
    }
    _d = field<uint32_t>(in_esi, 0x18);
    if ((gmem<uint32_t>(field<uint32_t>(in_esi, 0x14) + _n / _d * 4) & c << 1) == 0) {
        _ft0 = _ft0 + 7 & 7;
        _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
        t35 = field<uint32_t>(in_esi, 0x4);
        field<uint32_t>(in_esi, 0xc) = f2u(_fp0);
        return t35;
        L_00739B29:;
        return edi_unk;
    }
    _ft0 = _ft0 + 7 & 7;
    _fp0 = gmem<uint32_t>(cpu_st + (_ft0 & 7) * 4);
    return field<uint32_t>(in_esi, 0x4);
    L_00739B00:;
}
    }
}
