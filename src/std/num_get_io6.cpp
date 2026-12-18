// ---------------------------------------------------------------------------
// num_get_io6.cpp - num_get continuation bodies (B04-std cont-io6).
//
// 0x008B3FA0: locale facet initializer (see the block comment above it).
// 0x008BEB90: num_get slot-11 body (vtable 0x00944C0C), an 8-argument
// do_get-shaped function: it parses the current field either as a boolalpha
// text (ios flag 0x4000 set) or through the numeric engine 0x008BCF49 +
// __Stoulx, then reports the updated iterator, the iostate bits and a byte
// result.
//
// The SEH frames (__SEH_prolog_var / __EH_prolog3_GS, the [ebp-4] state
// counter) are scaffolding and are not modelled (batch convention); the
// helpers appear by name.
// ---------------------------------------------------------------------------
#include "mkdx/std/num_get_io6.h"
namespace mkdx {
    namespace stdx {
namespace {

// Facet vtables installed by 0x008B3FA0's create arms (address -> owning class
// per the symbol map's vtable-slot entries).
constexpr std::uintptr_t kVtNumGet_009448FC = 0x009448FC;   // num_get family
constexpr std::uintptr_t kVtNumPut_00944930 = 0x00944930;   // num_put family
constexpr std::uintptr_t kVtNumpunct_00944958 = 0x00944958; // numpunct family
constexpr std::uintptr_t kVtCodecvt_009448AC = 0x009448AC;  // codecvt family

} // namespace
// ===========================================================================
// 0x008B3FA0 - locale facet initializer (symbol-map name is a placeholder:
// the body is the locale's facet setup, not a num_get-only initializer).
// ===========================================================================
// @lift 008B3FA0
// @branches 16
// @indirect 0
void *num_get__vtable_init_008B3FA0(const void *locinfo, uint32_t cat,
                                    void *locimp, const void *source)
{
    __SEH_prolog_var(g_ehHandler_008F1D84, 4);  // lift 5-7 (SEH frame, not modelled)
    LocaleFacet *f;
    unsigned id;

    // ---- cat & 0x2: facet A, ctor 0x00429940, 0x18 bytes -------------------
    uint32_t hasA = cat & 0x2u;                  // [ebp-0x10], re-tested below
    if (hasA) {
        if (source == 0) {
            LocaleFacet *mem = (LocaleFacet *)operator_new(0x18);
            if (mem)
                f = (LocaleFacet *)ctype__vtable_init_00429940(mem, locinfo, 0);
            else
                f = 0;
            id = std_locale_id_operator_unsigned_int(&g_id_ctype_AAA5AC);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_ctype_AAA5AC);
            f = msg_bad_cast_00429BF0(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- cat & 0x8: num_get-family facet, vtable 0x009448FC, 0x10 bytes ----
    uint32_t hasNum = cat & 0x8u;                // the guest keeps it in [ebp+0x10]
    if (hasNum) {
        if (source == 0) {
            LocaleFacet *mem = (LocaleFacet *)operator_new(0x10);
            if (mem) {
                mem->refs = 0;
                mem->vptr = (void *)kVtNumGet_009448FC;
                uint64_t pair = crt_getcoll_008B3631();  // returned in eax:edx
                mem->f08 = (uint32_t)pair;
                mem->f0C = (uint32_t)(pair >> 32);
                f = mem;
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_num_get_AAA794);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_num_get_AAA794);
            f = msg_bad_cast_008B3F03(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- cat & 0x8 again: num_put-family facet, vtable 0x00944930 ---------
    if (hasNum) {
        if (source == 0) {
            LocaleFacet *mem = (LocaleFacet *)operator_new(0x10);
            if (mem) {
                mem->refs = 0;
                mem->vptr = (void *)kVtNumPut_00944930;
                uint64_t pair = crt_getcoll_008B3631();  // returned in eax:edx
                mem->f08 = (uint32_t)pair;
                mem->f0C = (uint32_t)(pair >> 32);
                f = mem;
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_num_put_EC5BA4);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_num_put_EC5BA4);
            f = msg_bad_cast_004BD8E0(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- cat & 0x8 again: numpunct-family facet, vtable 0x00944958 --------
    if (hasNum) {
        if (source == 0) {
            LocaleFacet *mem = (LocaleFacet *)operator_new(0x18);
            // The guest also records `mem` in the [ebp+0x10] slot and the SEH
            // state 7/8 around the constructor (scaffolding, not modelled).
            if (mem) {
                mem->refs = 0;
                mem->vptr = (void *)kVtNumpunct_00944958;
                msg_false_004BDD10(mem, locinfo, 0);
                f = mem;
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_numpunct_EC5BA0);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_numpunct_EC5BA0);
            f = msg_bad_cast_004BDA20(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- cat & 0x2 again: codecvt-family facet, vtable 0x009448AC ---------
    if (hasA) {
        if (source == 0) {
            LocaleFacet *mem = (LocaleFacet *)operator_new(8);
            if (mem) {
                mem->refs = 0;
                mem->vptr = (void *)kVtCodecvt_009448AC;
                f = mem;
            } else {
                f = 0;
            }
            id = std_locale_id_operator_unsigned_int(&g_id_codecvt_EC5B9C);
        } else {
            id = std_locale_id_operator_unsigned_int(&g_id_codecvt_EC5B9C);
            f = msg_bad_cast_00429070(source);
        }
        bad_alloc__vtable_init_008B3C4F(locimp, f, id);
    }

    // ---- shared facet-set initializers ------------------------------------
    collate__vtable_init_008C4AF9(locinfo, (int)cat, locimp, source); // 008B41CB
    ctype__vtable_init_008C0C22(locinfo, (int)cat, locimp, source);   // 008B41D8
    ctype__vtable_init_008C11FF(locinfo, (int)cat, locimp, source);   // 008B41E5

    // 008B41EA: the category mask is OR-ed into the locale's mask word.
    LocimpFacsimile *target = (LocimpFacsimile *)locimp;
    target->cat |= cat;

    // 008B41F0: the locale name is the _Locinfo text (std::string at +0x1C,
    // inline buffer at +0x20 when the pointer is null).
    const LocinfoFacsimile *info = (const LocinfoFacsimile *)locinfo;
    const char *name = info->namePtr;
    if (name == 0)
        name = info->nameBuf;
    uses_crt_0074F790(&target->name, name);      // 008B4201

    __security_failure_stub();                  // 008B4208 (SEH epilog)
    return locimp;                              // 008B4206
}
// ===========================================================================
// 0x008BEB90 - num_get slot 11 (vtable 0x00944C0C)
// ===========================================================================
// @lift 008BEB90
// @this ecx
// @class num_get_facet_io6
// @branches 7
// @indirect 0
// @extra 0x14 (ios_base argument in a1C, not this)
uint32_t num_get__vslot11_00944C0C(uint32_t a08, uint32_t a0C, uint32_t a10,
                                   uint32_t a14, uint32_t a18, uint32_t a1C,
                                   uint32_t a20, uint32_t a24, uint32_t self)
{
    __EH_prolog3_GS(g_ehHandler_008F2274, 0x60); // lift 5-7 (SEH frame, not modelled)
    uint32_t v68 = a08;              // [ebp-0x68] out: the final iterator pair
    uint32_t v58 = a20;              // [ebp-0x58] iostate out
    uint32_t v6C = a24;              // [ebp-0x6C] byte out
    uint32_t v54 = self;             // [ebp-0x54] this, reused as a locale temp
    uint32_t v50 = 0xFFFFFFFFu;      // [ebp-0x50] status, starts -1
    basic_ios_flags_io6 *ios = (basic_ios_flags_io6 *)(uintptr_t)a1C;
    (void)a18;                      // [ebp+0x18] is never read
    uint32_t ebx = 1;                // [008BEBB4] inc ebx
    uint32_t edi = 0;

    StringTemp str1 = {};           // [ebp-0x4C] buffer, size +0x10, cap +0x14
    StringTemp str2 = {};           // [ebp-0x2C]
    StringTemp str3 = {};           // [ebp-0x30]
    uint32_t v64 = 0;               // [ebp-0x64] __Stoulx end pointer
    uint32_t v5C = 0;               // [ebp-0x5C] locale/status word
    uint32_t v60 = 0;               // [ebp-0x60] locale temp

    if (ios->flags & 0x4000u) {      // 008BEBB5 je 008BEC98 (boolalpha)
        // ---- boolalpha arm: build the "true"/"false" text -----------------
        uint32_t loc = helper_num_get_00429700(&v54); // 008BEBCE
        v50 = msg_bad_cast_008B82E8(loc);             // 008BEBD9
        helper_num_get_0042A0D0(&v54);                // 008BEBEB

        // 008BEBF0-01: empty string, SSO capacity 7.
        str1.cap = 7;                                // 008BEBF7
        str1.size = 0;                               // 008BEBFE
        *(uint16_t *)str1.storage = 0;                // 008BEC01
        num_get__set_field_0x10_008BAF1A(&str1, ebx, edi); // 008BEC05
        uint32_t text = std_curr_symbol_008B8F82(v50, &str2); // 008BEC14
        msg_invalid_string_position_008B901F(&str1, text, edi, 0xFFFFFFFFu); // 008BEC23
        money_get__tidy_008B6CC8(&str2, ebx, edi);    // 008BEC30
        helper_money_put_008B9E88(&str1, ebx, edi);   // 008BEC3A
        text = std_positive_sign_008B8B10(v50, &str2); // 008BEC46
        msg_invalid_string_position_008B901F(&str1, text, edi, 0xFFFFFFFFu); // 008BEC55
        money_get__tidy_008B6CC8(&str2, ebx, edi);    // 008BEC62
        // 008BEC67-70: SSO-aware text pointer of str1.
        v50 = time_get__member_008BB03F(&a0C, &a14, 2, string_data(str1)); // 008BEC7E
        money_get__tidy_008B6CC8(&str1, ebx, edi);    // 008BEC91
    } else {
        // ---- numeric arm --------------------------------------------------
        v5C = 0;                                        // 008BEC9E
        uint32_t loc = helper_num_get_00429700(&v60);   // 008BECA1
        uint32_t flags = ios->flags;                     // 008BECA6
        uint32_t radix = msg_0123456789abcdefabcdef_008BCF49(
            v54, &str3, &a0C, &a14, flags, loc, &v5C);   // 008BECC5
        uint32_t n = __Stoulx(&str3, &v64, radix);       // 008BECD6
        helper_num_get_0042A0D0(&v60);                   // 008BECE7
        // 008BECEC-FB: keep the count only when __Stoulx consumed digits
        // (end != begin), the status word is clear and the count is <= 1.
        if ((uintptr_t)v64 != (uintptr_t)&str3 && v5C == 0 && n <= 1)
            v50 = n;                                    // 008BECFD
    }

    // ---- shared tail ------------------------------------------------------
    bool atEnd = std_istreambuf_iterator_equal(&a0C, &a14); // 008BED07
    uint32_t *state = (uint32_t *)(uintptr_t)v58;
    if (atEnd)                             // 008BED11 je
        *state |= 1;                       // 008BED13 iostate bit 1
    if ((int32_t)v50 < 0) {                 // 008BED15/18 jge
        *state |= 2;                       // 008BED1A iostate bit 2
    } else {
        *(uint8_t *)(uintptr_t)v6C = (v50 != 0); // 008BED22 setne al
    }
    *(uint32_t *)(uintptr_t)v68 = a0C;      // 008BED2D
    *(uint32_t *)(uintptr_t)(v68 + 4) = a10; // 008BED32
    __security_check_cookie_report();      // 008BED35
    return v68;                            // 008BED2A
}
    }
}
